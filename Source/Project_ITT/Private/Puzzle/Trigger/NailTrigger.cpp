// Fill out your copyright notice in the Description page of Project Settings.

#include "Puzzle/Trigger/NailTrigger.h"

#include "Net/UnrealNetwork.h"

#include "Items/Player/PlayerWeapon/Nail/PlayerWeaponBase_Nail.h"
#include "Puzzle/Platform/BasePuzzle.h"
#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogNailTrigger)

ANailTrigger::ANailTrigger()
{
    UE_LOG(LogNailTrigger, Log, TEXT("NailTrigger Constructor"));
    bReplicates = true;
    SetTriggeredType(FTriggerTags::Trigger_Type_Nail);
    SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
}

void ANailTrigger::OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (not HasAuthority()) return;
    
    UE_LOG(LogTrigger, Log, TEXT("Overllaped Actor Name : %s"), *OtherActor->GetName())

    if (APlayerWeaponBase_Nail* Nail = Cast<APlayerWeaponBase_Nail>(OtherActor))
    {
        UE_LOG(LogNailTrigger, Log, TEXT("Nail detected - HasAuthority: %s, IsNailAttached: %s"), 
               HasAuthority() ? TEXT("true") : TEXT("false"), 
               IsNailAttached() ? TEXT("true") : TEXT("false"));

        if (HasAuthority() && !IsNailAttached())
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Nail Trigger Set Nail Attached!"));
            SetNailAttachedTag(FTriggerTags::Trigger_Nail_Attached);
            
            // Host Server(== Listen Server)로 테스트한다면 아래에 OnRep 함수 활성화 할 것
            // OnRep_StateChange();
            Interact(Nail);
        }
        else if (!HasAuthority())
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Nail trigger enter on client - no action taken"));
        }
        else if (IsNailAttached())
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Nail already attached - ignoring enter"));
        }
    }
    else
    {
        UE_LOG(LogNailTrigger, Log, TEXT("Non-nail actor entered trigger"));
    }
}

void ANailTrigger::OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (not HasAuthority()) return;
    
    UE_LOG(LogNailTrigger, Log, TEXT("NailTrigger OnTriggerExit - OtherActor: %s"), 
           OtherActor ? *OtherActor->GetName() : TEXT("None"));

    if (APlayerWeaponBase_Nail* Nail = Cast<APlayerWeaponBase_Nail>(OtherActor))
    {
        UE_LOG(LogNailTrigger, Log, TEXT("Nail exit detected - HasAuthority: %s, IsNailAttached: %s"), 
               HasAuthority() ? TEXT("true") : TEXT("false"), 
               IsNailAttached() ? TEXT("true") : TEXT("false"));

        if (HasAuthority() && IsNailAttached())
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Nail Trigger Reset Nail Attached!"));
            SetNailAttachedTag(FTriggerTags::Trigger_Nail_Detached);
            
            // Host Server(== Listen Server)로 테스트한다면 아래에 OnRep 함수 활성화 할 것
            // OnRep_StateChange();
            EndInteract();
        }
        else if (!HasAuthority())
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Nail trigger exit on client - no action taken"));
        }
        else if (!IsNailAttached())
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Nail not attached - ignoring exit"));
        }
    }
    else
    {
        UE_LOG(LogNailTrigger, Log, TEXT("Non-nail actor exited trigger"));
    }
}

void ANailTrigger::Interact(AActor* InstigatorPawn)
{
    UE_LOG(LogNailTrigger, Log, TEXT("NailTrigger Interact called - InstigatorPawn: %s, ControlledPuzzles count: %d"), 
           InstigatorPawn ? *InstigatorPawn->GetName() : TEXT("None"), 
           ControlledPuzzles.Num());

    for (ABasePuzzle* Puzzle : ControlledPuzzles)
    {
        if (!IsValid(Puzzle))
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Invalid puzzle found in ControlledPuzzles array"));
            continue;
        }
        else if (IInteractable* Interactable = Cast<IInteractable>(Puzzle))
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Interacting with puzzle: %s"), *Puzzle->GetName());
            Interactable->Interact(InstigatorPawn);
        }
        else
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Puzzle %s does not implement IInteractable"), *Puzzle->GetName());
        }
    }
}

void ANailTrigger::EndInteract()
{
    UE_LOG(LogNailTrigger, Log, TEXT("NailTrigger EndInteract called - ControlledPuzzles count: %d"), 
           ControlledPuzzles.Num());

    for (ABasePuzzle* Puzzle : ControlledPuzzles)
    {
        if (!IsValid(Puzzle))
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Invalid puzzle found in ControlledPuzzles array"));
            continue;
        }
        else if (IInteractable* Interactable = Cast<IInteractable>(Puzzle))
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Ending interaction with puzzle: %s"), *Puzzle->GetName());
            // Puzzle들의 Interact를 종료
            Interactable->EndInteract();
        }
        else
        {
            UE_LOG(LogNailTrigger, Warning, TEXT("Puzzle %s does not implement IInteractable"), *Puzzle->GetName());
        }
    }
}

void ANailTrigger::SetNailAttachedTag(const FGameplayTag Tag)
{
    UE_LOG(LogNailTrigger, Log, TEXT("SetNailAttachedTag called with tag: %s"), *Tag.ToString());

    if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag("Trigger.Nail")))
    {
        NailAttachedTag = Tag;
        UE_LOG(LogNailTrigger, Log, TEXT("NailAttachedTag set to: %s"), *NailAttachedTag.ToString());

        if (NailAttachedTag.MatchesTag(FTriggerTags::Trigger_Nail_Attached))
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Setting trigger state to Activate"));
            SetTriggerState(FTriggerTags::Trigger_State_Activate);
        }
        else if (NailAttachedTag.MatchesTag(FTriggerTags::Trigger_Nail_Detached))
        {
            UE_LOG(LogNailTrigger, Log, TEXT("Setting trigger state to Deactivate"));
            SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
        }
        else
        {
            UE_LOG(LogNailTrigger, Error, TEXT("Invalid Nail Tag: %s"), *Tag.ToString());
        }
    }
    else
    {
        UE_LOG(LogNailTrigger, Error, TEXT("Invalid Nail Tag: %s"), *Tag.ToString());
    }
}

void ANailTrigger::OnRep_StateChange()
{
    UE_LOG(LogNailTrigger, Log, TEXT("NailTrigger OnRep_StateChange called - TriggerState: %s"), 
           *TriggerState.ToString());
    // To-Do: State Tag Change Effect Here.
}

void ANailTrigger::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ANailTrigger, NailAttachedTag);
}

bool ANailTrigger::IsNailAttached() const
{
    bool bAttached = NailAttachedTag.MatchesTag(FTriggerTags::Trigger_Nail_Attached);
    UE_LOG(LogNailTrigger, VeryVerbose, TEXT("IsNailAttached: %s (Tag: %s)"), 
           bAttached ? TEXT("true") : TEXT("false"), 
           *NailAttachedTag.ToString());
    return bAttached;
}