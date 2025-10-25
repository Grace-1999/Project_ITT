// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"
DECLARE_LOG_CATEGORY_EXTERN(LogInteractable, Log, All)

// This class does not need to be modified.
UINTERFACE(MinimalAPI, meta=(CannotImplementInterfaceInBlueprint))
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class PROJECT_ITT_API IInteractable
{
	GENERATED_BODY()

public:

#pragma region Interface Definition
	// Interface를 사용하고자 하는 Class에서는 이 Interface를 상속받으면
	// 반드시 아래 함수를 구현하여야 함.
	virtual void Interact(AActor* InstigatorPawn) = 0;
	virtual void EndInteract() = 0;

	virtual bool IsActivate() = 0;


	// ---- Interface를 사용하는 Class의 Type을 받는 함수 ----
	virtual FGameplayTag GetActorTypeTag() const = 0;
	virtual FGameplayTag GetInteractStateTag() const = 0;
#pragma endregion

#pragma region Utility
	// ---- utility Logging 함수 ----
	static void LogConsole(const UObject* WorldContextObject, const FString& Message);
	static void LogScreen(const UObject* WorldContextObject, const FString& Message);
	static void LogConsoleWithScreen(const UObject* WorldContextObject, const FString& Message);
#pragma endregion
};
