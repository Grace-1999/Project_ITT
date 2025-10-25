// Fill out your copyright notice in the Description page of Project Settings.

#include "Puzzle/Platform/RotatingPlatform.h"

#include "Components/BoxComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Puzzle/PuzzleTags.h"

#include "Net/UnrealNetwork.h"

DEFINE_LOG_CATEGORY(LogRotatingPlatform)

#pragma region Unreal Default Methods
ARotatingPlatform::ARotatingPlatform()
{
    UE_LOG(LogRotatingPlatform, Log, TEXT("RotatingPlatform Constructor"));
    
    PrimaryActorTick.bCanEverTick = false;
    PrimaryActorTick.bStartWithTickEnabled = false;

    Box->SetupAttachment(Mesh);
    bNetLoadOnClient = true;

    RotatingMovementComponent = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovementComponent"));
    RotatingMovementComponent->RotationRate = FRotator(0.0f, 0.0f, 0.0f);
    RotatingMovementComponent->bUpdateOnlyIfRendered = false;
    RotatingMovementComponent->SetIsReplicated(true);
    
    // 이건 그냥 Rider 오류줄 띄우는거 화나서 쓴거임
    // 실제로는 UPROPERTY() 매크로 없으면 BeginPlay에서 초기화 진행해야함
    TriggerCount = 0;
    ReplicatedTargetRotation = GetActorRotation();
}

void ARotatingPlatform::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogRotatingPlatform, Log, TEXT("RotatingPlatform BeginPlay - HasAuthority: %s"), 
           HasAuthority() ? TEXT("true") : TEXT("false"));

    TriggerCount = 0;
    AcceleratingTime = 0.0f;
    CurrentSpeed = 0.0f;
    
    ABasePuzzle::SetPuzzleType(FPuzzleTags::Puzzle_Type_Rotation);
    ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Deactivated);

    UE_LOG(LogRotatingPlatform, Log, TEXT("Initialized - RotateSpeed: %f, AccelDuration: %f, DecelDuration: %f"), 
           RotateSpeed, AccelerationDuration, DecelerationDuration);

    if (HasAuthority())
    {
        ReplicatedTargetRotation = GetActorRotation();
        TimerDelegate.BindUObject(this, &ARotatingPlatform::ServerRotate);
        UE_LOG(LogRotatingPlatform, Log, TEXT("Server timer delegate bound"));
    }
    else
    {
        TimerDelegate.BindUObject(this, &ARotatingPlatform::ClientRotate);
        UE_LOG(LogRotatingPlatform, Log, TEXT("Client timer delegate bound"));
    }
}
#pragma endregion

#pragma region Interfaces
void ARotatingPlatform::Interact(AActor* InstigatorPawn)
{
    UE_LOG(LogRotatingPlatform, Log, TEXT("RotatingPlatform Interact called - Instigator: %s, TriggerCount: %d"), 
           InstigatorPawn ? *InstigatorPawn->GetName() : TEXT("None"), TriggerCount);

    if (!ABasePuzzle::IsWorldAndInstigatorValid(InstigatorPawn) || !HasAuthority())
    {
        UE_LOG(LogRotatingPlatform, Warning, TEXT("Invalid world/instigator or not authority"));
        return;
    }

    if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Deactivated))
    {
        UE_LOG(LogRotatingPlatform, Log, TEXT("Activating rotating platform"));
        ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Activate);
        OnRep_ChangeState();
    }
    else
    {
        UE_LOG(LogRotatingPlatform, Log, TEXT("Platform already active"));
    }
    
    TriggerCount += 1;
    UE_LOG(LogRotatingPlatform, Log, TEXT("TriggerCount increased to: %d"), TriggerCount);
}

void ARotatingPlatform::EndInteract()
{
    UE_LOG(LogRotatingPlatform, Log, TEXT("RotatingPlatform EndInteract called - TriggerCount: %d"), TriggerCount);

    if (HasAuthority())
    {
        TriggerCount -= 1;
        UE_LOG(LogRotatingPlatform, Log, TEXT("TriggerCount decreased to: %d"), TriggerCount);

        if (TriggerCount <= 0)
        {
            UE_LOG(LogRotatingPlatform, Log, TEXT("Deactivating rotating platform - no more triggers"));
            ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Deactivated);
            OnRep_ChangeState();
            // Timer초기화는 회전이 끝나면 Delegate Event에서 처리함.
            TriggerCount = 0;
        }
    }
    else
    {
        UE_LOG(LogRotatingPlatform, Warning, TEXT("EndInteract called on non-authority"));
    }
}
#pragma endregion 

#pragma region Replication
void ARotatingPlatform::ServerRotate()
{
    float DeltaSeconds = 0.1f;
    
    if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Activate))
    {
        if (AcceleratingTime <= AccelerationDuration)
        {
            AcceleratingTime += DeltaSeconds;
            float Progress = FMath::Clamp(AcceleratingTime / AccelerationDuration, 0.0f, 1.0f);
            CurrentSpeed = FMath::Lerp(0.0f, RotateSpeed, Progress);
            
            UE_LOG(LogRotatingPlatform, VeryVerbose, TEXT("Accelerating - Progress: %f, Speed: %f"), 
                   Progress, CurrentSpeed);
        }
        else
        {
            AcceleratingTime = AccelerationDuration;
            CurrentSpeed = RotateSpeed;
            UE_LOG(LogRotatingPlatform, VeryVerbose, TEXT("Max speed reached: %f"), CurrentSpeed);
        }
    }
    else if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Deactivated))
    {
        if (AcceleratingTime >= 0.0f)
        {
            AcceleratingTime -= DeltaSeconds;
            float Progress = FMath::Clamp(AcceleratingTime / DecelerationDuration, 0.0f, 1.0f);
            CurrentSpeed = FMath::Lerp(0.0f, RotateSpeed, Progress);
            
            UE_LOG(LogRotatingPlatform, VeryVerbose, TEXT("Decelerating - Progress: %f, Speed: %f"), 
                   Progress, CurrentSpeed);
        }
        else
        {
            CurrentSpeed = 0.0f;
            AcceleratingTime = 0.0f;
            UE_LOG(LogRotatingPlatform, Log, TEXT("Rotation stopped"));
        }
    }

    RotatingMovementComponent->RotationRate = FRotator(0.0f, CurrentSpeed, 0.0f);
    ReplicatedCurrentSpeed = CurrentSpeed;
    
    if (FMath::IsNearlyEqual(CurrentSpeed, 0.0f, 0.001f))
    {
        RotatingMovementComponent->RotationRate = FRotator(0.0f, 0.0f, 0.0f);
        GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
        UE_LOG(LogRotatingPlatform, Log, TEXT("Server rotation timer cleared"));
    }
}

void ARotatingPlatform::ClientRotate()
{
    if (ReplicatedCurrentSpeed != 0.0f)
    {
        RotatingMovementComponent->RotationRate = FRotator(0.0f, ReplicatedCurrentSpeed, 0.0f);
        UE_LOG(LogRotatingPlatform, VeryVerbose, TEXT("Client rotation updated - Speed: %f"), ReplicatedCurrentSpeed);
    }
    
    if (FMath::IsNearlyEqual(0.0f, ReplicatedCurrentSpeed, 0.001f) && CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Deactivated))
    {
        RotatingMovementComponent->RotationRate = FRotator(0.0f, 0.0f, 0.0f);
        GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
        UE_LOG(LogRotatingPlatform, Log, TEXT("Client rotation timer cleared"));
    }
}

void ARotatingPlatform::OnRep_ChangeState()
{
    Super::OnRep_ChangeState();
    
    UE_LOG(LogRotatingPlatform, Log, TEXT("State changed to: %s"), *CurrentState.ToString());
    
    if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Activate))
    {
        if (!GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
        {
            GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 0.1f, true);
            UE_LOG(LogRotatingPlatform, Log, TEXT("Rotation timer started"));
        }
        else
        {
            UE_LOG(LogRotatingPlatform, Log, TEXT("Rotation timer already active"));
        }
    }
    else if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Deactivated))
    {
        UE_LOG(LogRotatingPlatform, Log, TEXT("Platform deactivated - timer will be cleared when speed reaches 0"));
        // 지금은 딱히 수행하는 게 없어서 생략.
        // ClearTimer는 Delegate Event 내에서 속도에 따라 알아서 처리됨.
    }
}

void ARotatingPlatform::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARotatingPlatform, ReplicatedTargetRotation);
    DOREPLIFETIME(ARotatingPlatform, ReplicatedCurrentSpeed);
    DOREPLIFETIME(ARotatingPlatform, ReplicatedSpeed);
}
#pragma endregion