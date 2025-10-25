// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/CombatComponent.h"

#include "AbilitySystemComponent.h"
#include "BaseDebugHelper.h"
#include "EngineUtils.h"
#include "AbilitySystem/BaseAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/GE/Cody/CodyBaseGameplayEffect.h"
#include "Characters/BaseCharacter.h"
#include "Frameworks/PlayerStates/BasePlayerState.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Items/Player/PlayerWeapon/PlayerWeaponBase.h"
#include "Items/Player/PlayerWeapon/Nail/PlayerWeaponBase_Nail.h"
#include "Net/UnrealNetwork.h"

class ABasePlayerState;

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCombatComponent::InitializeNailPool()
{
    if (!CurrentEquippedWeapon || !WeaponClass) return;
    
    USkeletalMeshComponent* MeshComp = CurrentEquippedWeapon->WeaponMesh;
    if (!MeshComp) return;
    
    // 기존 못들 정리
    for (APlayerWeaponBase_Nail* Nail : PreSpawnedNails)
    {
        if (IsValid(Nail))
        {
            Nail->Destroy();
        }
    }
    PreSpawnedNails.Empty();
    
    // 3개의 못을 미리 스폰하고 숨김
    TArray<FName> SocketNames = {
        FName("FirstNailSocket"),
        FName("SecondNailSocket"), 
        FName("ThirdNailSocket")
    };
    
    UWorld* World = GetWorld();
    if (!World) return;
    
    for (int32 i = 0; i < 3; i++)
    {
        const FTransform SocketTransform = MeshComp->GetSocketTransform(SocketNames[i], RTS_World);
        
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        SpawnParams.Owner = GetOwner();
        
        APlayerWeaponBase_Nail* SpawnedNail = World->SpawnActor<APlayerWeaponBase_Nail>(
            WeaponClass,
            SocketTransform.GetLocation(),
            SocketTransform.GetRotation().Rotator(),
            SpawnParams
        );
        
        if (SpawnedNail)
        {
            // 충돌과 물리 끄기
            SpawnedNail->SetActorEnableCollision(false);
            SpawnedNail->WeaponMesh->SetAllBodiesSimulatePhysics(false);
            SpawnedNail->WeaponMesh->SetSimulatePhysics(false);
            
            // 소켓에 붙이기
            SpawnedNail->WeaponMesh->AttachToComponent(
                MeshComp,
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                SocketNames[i]
            );
            
            // 처음에는 모두 숨김
            SpawnedNail->SetActorHiddenInGame(true);
            
            PreSpawnedNails.Add(SpawnedNail);
        }
    }
}

void UCombatComponent::RegisterSpawnedWeapon(FGameplayTag WeaponTag, APlayerWeaponBase* Weapon, bool bRegisterAsEquipped)
{
	// --- 유효성 및 권한 검사 ---
	if (!Weapon || !WeaponTag.IsValid())
	{
		return;
	}
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	// --- 무기 장착 로직 ---
	if (bRegisterAsEquipped)
	{
		CurrentEquippedWeaponTag = WeaponTag;
		CurrentEquippedWeapon = Weapon;

		// Nail일 경우에만 못3개스폰하고 시작
		if (APlayerWeaponBase_Nail* NailWeapon = Cast<APlayerWeaponBase_Nail>(Weapon))
		{
			InitializeNailPool();
		}

		UBaseAbilitySystemComponent* BaseASC = nullptr;
		if (const APawn* OwnerPawn = Cast<APawn>(GetOwner()))
		{
			if (ABasePlayerState* PS = OwnerPawn->GetPlayerState<ABasePlayerState>())
			{
				BaseASC = PS->GetBaseAbilitySystemComponent();
			}
		}

		// --- ASC를 찾았을 경우 어빌리티 및 GE 적용 ---
		if (BaseASC)
		{
			CurrentEquippedWeapon->GiveAbilitiesToAsc(BaseASC, 1);

			// ? 무기에서 GE 클래스 가져오기
			TSubclassOf<UGameplayEffect> EquipEffectClass = CurrentEquippedWeapon->EquipGameplayEffectClass;

			if (EquipEffectClass)
			{
				FGameplayEffectContextHandle Context = BaseASC->MakeEffectContext();
				FGameplayEffectSpecHandle SpecHandle = BaseASC->MakeOutgoingSpec(EquipEffectClass, 1.0f, Context);
				if (SpecHandle.IsValid())
				{
					BaseASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("무기에서 EquipGameplayEffectClass가 설정되지 않음"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("ASC를 찾을 수 없음"));
		}

		UE_LOG(LogTemp, Log, TEXT("무기 등록 및 장착: %s"), *WeaponTag.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("무기 등록 (장착은 아님): %s"), *WeaponTag.ToString());
	}
}

void UCombatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCombatComponent, MaxAmmoCount);
	DOREPLIFETIME(UCombatComponent, CurrentAmmoCount);
	DOREPLIFETIME(UCombatComponent, ShootedAmmoCount);
}

APlayerWeaponBase_Nail* UCombatComponent::NailHolsterSpawnNail()
{
    if (!CurrentEquippedWeapon) return nullptr;
    
    if (CurrentAmmoCount >= 3)
    {
        // 최대 개수 초과 시 nullptr 반환
        return nullptr;
    }
    
    // 미리 스폰된 못 풀이 비어있으면 초기화
    if (PreSpawnedNails.Num() == 0)
    {
        InitializeNailPool();
    }
    
    // 현재 카운트에 해당하는 못 보이기
    if (PreSpawnedNails.IsValidIndex(CurrentAmmoCount))
    {
        APlayerWeaponBase_Nail* NailToShow = PreSpawnedNails[CurrentAmmoCount];
        if (IsValid(NailToShow))
        {
            NailToShow->SetActorHiddenInGame(false);
            CurrentAmmoCount++;
            return NailToShow;
        }
    }
    
    return nullptr;
}

bool UCombatComponent::NailHolsterRemoveLastNail()
{
    if (CurrentAmmoCount <= 0)
    {
        return false;
    }
    
    // 마지막 못 숨기기 (카운트는 1~3이므로 -1 해서 인덱스 맞춤)
    int32 LastNailIndex = CurrentAmmoCount - 1;
    
    if (PreSpawnedNails.IsValidIndex(LastNailIndex))
    {
        APlayerWeaponBase_Nail* NailToHide = PreSpawnedNails[LastNailIndex];
        if (IsValid(NailToHide))
        {
            NailToHide->SetActorHiddenInGame(true);
            CurrentAmmoCount--;
            return true;
        }
    }
    
    return false;
}