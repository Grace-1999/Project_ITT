// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "MarkerSystem.generated.h"

class AMarkingPin;

DECLARE_LOG_CATEGORY_EXTERN(LogMarkerSystem, Log, All)

UCLASS()
class PROJECT_ITT_API UMarkerSystem : public UWorldSubsystem
{
	GENERATED_BODY()

// This Class Only Working On Server
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
#pragma region inline
public:
	FORCEINLINE void IncreaseMarkerIndex() { MarkerIndex += 1; }
	FORCEINLINE void DecreaseMarkerIndex() { MarkerIndex -= 1; }
#pragma endregion
#pragma region Function
private:
	void FirstInitSpawnMarker();
	bool IsGameplayAndWorldExist() const;
public:
	void ProjectMarkerOnScreen(const FVector& Location);
	void ResetAllMarkers();
	void ResetMarkerIndex() { MarkerIndex = 0; }
	bool MarkerIndexIsFull() const { return MarkerIndex >= MAX_MARKER_COUNT; }

#pragma endregion
#pragma region Variables
private:
	UPROPERTY()
	TMap<uint8, TObjectPtr<AMarkingPin>> MarkingPinMap;

	UPROPERTY()
	uint8 MarkerIndex{0};
public:
	UPROPERTY(EditAnywhere, Category = "Marker")
	uint8 MAX_MARKER_COUNT{10};
#pragma endregion
};
