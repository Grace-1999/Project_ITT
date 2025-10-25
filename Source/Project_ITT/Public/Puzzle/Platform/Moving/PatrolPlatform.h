// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Puzzle/Platform/MovingPlatform.h"
#include "PatrolPlatform.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogPatrolPlatform, Log, All)

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API APatrolPlatform : public AMovingPlatform
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
private:
	APatrolPlatform();

protected:
	virtual void BeginPlay() override;
#pragma endregion

#pragma region MovingAttributes
private:
	void DoPatrol();
public:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float PatrolSpeed{100};
#pragma endregion

#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
#pragma endregion 
};

