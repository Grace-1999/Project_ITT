// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "BaseInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UBaseInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()


#pragma region NativeInput
public:
	//Input 입력 바인딩
	template<class UserObject, typename CallbackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, 
	UserObject* ContextObject, CallbackFunc Func);
#pragma endregion
#pragma region AbilityInput
	//Ability 기반 입력 바인딩 
	template<class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig,
		UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc);
#pragma endregion
};
#pragma region NativeInput
template<class UserObject, typename CallbackFunc>
inline void UBaseInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, 
ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
{
	checkf(InInputConfig, TEXT("Input config data asset is null,can not proceed with binding"));
	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		//찾은액션 / 어떤 트리거 이벤트인지 / 어떤 오브젝트가 불렀는지 / 어떤 오브젝트의 함수를 실행할지
		BindAction(FoundAction, TriggerEvent, ContextObject, Func);
	}
};
#pragma endregion
#pragma region AbilityInput
template <class UserObject, typename CallbackFunc>
void UBaseInputComponent::BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject,
	CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc)
{
	checkf(InInputConfig, TEXT("InputConfig null / cant binding"));

	for (const FBaseInputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;

		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Started, ContextObject,
			InputPressedFunc, AbilityInputActionConfig.InputTag);
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Completed, ContextObject,
			InputReleasedFunc, AbilityInputActionConfig.InputTag);
	}
}
#pragma endregion