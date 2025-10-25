// Fill out your copyright notice in the Description page of Project Settings.


#include "SystemActor/MarkingPin.h"

#include "AssetTypeActions/AssetDefinition_SoundBase.h"
#include "Net/UnrealNetwork.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogMarkingPin)

// Sets default values
AMarkingPin::AMarkingPin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	
	UserWidget = CreateDefaultSubobject<UWidgetComponent>("UserWidget");
	UserWidget->SetWidgetSpace(EWidgetSpace::Screen);
	UserWidget->SetDrawSize(FVector2D(200, 200));
	UserWidget->SetupAttachment(RootComponent);
	UserWidget->SetVisibility(false);

	ConstructorHelpers::FClassFinder<UUserWidget> WidgetClassFinder(TEXT("/Game/_BP/PlaySystem/Mark/WBP_Marker.WBP_Marker_C"));
	if (WidgetClassFinder.Succeeded())
	{
		WidgetClass = WidgetClassFinder.Class;
		UserWidget->SetWidgetClass(WidgetClass);
	}

	CachedPingSound = LoadObject<USoundWave>(nullptr, TEXT("/Game/ITTAssets/Sound/SystemSound/MissingPing.MissingPing"));
	
	bReplicates = true;
	bNetLoadOnClient = false;
	
}

// Called when the game starts or when spawned
void AMarkingPin::BeginPlay()
{
	Super::BeginPlay();
	
	//SetActorHiddenInGame(true);
	if (HasAuthority())
	{
		SetReplicateMovement(true);
		TimerDelegate.BindUObject(this, &AMarkingPin::OnPingSignalReceived);
		//SetMarkerHiddenState(false);
	}
}

void AMarkingPin::ProjectOnScreenMarker(const FVector& Location)
{
	UE_LOG(LogMarkingPin, Log, TEXT("7. MarkingPin Actor Method ProjectOnScreenMakrer Enter!"))
	if (GetWorld()->GetTimerManager().IsTimerActive(TimerHandle))
	{
		UE_LOG(LogMarkingPin, Log, TEXT("6+a. Clear Timer!"))
		SetMarkerHiddenState(false);
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}

	UE_LOG(LogMarkingPin, Log, TEXT("8. MarkingPin Actor SetLocation!"))
	SetActorLocation(Location);
	SetMarkerHiddenState(true);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, TimerDelegate, 5.f, false);
}

void AMarkingPin::OnPingSignalReceived()
{
	UE_LOG(LogMarkingPin, Log, TEXT("9. Reset State Roll Back Hidden!"))
	SetMarkerHiddenState(false);
}

void AMarkingPin::OnRep_IsHidden()
{
	UE_LOG(LogMarkingPin, Log, TEXT("Client MarkingPin OnRep_IsHidden Enter!"))
	UserWidget->SetVisibility(IsHidden);

	// 소리 출력
	if (IsHidden && CachedPingSound)
	{
		UGameplayStatics::PlaySound2D(this, CachedPingSound);
	}

}

void AMarkingPin::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMarkingPin, IsHidden);
}