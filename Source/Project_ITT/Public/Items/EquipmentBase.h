// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EquipmentBase.generated.h"

UCLASS()
class PROJECT_ITT_API AEquipmentBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AEquipmentBase();
	
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, Category="Weapon")
	UStaticMeshComponent* WeaponMesh;

};
