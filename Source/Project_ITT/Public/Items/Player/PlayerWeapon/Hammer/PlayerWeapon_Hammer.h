// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Player/PlayerWeapon/PlayerWeaponBase.h"
#include "PlayerWeapon_Hammer.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API APlayerWeapon_Hammer : public APlayerWeaponBase
{
	GENERATED_BODY()

	virtual void BeginPlay() override;

public:
	UFUNCTION()
	void OnBoxOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
	
};
