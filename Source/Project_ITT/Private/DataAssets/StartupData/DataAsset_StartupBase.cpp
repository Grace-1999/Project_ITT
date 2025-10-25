// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartupData/DataAsset_StartupBase.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/BaseGameplayAbility.h"
#include "Characters/BaseCharacter.h"

void UDataAsset_StartupBase::GiveToAbilitySystemComponent(UBaseAbilitySystemComponent* ASC, int32 Level)
{
	//Level 아무것도 안주면 기본값으로 1 할당
	check(ASC);

	GrantAbilities(ActivateOnGivenAbilities, ASC, Level);
}

void UDataAsset_StartupBase::GrantAbilities(const TArray<TSubclassOf<UBaseGameplayAbility>> GAs,
	UBaseAbilitySystemComponent* InASC, int32 Level)
{
	if (GAs.IsEmpty())
	{UE_LOG(LogTemp,Warning,TEXT("empty"));
		return;
	}

	for (const TSubclassOf<UBaseGameplayAbility> Ability : GAs)
	{
		if (!Ability)
		{
			UE_LOG(LogTemp,Warning,TEXT("no ab"));
			continue;
		}

		//Spec으로 만들어야 ASC가 받을 수 있음
		FGameplayAbilitySpec Spec(Ability);
		Spec.SourceObject = InASC->GetAvatarActor();
		Spec.Level = Level;

		InASC->GiveAbility(Spec);
	}
}

void UDataAsset_StartupBase::GiveMontageToCharacter(ABaseCharacter* Character)
{
	Character->SetMontageInfos(MontageInfos);
}
