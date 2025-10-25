// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Player/PlayerWeapon/PlayerWeaponBase.h"
#include "PlayerWeaponBase_Nail.generated.h"

class UDataAsset_WeaponAbility;
class UProjectileMovementComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogWeaponNail, Log, All)

UCLASS()
class PROJECT_ITT_API APlayerWeaponBase_Nail : public APlayerWeaponBase
{
	GENERATED_BODY()
	
	APlayerWeaponBase_Nail();

	virtual void BeginPlay() override;

#pragma region Function
public:
	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp,
						   bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse,
						   const FHitResult& Hit) override;

	FVector SetFinalSpawnLocation(AActor* Other, const FVector& LocalImpact, const FVector& ImpactPoint, bool& bIsX);
	FRotator SetFinalSpawnRotation(const FVector& HitNormal, const bool& bIsX);

	void StartCurvedFollowToCody(AActor* Target);
	void UpdateCurvedFollow();
#pragma endregion

#pragma region Variable
#pragma region Naill Situation
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon Movement")
	UProjectileMovementComponent* ProjectileMovement;
	AActor* TargetActor = nullptr; // 따라갈 목표 (코디 캐릭터)
	FVector StartLocation; // 시작 위치 (화살의 곡선 시작점)
	float FlyTime = 0.f; // 이동 경과 시간
	float FlyTotalTime = 1.f; // 전체 도달 시간 (거리/속도)
	float SideAmount = 300.f; // 좌우 곡선 세기
	float CurveRadius = 300.f; // 최대 원 반지름
	float CurveHeight = 150.f; // 타원 형태면 Y/Z축 비율 조절
	FTimerHandle FlyTimerHandle; // 타이머 핸들 (곡선 이동에 사용)
	

	FName TargetSocketName = "LeftHandCollectNailSocket";


	bool Flying = false;
#pragma endregion
#pragma endregion

#pragma region Replication
// Only Using Left Hand Nail Object
private:
	UFUNCTION()
	void OnRep_IsVisible();
protected:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
public:
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_IsVisible)
	bool IsNailVisible;

	UFUNCTION(BlueprintCallable)
	void RPC_Wrapper(bool CurrentVisible);
	
	UFUNCTION(NetMulticast, Reliable)
	void SetNailVisibility(bool CurrentVisible);
#pragma endregion
	
};
