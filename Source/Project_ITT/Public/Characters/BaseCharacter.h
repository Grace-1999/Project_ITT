// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "Components/BoxComponent.h"
#include "DataAssets/StartupData/DataAsset_StartupBase.h"
#include "Frameworks/PlayerStates/BasePlayerState.h"
#include "Interfaces/Interactable.h"
#include "WorldPartition/ContentBundle/ContentBundleLog.h"
#include "Puzzle/Platform/SplineActor.h"
#include "BaseCharacter.generated.h"

#pragma region Forward Declarations
class UNiagaraComponent;
class UGameplayEffect;
class USphereComponent;
class ABasePlayerState;
class UCombatComponent;
class UPlayerCombatComponent;
struct FGameplayTag;
class UDataAsset_StartupBase;
class UBaseAttributeSet;
class UBaseAbilitySystemComponent;
class UDataAsset_InputConfig;
class UCameraComponent;
class USpringArmComponent;
struct FInputActionValue;
class ABasePuzzle;
class UWidgetComponent;
class UDamageType;
#pragma endregion

DECLARE_LOG_CATEGORY_EXTERN(LogCharacter, Log, All)

UCLASS()
class PROJECT_ITT_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()



#pragma region Unreal Default Methods	
protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual bool CanJumpInternal_Implementation() const override;
public:
	virtual void OnRep_PlayerState() override;
	ABaseCharacter();
#pragma endregion
#pragma region Montage
protected:
	UPROPERTY()
	TMap<FGameplayTag, TObjectPtr<UAnimMontage>> MontageMap;

public:
	void SetMontageInfos(TArray<FMontageInfo>& InMontageInfos);
	
	UFUNCTION()
	UAnimMontage* GetMontageByTag(FGameplayTag& MontageTag);

	UFUNCTION()
	void PlayMontageByTag(FGameplayTag& MontageTag);
	
#pragma endregion
#pragma region Components
#pragma region Camera
protected:
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UCombatComponent* PlayerCombatComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetWidget")
	UWidgetComponent* PlayerPointWidget;
#pragma endregion
#pragma region Spline
	UPROPERTY(EditAnywhere)
	UBoxComponent* BoxCollision;
	
	UPROPERTY()
	ASplineActor* OverlappedSplineActor;
#pragma endregion
#pragma region DeadEffect
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeadEffect")
	UNiagaraComponent* DeadEffect;
	UPROPERTY()
	USplineComponent* OverlappedSplineComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DeadEffect")
	UNiagaraComponent* DeadEffect2;
#pragma endregion
#pragma region AnimNotify
public: //애님 노티파이 사용
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LeftFootEffect")
	UNiagaraComponent* LeftFoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RightFootEffect")
	UNiagaraComponent* RightFoot;
#pragma endregion
#pragma endregion
#pragma region Inputs
private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UDataAsset_InputConfig* InputConfigDataAsset;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = "StartupData")
	TSoftObjectPtr<UDataAsset_StartupBase> StartupData;


#pragma region Input_Ability
protected:
	void Input_AbilityInputPressed(FGameplayTag InputTag);
	void Input_AbilityInputReleased(FGameplayTag InputTag);
	UFUNCTION(Server, Reliable)
	void Server_AbilityInputPressed(FGameplayTag InputTag);
	UFUNCTION(Server, Reliable)
	void Server_AbilityInputReleased(FGameplayTag InputTag);
#pragma endregion
#pragma region Input_Event
protected:
	virtual void Jump() override;
	virtual void StopJumping() override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode) override;
	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_Ping();
	void Input_Jump(const FInputActionValue& InputActionValue);
	void Input_Sprint();
	void Input_Dash(const FInputActionValue& InputActionValue);
	void Input_GroundPound(const FInputActionValue& InputActionValue);
	void Input_Interact();
#pragma endregion
#pragma region Server_RPC
protected:
	UFUNCTION(Server, Reliable)
	void Server_Ping();
	UFUNCTION(Server, Reliable)
	void Server_Sprint(bool bNewSprint);
	UFUNCTION(Server, Reliable)
	void Server_Dash();
	UFUNCTION(Server, Reliable)
	void Server_GroundPound();
	UFUNCTION(Server, Reliable)
	void Server_Jump();
	UFUNCTION(Server, Reliable)
	void Server_StopJumping();
#pragma endregion
#pragma endregion

#pragma region Functions
	void LoadMontageData();
#pragma region Ability
public:
	UBaseAbilitySystemComponent* GetBaseAbilitySystemComponent() const;
	UBaseAttributeSet* GetBaseAttributeSet() const;
	UCombatComponent* GetBaseCombatComponent() const;
	void UpdateTagCache();
	void OnAnyTagChanged();
	const FGameplayTagContainer& GetCachedOwnedTags() const { return CachedOwnedTags; }
	void InitAbilityActorInfo();
#pragma endregion
#pragma region Server_RPC
public:
	UFUNCTION(Server, Reliable)
	void Server_EquipWeaponNailFunc(FGameplayTag EquipTag);
#pragma endregion
#pragma region Puzzle
public:
	// 퍼즐 트리거에서 해당함수 호출해서 무기장착 해야함
	void Press1Key();
	void Press2Key();
	void EquipWeaponNailFunc(FGameplayTag EquipTag);
	
	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION(NetMulticast, Reliable)
	void ClearSplineRef();

	UFUNCTION(BlueprintCallable)
	bool IsOverlappedSplineActor() const;

	UFUNCTION(BlueprintCallable)
	void SetupDynamicMaterial();
	
	UFUNCTION(BlueprintCallable)
	void SetMaterialEffect(float ParamValue);
#pragma endregion
#pragma  endregion

#pragma region Variables
#pragma region Ability
public:
	UPROPERTY(Replicated, BlueprintReadOnly, Category="GAS")
	FGameplayTagContainer CachedOwnedTags;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GAS")
	TSubclassOf<UGameplayEffect> EquipWeaponGameplayEffectClass;
	
	bool bIsAbilityActorInfoInitialized;
#pragma endregion
#pragma region Charater Situation
public:
	UPROPERTY(Replicated)
	bool bSprint = false;
	UPROPERTY(Replicated)
	bool bDash=false;
	UPROPERTY(Replicated)
	bool bGroundPound=false;
	UPROPERTY(Replicated)
	bool bIsFalling=false;
	UPROPERTY(Replicated)
	int32 DashCurrentCount;
	UPROPERTY(Replicated)
	bool bJump = false;
	UPROPERTY(Replicated)
	bool bSlide = false;
	UPROPERTY(Replicated)
	int32 ReplicatedJumpCurrentCount = 0;
	UPROPERTY(Replicated)
	bool bIsJumpPressed;
	bool bJumpStopCalled = false;
	FTimerHandle TimerHandle_JumpHold;
	float StartDistance = 0.f;

	int32 ForwardCheck = 1;
	double LastLookInputTime = 0.0;
#pragma endregion
#pragma endregion

#pragma region Interaction
#pragma region Variables
protected:
	UPROPERTY()
	AActor* InteractObject;
	
	UPROPERTY()
	FGameplayTag InteractTypeTag;

	UPROPERTY()
	FGameplayTag InteractStateTag;
	
	UPROPERTY(ReplicatedUsing = OnRep_ElectricalEffect)
	bool bIsElectricalEffect = false;
	
	UPROPERTY(BlueprintReadOnly)
	TMap<uint8, UMaterialInstanceDynamic*> DMatMap;
	
	FTimerHandle EffectTimerHandle;
	FTimerDelegate EffectTimerDelegate;
	
	UPROPERTY()
	FGameplayTag CachedInteractTypeTag;
#pragma endregion
#pragma region Functions
protected:
	UFUNCTION()
	void OnRep_ElectricalEffect();

	bool IsInteractObjectValid() const;

	void RunEffectTimer();
public:
	virtual void PlayInteractAnim(FGameplayTag InType, FGameplayTag InState);
	void SetInteractPuzzle(AActor* InObject);

	// Only For Spline Trigger Activation Change
	UFUNCTION(Server, Reliable)
	void ForceSetInteractStateDeactivate();
#pragma endregion
#pragma region RPC
	UFUNCTION(Server, Reliable)
	void ServerRequestInteract();

	UFUNCTION(NetMulticast, Reliable)
	void SetClientTriggerState(const FGameplayTag& InType, const FGameplayTag& InState);
#pragma endregion
#pragma region Inline
	FORCEINLINE void SetElectricalEffect(const bool bNewEffect) {bIsElectricalEffect = bNewEffect; }
#pragma endregion
#pragma endregion

#pragma region Player Death
private:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterStateChange)
	bool bCharacterIsAlive=false;

	FTimerHandle DeathTimerHandle;
	FTimerDelegate DeathTimerDelegate;
#pragma region Functions
private:
	void RunDeathTimer();

protected:
	virtual void FellOutOfWorld(const UDamageType& dmgType) override;

	UFUNCTION(BlueprintCallable)
	void CharacterDead();

	
	bool GetCharacterIsAlive();
	void SetCharacterIsAlive(bool bAlive);
	
	UFUNCTION()
	void OnRep_CharacterStateChange();
#pragma endregion
#pragma endregion
	
#pragma region Debug
protected:
	UFUNCTION(Server, Reliable)
	void Server_PrintServerGameplayAbilities();
	void PrintServerGameplayAbilities();
	void RequestPrintAbilities();
	void PrintClientOwnedTags();
	void CallServerToPrintTags();
	void Server_RequestPrintServerTags_Implementation();
	void RequestPrintServerTags();
	void Client_PrintServerOwnedTags_Implementation(const FGameplayTagContainer& ServerTags);
	void PrintOwnedGameplayTags();
	void Debug_CheckClientAbilities();
	UFUNCTION(Client, Reliable)
	void Client_ReceiveServerTags(const FGameplayTagContainer& ServerOwnedTags);
	UFUNCTION(Client, Reliable)
	void Client_PrintServerOwnedTags(const FGameplayTagContainer& ServerTags);
	UFUNCTION(Server, Reliable)
	void Server_RequestPrintServerTags(); 
	UFUNCTION(BlueprintCallable)
	void PrintCachedTags();
#pragma endregion

#pragma region WallJump
#pragma region Variables
public:
	UPROPERTY(Replicated)
	int32 WallJumpStage = 0;
	UPROPERTY(Replicated)
	bool bWallAttached = false;
	UPROPERTY(Replicated)
	FVector WallJumpNormal;
	UPROPERTY(Replicated)
	FRotator WallRotation;
#pragma endregion
#pragma region Functions
protected:
	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
	UFUNCTION(Server,Reliable)
	void Server_CustomJump();
#pragma endregion
#pragma endregion

#pragma region Sound Asset
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Category="Sound"))
	TObjectPtr<USoundCue> DeathSound;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Category="Sound"))
	TObjectPtr<USoundCue> RespawnSound;
	
#pragma endregion
};

