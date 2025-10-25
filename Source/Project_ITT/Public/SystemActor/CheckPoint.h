// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckPoint.generated.h"

class UNiagaraComponent;
DECLARE_LOG_CATEGORY_EXTERN(LogCheckPoint, Log, All)

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCheckPointActivated, uint8, CheckPointIndex);

class UBoxComponent;

UCLASS()
class PROJECT_ITT_API ACheckPoint : public AActor
{
	GENERATED_BODY()
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
protected:
	UFUNCTION()
	void ServerOnlyInitialization();
	
public:
	ACheckPoint();
#pragma region Variables
private:
	UPROPERTY(BlueprintReadOnly, meta=(allowprivateaccess = "true"))
	uint8 CheckPointID;
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CheckPoint")
	UBoxComponent* CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CheckPoint")
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CheckPoint")
	UNiagaraComponent* NiagaraComponent;
public:	
	UPROPERTY(BlueprintAssignable, Category = "CheckPoint")
	FOnCheckPointActivated OnCheckPointActivated;
	
#pragma endregion
#pragma region Inline
	UFUNCTION(BlueprintCallable, Category = "CheckPoint")
	FORCEINLINE uint8 GetCheckPointID() {return CheckPointID;}

	UFUNCTION(BlueprintCallable, Category = "CheckPoint")
	FORCEINLINE void SetCheckPointID(uint8 InCheckPointID) {CheckPointID = InCheckPointID;}
#pragma endregion
};
