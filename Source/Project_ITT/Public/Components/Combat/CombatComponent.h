// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"


class APlayerWeaponBase_Nail;
class APlayerWeaponBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_ITT_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCombatComponent();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

#pragma region Inline
	UFUNCTION(BlueprintCallable, Category="Combat")
	APlayerWeaponBase* GetEquippedWeapon() const { return CurrentEquippedWeapon; }
#pragma endregion

#pragma region Components
public:
	UPROPERTY(EditAnywhere,Replicated, Category="Weapon")
	TSubclassOf<APlayerWeaponBase> WeaponClass;
#pragma endregion

#pragma region Functions
public:
	// 무기 등록 함수: GA_Shared_SpawnWeapon에서 생성된 무기 등록
	UFUNCTION(BlueprintCallable, Category="Combat")
	void RegisterSpawnedWeapon(FGameplayTag WeaponTag, APlayerWeaponBase* Weapon, bool bRegisterAsEquipped = false);
	
	UFUNCTION(BlueprintCallable)
	APlayerWeaponBase_Nail* NailHolsterSpawnNail();

	UFUNCTION(BlueprintCallable)
	bool NailHolsterRemoveLastNail();
#pragma endregion

#pragma region Variables	
public:
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 MaxAmmoCount = 0;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 CurrentAmmoCount=0;
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Replicated)
	int32 ShootedAmmoCount=0;
protected:
	// [7.17기준 미사용] 사전등록된 무기 태그 배열모음
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TArray<FGameplayTag> WeaponTags;
	// 현재 장착중인 무기태그
	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayTag CurrentEquippedWeaponTag;
	UPROPERTY(BlueprintReadOnly, Category="Combat")
	APlayerWeaponBase* CurrentEquippedWeapon;
#pragma endregion

// 헤더 파일에 추가할 멤버 변수들
public:
	UPROPERTY()
	TArray<APlayerWeaponBase_Nail*> PreSpawnedNails; // 미리 스폰된 못들을 저장

	// 새로운 함수 선언
	UFUNCTION(BlueprintCallable)
	void InitializeNailPool(); // 못 풀 초기화
	// UFUNCTION(BlueprintCallable)
	// void ShowNextNail(); // 다음 못 보이기
	// UFUNCTION(BlueprintCallable)
	// bool HideLastNail(); // 마지막 못 숨기기
};