// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Input/DataAsset_InputConfig.h"


UInputAction* UDataAsset_InputConfig::FindNativeInputActionByTag(const FGameplayTag& InInputTag) const
{
	for (const FBaseInputActionConfig& InputActionConfig : NativeInputActions)
	{
		if (!InputActionConfig.InputAction)
		{
			UE_LOG(LogTemp, Error, TEXT("InputTag %s has NULL InputAction"), *InputActionConfig.InputTag.ToString());
		}
		//배열에 해당되는 태그가 있는지확인하고, InputAction이 있는지도 확인
		if (InputActionConfig.InputTag == InInputTag && InputActionConfig.InputAction)
		{
			return InputActionConfig.InputAction;
		}
	}
	return nullptr;
}
