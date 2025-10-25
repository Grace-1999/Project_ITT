// Fill out your copyright notice in the Description page of Project Settings.


#include "Puzzle/Trigger/HammerTrigger.h"

#include "Items/Player/PlayerWeapon/Hammer/PlayerWeapon_Hammer.h"
#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogHammerTrigger)

AHammerTrigger::AHammerTrigger()
{
	SetTriggeredType(FTriggerTags::Trigger_Type_HammerButton);
	SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
}

void AHammerTrigger::Interact(AActor* InstigatorPawn)
{
	Super::Interact(InstigatorPawn);
}
