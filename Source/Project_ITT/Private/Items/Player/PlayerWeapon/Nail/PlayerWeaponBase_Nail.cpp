// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Player/PlayerWeapon/Nail/PlayerWeaponBase_Nail.h"

#include "BaseDebugHelper.h"
#include "Characters/Players/Cody_Character.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"
#include "Puzzle/Trigger/TriggerPlatform.h"

DEFINE_LOG_CATEGORY(LogWeaponNail)

APlayerWeaponBase_Nail::APlayerWeaponBase_Nail()
{
	// 무기 Nail Movement
	ProjectileMovement=CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->InitialSpeed=5000;
	ProjectileMovement->MaxSpeed=5000;
	ProjectileMovement->ProjectileGravityScale=0.0;
	ProjectileMovement->SetVelocityInLocalSpace(FVector(1,0,0));
	ProjectileMovement->bAutoActivate=false;
	ProjectileMovement->UpdatedComponent = WeaponMesh;
	
	ProjectileMovement->bRotationFollowsVelocity = true; // 화살이 날아가는 방향으로 회전
	ProjectileMovement->bInitialVelocityInLocalSpace = false; // 월드 방향으로 날아가게
	
	// 콜리전
	WeaponMesh->SetSimulatePhysics(false);
	WeaponMesh->SetEnableGravity(false);
	WeaponMesh->SetNotifyRigidBodyCollision(true);

	
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics); // Collision Enabled (Query and Physics)
	WeaponMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic); // Object Type: WorldDynamic
	
	WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	WeaponMesh->SetCollisionResponseToChannel(ECC_Visibility, ECollisionResponse::ECR_Block);
	WeaponMesh->SetCollisionResponseToChannel(ECC_Camera, ECollisionResponse::ECR_Ignore);
	WeaponMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECollisionResponse::ECR_Block);
	WeaponMesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECollisionResponse::ECR_Block);
	WeaponMesh->SetCollisionResponseToChannel(ECC_Pawn, ECollisionResponse::ECR_Ignore);


	WeaponCollisionBox->SetCollisionProfileName(FName("NoCollision"));
	WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

void APlayerWeaponBase_Nail::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		SetReplicates(true);
		SetReplicateMovement(true);	
	}
	
}


void APlayerWeaponBase_Nail::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other,
	UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation,
	FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	//if (!HasAuthority()) return;

	UE_LOG(LogTemp,Warning,TEXT("HIT"));
	
	// ProjectileMovement 비활성화로 반복 충돌 방지
	if (ProjectileMovement)
	{
		ProjectileMovement->StopMovementImmediately();
		ProjectileMovement->SetActive(false); // Tick 자체 중단
	}

	FVector FinalSpawnLocation;
	FRotator FinalSpawnRotation;
	bool bIsX;

	// 태그 기반 충돌 처리
	if (ATriggerPlatform* Trigger = Cast<ATriggerPlatform>(Other))
	{
		UE_LOG(LogTemp,Warning,TEXT("HIT & Trigger In"));
		if (Trigger->GetTriggeredType().MatchesTag(FTriggerTags::Trigger_Type_Nail))
		{
			UE_LOG(LogTemp,Warning,TEXT("HIT & Trigger In & Match Tag"));
			FVector LocalImpact = UKismetMathLibrary::InverseTransformLocation(Other->GetActorTransform(), Hit.ImpactPoint);
			FinalSpawnLocation = SetFinalSpawnLocation(Other, LocalImpact, Hit.ImpactPoint, bIsX);
			FinalSpawnRotation = SetFinalSpawnRotation(HitNormal, bIsX);

			// ? 1. 물리 끄기 (이게 먼저)
			WeaponMesh->SetSimulatePhysics(false);
			WeaponMesh->SetEnableGravity(false);

			// ? 2. 콜리전 끄기 (추천)
			//WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

			// ? 3. 이동 (Teleport 사용)
			SetActorLocationAndRotation(FinalSpawnLocation, FinalSpawnRotation, false, nullptr, ETeleportType::TeleportPhysics);
		}
	}
	else
	{
		UE_LOG(LogTemp,Warning,TEXT("HIT & DisMatch Tag"));
		WeaponMesh->SetEnableGravity(true);
		WeaponMesh->SetSimulatePhysics(true);
		WeaponMesh->SetNotifyRigidBodyCollision(false);
	}
	
}


FVector APlayerWeaponBase_Nail::SetFinalSpawnLocation(AActor* Other, const FVector& LocalImpact,
	const FVector& ImpactPoint, bool& bIsX)
{
	FVector Origin, BoxExtent;
	Other->GetActorBounds(false, Origin, BoxExtent); 

	const float depthCenter = 0.9f;
	const float depthInside = 10.f; //20
	const float depthPushIn = 30.f; // 벽 안쪽으로 더 깊게 넣을 값 //70

	const float MaxBoundX = BoxExtent.X * depthCenter;
	const float MaxBoundY = BoxExtent.Y * depthCenter;

	FVector SpawnLocation = ImpactPoint;

	if (FMath::Abs(LocalImpact.X) >= FMath::Abs(LocalImpact.Y))
	{
		bIsX = true;
		if (FMath::Abs(LocalImpact.Y) > MaxBoundY)
		{
			UE_LOG(LogTemp, Display, TEXT("X O"));
			if (LocalImpact.Y >= 0)
			{
				SpawnLocation = FVector(ImpactPoint.X, ImpactPoint.Y - depthInside, ImpactPoint.Z);
			}
			else
			{
				SpawnLocation = FVector(ImpactPoint.X, ImpactPoint.Y + depthInside, ImpactPoint.Z);
			}
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("X X"));
			SpawnLocation = ImpactPoint;
		}
	}
	else
	{
		bIsX = false;
		if (FMath::Abs(LocalImpact.X) > MaxBoundX)
		{
			UE_LOG(LogTemp, Display, TEXT("Y O"));
			if (LocalImpact.X >= 0)
			{
				SpawnLocation = FVector(ImpactPoint.X - depthInside, ImpactPoint.Y, ImpactPoint.Z);
			}
			else
			{
				SpawnLocation = FVector(ImpactPoint.X + depthInside, ImpactPoint.Y, ImpactPoint.Z);
			}
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("Y X"));
			SpawnLocation = ImpactPoint;
		}
	}

	// 전방 방향 유추 (X축 또는 Y축), 박는 방향 기준 보정
	FVector ForwardDirection = FVector::ZeroVector;
	if (bIsX)
	{
		ForwardDirection = FVector(FMath::Sign(LocalImpact.X), 0.f, 0.f);
	}
	else
	{
		ForwardDirection = FVector(0.f, FMath::Sign(LocalImpact.Y), 0.f);
	}

	// 위치 보정 (전방 방향으로 밀기)
	SpawnLocation += ForwardDirection * -depthPushIn;

	return SpawnLocation;
}


FRotator APlayerWeaponBase_Nail::SetFinalSpawnRotation(const FVector& HitNormal, const bool& bIsX)
{
	if (bIsX)
	{
		return UKismetMathLibrary::MakeRotFromX( FVector(FMath::Sign(HitNormal.X),0,0)*-1);
	}
	else
	{
		return UKismetMathLibrary::MakeRotFromX( FVector(0,FMath::Sign(HitNormal.Y),0)*-1);
	}
}

void APlayerWeaponBase_Nail::StartCurvedFollowToCody(AActor* Target)
{
	if (!Target) return;

	WeaponMesh->SetSimulatePhysics(false);
	WeaponMesh->SetEnableGravity(false);
	WeaponMesh->SetAllPhysicsLinearVelocity(FVector::ZeroVector);
	WeaponMesh->SetAllPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

	TargetActor = Target;
	StartLocation = GetActorLocation();
	FlyTime = 0.f;

	// 초기 추정 거리로 비행 시간 계산 (후에 End는 계속 추적됨)
	float InitDistance = FVector::Dist(StartLocation, Target->GetActorLocation());
	const float Speed = 5000.f; // 돌아오는 속도
	FlyTotalTime = FMath::Max(0.01f, InitDistance / Speed);

	GetWorldTimerManager().SetTimer(FlyTimerHandle, this, &APlayerWeaponBase_Nail::UpdateCurvedFollow, 0.008f, true);
}


void APlayerWeaponBase_Nail::UpdateCurvedFollow()
{
	if (!TargetActor)
	{
		GetWorldTimerManager().ClearTimer(FlyTimerHandle);
		return;
	}

	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FlyTime += DeltaTime;

	// 타겟 위치: 매 프레임 추적
	USkeletalMeshComponent* Mesh = Cast<USkeletalMeshComponent>(TargetActor->GetComponentByClass(USkeletalMeshComponent::StaticClass()));
	if (!Mesh || !Mesh->DoesSocketExist(TargetSocketName)) return;

	FVector End = Mesh->GetSocketLocation(TargetSocketName);
	float Distance = FVector::Dist(StartLocation, End);

	// 곡선 위치 계산
	float Alpha = FMath::Clamp(FlyTime / FlyTotalTime, 0.f, 1.f);
	float SmoothAlpha = FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.5f); // 부드러운 가속/감속

	FVector LinearPos = FMath::Lerp(StartLocation, End, SmoothAlpha);

	FVector Forward = (End - StartLocation).GetSafeNormal();
	FVector Right = FVector::CrossProduct(FVector::UpVector, Forward).GetSafeNormal();
	float Radius = Distance * 0.04f;
	float CurveAngle = SmoothAlpha * PI;
	FVector CurveOffset = Right * FMath::Sin(CurveAngle) * Radius;

	FVector NewPos = LinearPos + CurveOffset;

	SetActorLocation(NewPos, false, nullptr, ETeleportType::TeleportPhysics);

	// 도착 판단: 위치 기준
	if (FVector::Dist(NewPos, End) < 100.f)
	{
		GetWorldTimerManager().ClearTimer(FlyTimerHandle);

		if (ACody_Character* Cody = Cast<ACody_Character>(TargetActor))
		{
			Cody->bCollectArrowComplete = true;
		}

		Destroy(); // 또는 AttachToComponent
	}
}


void APlayerWeaponBase_Nail::RPC_Wrapper(bool CurrentVisible)
{
	SetNailVisibility(CurrentVisible);
}

void APlayerWeaponBase_Nail::SetNailVisibility_Implementation(bool CurrentVisible)
{
	if (WeaponMesh)
	{
		WeaponMesh->SetVisibility(CurrentVisible);
	}
}



void APlayerWeaponBase_Nail::OnRep_IsVisible()
{
	UE_LOG(LogWeaponNail, Log, TEXT("Client Accept RepNotify"))
	WeaponMesh->SetVisibility(IsNailVisible);
	
	//SetVisibility();
}

void APlayerWeaponBase_Nail::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(APlayerWeaponBase_Nail, IsNailVisible);
}