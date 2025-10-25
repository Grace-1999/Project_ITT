// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "TriggerPlatform.generated.h"
DECLARE_LOG_CATEGORY_EXTERN(LogTrigger, Log, All)

class ABasePuzzle;
class UBoxComponent;

UCLASS()
class PROJECT_ITT_API ATriggerPlatform : public AActor, public IInteractable
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
public:	
	// Sets default values for this actor's properties
	ATriggerPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
#pragma endregion
	
#pragma region Variables
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category="Trigger", meta=(AllowPrivateAccess = "true"))
	UBoxComponent* TriggerBox;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category="Trigger")
	UStaticMeshComponent* TriggerMesh;

	UPROPERTY(EditAnywhere, Category="Trigger")
	TArray<ABasePuzzle*> ControlledPuzzles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Trigger", meta=(Categories="Trigger.Type"))
	FGameplayTag TriggerType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Trigger")
	bool IsAutoActiveTrigger{false};
	
#pragma endregion

#pragma region Trigger Methods
protected:
	UFUNCTION()
	virtual void OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	virtual void OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
#pragma endregion

#pragma region Replication
protected:
	// Replication Variables
	UPROPERTY(EditAnywhere, ReplicatedUsing=OnRep_StateChange  , BlueprintReadOnly, Category="Trigger", meta=(Categories="Trigger.State"))
	FGameplayTag TriggerState;

	// Replication Methods
	UFUNCTION()
	virtual void OnRep_StateChange();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

#pragma endregion 
	
#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
	virtual bool IsActivate() override;
	virtual FGameplayTag GetActorTypeTag() const override;
	virtual FGameplayTag GetInteractStateTag() const override {return TriggerState;}
#pragma endregion

#pragma region Tag Methods
public:
	FORCEINLINE FGameplayTag GetTriggeredType() const {return TriggerType;}
	void SetTriggeredType(const FGameplayTag& NewTag);
	void SetTriggerState(const FGameplayTag& NewTag);

	bool IsValidTriggeredType(const FGameplayTag& NewTag) const;
#pragma endregion
};
