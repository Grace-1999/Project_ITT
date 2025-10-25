// Fill out your copyright notice in the Description page of Project Settings.

#include "Puzzle/Platform/Moving/PatrolPlatform.h"

#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogPatrolPlatform)

APatrolPlatform::APatrolPlatform()
{
    UE_LOG(LogPatrolPlatform, Log, TEXT("PatrolPlatform Constructor"));
    // 기타 초기화 코드
}

void APatrolPlatform::BeginPlay()
{
    Super::BeginPlay();
    
    UE_LOG(LogPatrolPlatform, Log, TEXT("PatrolPlatform BeginPlay - HasAuthority: %s"), 
           HasAuthority() ? TEXT("true") : TEXT("false"));
    
    if (HasAuthority())
    {
        // Timer 바인딩
        TimerDelegate.BindUObject(this, &APatrolPlatform::DoPatrol);
        UE_LOG(LogPatrolPlatform, Log, TEXT("Timer delegate bound for patrol"));
    }
}

void APatrolPlatform::DoPatrol()
{
    if (!HasAuthority())
    {
        UE_LOG(LogPatrolPlatform, Warning, TEXT("DoPatrol called on non-authority"));
        return;
    }

    // 패트롤 로직
    FVector Location = GetActorLocation();
    float TargetLength = (FinalTargetLocation - StartLocation).Size();
    float TravelledLength = (Location - StartLocation).Size();

    if (TravelledLength >= TargetLength)
    {
        UE_LOG(LogPatrolPlatform, Log, TEXT("Patrol direction changed - StartLocation: %s, FinalTargetLocation: %s"), 
               *StartLocation.ToString(), *FinalTargetLocation.ToString());
        
        // 방향 전환
        FVector Temp = FinalTargetLocation;
        FinalTargetLocation = StartLocation;
        StartLocation = Temp;
    }

    FVector Direction = (FinalTargetLocation - StartLocation).GetSafeNormal();
    Location += Direction * PatrolSpeed * GetWorld()->GetDeltaSeconds();
    SetActorLocation(Location);

    ReplicatedTargetLocation = GetActorLocation();
}

void APatrolPlatform::Interact(AActor* InstigatorPawn)
{
    UE_LOG(LogPatrolPlatform, Log, TEXT("PatrolPlatform Interact called - Instigator: %s"), 
           InstigatorPawn ? *InstigatorPawn->GetName() : TEXT("None"));

    if (!IsWorldAndInstigatorValid(InstigatorPawn) || !HasAuthority())
    {
        UE_LOG(LogPatrolPlatform, Warning, TEXT("Invalid world/instigator or not authority"));
        return;
    }

    if (!GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
    {
        UE_LOG(LogPatrolPlatform, Log, TEXT("Starting patrol timer"));
        ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Activate);
        OnRep_ChangeState();
        TriggerCount += 1;
    }
    else
    {
        UE_LOG(LogPatrolPlatform, Log, TEXT("Patrol already active, incrementing trigger count"));
        TriggerCount += 1;
    }
}

void APatrolPlatform::EndInteract()
{
    UE_LOG(LogPatrolPlatform, Log, TEXT("PatrolPlatform EndInteract called - TriggerCount: %d"), TriggerCount);

    if (HasAuthority())
    {
        TriggerCount -= 1;
        
        if (TriggerCount <= 0)
        {
            UE_LOG(LogPatrolPlatform, Log, TEXT("Stopping patrol - no more triggers"));
            ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Deactivated);
            OnRep_ChangeState();
            TriggerCount = 0;
        }
    }
}