// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Abilities/BaseGameplayAbility.h"
#include "Engine/DataAsset.h"
#include "DataAsset_WeaponAbility.generated.h"

class UBaseAbilitySystemComponent;
class UBaseGameplayAbility;

#pragma region AbilityAction Structs
USTRUCT(BlueprintType)
struct FBaseAbilityActionConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UBaseGameplayAbility> AbilityAction;


	bool IsValid() const
	{
		return InputTag.IsValid() && AbilityAction != nullptr;
	}

};
#pragma endregion

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UDataAsset_WeaponAbility : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UBaseAbilitySystemComponent* ASC, int32 Level = 1);

protected:
	//무기가 주어졌을때 얻는 어빌리티
	UPROPERTY(EditDefaultsOnly, Category="WeaponAbilityData")
	TArray<FBaseAbilityActionConfig> ActivateWithWeapon;

public:
	void GrantAbilities(TArray<FBaseAbilityActionConfig> GAs, UBaseAbilitySystemComponent* InASC, int32 Level);
};
