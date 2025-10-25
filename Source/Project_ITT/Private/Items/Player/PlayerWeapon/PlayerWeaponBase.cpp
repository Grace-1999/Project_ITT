// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Player/PlayerWeapon/PlayerWeaponBase.h"

#include "BaseDebugHelper.h"
#include "DataAssets/Dynamic/DataAsset_WeaponAbility.h"

APlayerWeaponBase::APlayerWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
}

void APlayerWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		SetReplicateMovement(true);
	}
}


void APlayerWeaponBase::GiveAbilitiesToAsc(UBaseAbilitySystemComponent* ASC, int32 Level)
 {
 	if (WeaponAbilityData && ASC)
 	{
 		WeaponAbilityData->GiveToAbilitySystemComponent(ASC, Level);
 	}
 }
