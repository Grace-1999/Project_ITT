// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "AnimInstances/BaseAnimInstance.h"
#include "CharacterAnimInstance.generated.h"

struct FGameplayTag;
class UAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UCharacterAnimInstance : public UBaseAnimInstance
{
	GENERATED_BODY()

#pragma region Unreal Default Methods	
public:
	virtual void NativeInitializeAnimation() override; //초기값 설정
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override; //가볍고 안전한 변수만 갱신(ex. 숫자 복사)
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; //실제 계산
#pragma endregion


#pragma region Variables Charater Situation
	UPROPERTY(BlueprintReadOnly, Category = "GAS")
	FGameplayTagContainer CachedOwnedTags;

	UPROPERTY(BlueprintReadOnly)
	class  ABaseCharacter* OwningCharacter;
	
	UPROPERTY()
	class UCharacterMovementComponent* OwningMovementComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Locomotion")
	float GroundSpeed;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Locomotion")
	bool bHasAcceleration;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Locomotion")
	bool bIsFalling;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Locomotion")
	bool bSprint;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Locomotion")
	int32 DashCurrentCount;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Locomotion")
	bool bDash;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Locomotion")
	int32 JumpCurrentCount;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	bool bSlide;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	bool bGroundPound;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	int32 CurrentAmmoCount;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	int32 MaxAmmoCount;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	int32 WallJumpStage;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	bool bWallAttached;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "PlayerAction")
	bool bWallCorner;

	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly, Category="Direction")
	float Direction;

	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly, Category="Direction")
	float DeltaDirection;

	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly, Category="Direction")
	float Direction_Character;

	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly, Category="Direction")
	float DirectionForBank;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, category = "Montage")
	bool bPlayMontage;

	float PreviousDirection = 0.f;
	
#pragma endregion
};
