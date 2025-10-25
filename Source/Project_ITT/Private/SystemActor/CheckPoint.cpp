// Fill out your copyright notice in the Description page of Project Settings.


#include "SystemActor/CheckPoint.h"

#include "NiagaraComponent.h"
#include "Characters/BaseCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Frameworks/GameInstances/ITTGameInstance.h"

DEFINE_LOG_CATEGORY(LogCheckPoint)

// Sets default values
ACheckPoint::ACheckPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	//bReplicates = true;
	bNetLoadOnClient = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CollisionBox");
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetBoxExtent(FVector(100, 100, 100));
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	Mesh->SetupAttachment(RootComponent);

	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("NiagaraComponent");
	NiagaraComponent->SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void ACheckPoint::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		ServerOnlyInitialization();
	}
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ACheckPoint::OnBoxBeginOverlap);
}

void ACheckPoint::ServerOnlyInitialization()
{
	if (UITTGameInstance* GIS = Cast<UITTGameInstance>(GetGameInstance()))
	{
		GIS->RegisterCheckPoint(this);
	}
	else
	{
		UE_LOG(LogCheckPoint, Error, TEXT("CheckPoint : GameInstance is not <UITTGameInstance>. Check Project Setting."));
		UE_LOG(LogCheckPoint, Error, TEXT("%s : will not working this time"), *GetName());
	}
}



void ACheckPoint::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (UCapsuleComponent* PlayerCapsule = Cast<UCapsuleComponent>(OtherComp))
	{
		if (HasAuthority())
		{
			if (UITTGameInstance* GIS = Cast<UITTGameInstance>(GetGameInstance()))
			{
				OnCheckPointActivated.Broadcast(CheckPointID);
			}
		}
		else
		{
			
			UE_LOG(LogCheckPoint, Log, TEXT("Client CheckPoint Begin Overlap"))
			FLinearColor Color = FLinearColor(15.0f, 7.0f, 3.0f, 1.0f);
			NiagaraComponent->SetVariableLinearColor(FName("User.Color Vortex"), Color);
		}
	}
}
