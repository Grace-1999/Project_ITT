#include "SystemActor/CheckPointData.h"

FCheckPointData::FCheckPointData(): CheckPointRef(nullptr), IsActivated(false), CheckPointID(0)
{
	
}

FCheckPointData::FCheckPointData(ACheckPoint* InCheckPointRef, uint8 InCheckPointID): CheckPointRef(InCheckPointRef), IsActivated(false), CheckPointID(InCheckPointID)
{
	CheckPointRef->SetCheckPointID(InCheckPointID);
	SpawnLocation = InCheckPointRef->GetActorLocation();
	SpawnRotation = InCheckPointRef->GetActorRotation();
}

FCheckPointData::~FCheckPointData()
{
	CheckPointRef = nullptr;
}

FVector FCheckPointData::GetCheckPointLocation() const
{
	return SpawnLocation;
}

FRotator FCheckPointData::GetCheckPointRotation() const
{
	return SpawnRotation;
}

ACheckPoint* FCheckPointData::GetCheckPointRef() const
{
	return CheckPointRef.Get();
}

void FCheckPointData::RespawnCheckPoint(UWorld* world)
{
	CheckPointRef = world->SpawnActor<ACheckPoint>();
	CheckPointRef->SetCheckPointID(CheckPointID);
	CheckPointRef->SetActorLocation(SpawnLocation);
	CheckPointRef->SetActorRotation(SpawnRotation);
}

void FCheckPointData::ActivateCheckPoint()
{
	if (IsActivatedCheckPoint())
	{
		UE_LOG(LogCheckPoint, Warning, TEXT("%s is Already Activated CheckPoint"), *CheckPointRef->GetName())
		return;
	}
	UE_LOG(LogCheckPoint, Log, TEXT("%s is Activated CheckPoint"), *CheckPointRef->GetName())
	SetActivatedCheckPoint(true);
}

void FCheckPointData::DeactivateCheckPoint()
{
	// IsValid()로 유효성 검사
	if (!IsValid(CheckPointRef.Get()))
	{
		UE_LOG(LogCheckPoint, Warning, TEXT("CheckPointRef is invalid in DeactivateCheckPoint. Maybe Far from Player."));
		return;
	}
    
	if (IsActivatedCheckPoint())
	{
		UE_LOG(LogCheckPoint, Log, TEXT("%s is Deactivated CheckPoint"), *CheckPointRef->GetName());
		SetActivatedCheckPoint(false);
		return;
	}
    
	UE_LOG(LogCheckPoint, Warning, TEXT("%s is Already Deactivated CheckPoint"), *CheckPointRef->GetName());
}

bool FCheckPointData::IsActivatedCheckPoint() const
{
	return IsActivated;
}

void FCheckPointData::SetActivatedCheckPoint(bool InIsActivated)
{
	IsActivated = InIsActivated;
}

ACheckPoint* FCheckPointData::TryAwakeCheckPoint(UWorld* World)
{
	if (not CheckPointRef.IsValid())
	{
		RespawnCheckPoint(World);
		UE_LOG(LogCheckPoint, Warning, TEXT("%s was Deleted by GC. now Respawned"), *CheckPointRef->GetName())
	}

	return CheckPointRef.Get();
}

