// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "NativeGameplayTags.h"

namespace FPuzzleTags
{
	// Puzzle Type
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_Type_Moving)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_Type_Rotation)

	// Puzzle State
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_State_Activate)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_State_Deactivated)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_State_Hold)

	// Puzzle Event
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_Event_Interact)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Puzzle_Event_EndInteract)
	
	// Moving Platform States
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(MovingPlatform_State_Idle)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(MovingPlatform_State_Moving)

	// Return Puzzle Tag To Integer for C++ Switch Case
	int8 PuzzleTypeToInteger(FGameplayTag Tags);
	// Return Puzzle State To Integer for C++ Switch Case
	int8 PuzzleStateToInteger(FGameplayTag Tags);
	// Return Puzzle Event To Integer for C++ Switch Case
	int8 PuzzleEventToInteger(FGameplayTag Tags);
	
}

namespace FTriggerTags
{
	// Trigger Type
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_Box)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_Switch)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_Lever)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_Nail)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_HammerButton)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Type_Electric)

	// Trigger State
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_State_Activate)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_State_Deactivate)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_State_Done)

	// Nail Trigger Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Nail_Attached)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Trigger_Nail_Detached)

	// Return Trigger Tag To Integer for C++ Switch Case
	int8 TriggerTypeToInteger(FGameplayTag Tags);
	// Return Trigger State To Integer for C++ Switch Case
	int8 TriggerStateToInteger(FGameplayTag Tags);
	// Return Trigger Event To Integer for C++ Switch Case
	int8 TriggerEventToInteger(FGameplayTag Tags);
}