// Fill out your copyright notice in the Description page of Project Settings.


#include "Puzzle/Trigger/TriggerPlatform.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/DirectXShaderCompiler/include/dxc/DXIL/DxilConstants.h>

#include "Characters/BaseCharacter.h"
#include "Interfaces/Interactable.h"
#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"
#include "Puzzle/Platform/BasePuzzle.h"
#include "Puzzle/PuzzleTags.h"

DEFINE_LOG_CATEGORY(LogTrigger)

#pragma region Unreal Default Methods
// Sets default values
ATriggerPlatform::ATriggerPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	bReplicates = true;
	bAlwaysRelevant = true;
	bNetLoadOnClient = true;
	NetUpdateFrequency = 1.0f;

	TriggerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	TriggerMesh->SetupAttachment(RootComponent);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(TriggerMesh);
	TriggerBox->SetBoxExtent(FVector(200, 200, 200));

	SetTriggerState(FTriggerTags::Trigger_State_Deactivate);

	UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Constructor"))
}

void ATriggerPlatform::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform BeginPlay - HasAuthority : %s"), HasAuthority() ? TEXT("True") : TEXT("False"))
	if (HasAuthority())
	{
		UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Set Replicates : true"))
	}

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATriggerPlatform::OnTriggerEnter);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ATriggerPlatform::OnTriggerExit);
	UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Bind TriggerBox Overlap Event"))

}
#pragma endregion

#pragma region Trigger Methods
void ATriggerPlatform::OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 들어온 Actor가 Character인지 확인
	if (ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor))
	{
		UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Entered!"));
		// Moving Platform은 Server에서 계산하고 동작하므로 동작 명령은 Server에서만 처리한다.
		if (HasAuthority())
		{
			UE_LOG(LogTrigger, Log, TEXT("1. TriggerPlatform Server Trigger Entered!"));
			if (IsAutoActiveTrigger)
			{
				UE_LOG(LogTrigger, Log, TEXT("2. TriggerPlatform Auto Active Trigger Entered!"));
				Interact(Character);
			}
			else
			{
				SetOwner(Character);
				UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Set Owner!"));
				Character->SetInteractPuzzle(this);	
			}
		}
		else if (Cast<APawn>(OtherActor)->IsLocallyControlled())
		{
			// Server 말고 Client에서 처리되는 이벤트는 이쪽에서 처리한다.
			// State Tag외 접근만 해도 뭔가 발동해야 하는 이벤트가 있으면
			// 여기에 정의하도록 한다.
			UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Client Trigger Entered!"));
		}
	}
	else
	{
		UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform BeginOverlap Other Actor is not Character!"));
	}
}

void ATriggerPlatform::OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// 다시 한번, 나가는 Actor가 Character인지 확인
	if (ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor))
	{
		// 우리는 움직이는 이벤트는 Server에서 처리하므로, Authority를 체크한다.
		if (HasAuthority())
		{
			if (IsAutoActiveTrigger)
			{
				EndInteract();
			}
			else
			{
				// Begin Overlap과 동일
				UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Reset Owner!"));
				SetOwner(nullptr);
				Character->SetInteractPuzzle(nullptr);
			}
		}
	}
	else
	{
		UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform EndOverlap Other Actor is not Character!"));
	}
}
#pragma endregion

#pragma region Replication
void ATriggerPlatform::OnRep_StateChange()
{
	// To-Do: Replication Code Here.
	UE_LOG(LogTrigger, Log, TEXT("%s : Receive Trigger State Change!"), GetNetMode() == NM_Client ? TEXT("Client") : TEXT("Server"))
}

void ATriggerPlatform::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATriggerPlatform, TriggerState);
}
#pragma endregion

#pragma region Interfaces
void ATriggerPlatform::Interact(AActor* InstigatorPawn)
{
	
	if (HasAuthority())
	{
		SetTriggerState(FTriggerTags::Trigger_State_Activate);
		UE_LOG(LogTrigger, Log, TEXT("3. TriggerPlatform Begin Interact! Trigger State : %s"), *TriggerState.ToString())
		// Host Server(== Listen Server)로 테스트한다면 아래에 OnRep 함수 활성화 할 것
		// OnRep_StateChange();
	}

	UE_LOG(LogTrigger, Log, TEXT("4. Trigger Interact!!"))
	// Controlled Puzzles에 등록된 Puzzle들에게 Interact를 호출
	for (ABasePuzzle* Puzzle : ControlledPuzzles)
	{
		if (not IsValid(Puzzle))
		{
			//UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Puzzle is not Valid. Check ControlledPuzzled Array."))
			continue;
		}
		// Puzzle이 Interface를 가지고 있는지 확인
		else if (IInteractable* Interactable = Cast<IInteractable>(Puzzle))
		{
			// 가지고있다면? Interact 호출
			// InstigatorPawn은 혹시라도 필요할까봐 만들어만 뒀음
			//UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform Interact Puzzle : %s"), *Puzzle->GetName())
			Interactable->Interact(InstigatorPawn);
		}
	}
}

void ATriggerPlatform::EndInteract()
{
	if (HasAuthority())
	{
		SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
		UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform End Interact! Trigger State : %s"), *TriggerState.ToString())
		// Host Server(== Listen Server)로 테스트한다면 아래에 OnRep 함수 활성화 할 것
		// OnRep_StateChange();
	}
	
	for (ABasePuzzle* Puzzle : ControlledPuzzles)
	{
		if (IInteractable* Interactable = Cast<IInteractable>(Puzzle))
		{
			//UE_LOG(LogTrigger, Log, TEXT("TriggerPlatform End Interact Puzzle : %s"), *Puzzle->GetName())
			// Puzzle들의 Interact를 종료
			Interactable->EndInteract();
		}
	}
}

bool ATriggerPlatform::IsActivate()
{
	return TriggerState.MatchesTag(FTriggerTags::Trigger_State_Activate);
}
#pragma endregion

#pragma region Tag Methods
bool ATriggerPlatform::IsValidTriggeredType(const FGameplayTag& NewTag) const
{
	return NewTag.MatchesTag(FGameplayTag::RequestGameplayTag("Trigger.Type"));
}

FGameplayTag ATriggerPlatform::GetActorTypeTag() const
{
	return GetTriggeredType();
}

void ATriggerPlatform::SetTriggeredType(const FGameplayTag& NewTag)
{
	if (IsValidTriggeredType(NewTag))
	{
		TriggerType = NewTag;
	}
	else
	{
		UE_LOG(LogTrigger, Error, TEXT("Invalid Triggered Type Tag: %s"), *NewTag.ToString());
	}
}

void ATriggerPlatform::SetTriggerState(const FGameplayTag& NewTag)
{
	if (NewTag.MatchesTag(FGameplayTag::RequestGameplayTag("Trigger.State")))
	{
		TriggerState = NewTag;
	}
}

#pragma endregion

