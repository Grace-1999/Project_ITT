#pragma once

#include "CoreMinimal.h"
#include "CheckPoint.h"
#include "CheckPointData.generated.h"

USTRUCT(BlueprintType)
struct PROJECT_ITT_API FCheckPointData
{
	GENERATED_BODY()
#pragma region Variables
	UPROPERTY(BlueprintReadOnly, Category="CheckPoint")
	TWeakObjectPtr<ACheckPoint> CheckPointRef;
	
	UPROPERTY(BlueprintReadOnly, Category="CheckPoint")
	bool IsActivated;

	UPROPERTY(BlueprintReadOnly, Category="CheckPoint")
	uint8 CheckPointID;

	// Cached Location
	UPROPERTY(BlueprintReadOnly, Category="CheckPoint")
	FVector SpawnLocation{FVector::ZeroVector};

	// Cached Rotator-
	UPROPERTY(BlueprintReadOnly, Category="CheckPoint")
	FRotator SpawnRotation{FRotator::ZeroRotator};
#pragma endregion
#pragma region Constructor and Destructor
	FCheckPointData();
	FCheckPointData(ACheckPoint* InCheckPointRef, uint8 InCheckPointID);
	~FCheckPointData();
#pragma endregion

#pragma region Getter and Setter
	FORCEINLINE FVector GetCheckPointLocation() const;
	FORCEINLINE FRotator GetCheckPointRotation() const;
	FORCEINLINE ACheckPoint* GetCheckPointRef() const;
	
	void RespawnCheckPoint(UWorld* world);
	
	void ActivateCheckPoint();
	void DeactivateCheckPoint();
	
	FORCEINLINE bool IsActivatedCheckPoint() const;
	FORCEINLINE void SetActivatedCheckPoint(bool InIsActivated);
#pragma endregion

#pragma region CheckPoint Utility
public:
	ACheckPoint* TryAwakeCheckPoint(UWorld* World);
#pragma endregion
};
