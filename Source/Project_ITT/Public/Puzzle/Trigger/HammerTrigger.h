// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Puzzle/Trigger/TriggerPlatform.h"
#include "HammerTrigger.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogHammerTrigger, Log, All);

UCLASS()
class PROJECT_ITT_API AHammerTrigger : public ATriggerPlatform
{
	GENERATED_BODY()

#pragma region Hammer Init
public:
	AHammerTrigger();
#pragma endregion

#pragma region Interfaces
public:
	virtual void Interact(AActor* InstigatorPawn) override;
#pragma endregion

};
