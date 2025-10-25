// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Puzzle/Trigger/TriggerPlatform.h"
#include "NailTrigger.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogNailTrigger, Log, All);

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API ANailTrigger : public ATriggerPlatform
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
public:
	ANailTrigger();
protected:
	//virtual void BeginPlay() override;
	
	virtual void OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	virtual void OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;
#pragma endregion

#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
#pragma endregion
	
#pragma region Replicattion
private:
	UPROPERTY(Replicated)
	FGameplayTag NailAttachedTag;

public:
	void SetNailAttachedTag(const FGameplayTag Tag);
protected:
	virtual void OnRep_StateChange() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion

#pragma region NailAttached
private:
	bool IsNailAttached() const;
#pragma endregion
	
};



