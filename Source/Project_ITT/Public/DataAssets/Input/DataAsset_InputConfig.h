// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DataAsset_InputConfig.generated.h"

class UInputMappingContext;
class UInputAction;
#pragma region InputAction Structs
USTRUCT(BlueprintType)
struct FBaseInputActionConfig
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* InputAction{nullptr};

	bool IsValid() const
	{
		return InputTag.IsValid() && InputAction;
	}
};
#pragma endregion

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputMappingContext* DefaultMappingContext;

	//FBaseInputActionConfig 라는 구조체로 정의하고 배열로 생성해서 여러입력 받게 함
	//기본 Input Movement Action
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FBaseInputActionConfig> NativeInputActions;

	//Ability 기반 Input Action
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(TitleProperty="InputTag"))
	TArray<FBaseInputActionConfig> AbilityInputActions;
	
	//태그로 입력액션 반환
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;
};
