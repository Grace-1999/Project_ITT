// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Puzzle/Platform/BasePuzzle.h"
#include "RotatingPlatform.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogRotatingPlatform, Log, All)

class URotatingMovementComponent;
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API ARotatingPlatform : public ABasePuzzle
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
public:
	ARotatingPlatform();
protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	URotatingMovementComponent* RotatingMovementComponent;
#pragma endregion

#pragma region Replication
protected:
    UPROPERTY(Replicated)
    FRotator ReplicatedTargetRotation;
    
    UPROPERTY(Replicated)
    float ReplicatedCurrentSpeed;  // 현재 속도도 리플리케이트
    
    UPROPERTY(Replicated)
    float ReplicatedSpeed;
    
    void ServerRotate();
    void ClientRotate();
    
    virtual void OnRep_ChangeState() override;
    
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion

#pragma region RotatingAttributes
private:
	uint8 TriggerCount;
public:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float RotateSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float AccelerationDuration; // 가속 시간

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float DecelerationDuration; // 감속 시간
	
	float CurrentSpeed;		// 현재 속도
	float AcceleratingTime; // 활성 시간
	
	
#pragma endregion

#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
#pragma endregion
};