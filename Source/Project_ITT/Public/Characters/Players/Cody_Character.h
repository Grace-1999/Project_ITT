// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "Components/Combat/CombatComponent.h"
#include "Cody_Character.generated.h"

class APlayerWeaponBase_Nail;
class UTimelineComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogCody, Log, All)
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API ACody_Character : public ABaseCharacter
{
	GENERATED_BODY()
#pragma region Unreal Default Methods
protected:
	ACody_Character();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UWidgetComponent* CrossHair;
	
#pragma endregion

#pragma region Functions
protected:
	APlayerController* GetPlayerController();

#pragma region Naill
	// Nail 관련 함수
	UFUNCTION(BlueprintCallable, Category = "Shoot")
	void ShootArrow();
	UFUNCTION(BlueprintCallable, Category = "Shoot")
	void CollectArrow();
	UFUNCTION(BlueprintCallable, Server, Reliable)
	void Server_SpawnArrow(FVector_NetQuantize ImpactPoint);
	UFUNCTION(Server, Reliable)
	void Server_CollectArrowAtLocation(const FVector& HitLocation);
	FHitResult ViewportLineTrace();
	void SpawnArrowFromPlayerSocket(const FVector& ImpactPoint);
#pragma endregion
	
#pragma region Zoom
	// Zoom 관련 함수
	UFUNCTION(BlueprintCallable, Category = "Zoom")
	void StartZoom();
	UFUNCTION(BlueprintCallable, Category = "Zoom")
	void StopZoom();
	UFUNCTION()
	void UpdateZoom(float Value);
	UFUNCTION(Server, Reliable)
	void Server_SetIsZooming(bool bNewZooming);
	UFUNCTION()
	void OnRep_IsZooming();
#pragma endregion

public:
	// Nail Target 위젯 
	UFUNCTION()
	void MayTargetSet();
#pragma endregion

#pragma region Variables
#pragma region Zoom
	// Zoom 관련 변수
	UPROPERTY()
	UTimelineComponent* ZoomTimeline;
	UPROPERTY(EditAnywhere, Category="Zoom")
	UCurveFloat* ZoomCurve;
	UPROPERTY(EditAnywhere, Category="Zoom")
	float ZoomedArmLength = 400.f;
	UPROPERTY(EditAnywhere, Category="Zoom")
	float DefaultArmLength = 700.f;
	UPROPERTY(ReplicatedUsing = OnRep_IsZooming)
	bool bIsZooming = false;
	UPROPERTY(EditAnywhere ,BlueprintReadWrite, Replicated)
	bool bCollectArrowComplete=false;
	
	FVector DefaultSocketOffset = FVector(0.f, 0.f, 65.f);
	FVector ZoomedSocketOffset = FVector(0.f, 60.f, 65.f);
#pragma endregion

#pragma region Naill
	// Nail 관련 변수
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 MaxAmmoCount;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 CurrentAmmoCount;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 ShootedAmmoCount;
	
	UPROPERTY()
	TArray<APlayerWeaponBase_Nail*> SpawnedNails;
	UPROPERTY(EditAnywhere,BlueprintReadWrite , Replicated)
	APlayerWeaponBase_Nail* ZoomingNail;
	UPROPERTY(Replicated)
	bool bCollectArrowSuccess = false;
	
	FTimerDelegate TimerDelegate;
	FTimerHandle TimerHandle;
#pragma endregion
#pragma region Server_Naill
public:
	UFUNCTION(Server, Reliable)
	void Server_NailAdd();
	UFUNCTION(Server, Reliable)
	void Server_NailMinus();
protected:
	uint8 NailNum = 0;
#pragma endregion
#pragma endregion
};
