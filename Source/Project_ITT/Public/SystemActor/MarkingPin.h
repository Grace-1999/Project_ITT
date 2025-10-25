// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MarkingPin.generated.h"

class UWidgetComponent;
DECLARE_LOG_CATEGORY_EXTERN(LogMarkingPin, Log, All)

UCLASS()
class PROJECT_ITT_API AMarkingPin : public AActor
{
	GENERATED_BODY()
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
public:	
	// Sets default values for this actor's properties
	AMarkingPin();
#pragma region Inline
public:
	FORCEINLINE void SetMarkerHiddenState(const bool NewHidden) {IsHidden = NewHidden;}
	FORCEINLINE bool GetMarkerHiddenState() const {return IsHidden;}
#pragma endregion
#pragma region Functions
protected:
	void OnPingSignalReceived();
	
	UFUNCTION()
	void OnRep_IsHidden();
public:
	void ProjectOnScreenMarker(const FVector& Location);
#pragma endregion
#pragma region Variables
private:
	FTimerDelegate TimerDelegate;
	FTimerHandle TimerHandle;

	UPROPERTY()
	TObjectPtr<USoundWave> CachedPingSound;
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MarkingPin")
	UWidgetComponent* UserWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MarkingPin")
	TSubclassOf<UUserWidget> WidgetClass;

	UPROPERTY(ReplicatedUsing = OnRep_IsHidden)
	bool IsHidden;
#pragma endregion
};
