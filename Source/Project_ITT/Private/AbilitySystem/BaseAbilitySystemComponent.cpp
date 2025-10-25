// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "BaseDebugHelper.h"
#include "BaseGamePlayTags.h"
#include "AbilitySystem/Abilities/BaseGameplayAbility.h"
#include "GameFramework/Character.h"


void UBaseAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();

	// 모든 태그 변화 감지
	if (GetOwner()->HasAuthority())
	{
		RegisterGenericGameplayTagEvent().AddUObject(this, &ThisClass::HandleAnyTagChanged);
	}
}


void UBaseAbilitySystemComponent::HandleAnyTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	OnAnyTagChanged.Broadcast(); 
}

void UBaseAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		
		if (!Spec.DynamicAbilityTags.HasTagExact(InputTag)) continue;

		if (const auto* AbilityCDO = Cast<UBaseGameplayAbility>(Spec.Ability))
		{
			EBaseAbilityActivationPolicy Policy = AbilityCDO->GetActivationPolicy();

			if (Policy == EBaseAbilityActivationPolicy::OnHold ||
				Policy == EBaseAbilityActivationPolicy::OnTriggered)
			{
				TryActivateAbility(Spec.Handle);
			}
		}
	}
}


void UBaseAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		if (!Spec.DynamicAbilityTags.HasTagExact(InputTag)) continue;
		if (!Spec.IsActive()) continue;

		if (const auto* AbilityCDO = Cast<UBaseGameplayAbility>(Spec.Ability))
		{
			if (AbilityCDO->GetActivationPolicy() == EBaseAbilityActivationPolicy::OnHold)
			{
				CancelAbilityHandle(Spec.Handle);
			}
		}
	}
}

void UBaseAbilitySystemComponent::OnRep_ReplicatedAnimMontage()
{
	Super::OnRep_ReplicatedAnimMontage();
	
	ACharacter* CharacterOwner = Cast<ACharacter>(GetAvatarActor());
	if (!CharacterOwner)
	{
		UE_LOG(LogTemp, Error, TEXT("Avatar is not a character"));
		return;
	}

	USkeletalMeshComponent* Mesh = CharacterOwner->GetMesh();
	UAnimInstance* AnimInstance = Mesh ? Mesh->GetAnimInstance() : nullptr;

	if (!AnimInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("AnimInstance is null"));
		return;
	}
}


