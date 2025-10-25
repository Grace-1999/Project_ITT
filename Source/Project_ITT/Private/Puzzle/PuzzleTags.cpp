// Fill out your copyright notice in the Description page of Project Settings.

#include "Puzzle/PuzzleTags.h"

namespace FPuzzleTags
{
	// Puzzle Type
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_Type_Moving, "Puzzle.Type.Moving" )
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_Type_Rotation, "Puzzle.Type.Rotation" )

	// Puzzle State
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_State_Activate, "Puzzle.State.Activate" )
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_State_Deactivated, "Puzzle.State.Deactivate" )
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_State_Hold, "Puzzle.State.Hold" )

	// Puzzle Event
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_Event_Interact, "Puzzle.Event.Interact")
	UE_DEFINE_GAMEPLAY_TAG(Puzzle_Event_EndInteract, "Puzzle.Event.EndInteract")
	
	// Moving Platform States
	UE_DEFINE_GAMEPLAY_TAG(MovingPlatform_State_Idle, "MovingPlatform.State.Idle" )
	UE_DEFINE_GAMEPLAY_TAG(MovingPlatform_State_Moving, "MovingPlatform.State.Moving" )

	// 0: Moving, 1: Rotation
	int8 PuzzleTypeToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Puzzle_Type_Moving))
			return 0;
		else if (Tags.MatchesTag(Puzzle_Type_Rotation))
			return 1;
		else
			return -1;	
	}

	int8 PuzzleStateToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Puzzle_State_Activate))
			return 0;
		else if (Tags.MatchesTag(Puzzle_State_Deactivated))
			return 1;
		else if (Tags.MatchesTag(Puzzle_State_Hold))
			return 2;
		else
			return -1;
	}

	int8 PuzzleEventToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Puzzle_Event_Interact))
			return 0;
		else if (Tags.MatchesTag(Puzzle_Event_EndInteract))
			return 1;
		else
			return -1;
	}
}
namespace FTriggerTags
{
	// Trigger Type
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_Box, "Trigger.Type.Box")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_Switch, "Trigger.Type.Switch")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_Lever, "Trigger.Type.Lever")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_Nail, "Trigger.Type.Nail")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_HammerButton, "Trigger.Type.HammerButton")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Type_Electric, "Trigger.Type.Electric")

	// Trigger State
	UE_DEFINE_GAMEPLAY_TAG(Trigger_State_Activate, "Trigger.State.Activate")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_State_Deactivate, "Trigger.State.Deactivate")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_State_Done, "Trigger.State.Done")
	
	// Nail Trigger Tags
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Nail_Attached, "Trigger.Nail.Attached")
	UE_DEFINE_GAMEPLAY_TAG(Trigger_Nail_Detached, "Trigger.Nail.Detached")

	int8 TriggerTypeToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Trigger_Type_Box))
			return 0;
		else if (Tags.MatchesTag(Trigger_Type_Switch))
			return 1;
		else if (Tags.MatchesTag(Trigger_Type_Lever))
			return 2;
		else if (Tags.MatchesTag(Trigger_Type_Nail))
			return 3;
		else if (Tags.MatchesTag(Trigger_Type_Electric))
			return 4;
		else
			return -1;
	}

	int8 TriggerStateToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Trigger_State_Activate))
			return 0;
		else if (Tags.MatchesTag(Trigger_State_Deactivate))
			return 1;
		else if (Tags.MatchesTag(Trigger_State_Done))
			return 2;
		else
			return -1;
	}

	int8 TriggerEventToInteger(FGameplayTag Tags)
	{
		if (Tags.MatchesTag(Trigger_Nail_Attached))
			return 0;
		else if (Tags.MatchesTag(Trigger_Nail_Detached))
			return 1;
		else
			return -1;
	}
}
