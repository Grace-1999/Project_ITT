// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "BaseGameplayAbility.generated.h"

/**
 * 
 */

class UCombatComponent;
class UPlayerCombatComponent;

// GA 트리거 타입
UENUM()
enum class EBaseAbilityActivationPolicy : uint8
{
	OnTriggered,
	OnGiven,
	OnHold
};

UCLASS()
class PROJECT_ITT_API UBaseGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
#pragma region Unreal Default Methods	
protected:
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
#pragma endregion

#pragma region Functions
public:
	UFUNCTION(BlueprintPure, Category="Ability")
	UCombatComponent* GetPlayerCombatComponentFromActorInfo() const;

	UFUNCTION(BlueprintPure, Category = "Ability")
	EBaseAbilityActivationPolicy GetActivationPolicy() const { return AbilityActivationPolicy; }
#pragma endregion


protected:
	UPROPERTY(EditDefaultsOnly, Category="BaseAbility")
	EBaseAbilityActivationPolicy AbilityActivationPolicy = EBaseAbilityActivationPolicy::OnTriggered;

	
};
