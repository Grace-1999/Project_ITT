// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DataAsset_StartupBase.generated.h"

class ABaseCharacter;
class APlayerWeaponBase;
class UBaseGameplayAbility;
class UBaseAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FMontageInfo
{
	GENERATED_BODY()

	// 이 몽타주를 식별하는 게임플레이 태그
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag MontageTag;

	// 재생할 애니메이션 몽타주 애셋
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimMontage> Montage;
};
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UDataAsset_StartupBase : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UBaseAbilitySystemComponent* ASC, int32 Level = 1);
	

protected:
	//행동기반 기반 시작했을때 주어진 능력
	UPROPERTY(EditDefaultsOnly, Category="StartupData")
	TArray<TSubclassOf<UBaseGameplayAbility>> ActivateOnGivenAbilities;

	//맞을 시 실행되는 능력
	UPROPERTY(EditDefaultsOnly, Category="StartupData")
	TArray<TSubclassOf<UBaseGameplayAbility>> ReactiveAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "StartupData")
	TArray<FMontageInfo> MontageInfos;

public:
	void GrantAbilities(const TArray<TSubclassOf<UBaseGameplayAbility>> GAs, UBaseAbilitySystemComponent* InASC, int32 Level);
	void GiveMontageToCharacter(ABaseCharacter* Character);
	
};
