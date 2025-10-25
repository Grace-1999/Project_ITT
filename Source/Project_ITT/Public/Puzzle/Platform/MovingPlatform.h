// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Puzzle/Platform/BasePuzzle.h"
#include "Interfaces/Interactable.h"
#include "MovingPlatform.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogMovingPlatform, Log, All)
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API AMovingPlatform : public ABasePuzzle
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
public:
	AMovingPlatform();
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
#pragma endregion
	
#pragma region Replication
protected:
	// Sync in Server
	UPROPERTY(Replicated)
	FVector ReplicatedTargetLocation;

	FGameplayTag PuzzleType;
	
	virtual void OnRep_ChangeState() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion

#pragma region MovingAttributes
protected:
	FVector StartLocation;
	FVector FinalTargetLocation;
	uint8 TriggerCount;

public:
	UPROPERTY(EditAnywhere, Category = "Movement", meta=(MakeEditWidget = true))
	FVector TargetLocation;
#pragma endregion
	
// Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
};
