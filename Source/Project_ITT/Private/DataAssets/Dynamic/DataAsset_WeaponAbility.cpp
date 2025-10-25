// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Dynamic/DataAsset_WeaponAbility.h"

#include "GameplayAbilitySpec.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/BaseGameplayAbility.h"

void UDataAsset_WeaponAbility::GiveToAbilitySystemComponent(UBaseAbilitySystemComponent* ASC, int32 Level)
{
	//Level 아무것도 안주면 기본값으로 1 할당
	check(ASC);

	if (!ASC || !ASC->GetOwner() || !ASC->GetOwner()->HasAuthority()) return; // 서버가 아닐 경우 return
	
	GrantAbilities(ActivateWithWeapon, ASC, Level);
}


void UDataAsset_WeaponAbility::GrantAbilities(const TArray<FBaseAbilityActionConfig> GAs,
	UBaseAbilitySystemComponent* InASC, int32 Level)
{
	if (GAs.IsEmpty() || !InASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("error AbilityAction or InputTag"));
		return;
	}

	// 서버에서만 권한 줄수 있도록 제한
	if (!InASC->IsOwnerActorAuthoritative())
	{
		UE_LOG(LogTemp, Warning, TEXT("GrantAbilities called on client! Blocked.2"));
		return;
	}

	for (const FBaseAbilityActionConfig& Ability : GAs)
	{
		if (!Ability.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("AbilityAction 또는 InputTag가 유효하지 않습니다."));
			continue;
		}

		FGameplayAbilitySpec Spec(Ability.AbilityAction, Level);
		Spec.DynamicAbilityTags.AddTag(Ability.InputTag);
		Spec.SourceObject = InASC->GetAvatarActor();

		InASC->GiveAbility(Spec);

		
	}
}

