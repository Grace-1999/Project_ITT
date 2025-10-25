// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "BaseAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UBaseAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
#pragma region Unreal Default Methods	
public:
	void BeginPlay() override;
protected:
	virtual void OnRep_ReplicatedAnimMontage() override;
#pragma endregion

#pragma region Tags
public:
	DECLARE_MULTICAST_DELEGATE(FOnAnyTagChangedSignature);
	FOnAnyTagChangedSignature OnAnyTagChanged;

public:
	void HandleAnyTagChanged(FGameplayTag Tag, int32 NewCount);
#pragma endregion

#pragma region Input
	void OnAbilityInputPressed(const FGameplayTag& InputTag);
	void OnAbilityInputReleased(const FGameplayTag& InputTag);
#pragma endregion



};
