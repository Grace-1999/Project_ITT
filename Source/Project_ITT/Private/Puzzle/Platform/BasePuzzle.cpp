// Fill out your copyright notice in the Description page of Project Settings.


#include "Puzzle/Platform/BasePuzzle.h"

#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/PuzzleTags.h"
DEFINE_LOG_CATEGORY(LogPuzzle)

// Sets default values
ABasePuzzle::ABasePuzzle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	bReplicates = true;
	bAlwaysRelevant = true;
	bNetLoadOnClient = true;
	NetUpdateFrequency = 10.0f;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	Box->SetBoxExtent(FVector(100, 100, 100));
}

void ABasePuzzle::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		SetReplicateMovement(false);
	}
	
}

bool ABasePuzzle::IsActivate()
{
	return CurrentState.MatchesTag(FPuzzleTags::Puzzle_State_Activate);
}

FGameplayTag ABasePuzzle::GetActorTypeTag() const
{
	return GetPuzzleType();
}

bool ABasePuzzle::IsValidPuzzleType(const FGameplayTag& NewTag) const
{
	return NewTag.MatchesTag(FGameplayTag::RequestGameplayTag("Puzzle.Type"));
}

void ABasePuzzle::SetPuzzleType(const FGameplayTag& NewTag)
{
	if (IsValidPuzzleType(NewTag))
	{
		PuzzleType = NewTag;
	}
	else
	{
		UE_LOG(LogPuzzle, Error, TEXT("Invalid Puzzle Type Tag: %s"), *NewTag.ToString());
	}
}

void ABasePuzzle::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABasePuzzle, CurrentState);
}

void ABasePuzzle::OnRep_ChangeState()
{
	// To-Do: State Tag Change Effect Here.
}

void ABasePuzzle::SetCurrentState(const FGameplayTag& NewState)
{
	if (IsValidStateType(NewState))
	{
		CurrentState = NewState;
	}
	else
	{
		UE_LOG(LogPuzzle, Error, TEXT("Invalid State Tag: %s"), *NewState.ToString());
	}
}

bool ABasePuzzle::IsValidStateType(const FGameplayTag& NewState) const
{
	return NewState.MatchesTag(FGameplayTag::RequestGameplayTag("Puzzle.State"));
}

bool ABasePuzzle::IsWorldAndInstigatorValid(const AActor* InstigatorPawn) const
{
	if (not GetWorld())
	{
		UE_LOG(LogPuzzle, Error, TEXT("World is not Ready"));
		return false;
	}
	// InstigatorPawn의 Null 체크하고
	if (not InstigatorPawn)
	{
		return false;
	}
	return true;
}
