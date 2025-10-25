// Fill out your copyright notice in the Description page of Project Settings.

#include "Puzzle/Platform/Moving/TogglePlatform.h"

#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogTogglePlatform)

ATogglePlatform::ATogglePlatform()
{
    UE_LOG(LogTogglePlatform, Log, TEXT("TogglePlatform Constructor"));
    // 기타 초기화 코드
}

void ATogglePlatform::BeginPlay()
{
    Super::BeginPlay();
    
    UE_LOG(LogTogglePlatform, Log, TEXT("TogglePlatform BeginPlay - HasAuthority: %s"), 
           HasAuthority() ? TEXT("true") : TEXT("false"));
    
    if (HasAuthority())
    {
        // Toggle 플랫폼 초기화
        UE_LOG(LogTogglePlatform, Log, TEXT("TogglePlatform initialized on server"));
    }
}

void ATogglePlatform::MoveToTarget()
{
    if (!HasAuthority())
    {
        return;
    }

    FVector TargetPosition;
    
    // CurrentState의 Tag에 따라 위치 결정
    if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Activate))
    {
        TargetPosition = FinalTargetLocation;
        UE_LOG(LogTogglePlatform, Log, TEXT("Moving to activated position: %s"), *TargetPosition.ToString());
    }
    else
    {
        TargetPosition = StartLocation;
        UE_LOG(LogTogglePlatform, Log, TEXT("Moving to deactivated position: %s"), *TargetPosition.ToString());
    }
    
    SetActorLocation(TargetPosition);
    ReplicatedTargetLocation = TargetPosition;
}

bool ATogglePlatform::IsHoldState() const
{
    // Hold 상태인지 확인하는 로직
    return CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Hold);
}

void ATogglePlatform::Interact(AActor* InstigatorPawn)
{
    UE_LOG(LogTogglePlatform, Log, TEXT("TogglePlatform Interact called - Instigator: %s"), 
           InstigatorPawn ? *InstigatorPawn->GetName() : TEXT("None"));

    if (!IsWorldAndInstigatorValid(InstigatorPawn) || !HasAuthority())
    {
        UE_LOG(LogTogglePlatform, Warning, TEXT("Invalid world/instigator or not authority"));
        return;
    }

    UE_LOG(LogTogglePlatform, Log, TEXT("Toggling to activated state"));
    ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Activate);

    OnRep_ChangeState();
    TriggerCount += 1;
}

void ATogglePlatform::EndInteract()
{
    UE_LOG(LogTogglePlatform, Log, TEXT("TogglePlatform EndInteract called - TriggerCount: %d"), TriggerCount);

    if (HasAuthority())
    {
        TriggerCount -= 1;
        
        if (TriggerCount <= 0)
        {
            UE_LOG(LogTogglePlatform, Log, TEXT("No more triggers - resetting"));
            TriggerCount = 0;
            
            // Hold 상태가 아니라면 원래 위치로 복귀
            if (!IsHoldState())
            {
                UE_LOG(LogTogglePlatform, Log, TEXT("Returning to original position"));
                ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Deactivated);
                OnRep_ChangeState();
            }
        }
    }
}

void ATogglePlatform::OnRep_ChangeState()
{
    UE_LOG(LogTogglePlatform, Log, TEXT("State changed to: %s"), *CurrentState.ToString());
    // 상태 변경에 따른 이동 처리
    if (HasAuthority())
    {
        MoveToTarget();
    }
}