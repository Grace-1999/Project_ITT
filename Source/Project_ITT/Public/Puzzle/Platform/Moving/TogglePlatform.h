// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Puzzle/Platform/MovingPlatform.h"
#include "TogglePlatform.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogTogglePlatform, Log, All)

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API ATogglePlatform : public AMovingPlatform
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
private:
	ATogglePlatform();
protected:
	virtual void BeginPlay() override;
#pragma endregion

#pragma region MovingAttributes
public:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveSpeed{100};
private:
	void MoveToTarget();
	bool IsHoldState() const;
#pragma endregion

#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
#pragma endregion

// Replication
protected:
	virtual void OnRep_ChangeState() override;
};
