// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "BasePuzzle.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogPuzzle, Log, All)

class UBoxComponent;
UCLASS()
class PROJECT_ITT_API ABasePuzzle : public AActor, public IInteractable
{
	GENERATED_BODY()
#pragma region Unreal Default Methods	
public:	
	// Sets default values for this actor's properties
	ABasePuzzle();

protected:
	virtual void BeginPlay() override;
#pragma endregion

#pragma region Variables
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UBoxComponent* Box;
	
	// Event가 발생할 때 동작시키기 위한 FTimer 객체들
	FTimerHandle TimerHandle;
	FTimerDelegate TimerDelegate;
#pragma endregion

#pragma region Interact Interface
protected:
	virtual void Interact(AActor* InstigatorPawn) override {};
	virtual void EndInteract() override {}
	virtual bool IsActivate() override;
	virtual FGameplayTag GetActorTypeTag() const override;
	virtual FGameplayTag GetInteractStateTag() const override {return CurrentState;}
#pragma endregion

#pragma region Puzzle Type
protected:
	FGameplayTag PuzzleType;
	bool IsValidPuzzleType(const FGameplayTag& NewTag) const;

public:
	void SetPuzzleType(const FGameplayTag& NewTag);
	FORCEINLINE FGameplayTag GetPuzzleType() const {return PuzzleType;}
#pragma endregion

#pragma region Puzzle State
protected:
	// Replication
	UPROPERTY(ReplicatedUsing=OnRep_ChangeState)
	FGameplayTag CurrentState;
	
	UFUNCTION()
	virtual void OnRep_ChangeState();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	bool IsValidStateType(const FGameplayTag& NewState) const;

	bool IsWorldAndInstigatorValid(const AActor* InstigatorPawn) const;

public:
	FORCEINLINE FGameplayTag GetCurrentState() const {return CurrentState;}
	FORCEINLINE void SetCurrentState(const FGameplayTag& NewState);
	
#pragma endregion
};
