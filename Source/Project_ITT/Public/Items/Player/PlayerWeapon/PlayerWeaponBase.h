// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/WeaponBase.h"
#include "PlayerWeaponBase.generated.h"

class UGameplayEffect;
class UBaseAbilitySystemComponent;
class UDataAsset_WeaponAbility;
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API APlayerWeaponBase : public AWeaponBase
{
	GENERATED_BODY()
	
public:
	APlayerWeaponBase();
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	UDataAsset_WeaponAbility* WeaponAbilityData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GAS")
	TSubclassOf<UGameplayEffect> EquipGameplayEffectClass;
	
	// 능력 부여 함수
	UFUNCTION(BlueprintCallable)
	virtual void GiveAbilitiesToAsc(UBaseAbilitySystemComponent* ASC, int32 Level = 1);

};
