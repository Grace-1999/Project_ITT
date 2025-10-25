// Fill out your copyright notice in the Description page of Project Settings.


#include "Frameworks/WorldSystem/MarkerSystem.h"
#include "SystemActor/MarkingPin.h"

DEFINE_LOG_CATEGORY(LogMarkerSystem)

void UMarkerSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	if (GetWorld()->GetNetMode() == NM_Client)
	{
		return;
	}
	UE_LOG(LogMarkerSystem, Log, TEXT("Server Initialize MarkerSystem"));
	Super::Initialize(Collection);
	if (IsGameplayAndWorldExist())
	{
		FirstInitSpawnMarker();
	}
}

void UMarkerSystem::FirstInitSpawnMarker()
{
	ResetAllMarkers();
	MarkingPinMap.Empty();
	UE_LOG(LogMarkerSystem, Log, TEXT("MAX_MARKER_COUNT : %d"), MAX_MARKER_COUNT);
	for (uint8 i = 0; i < MAX_MARKER_COUNT; i++)
	{
		AMarkingPin* Pin = GetWorld()->SpawnActor<AMarkingPin>();
		MarkingPinMap.Add(i, Pin);
	}
}

bool UMarkerSystem::IsGameplayAndWorldExist() const
{
	UWorld* World = GetWorld();
	if (not World)
	{
		return false;
	}

#if WITH_EDITOR
	if (not World->IsPlayInEditor())
	{
		return false;
	}
#endif

	return true;
}

void UMarkerSystem::Deinitialize()
{
	for (TPair<uint8, TObjectPtr<AMarkingPin>>& Pair : MarkingPinMap)
	{
		if (AMarkingPin* Pin = Pair.Value.Get())
		{
			if (IsValid(Pin))
			{
				GetWorld()->GetTimerManager().ClearAllTimersForObject(Pin);
				Pin->Destroy();
			}
		}
	}
	MarkingPinMap.Empty();
	MarkerIndex = 0;
	Super::Deinitialize();
}

void UMarkerSystem::ProjectMarkerOnScreen(const FVector& Location)
{
	UE_LOG(LogMarkerSystem, Log, TEXT("3. ProjectMarkerOnScreen Enter"));
	UE_LOG(LogMarkerSystem, Log, TEXT("4. Hit Location : %s"), *Location.ToString());
	if (AMarkingPin* Pin = MarkingPinMap.FindRef(MarkerIndex))
	{
		UE_LOG(LogMarkerSystem, Log, TEXT("5. Enter Find Pin if-state"));
		if (IsValid(Pin))
		{
			UE_LOG(LogMarkerSystem, Log, TEXT("6. Pin is valid!"));
			Pin->ProjectOnScreenMarker(Location);
			MarkerIndex = (MarkerIndex + 1) % MAX_MARKER_COUNT;
		}
	}
	else
	{
		UE_LOG(LogMarkerSystem, Error, TEXT("Cannot find Pin! Try to Regenerate Pins"));
		ResetAllMarkers();
		FirstInitSpawnMarker();
	}
}


void UMarkerSystem::ResetAllMarkers()
{
	for (TPair<uint8, TObjectPtr<AMarkingPin>>& Pair : MarkingPinMap)
	{
		if (AMarkingPin* Pin = Pair.Value.Get())
		{
			if (IsValid(Pin))
			{
				Pin->SetMarkerHiddenState(true);
				Pin->Destroy();
				Pin = nullptr;
			}
		}
	}
	MarkingPinMap.Empty();
	ResetMarkerIndex();
}
