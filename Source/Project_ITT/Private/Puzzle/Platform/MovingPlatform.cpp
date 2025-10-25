// Fill out your copyright notice in the Description page of Project Settings.


#include "Puzzle/Platform//MovingPlatform.h"

#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogMovingPlatform)

#pragma region Unreal Default Methods
AMovingPlatform::AMovingPlatform()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	Box->SetupAttachment(Mesh);

	bNetLoadOnClient = true;
	bAlwaysRelevant = true;
	ABasePuzzle::SetCurrentState(FPuzzleTags::Puzzle_State_Deactivated);
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	TriggerCount = 0;
	
	if (HasAuthority())
	{
		StartLocation = GetActorLocation();
		FinalTargetLocation = GetTransform().TransformPosition(TargetLocation);
		ReplicatedTargetLocation = GetActorLocation();
	}
}

void AMovingPlatform::Tick(float DeltaTime)
{
	if (not HasAuthority())
	{
		float Distance = (GetActorLocation() - ReplicatedTargetLocation).Size();
	
		if ( Distance > 0.1f)
		{
			float DeltaSeconds = GetWorld()->GetDeltaSeconds();
			FVector NewLocation = FMath::VInterpTo(GetActorLocation(), ReplicatedTargetLocation, DeltaSeconds, 10.f);
			SetActorLocation(NewLocation);
		}
	}
}


#pragma endregion

#pragma region Interfaces
void AMovingPlatform::Interact(AActor* InstigatorPawn)
{
	// MovingPlatform Interact
	// 자식으로 기능을 옮겼음.
	// 부모에서 발동되는 기능이 있다면 여기에 작성.
}

void AMovingPlatform::EndInteract()
{
}
#pragma endregion

#pragma region Replication
void AMovingPlatform::OnRep_ChangeState()
{
	// To-Do: State Tag Change Effect Here.
	// Timer를 활성화/비활성화 하기 위한 코드.
	if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Activate))
	{
		if (not GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 0.01f, true);
		}
	}
	else if (CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Deactivated))
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
		{
			GetWorld()->GetTimerManager().ClearTimer(TimerHandle);	
		}
	}
}

void AMovingPlatform::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMovingPlatform, ReplicatedTargetLocation);
}
#pragma endregion