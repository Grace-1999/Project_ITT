// Fill out your copyright notice in the Description page of Project Settings.


#include "Puzzle/Trigger/SplineTrigger.h"
#include "Puzzle/Trigger/SplineTrigger.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Characters/BaseCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"

#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Puzzle/PuzzleTags.h"
#include "Puzzle/Platform/BasePuzzle.h"

DEFINE_LOG_CATEGORY(LogSplineTrigger)

ASplineTrigger::ASplineTrigger()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	bReplicates = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	TriggerMesh->SetupAttachment(RootComponent);
	//SetRootComponent(TriggerMesh);

	SparkGateCheckBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SparkGateCheckBox"));
	SparkGateCheckBox->SetupAttachment(RootComponent);
	
	StartSplineComp = CreateDefaultSubobject<USplineComponent>(TEXT("StartSplilneComp"));
	StartSplineComp->SetupAttachment(RootComponent);
	ActiveSplineComp = StartSplineComp;
	
	EndSplineComp = CreateDefaultSubobject<USplineComponent>(TEXT("EndSplineComp"));
	EndSplineComp->SetupAttachment(RootComponent);

	//MovementCurve = CreateDefaultSubobject<UCurveFloat>(TEXT("MovementCurve"));

	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	NiagaraComponent->SetupAttachment(RootComponent);
	NiagaraComponent->Deactivate();
	NiagaraComponent->SetIsReplicated(true);
	
	EndProp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EndProp"));
	EndProp->SetupAttachment(RootComponent);

	PointLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLight"));
	PointLight->SetupAttachment(RootComponent);
	

	InForwardAxis = ESplineMeshAxis::X;

	TimelineCallback.BindUFunction(this, FName("UpdateVFX"));
	TimelineFinishedCallback.BindUFunction(this, FName("OnTimelineFinished"));

	SetTriggeredType(FTriggerTags::Trigger_Type_Electric);
	SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
}

void ASplineTrigger::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogSplineTrigger, Log, TEXT("SplineTrigger BeginPlay"));
	NiagaraComponent->Deactivate();

	ActiveSplineComp = StartSplineComp;
	CachedCharacter = nullptr;
	
	if (HasAuthority())
	{
		SetReplicateMovement(true);
		SparkGateCheckBox->OnComponentBeginOverlap.AddDynamic(this, &ASplineTrigger::OnCharacterInBox);
		SparkGateCheckBox->OnComponentEndOverlap.AddDynamic(this, &ASplineTrigger::OnCharacterOutBox);

		MovementCurve = NewObject<UCurveFloat>(this);
		if (MovementCurve)
		{
			UE_LOG(LogSplineTrigger, Log, TEXT("SplineTrigger MovementCurve Created! Name : %s"), *GetName())
			
			MovementCurve->FloatCurve.Reset();
			MovementCurve->FloatCurve.AddKey(0.0f, 0.0f);
			MovementCurve->FloatCurve.AddKey(EffectMovementDuration, 1.0f);
			MovementCurve->FloatCurve.SetKeyInterpMode(MovementCurve->FloatCurve.GetFirstKeyHandle(), RCIM_Linear);
			MovementCurve->FloatCurve.SetKeyInterpMode(MovementCurve->FloatCurve.GetLastKeyHandle(), RCIM_Linear);

			// Timeline에 Curvefloat이라는 증감에 따른 변화그래프를 전달해준다.
			// 그리고 그 증감에 따른 변화는 TimelineCallback으로 처리함
			MovementTimeline.AddInterpFloat(MovementCurve, TimelineCallback);
			// Timeline이 끝나면 끝나는 함수를 바인딩 한 TimelineFinishedCallback으로 처리함.
			MovementTimeline.SetTimelineFinishedFunc(TimelineFinishedCallback);

			// Timeline의 재생시간을 설정
			MovementTimeline.SetTimelineLength(EffectMovementDuration);
		}
	}
	else
	{
		PointLight->SetLightColor(FColor::Orange);
		SetActorTickEnabled(false);
	}
}

void ASplineTrigger::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (HasAuthority())
	{
		
		if (MovementTimeline.IsPlaying())
		{
			MovementTimeline.TickTimeline(DeltaSeconds);
		}
	}
}

void ASplineTrigger::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (!Mesh)
	{return;}

	MakeSplineMesh(StartSplineComp);
	MakeSplineMesh(EndSplineComp);
	
}
void ASplineTrigger::UpdateVFX(float Value) const
{
	if (not ActiveSplineComp) return;

	float SplineLength = ActiveSplineComp->GetSplineLength();
	float CurrentDistance = Value * SplineLength;

	FVector CurrentLocation = ActiveSplineComp->GetLocationAtDistanceAlongSpline(
		CurrentDistance, ESplineCoordinateSpace::World
	);
	FRotator CurrentRotation = ActiveSplineComp->GetRotationAtDistanceAlongSpline(
		CurrentDistance, ESplineCoordinateSpace::World
	);
	if (NiagaraComponent)
	{
		NiagaraComponent->SetWorldLocationAndRotation(CurrentLocation, CurrentRotation);
	}
}

void ASplineTrigger::OnTimelineFinished()
{
	UE_LOG(LogSplineTrigger, Log, TEXT("SplineTrigger OnTimelineFinished"))
	if (ActiveSplineComp == EndSplineComp)
	{
		if (IsValid(CachedCharacter))
		{
			CachedCharacter->SetElectricalEffect(false);
			CachedCharacter = nullptr;	
		}
		EndInteract();
		UE_LOG(LogSplineTrigger, Log, TEXT("Done Spline Trigger."))
	}
	else if (IsCharacterInBox)
	{
		ActiveSplineComp = EndSplineComp;
		MovementTimeline.PlayFromStart();
		if (IsValid(CachedCharacter))
		{
			CachedCharacter->SetElectricalEffect(true);	
		}
	}
	else
	{
		EndInteract();
		UE_LOG(LogSplineTrigger, Log, TEXT("Character Not in Box. Stop Timeline."))
	}
}

void ASplineTrigger::MakeSplineMesh(USplineComponent* SplineComponent)
{
	for (int SplineCount = 0; SplineCount < (SplineComponent->GetNumberOfSplinePoints() - 1); SplineCount++)
	{
		USplineMeshComponent* SplineMeshComponent = NewObject<USplineMeshComponent>(this, USplineMeshComponent::StaticClass());
		
		SplineMeshComponent->SetStaticMesh(Mesh);
		SplineMeshComponent->SetMobility(EComponentMobility::Movable);
		SplineMeshComponent->CreationMethod = EComponentCreationMethod::UserConstructionScript;
		SplineMeshComponent->RegisterComponentWithWorld(GetWorld());
		SplineMeshComponent->AttachToComponent(SplineComponent, FAttachmentTransformRules::KeepRelativeTransform);
		SplineMeshComponent->bCastDynamicShadow = false;
		SplineMeshComponent->CastShadow = false;
		
		const FVector StartPoint = SplineComponent->GetLocationAtSplinePoint(SplineCount, ESplineCoordinateSpace::Local);
		const FVector StartTangent = SplineComponent->GetTangentAtSplinePoint(SplineCount, ESplineCoordinateSpace::Local);
		const FVector EndPoint = SplineComponent->GetLocationAtSplinePoint(SplineCount + 1, ESplineCoordinateSpace::Local);
		const FVector EndTangent = SplineComponent->GetTangentAtSplinePoint(SplineCount + 1, ESplineCoordinateSpace::Local);

		SplineMeshComponent->SetStartAndEnd(StartPoint, StartTangent, EndPoint, EndTangent, true);
		SplineMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		SplineMeshComponent->SetForwardAxis(ForwardAxis);

	}
}

#pragma region Overlap Event
void ASplineTrigger::OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnTriggerEnter(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	if (not HasAuthority())
	{
		return;
	}
	
	if (ABaseCharacter* OtherCharacter = Cast<ABaseCharacter>(OtherActor))
	{
		UE_LOG(LogSplineTrigger,Log, TEXT("Character Entered SplineTrigger"))
	}
}

void ASplineTrigger::OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (not HasAuthority())
	{
		return;
	}
	
	if (ABaseCharacter* OtherCharacter = Cast<ABaseCharacter>(OtherActor))
	{
		UE_LOG(LogSplineTrigger, Log, TEXT("Character Exited SplineTrigger"))
	}
	
	Super::OnTriggerExit(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);
}

void ASplineTrigger::OnCharacterInBox(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ABaseCharacter* OtherCharacter = Cast<ABaseCharacter>(OtherActor))
	{
		CachedCharacter = OtherCharacter;
		if (HasAuthority())
		{
			IsCharacterInBox = true;
			UE_LOG(LogSplineTrigger, Log, TEXT("Character In CheckBox"))	
		}
	}
}

void ASplineTrigger::OnCharacterOutBox(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ABaseCharacter* OtherCharacter = Cast<ABaseCharacter>(OtherActor))
	{
		if (HasAuthority())
		{
			IsCharacterInBox = false;
			UE_LOG(LogSplineTrigger, Log, TEXT("Character Out CheckBox"))
		}
	}
}
#pragma endregion

void ASplineTrigger::Interact(AActor* InstigatorPawn)
{
	if (not HasAuthority() || TriggerState.MatchesTag(FTriggerTags::Trigger_State_Done))
	{
		return;
	}
	
	if (not TriggerState.MatchesTag(FTriggerTags::Trigger_State_Activate))
	{
		ATriggerPlatform::SetTriggerState(FTriggerTags::Trigger_State_Activate);	
		UE_LOG(LogSplineTrigger, Log, TEXT("Spline Trigger is Activate."))
		MovementTimeline.PlayFromStart();
	}
	else
	{
		UE_LOG(LogSplineTrigger, Log, TEXT("This Trigger Done to Task."))
	}
}

void ASplineTrigger::EndInteract()
{
	if (not HasAuthority())
	{
		return;
	}
	if (MovementTimeline.IsPlaying())
	{
		// Spline Trigger는 수동으로 중간에 끌 수 없음.
		return;
	}

	if (ActiveSplineComp == EndSplineComp)
	{
		UE_LOG(LogSplineTrigger, Log, TEXT("Spline Trigger is Done."))
		ATriggerPlatform::SetTriggerState(FTriggerTags::Trigger_State_Done);

		// 다른 Trigger와 다르게 Spline Trigger는 자체 Interact가 완료된 상태(Done)가 성공 판정
		// 고로, EndInteract에서 Done 상태 체크하고 다음 연결된 퍼즐 Interact() 호출
		for (ABasePuzzle* Puzzle : ControlledPuzzles)
		{
			if (not IsValid(Puzzle))
			{
				continue;
			}
			else if (IInteractable* Interactable = Cast<IInteractable>(Puzzle))
			{
				Interactable->Interact(this);
			}
		}
	}
	else
	{
		UE_LOG(LogSplineTrigger, Log, TEXT("Spline Trigger is Deactivate."))
		ATriggerPlatform::SetTriggerState(FTriggerTags::Trigger_State_Deactivate);	
	}
}

void ASplineTrigger::OnRep_StateChange()
{
	// Server에서 State Change가 감지되면 Client에서 발동 ㄱㄱ
	UE_LOG(LogSplineTrigger, Log, TEXT("Spline Trigger OnRep_StateChange : %s"), *TriggerState.ToString())
	if (TriggerState.MatchesTag(FTriggerTags::Trigger_State_Done))
	{
		PointLight->SetLightColor(FColor::Green);
		NiagaraComponent->Deactivate();
	}
	else if (TriggerState.MatchesTag(FTriggerTags::Trigger_State_Activate))
	{
		// Do-Nothing
		NiagaraComponent->Activate();
	}
	else
	{
		PointLight->SetLightColor(FColor::Orange);
		NiagaraComponent->Deactivate();
	}
}

void ASplineTrigger::ResetState()
{
	if (HasAuthority())
	{
		SetTriggerState(FTriggerTags::Trigger_State_Deactivate);
	}
	ActiveSplineComp = StartSplineComp;
}
