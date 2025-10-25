// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Players/May_Character.h"

#include "BaseDebugHelper.h"
#include "EngineUtils.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "Components/Image.h"
#include "Components/WidgetComponent.h"
#include "DataAssets/StartupData/DataAsset_StartupBase.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"
#include "Widget/PlayerSelect.h"


AMay_Character::AMay_Character()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AMay_Character::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority() && IsLocallyControlled())
	{
		Server_EquipWeaponNailFunc(FGameplayTag::RequestGameplayTag(FName("Player.Equip.Weapon.Hammer")));
	}
}

void AMay_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CodyTargetSet();
}

void AMay_Character::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void AMay_Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMay_Character, HammerWeaponClass);
}

void AMay_Character::CodyTargetSet()
{
	ABaseCharacter* TargetCharacter = nullptr;
	for (AActor* Actor : TActorRange<ABaseCharacter>(GetWorld()))
	{
		ABaseCharacter* OtherChar = Cast<ABaseCharacter>(Actor);
		if (!IsValid(OtherChar) || OtherChar == this) continue;

		if (OtherChar->ActorHasTag("Cody"))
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

	FVector CameraLocation =PC->PlayerCameraManager->GetCameraLocation();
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





