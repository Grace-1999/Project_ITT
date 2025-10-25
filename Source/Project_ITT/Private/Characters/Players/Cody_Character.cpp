// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Players/Cody_Character.h"

#include "BaseDebugHelper.h"
#include "EngineUtils.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/Image.h"
#include "Components/SphereComponent.h"
#include "Components/TimelineComponent.h"
#include "Components/WidgetComponent.h"
#include "DataAssets/StartupData/DataAsset_StartupBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Items/Player/PlayerWeapon/Nail/PlayerWeaponBase_Nail.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"
#include "Widget/PlayerSelect.h"

DEFINE_LOG_CATEGORY(LogCody)

ACody_Character::ACody_Character()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	ZoomTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("ZoomTimeline"));
	CameraBoom->TargetArmLength = DefaultArmLength;
	NailNum = 0;

	CrossHair = CreateDefaultSubobject<UWidgetComponent>(TEXT("CrossHair"));
	CrossHair->SetupAttachment(FollowCamera);
	
}

void ACody_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MayTargetSet();
}

void ACody_Character::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void ACody_Character::BeginPlay()
{
	Super::BeginPlay();
	
	PlayerCombatComponent->MaxAmmoCount = 3;
	MaxAmmoCount = PlayerCombatComponent->MaxAmmoCount;
	CurrentAmmoCount = 3;
	
	// GA_Zoom 바인딩 
	if (ZoomCurve)
	{
		FOnTimelineFloat ProgressFunc;
		ProgressFunc.BindUFunction(this, FName("UpdateZoom"));
		ZoomTimeline->AddInterpFloat(ZoomCurve, ProgressFunc);
	}

	if (!HasAuthority() && IsLocallyControlled())
	{
		Server_EquipWeaponNailFunc(FGameplayTag::RequestGameplayTag(FName("Player.Equip.Weapon.Nail")));
		TimerDelegate.BindUObject(this, &ACody_Character::Server_NailAdd);
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 0.1, true);
	}
}


APlayerController* ACody_Character::GetPlayerController()
{
	return UGameplayStatics::GetPlayerController(GetWorld(), 0);
}

void ACody_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACody_Character, bIsZooming);
	DOREPLIFETIME(ACody_Character, MaxAmmoCount);
	DOREPLIFETIME(ACody_Character, CurrentAmmoCount);
	DOREPLIFETIME(ACody_Character, ShootedAmmoCount);
	DOREPLIFETIME(ACody_Character, ZoomingNail);
	DOREPLIFETIME(ACody_Character, bCollectArrowComplete);
	
}

void ACody_Character::MayTargetSet()
{
	ABaseCharacter* TargetCharacter = nullptr;
	for (AActor* Actor : TActorRange<ABaseCharacter>(GetWorld()))
	{
		ABaseCharacter* OtherChar = Cast<ABaseCharacter>(Actor);
		if (!IsValid(OtherChar) || OtherChar == this) continue;

		if (OtherChar->ActorHasTag("May"))
		{
			TargetCharacter = OtherChar;
			break;
		}
	}

	if (!IsValid(TargetCharacter) || !IsValid(PlayerPointWidget)) return;

	PlayerPointWidget->SetWidgetSpace(EWidgetSpace::World);
	PlayerPointWidget->SetDrawSize(FVector2D(500, 500));
	PlayerPointWidget->SetVisibility(true);

	FVector TargetLocation = TargetCharacter->GetActorLocation();
	TargetLocation.Z += 220.0f; // 머리 위, 너무 높지 않게

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!IsValid(PC) || !IsValid(PC->PlayerCameraManager)) return;

	FVector CameraLocation = PC->PlayerCameraManager->GetCameraLocation();
	FVector ToCamera = CameraLocation - TargetLocation;
	FRotator LookRot = ToCamera.Rotation();
	float Distance = FVector::Dist2D(TargetLocation, CameraLocation);
	if (Distance > 5000.0f)
	{
		FVector ToTarget = (TargetLocation - CameraLocation).GetSafeNormal();

		// 내 캐릭터 기준으로 Z 고정
		float FixedZ = GetActorLocation().Z + 50.0f;

		FVector WidgetLocation = CameraLocation + ToTarget * 1000.0f;
		WidgetLocation.Z = FixedZ;

		FRotator WidgetRotation = FRotator(90.0f, ToTarget.Rotation().Yaw, 0.0f);

		PlayerPointWidget->SetWorldLocationAndRotation(WidgetLocation, WidgetRotation);
	}
	else
	{
		PlayerPointWidget->SetWorldLocationAndRotation(TargetLocation, LookRot);
	}
}

void ACody_Character::Server_NailMinus_Implementation()
{
	PlayerCombatComponent->NailHolsterRemoveLastNail();
}

void ACody_Character::Server_NailAdd_Implementation()
{
	NailNum += 1;
	if (NailNum <=3)
	{
		PlayerCombatComponent->NailHolsterSpawnNail();		
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}
	
}


void ACody_Character::StartZoom()
{
	if (!bIsZooming)
	{
		Server_SetIsZooming(true);
	}
}

void ACody_Character::StopZoom()
{
	if (!HasAuthority())
	{
		Server_SetIsZooming(false);
		return;
	}

	if (bIsZooming)
	{
		bIsZooming = false;
		OnRep_IsZooming();
	}
}

void ACody_Character::OnRep_IsZooming()
{
	if (ZoomTimeline)
	{
		if (bIsZooming)
		{
			ZoomTimeline->Play();
		}
		else
		{
			ZoomTimeline->Reverse();
		}
	}
}


void ACody_Character::Server_SetIsZooming_Implementation(bool bNewZooming)
{
	if (bIsZooming != bNewZooming)
	{
		bIsZooming = bNewZooming;
		OnRep_IsZooming();
	}
}


void ACody_Character::UpdateZoom(float Value)
{
	// ArmLength 조절
	float NewLength = FMath::Lerp(DefaultArmLength, ZoomedArmLength, Value);
	CameraBoom->TargetArmLength = NewLength;

	// SocketOffset 조절
	FVector NewOffset = FMath::Lerp(DefaultSocketOffset, ZoomedSocketOffset, Value);
	CameraBoom->SocketOffset = NewOffset;
}

void ACody_Character::CollectArrow()
{
	FHitResult HitResult = ViewportLineTrace();
	Server_CollectArrowAtLocation(HitResult.Location);
}

void ACody_Character::Server_CollectArrowAtLocation_Implementation(const FVector& HitLocation)
{
	if (!PlayerCombatComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("CombatComponent is NULL"));
		return;
	}

	if (PlayerCombatComponent->ShootedAmmoCount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No arrows to collect"));
		return;
	}

	float ShortestDistance = TNumericLimits<float>::Max();
	APlayerWeaponBase_Nail* ClosestArrow = nullptr;

	for (APlayerWeaponBase_Nail* Arrow : SpawnedNails)
	{
		if (!IsValid(Arrow)) continue;
		if (Arrow->Flying) continue;

		float Dist = FVector::Distance(Arrow->GetActorLocation(), HitLocation);
		if (Dist < ShortestDistance)
		{
			ShortestDistance = Dist;
			ClosestArrow = Arrow;
		}
	}

	if (ClosestArrow)
	{
		ClosestArrow->Flying = true;
		ClosestArrow->StartCurvedFollowToCody(this);
		PlayerCombatComponent->ShootedAmmoCount--;
		
		// 여기서 못을 홀스터에 다시 보이게 처리
		//PlayerCombatComponent->NailHolsterSpawnNail();

		UE_LOG(LogTemp, Warning, TEXT("Arrow collected: %s | New Ammo: %d"), *ClosestArrow->GetName(), PlayerCombatComponent->CurrentAmmoCount);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No valid arrow found near: %s"), *HitLocation.ToString());
	}
}


FHitResult ACody_Character::ViewportLineTrace()
{
	FVector WorldLocation;
	FVector WorldDirection;
	FHitResult HitResult;
	int32 ViewportSizeX;
	int32 ViewportSizeY;

	// 화면 중심 픽셀 위치를 가져옴
	GetPlayerController()->GetViewportSize(ViewportSizeX, ViewportSizeY);
	GetPlayerController()->DeprojectScreenPositionToWorld(
		ViewportSizeX / 2, ViewportSizeY / 2,
		WorldLocation, WorldDirection
	);

	FVector StartLocation = WorldLocation;
	FVector EndLocation = StartLocation + WorldDirection * 1000000.0f;

	// 충돌 설정
	FCollisionQueryParams Params;
	Params.bTraceComplex = true;
	Params.AddIgnoredActor(this);                       // Actor 무시
	Params.AddIgnoredComponent(GetMesh());              // SkeletalMesh 무시
	Params.AddIgnoredComponent(GetCapsuleComponent());  // Capsule 무시

	// 트레이스 실행
	GetWorld()->LineTraceSingleByChannel(
		HitResult,
		StartLocation,
		EndLocation,
		ECC_Visibility,
		Params
	);

	// 디버그 선
	//DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 5.0f);

	return HitResult;
}


void ACody_Character::Server_SpawnArrow_Implementation(FVector_NetQuantize ImpactPoint)
{
	if (HasAuthority()) 
	{
		PlayerCombatComponent->ShootedAmmoCount++; 
		SpawnArrowFromPlayerSocket(ImpactPoint);
	}
}

void ACody_Character::ShootArrow()
{
	if (!IsLocallyControlled())
	{
		return;
	}

	if (PlayerCombatComponent->CurrentAmmoCount>0)
	{
		FHitResult HitResult = ViewportLineTrace();

		if (HitResult.bBlockingHit)
		{
			// 서버에게 Nail 스폰 요청
			Server_SpawnArrow(HitResult.ImpactPoint);
		}
	}
}


void ACody_Character::SpawnArrowFromPlayerSocket(const FVector& ImpactPoint) 
{
	FVector SpawnLocation = FVector::ZeroVector;
	FRotator SpawnRotation = FRotator::ZeroRotator;

	GetMesh()->GetSocketWorldLocationAndRotation(FName("ShootNailSocket"),SpawnLocation,SpawnRotation);
	FVector Direction = (CrossHair->GetComponentLocation() - SpawnLocation).GetSafeNormal();
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	APlayerWeaponBase_Nail* Nail = GetWorld()->SpawnActor<APlayerWeaponBase_Nail>(
		GetBaseCombatComponent()->WeaponClass,
		SpawnLocation, 
		SpawnRotation,
		SpawnParams
	);

	if (Nail)
	{
		Nail->ProjectileMovement->Velocity = Direction * Nail->ProjectileMovement->InitialSpeed;
		Nail->ProjectileMovement->Activate(true);
		SpawnedNails.Add(Nail);
		//PlayerCombatComponent->CurrentAmmoCount--;
	}
}