// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "May_Character.generated.h"

class APlayerWeapon_Hammer;

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API AMay_Character : public ABaseCharacter
{
	GENERATED_BODY()

#pragma region Unreal Default Methods	
	AMay_Character();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
#pragma endregion
	
#pragma region Components
private:
	UPROPERTY(EditAnywhere,Replicated, Category="Weapon")
	TSubclassOf<APlayerWeapon_Hammer> HammerWeaponClass;
#pragma endregion
	
#pragma region Functions
public:
	UFUNCTION()
	void CodyTargetSet();

#pragma endregion
	
};
