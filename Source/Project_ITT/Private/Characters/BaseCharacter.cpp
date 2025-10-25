// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BaseCharacter.h"

#include "BaseDebugHelper.h"
#include "BaseGamePlayTags.h"
#include "EnhancedInputSubsystems.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "AbilitySystem/BaseAttributeSet.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/Image.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/Combat/CombatComponent.h"
#include "Components/Input/BaseInputComponent.h"
#include "Controllers/BasePlayerController.h"
#include "DataAssets/StartupData/DataAsset_StartupBase.h"
#include "Frameworks/GameInstances/ITTGameInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Frameworks/WorldSystem/MarkerSystem.h"
#include "HLSLTree/HLSLTreeTypes.h"
#include "Items/Player/PlayerWeapon/PlayerWeaponBase.h"
#include "Interfaces/Interactable.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"
#include "Widget/PlayerSelect.h"
#include "Materials/MaterialInterface.h"
#include "Puzzle/Trigger/TriggerPlatform.h"
#include "Sound/SoundCue.h"

class USplineComponent;
DEFINE_LOG_CATEGORY(LogCharacter)

ABaseCharacter::ABaseCharacter()
{
	bCharacterIsAlive = true;
	
	// Combat
	PlayerCombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("PlayerCombatComponent"));
	if (PlayerCombatComponent)
	{
		PlayerCombatComponent->SetIsReplicated(true);
	}
	
	//VFX 지상 데칼 투영 영향을 주지 않도록 처리
	GetMesh()->bReceivesDecals = false;

	// Replicate
	GetMesh()->SetIsReplicated(true);

	//캡슐 컴포넌트 초기사이즈 세팅
	GetCapsuleComponent()->InitCapsuleSize(42.0,96.0);

	//회전 사용 비활성화
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	//스프링암 초기세팅
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.f, 0.0f, 65.f);
	CameraBoom->TargetArmLength = 700.0;

	//카메라 초기세팅
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	//박스콜리전
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);
	BoxCollision->SetGenerateOverlapEvents(true);
	BoxCollision->InitBoxExtent(FVector(50,50,50));

	//캐릭터 움직임 초기세팅
	GetCharacterMovement()->RotationRate = FRotator(0.5, 150.0, 750.0);
	GetCharacterMovement()->MaxWalkSpeed = 1000;
	
	//점프관련 세팅
	GetCharacterMovement()->GravityScale=2;												// 중력 배수
	GetCharacterMovement()->MaxAcceleration=3000;										// 최대 가속도
	GetCharacterMovement()->BrakingFriction=5;											// 멈출때 마찰력
	GetCharacterMovement()->AirControl=1;												// 공중 방향 제어력
	GetCharacterMovement()->AirControlBoostVelocityThreshold=0;							// 공중 속도 임계값
	GetCharacterMovement()->BrakingDecelerationFlying=4096;								// 공중 브레이크 감속도
	GetCharacterMovement()->RotationRate = FRotator(0.f, 750.f, 0.f);	// 캐릭터 자동회전 속도
	GetCharacterMovement()->bOrientRotationToMovement=true;								// 이동방향 자동회전
	GetCharacterMovement()->JumpZVelocity = 1000.f;										// 점프 힘
	this->JumpMaxHoldTime = 0.25f;														// 길게 눌렀을 때 최대 유지 시간
	this->JumpMaxCount = 2;																// 최대 점프

	//머리 위 위젯
	PlayerPointWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("PlayerPointWidget"));
	PlayerPointWidget->SetupAttachment(RootComponent);

	// 죽음 이펙트
	DeadEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("DeadEffect"));
	DeadEffect->SetupAttachment(RootComponent);
	DeadEffect->SetAutoDestroy(false);
	DeadEffect->bAutoActivate = false;

	DeadEffect2 = CreateDefaultSubobject<UNiagaraComponent>(TEXT("DeadEffect2"));
	DeadEffect2->SetupAttachment(DeadEffect);
	DeadEffect2->SetAutoDestroy(false);
	DeadEffect2->bAutoActivate = false;

	LeftFoot = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LeftFoot"));
	LeftFoot->SetupAttachment(GetMesh(),TEXT("LeftFoot"));
	LeftFoot->SetAutoDestroy(false);
	LeftFoot->bAutoActivate = false;

	RightFoot = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RightFoot"));
	RightFoot->SetupAttachment(GetMesh(),TEXT("RightFoot"));
	RightFoot->SetAutoDestroy(false);
	RightFoot->bAutoActivate = false;

	//Wall
	WallJumpNormal = FVector::ZeroVector;
	WallRotation = FRotator::ZeroRotator;
	bReplicates = true;
	bIsAbilityActorInfoInitialized = false;

	DeathSound = CreateDefaultSubobject<USoundCue>(TEXT("DeathSound"));
	RespawnSound = CreateDefaultSubobject<USoundCue>(TEXT("RespawnSound"));

}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	SetReplicateMovement(true);
	SetCharacterIsAlive(true);
	if (HasAuthority())
	{
		DeathTimerDelegate.BindUObject(this, &ABaseCharacter::RunDeathTimer);
	}
	else
	{
		UE_LOG(LogCharacter, Log, TEXT("Not Authority, Start Create Dynamic Material"))
		SetupDynamicMaterial();
		EffectTimerDelegate.BindUObject(this, &ABaseCharacter::RunEffectTimer);
	}

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ABaseCharacter::OnBoxBeginOverlap);
	UE_LOG(LogCharacter, Log, TEXT("Bind Overlap Event on Server"))
}

void ABaseCharacter::FellOutOfWorld(const class UDamageType& dmgType)
{
	if (HasAuthority() && GetCharacterIsAlive())
	{
		UE_LOG(LogCharacter, Log, TEXT("Character FellOutOfWorld"))
		CharacterDead();
	}
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (OverlappedSplineComponent && GetCharacterIsAlive() && not bJump)
	{
		bSlide=true;
		StartDistance += (DeltaTime * 2000.f);
		float EndDistance = OverlappedSplineComponent->GetSplineLength();
		
		FVector2D MeshScale = OverlappedSplineActor->MeshScale;
		UStaticMesh* BaseMesh = OverlappedSplineActor->Mesh;
		
		FVector InSplineVector = OverlappedSplineComponent->GetLocationAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);

		InSplineVector.Z += OverlappedSplineActor->MeshHeight;
		SetActorLocation(InSplineVector);

		FVector TangentVector = OverlappedSplineComponent->GetDirectionAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);
		FRotator LookRotation = TangentVector.Rotation();
		SetActorRotation(LookRotation);


		if ((StartDistance - 100 >= EndDistance))
		{
			//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "Spline End");
			OverlappedSplineComponent = nullptr;
			OverlappedSplineActor = nullptr;
			bSlide = false;
			SetActorTickEnabled(false);
		}	
	}
}


void ABaseCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	checkf(InputConfigDataAsset, TEXT("Forgot to assign a valid data asset as input config"));

	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	
	
	check(Subsystem);
	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);

	UBaseInputComponent* BaseInputComponent= CastChecked<UBaseInputComponent>(PlayerInputComponent);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ABaseCharacter::Input_Move);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Look, ETriggerEvent::Triggered, this, &ABaseCharacter::Input_Look);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Jump, ETriggerEvent::Started, this, &ABaseCharacter::Input_Jump);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Jump, ETriggerEvent::Completed, this, &ABaseCharacter::StopJumping);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Sprint, ETriggerEvent::Triggered, this, &ABaseCharacter::Input_Sprint);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Dash, ETriggerEvent::Started, this, &ABaseCharacter::Input_Dash);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_GroundPound, ETriggerEvent::Started, this, &ABaseCharacter::Input_GroundPound);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Interact, ETriggerEvent::Triggered, this, &ABaseCharacter::Input_Interact);
	BaseInputComponent->BindNativeInputAction(InputConfigDataAsset, BaseGamePlayTags::InputTag_Ping, ETriggerEvent::Started, this, &ABaseCharacter::Input_Ping);

	BaseInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ABaseCharacter::Input_AbilityInputPressed, &ABaseCharacter::Input_AbilityInputReleased);
	
	PlayerInputComponent->BindKey(EKeys::One, IE_Pressed, this, &ABaseCharacter::Press1Key); //코디 장비 장착 테스트용
	PlayerInputComponent->BindKey(EKeys::Two, IE_Pressed, this, &ABaseCharacter::Press2Key); //메이 장비 장착 테스트용
	PlayerInputComponent->BindKey(EKeys::Three, IE_Pressed, this, &ABaseCharacter::Debug_CheckClientAbilities); //[Client] 어빌리티 확인
	PlayerInputComponent->BindKey(EKeys::Four, IE_Pressed, this, &ABaseCharacter::PrintClientOwnedTags); //[Client] 로컬 태그 확인
	PlayerInputComponent->BindKey(EKeys::Five, IE_Pressed, this, &ABaseCharacter::PrintCachedTags); //[Client] 캐시된 태그 확인
	PlayerInputComponent->BindKey(EKeys::Six, IE_Pressed, this, &ABaseCharacter::CallServerToPrintTags); //[Client] 서버로부터 받아온 본인태그
	PlayerInputComponent->BindKey(EKeys::Seven, IE_Pressed, this, &ABaseCharacter::PrintOwnedGameplayTags); //[server only] 서버 캐릭터의 태그확인
	PlayerInputComponent->BindKey(EKeys::Eight, IE_Pressed, this, &ABaseCharacter::RequestPrintAbilities); //[server only] 서버 캐릭터의 능력확인
}


void ABaseCharacter::Input_AbilityInputPressed(FGameplayTag InputTag)
{
	Server_AbilityInputPressed(InputTag); 
}

void ABaseCharacter::Input_AbilityInputReleased(FGameplayTag InputTag)
{
	Server_AbilityInputReleased(InputTag);
}

void ABaseCharacter::Server_AbilityInputPressed_Implementation(FGameplayTag InputTag)
{
	if (ABasePlayerState* PS = GetPlayerState<ABasePlayerState>())
	{
		if (UBaseAbilitySystemComponent* ASC = Cast<UBaseAbilitySystemComponent>(PS->GetAbilitySystemComponent()))
		{
			ASC->OnAbilityInputPressed(InputTag);
		}
	}
}

void ABaseCharacter::Server_AbilityInputReleased_Implementation(FGameplayTag InputTag)
{
	if (ABasePlayerState* PS = GetPlayerState<ABasePlayerState>())
	{
		if (UBaseAbilitySystemComponent* ASC = Cast<UBaseAbilitySystemComponent>(PS->GetAbilitySystemComponent()))
		{
			ASC->OnAbilityInputReleased(InputTag);
		}
	}

}

void ABaseCharacter::Press1Key()
{
	EquipWeaponNailFunc(FGameplayTag::RequestGameplayTag(FName("Player.Equip.Weapon.Nail")));
}

void ABaseCharacter::Press2Key()
{
	EquipWeaponNailFunc(FGameplayTag::RequestGameplayTag(FName("Player.Equip.Weapon.Hammer")));
}

void ABaseCharacter::EquipWeaponNailFunc(FGameplayTag EquipTag)
{
	Server_EquipWeaponNailFunc_Implementation(EquipTag);
}

void ABaseCharacter::Server_EquipWeaponNailFunc_Implementation(FGameplayTag EquipTag)
{
	// PlayerState를 통해 ASC를 가져옵니다.
	if (ABasePlayerState* PS = GetPlayerState<ABasePlayerState>())
	{
		if (UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent())
		{
			FGameplayTagContainer WeaponTagContainer;
			WeaponTagContainer.AddTag(EquipTag);
			ASC->TryActivateAbilitiesByTag(WeaponTagContainer);
		}
	}
}

void ABaseCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	if (bWallAttached)
	{
		return;
	}
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f)
	{
		
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection, MovementVector.Y);
		if ( MovementVector.Y>0)
		{
			ForwardCheck=1;
		}
		else if (MovementVector.Y<0)
		{
			ForwardCheck=-1;
		}
		
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection, MovementVector.X);

		const float LookInputGracePeriod = 0.5f; //몇초뒤 회전시작할건지
		const bool bIsPlayerLooking = (GetWorld()->GetTimeSeconds() - LastLookInputTime) < LookInputGracePeriod;

		if (!bIsPlayerLooking){
			if (MovementVector.X < 0)
			{
				if (ForwardCheck==1)
				{
					AddControllerYawInput(-0.1);	
				}else if (ForwardCheck==-1)
				{
					AddControllerYawInput(0.2);
				}
				else
				{
					AddControllerYawInput(-0.2);
				}
			}
			if (MovementVector.X > 0)
			{
				if (ForwardCheck==1)
				{
					AddControllerYawInput(0.1);	
				}
				else if (ForwardCheck==-1)
				{
					AddControllerYawInput(-0.1);
				}
				else
				{
					AddControllerYawInput(0.2);
				}
			}
			ForwardCheck = false;
		}
	}
}

void ABaseCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}

	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}

	if (LookAxisVector.SizeSquared() > 0.f)
	{
		LastLookInputTime = GetWorld()->GetTimeSeconds();
	}
}

void ABaseCharacter::Input_Ping()
{
	if (not HasAuthority())
	{
		Server_Ping();
	}
}

void ABaseCharacter::Server_Ping_Implementation()
{
	if (GetWorld()->GetNetMode() == NM_Client) return;
	UE_LOG(LogMarkerSystem, Log, TEXT("1. Server Input Ping Enter."))
	FVector CameraForward = FollowCamera->GetForwardVector();
	FVector TargetLocation = GetActorLocation() + CameraForward * 5000.0f;
	FHitResult HitResult;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this); 
	
	GetWorld()->LineTraceSingleByChannel(
	HitResult,
	GetActorLocation(),
	TargetLocation,
	ECollisionChannel::ECC_Visibility,
	Params 
	);


	if (UMarkerSystem* MarkerSystem = GetWorld()->GetSubsystem<UMarkerSystem>())
	{
		UE_LOG(LogMarkerSystem, Log, TEXT("2. MarkerSystem Enter."))
		MarkerSystem->ProjectMarkerOnScreen(HitResult.ImpactPoint);
	}
}

void ABaseCharacter::Input_Jump(const FInputActionValue& InputActionValue)
{
	if (!bIsJumpPressed)
	{
		bIsJumpPressed = true;
		// 벽 점프 조건 우선 처리
		if (bWallAttached)
		{
			Server_CustomJump();  // 벽 점프 로직 수행
		}
		else
		{
			Server_Jump();  // 일반 점프 로직
		}
	}
}

void ABaseCharacter::Server_Jump_Implementation()
{
	if (CanJump())
	{
		Jump();	
	}
}

void ABaseCharacter::Jump()
{
	if (OverlappedSplineComponent)
	{
		ClearSplineRef();
	}
	GetCharacterMovement()->DoJump(false);
	GetCharacterMovement()->bStayBasedInAir = false;
	ReplicatedJumpCurrentCount++;
	bJump = true;
	
}


void ABaseCharacter::OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PrevMovementMode, PreviousCustomMode);
	const bool bIsJumping = bIsJumpPressed;

	bIsFalling = GetCharacterMovement()->IsFalling();

	if (!bIsFalling)
	{
		ReplicatedJumpCurrentCount = 0;
	}

	// 점프 없이 낙하 시작한 경우: 강제 1단 점프 소비 처리
	if (PrevMovementMode == MOVE_Walking && GetCharacterMovement()->IsFalling() && !bJump)
	{
		JumpCurrentCountPreJump = 1;
	}
}


void ABaseCharacter::StopJumping()
{
	bIsJumpPressed = false;
	Server_StopJumping();
}

void ABaseCharacter::Server_StopJumping_Implementation()
{
	Super::StopJumping();
}


bool ABaseCharacter::CanJumpInternal_Implementation() const
{
	return ReplicatedJumpCurrentCount < JumpMaxCount;
}

void ABaseCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	if (HasAuthority())
	{
		GetCharacterMovement()->AirControl = 1;
		GetCharacterMovement()->GravityScale = 2;
		DashCurrentCount = 0;
		bDash = false;
		bJump = false;
		bIsFalling=false;
		bIsJumpPressed=false;
		bGroundPound = false;
		ReplicatedJumpCurrentCount=0;
	}
	
	//벽점프
	WallJumpStage = 0;
	GetCharacterMovement()->AirControl=1;												
	GetCharacterMovement()->GravityScale = 2.0f;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	//bUseControllerRotationYaw = true;
	bWallAttached = false;
}


void ABaseCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABaseCharacter, bSprint);
	DOREPLIFETIME(ABaseCharacter, bDash);
	DOREPLIFETIME(ABaseCharacter, bIsFalling);
	
	DOREPLIFETIME(ABaseCharacter, bJump);
	DOREPLIFETIME(ABaseCharacter, JumpMaxCount);
	DOREPLIFETIME(ABaseCharacter, bIsJumpPressed);
	DOREPLIFETIME(ABaseCharacter, JumpMaxHoldTime);

	DOREPLIFETIME(ABaseCharacter, ReplicatedJumpCurrentCount);
	DOREPLIFETIME(ABaseCharacter, bGroundPound);
	DOREPLIFETIME(ABaseCharacter, DashCurrentCount);
	DOREPLIFETIME(ABaseCharacter, CachedOwnedTags);

	DOREPLIFETIME(ABaseCharacter, bCharacterIsAlive);
	DOREPLIFETIME(ABaseCharacter, bIsElectricalEffect);

	//벽점프
	DOREPLIFETIME(ABaseCharacter, WallJumpStage);
	DOREPLIFETIME(ABaseCharacter, bWallAttached);
	DOREPLIFETIME(ABaseCharacter, WallJumpNormal);
	DOREPLIFETIME(ABaseCharacter, WallRotation);

	DOREPLIFETIME(ABaseCharacter, bSlide);
	
}

void ABaseCharacter::Input_Sprint()
{
	Server_Sprint(!bSprint);
}

void ABaseCharacter::Server_Sprint_Implementation(bool bNewSprint)
{
	bSprint = bNewSprint;

	if (bSprint)
	{
		GetCharacterMovement()->MaxWalkSpeed = 1300.f;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = 1000.f;
	}
}

void ABaseCharacter::Server_Dash_Implementation()
{
	const FVector DashVector = GetActorForwardVector() * 1500.0f + FVector(0, 0, 650.0f);

	if (DashCurrentCount == 0 && GetCharacterMovement()->IsFalling())
	{
		DashCurrentCount = 3;
		LaunchCharacter(DashVector, true, true);
		bDash = true;
	}
	else if (!bJump && DashCurrentCount < 2)
	{
		DashCurrentCount++;
		LaunchCharacter(DashVector, true, true);
		bDash = true;
	}
}

void ABaseCharacter::Server_GroundPound_Implementation()
{
	if (!bGroundPound)
	{
		bGroundPound=true;
	}
}

void ABaseCharacter::Input_Dash(const FInputActionValue& InputActionValue)
{
	Server_Dash();
}

void ABaseCharacter::Input_GroundPound(const FInputActionValue& InputActionValue)
{
	Server_GroundPound();
}

void ABaseCharacter::Input_Interact()
{
	if (not HasAuthority())
	{
		ServerRequestInteract();
	}
}

void ABaseCharacter::ServerRequestInteract_Implementation()
{
	if (IsInteractObjectValid())
	{
		if (IInteractable* interface = Cast<IInteractable>(InteractObject))
		{
			if (not interface->IsActivate())
			{
				interface->Interact(this);
			}
			else
			{
				interface->EndInteract();
			}
			SetClientTriggerState(interface->GetActorTypeTag(), interface->GetInteractStateTag());
		}
	}
}

void ABaseCharacter::SetClientTriggerState_Implementation(const FGameplayTag& InType, const FGameplayTag& InState)
{
	InteractTypeTag = InType;
	InteractStateTag = InState;
	PlayInteractAnim(InType, InState);
}

void ABaseCharacter::PlayInteractAnim(FGameplayTag InType, FGameplayTag InState)
{
	// 이 함수를 사용한다면, 아래와 같은 구성을 해주길 바람.
	/*
		1. Tag별로 실행 될 Data Asset을 만듦 
		2. 이 함수에 Data Asset에 따라 애니메이션이 실행되게 설정함
		3. 애니메이션 몽타주 실행
		4. 애니메이션이 실행되는 동안 다른 Input을 제한함.
	*/
	UE_LOG(LogCharacter, Warning, TEXT("Client PlayInteractAnim : %s, %s"), *InType.ToString(), *InState.ToString());
	switch (int8 TagIndex = FTriggerTags::TriggerTypeToInteger(InType))
	{
	case 0:
		// Box(TriggerPlatform) Type Animation
		UE_LOG(LogCharacter, Log, TEXT("Box Trigger Animation."))
		break;
	case 1:
		// Switch Type Animation
		UE_LOG(LogCharacter, Log, TEXT("Switch Trigger Animation."))
		break;
	case 2:
		// Lever Type Animation
		UE_LOG(LogCharacter, Log, TEXT("Lever Trigger Animation."))
		break;
	case 3:
		// Nail Trigger Animation
		// Do-Nothing
		break;
	case 4:
		// Electric(SplineTrigger)
		if (InteractStateTag.MatchesTag(FTriggerTags::Trigger_State_Deactivate))
		{
			break;
		}
		else if (InteractStateTag.MatchesTag(FTriggerTags::Trigger_State_Done))
		{
			UE_LOG(LogCharacter, Log, TEXT("Spline Trigger Finish Task. Skip Animation."))
			break;
		}
		else
		{
			// Activate State.
			// Play Animation Here
			PlayMontageByTag(InType);
			ForceSetInteractStateDeactivate();
			break;
		}
	default:
		UE_LOG(LogCharacter, Error, TEXT("Invalid Tag Index."))
		break;
	};
}

void ABaseCharacter::SetInteractPuzzle(AActor* InObject)
{
	if (HasAuthority())
	{
		if (Cast<IInteractable>(InObject) && InObject != nullptr)
		{
			InteractObject = InObject;
		}
		else
		{
			InteractObject = nullptr;
		}
	}
}



void ABaseCharacter::SetMontageInfos(TArray<FMontageInfo>& InMontageInfos)
{
    MontageMap.Empty();
    
    UE_LOG(LogCharacter, Log, TEXT("Setting montage infos, count: %d"), InMontageInfos.Num());

    for (const FMontageInfo& Info : InMontageInfos)
    {
       if (Info.MontageTag.IsValid() && Info.Montage != nullptr)
       {
          MontageMap.Add(Info.MontageTag, Info.Montage);
          UE_LOG(LogCharacter, Log, TEXT("Added montage: Tag[%s], Montage[%s]"), 
                 *Info.MontageTag.ToString(), 
                 *Info.Montage->GetName());
       }
       else
       {
          UE_LOG(LogCharacter, Warning, TEXT("Invalid montage info: Tag[%s], Montage[%s]"), 
                 Info.MontageTag.IsValid() ? *Info.MontageTag.ToString() : TEXT("INVALID"),
                 Info.Montage ? *Info.Montage->GetName() : TEXT("NULL"));
       }
    }
    
    UE_LOG(LogCharacter, Log, TEXT("MontageMap setup complete, total entries: %d"), MontageMap.Num());
}

UAnimMontage* ABaseCharacter::GetMontageByTag(FGameplayTag& MontageTag)
{
    UE_LOG(LogCharacter, VeryVerbose, TEXT("Searching montage for tag: %s"), *MontageTag.ToString());
    
    TObjectPtr<UAnimMontage>* FoundMontage = MontageMap.Find(MontageTag);
    
    if (FoundMontage && *FoundMontage)
    {
        UE_LOG(LogCharacter, VeryVerbose, TEXT("Found montage: %s"), *(*FoundMontage)->GetName());
        return *FoundMontage;
    }
    else
    {
        UE_LOG(LogCharacter, Warning, TEXT("No montage found for tag: %s"), *MontageTag.ToString());
        return nullptr;
    }
}

void ABaseCharacter::PlayMontageByTag(FGameplayTag& MontageTag)
{
	UE_LOG(LogCharacter, Log, TEXT("Attempting to play montage with tag: %s"), *MontageTag.ToString());
    
	if (UAnimMontage* MontageToPlay = GetMontageByTag(MontageTag))
	{
		if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
		{
			UE_LOG(LogCharacter, Log, TEXT("Playing montage: %s"), *MontageToPlay->GetName());
			AnimInstance->Montage_Play(MontageToPlay);
		}
		else
		{
			UE_LOG(LogCharacter, Error, TEXT("AnimInstance is null! Cannot play montage: %s"), *MontageToPlay->GetName());
		}
	}
	else
	{
		UE_LOG(LogCharacter, Warning, TEXT("No montage found for tag: %s. Available tags in map:"), *MontageTag.ToString());
       
		// 현재 맵에 있는 모든 태그들을 출력
		for (const auto& Pair : MontageMap)
		{
			UE_LOG(LogCharacter, Warning, TEXT("  - Available tag: %s"), *Pair.Key.ToString());
		}
	}
}

void ABaseCharacter::ForceSetInteractStateDeactivate_Implementation()
{
	InteractStateTag = FTriggerTags::Trigger_State_Deactivate;
}

bool ABaseCharacter::IsInteractObjectValid() const
{
	return (InteractObject != nullptr) && HasAuthority();
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return GetBaseAbilitySystemComponent();
}

void ABaseCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	// 클라 전용 초기화
	InitAbilityActorInfo();
	
	LoadMontageData();
}

void ABaseCharacter::CharacterDead()
{
	UE_LOG(LogCharacter, Warning, TEXT("Server Enter CharacterDead in Server"));
	
	SetCharacterIsAlive(false);
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetCharacterMovement()->StopMovementImmediately();
	if (OverlappedSplineComponent)
	{
		OverlappedSplineActor = nullptr;
		OverlappedSplineComponent = nullptr;
		bSlide=false;
	}
	UE_LOG(LogCharacter, Warning, TEXT("Server SetCharacterIsAlive Success!"));
	
	GetWorld()->GetTimerManager().SetTimer(
		DeathTimerHandle, DeathTimerDelegate,2.0f,false
	);
}


void ABaseCharacter::RunDeathTimer()
{
	if (ABasePlayerController* PlayerController =Cast<ABasePlayerController>(GetController()))
	{
		if (UITTGameInstance* GameInstance = Cast<UITTGameInstance>(GetGameInstance()))
		{
			GameInstance->RespawnPlayerCharacter(PlayerController);
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			GetCharacterMovement()->SetDefaultMovementMode();
			SetCharacterIsAlive(true);
		}
	}
}

void ABaseCharacter::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ASplineActor* SplineActor = Cast<ASplineActor>(OtherActor);
	if (!SplineActor)
	{
		return;
	}

	if (OverlappedSplineActor && OverlappedSplineComponent)
	{
		return;
	}
	SetActorTickEnabled(true);
	OverlappedSplineActor = SplineActor;
	OverlappedSplineComponent = SplineActor->FindComponentByClass<USplineComponent>();

	if (OverlappedSplineComponent)
	{
		FVector MyLocation = GetActorLocation();
		StartDistance = OverlappedSplineComponent->GetDistanceAlongSplineAtLocation(MyLocation, ESplineCoordinateSpace::World);
		
		//UE_LOG(LogCharacter, Log, TEXT("Started overlapping distance: %f"), StartDistance);
		//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Overlapping SplineActor"));
	}
}

void ABaseCharacter::OnRep_CharacterStateChange()
{
	UE_LOG(LogCharacter, Log, TEXT("Client Accept RepNotify"))
	if (not GetCharacterIsAlive())
	{
		// To-Do Effects
		UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation(), GetActorRotation());
		GetMesh()->SetVisibility(false, true);
		DisableInput(Cast<APlayerController>(GetController()));
		DeadEffect->ResetSystem();
		DeadEffect->Activate();
		DeadEffect2->ResetSystem();
		DeadEffect2->Activate();
	}
	else
	{
		GetMesh()->SetVisibility(true, true);
		EnableInput(Cast<APlayerController>(GetController()));
		DeadEffect->ResetSystem();
		DeadEffect->Deactivate();
		DeadEffect2->ResetSystem();
		DeadEffect2->Activate();
	}
}

void ABaseCharacter::ClearSplineRef_Implementation()
{
	OverlappedSplineActor = nullptr;
	OverlappedSplineComponent = nullptr;
	bSlide=false;
}

bool ABaseCharacter::GetCharacterIsAlive()
{
	return bCharacterIsAlive;
}

void ABaseCharacter::SetCharacterIsAlive(bool bAlive)
{
	if (not HasAuthority()) return;
	if (GetCharacterIsAlive() == bAlive) return;
	UE_LOG(LogCharacter, Log, TEXT("Server SetCharacterIsAlive : %s"), bAlive ? TEXT("true") : TEXT("false"))
	bCharacterIsAlive = bAlive;
}

void ABaseCharacter::InitAbilityActorInfo()
{
	if (bIsAbilityActorInfoInitialized)
	{
		return;
	}

	ABasePlayerState* PS = GetPlayerState<ABasePlayerState>();
	if (!PS) return;

	UBaseAbilitySystemComponent* ASC = Cast<UBaseAbilitySystemComponent>(PS->GetAbilitySystemComponent());
	if (!ASC) return;

	// ASC 초기화 (클라/서버 모두 동일하게)
	ASC->InitAbilityActorInfo(this, this);

	// 델리게이트 및 태그 캐시
	if (!ASC->OnAnyTagChanged.IsBoundToObject(this))
	{
		ASC->OnAnyTagChanged.AddUObject(this, &ABaseCharacter::OnAnyTagChanged);
	}
	UpdateTagCache();

	bIsAbilityActorInfoInitialized = true;
}

void ABaseCharacter::UpdateTagCache()
{

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->GetOwnedGameplayTags(CachedOwnedTags);
	}
}

void ABaseCharacter::OnAnyTagChanged()
{
	UpdateTagCache();
}

void ABaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// 서버 전용 초기화
	if (HasAuthority())
	{
		InitAbilityActorInfo();

		if (!StartupData.IsNull())
		{
			if (UDataAsset_StartupBase* LoadedData = StartupData.LoadSynchronous())
			{
				//몽타지 주입
				LoadMontageData();
				if (UBaseAbilitySystemComponent* ASC = GetBaseAbilitySystemComponent())
				{
					LoadedData->GiveToAbilitySystemComponent(ASC);
				}
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Server: Failed to load StartupData asset."));
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Server: StartupData is not set."));
		}
	}
}

void ABaseCharacter::LoadMontageData()
{
	if (!StartupData.IsNull())
	{
		if (UDataAsset_StartupBase* LoadedData = StartupData.LoadSynchronous())
		{
			LoadedData->GiveMontageToCharacter(this);
			UE_LOG(LogCharacter, Log, TEXT("Loaded montages on %s - MontageMap size: %d"), 
				   HasAuthority() ? TEXT("Server") : TEXT("Client"), MontageMap.Num());
		}
	}
}

UBaseAbilitySystemComponent* ABaseCharacter::GetBaseAbilitySystemComponent() const
{
	if (ABasePlayerState* PS = GetPlayerState<ABasePlayerState>())
	{
		return PS->GetBaseAbilitySystemComponent();
	}
	return nullptr;
}

UBaseAttributeSet* ABaseCharacter::GetBaseAttributeSet() const
{
	if (ABasePlayerState* PS = GetPlayerState<ABasePlayerState>())
	{
		return PS->GetBaseAttributeSet();
	}
	return nullptr;
}

UCombatComponent* ABaseCharacter::GetBaseCombatComponent() const
{
	if (PlayerCombatComponent)
	{
		return PlayerCombatComponent;
	}
	return nullptr;
}

bool ABaseCharacter::IsOverlappedSplineActor() const
{
	if (OverlappedSplineActor && OverlappedSplineComponent)
	{
		return true;
	}
	return false;
}

void ABaseCharacter::SetupDynamicMaterial()
{
	if (HasAuthority())
	{
		UE_LOG(LogCharacter, Log, TEXT("Invalid Mesh or HasAuthority"))
		return;
	}
	else
	{
		UE_LOG(LogCharacter, Log, TEXT("Enter Client"))
	}
	TArray<UMaterialInterface*> CurrentMaterials = GetMesh()->GetMaterials();
	UE_LOG(LogCharacter, Log, TEXT("Get Materials for Convert Dynamic"))
	for (uint8 i = 0; i < CurrentMaterials.Num(); i++)
	{
		if (UMaterialInterface* CurrentMaterial = CurrentMaterials[i])
		{
			// To-Do: Convert Dynamic
			UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(CurrentMaterial, this);
			GetMesh()->SetMaterial(i, DynamicMaterial);
			DMatMap.Add(i, DynamicMaterial);
			UE_LOG(LogCharacter, Log, TEXT("%d Materials Convert Dynamic"), i);
		}	
	}
	UE_LOG(LogCharacter, Log, TEXT("Finish Convert Dynamic"))
}

void ABaseCharacter::SetMaterialEffect(const float ParamValue)
{
	for (uint8 i = 0; i < DMatMap.Num(); i++)
	{
		if (UMaterialInstanceDynamic* DynamicMaterial = DMatMap[i])
		{
			DynamicMaterial->SetScalarParameterValue(FName("electricity"), ParamValue);
		}
	}
	GetWorld()->GetTimerManager().SetTimer(EffectTimerHandle, EffectTimerDelegate, 2.0f, false);
}

void ABaseCharacter::RunEffectTimer()
{
	SetMaterialEffect(0.0f);
	bIsElectricalEffect = false;
}

void ABaseCharacter::OnRep_ElectricalEffect()
{
	if (bIsElectricalEffect)
	{
		SetMaterialEffect(1.0f);
	}
}

#pragma region Debug

void ABaseCharacter::Debug_CheckClientAbilities()
{
	// 이 함수는 내가 조종하는 클라이언트에서만 실행합니다.
	if (!IsLocallyControlled())
	{
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("--- [CLIENT DEBUG KEY PRESSED] ---"));

	ABasePlayerState* PS = GetPlayerState<ABasePlayerState>();
	if (!PS)
	{
		UE_LOG(LogTemp, Error, TEXT("[CLIENT DEBUG] PlayerState is NULL."));
		return;
	}

	UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
	if (!ASC)
	{
		UE_LOG(LogTemp, Error, TEXT("[CLIENT DEBUG] AbilitySystemComponent is NULL."));
		return;
	}

	// 현재 활성화 가능한 모든 어빌리티 목록을 가져옵니다.
	TArray<FGameplayAbilitySpec> Specs = ASC->GetActivatableAbilities();

	// 어빌리티 개수를 로그로 출력합니다.
	UE_LOG(LogTemp, Warning, TEXT("[CLIENT DEBUG] Found %d abilities."), Specs.Num());

	// 각 어빌리티의 이름을 로그로 출력합니다.
	for (const FGameplayAbilitySpec& Spec : Specs)
	{
		if (Spec.Ability)
		{
			UE_LOG(LogTemp, Log, TEXT("  > Ability Name: %s"), *Spec.Ability->GetName());
		}
	}
}


void ABaseCharacter::Client_ReceiveServerTags_Implementation(const FGameplayTagContainer& ServerOwnedTags)
{
	for (const FGameplayTag& Tag : ServerOwnedTags)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Client Received Tag] %s"), *Tag.ToString());
	}
}

void ABaseCharacter::PrintCachedTags()
{
	const FGameplayTagContainer& Tags2 = GetCachedOwnedTags(); // 너가 만든 함수 호출

	UE_LOG(LogTemp, Warning, TEXT("▶ Cached Tags Count: %d"), Tags2.Num());

	for (const FGameplayTag& Tag : Tags2)
	{
		UE_LOG(LogTemp, Warning, TEXT("- %s"), *Tag.ToString());
	}
}


void ABaseCharacter::NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp,
	bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
	if (bIsFalling)
	{
		if (Other && Other->ActorHasTag("Wall"))
		{
			//2.벽이벤트 시작
			WallJumpNormal = Hit.ImpactNormal;
			WallRotation= (-WallJumpNormal).Rotation();
			SetActorRotation(WallRotation);
			WallJumpStage = 0;
			bWallAttached = true;
			GetCharacterMovement()->GravityScale = 0.05f;
			GetCharacterMovement()->Velocity = FVector::ZeroVector;
			GetCharacterMovement()->bOrientRotationToMovement = false;
			bUseControllerRotationYaw = false;
		}
	}
}


void ABaseCharacter::Server_CustomJump_Implementation()
{
	if (!bWallAttached) return;
	WallJumpStage+=1;
	FVector JumpDir;
	FRotator JumpYawRotation;
	switch (WallJumpStage)
	{
	case 1:
		GetCharacterMovement()->GravityScale = 2.0f;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		bUseControllerRotationYaw = true;
		bWallAttached=false;
		JumpDir = -GetActorForwardVector() * 800.f + FVector(0, 0, 900.f);
		JumpYawRotation = FRotationMatrix::MakeFromX(JumpDir).Rotator();
		break;
	case 2:
		GetCharacterMovement()->GravityScale = 2.0f;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		bUseControllerRotationYaw = true;
		JumpDir = FVector(0, 0, 900.f);
		bWallAttached = false;
		JumpYawRotation = FRotationMatrix::MakeFromX(JumpDir).Rotator();
		
		GetCharacterMovement()->AirControl=0.2;												
		break;
	default:
		return;
	}
	SetActorRotation(FRotator(0, JumpYawRotation.Yaw, 0)); // 원하는 방향 강제 적용
	LaunchCharacter(JumpDir, false, true);
}

// 클라이언트 키 입력 시 호출
void ABaseCharacter::RequestPrintAbilities()
{
	if (HasAuthority())
	{
		PrintServerGameplayAbilities(); // Listen Server일 경우
	}
	else
	{
		Server_PrintServerGameplayAbilities(); // 클라 → 서버 RPC
	}
}

void ABaseCharacter::Server_PrintServerGameplayAbilities_Implementation()
{
	PrintServerGameplayAbilities(); // 실제 서버 함수 호출
}

// 능력 리스트 출력
void ABaseCharacter::PrintServerGameplayAbilities()
{
	if (!HasAuthority())
	{
		UE_LOG(LogTemp, Warning, TEXT("[Print] Not Authority!")); // 클라일 경우 방지
		return;
	}

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const TArray<FGameplayAbilitySpec>& Specs = ASC->GetActivatableAbilities();

		if (Specs.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("[Print] ASC has no abilities!"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("[Print] Found %d abilities:"), Specs.Num());
			for (const FGameplayAbilitySpec& Spec : Specs)
			{
				UE_LOG(LogTemp, Warning, TEXT("  - [SERVER ASC] Ability: %s"), *GetNameSafe(Spec.Ability));
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[Print] ASC is nullptr"));
	}
}



void ABaseCharacter::PrintClientOwnedTags()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		FGameplayTagContainer Tags3;
		ASC->GetOwnedGameplayTags(Tags3);

		UE_LOG(LogTemp, Warning, TEXT("▶ [CLIENT ASC Tags] Count: %d"), Tags3.Num());
		for (const FGameplayTag& Tag : Tags3)
		{
			UE_LOG(LogTemp, Warning, TEXT("- %s"), *Tag.ToString());
		}
	}
}

void ABaseCharacter::CallServerToPrintTags()
{
	if (IsLocallyControlled()) // 클라이언트일 때만 요청
	{
		Server_RequestPrintServerTags();
	}
}

void ABaseCharacter::Server_RequestPrintServerTags_Implementation()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		FGameplayTagContainer OwnedTags;
		ASC->GetOwnedGameplayTags(OwnedTags);
		Client_PrintServerOwnedTags(OwnedTags);  // 서버 → 클라
	}
}

void ABaseCharacter::Client_PrintServerOwnedTags_Implementation(const FGameplayTagContainer& ServerTags)
{
	for (const FGameplayTag& Tag : ServerTags)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Client Received Server Tag] %s"), *Tag.ToString());
	}
}

void ABaseCharacter::RequestPrintServerTags()
{
	if (HasAuthority())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
		{
			FGameplayTagContainer OwnedTags;
			ASC->GetOwnedGameplayTags(OwnedTags);
			Client_PrintServerOwnedTags(OwnedTags); // 서버 → 클라
		}
	}
	else
	{
		// 클라이언트에서 요청 시 서버에서 처리하게끔 RPC 만들어도 됨
		UE_LOG(LogTemp, Warning, TEXT("RequestPrintServerTags called on client, not server"));
	}
}


void ABaseCharacter::PrintOwnedGameplayTags()
{
	if (!HasAuthority()) return;  // 서버에서만 실행

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		FGameplayTagContainer OwnedTags;
		ASC->GetOwnedGameplayTags(OwnedTags);

		for (const FGameplayTag& Tag : OwnedTags)
		{
			UE_LOG(LogTemp, Warning, TEXT("[Server Tags] %s"), *Tag.ToString());
		}
	}
}

#pragma endregion