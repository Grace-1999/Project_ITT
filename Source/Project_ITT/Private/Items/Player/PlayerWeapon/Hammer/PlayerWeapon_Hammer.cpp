// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Player/PlayerWeapon/Hammer/PlayerWeapon_Hammer.h"

#include "Characters/BaseCharacter.h"
#include "Components/BoxComponent.h"
#include "Puzzle/Trigger/HammerTrigger.h"

void APlayerWeapon_Hammer::BeginPlay()
{
	Super::BeginPlay();

	if (WeaponCollisionBox)
	{
		WeaponCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &APlayerWeapon_Hammer::OnBoxOverlap);

		WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		WeaponCollisionBox->SetGenerateOverlapEvents(true);
		WeaponCollisionBox->SetCollisionObjectType(ECC_WorldDynamic);

		WeaponCollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
		WeaponCollisionBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);
		WeaponCollisionBox->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
		WeaponCollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
		WeaponCollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	}
}

void APlayerWeapon_Hammer::OnBoxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;
	if (not HasAuthority() || Cast<ABaseCharacter>(OtherActor)) return;
	
	UE_LOG(LogHammerTrigger, Log, TEXT("Hammer Trigger Overlap : %s"), *OtherActor->GetName());
	if (AHammerTrigger* Trigger = Cast<AHammerTrigger>(OtherActor))
	{
		UE_LOG(LogHammerTrigger, Log, TEXT("Hammer Trigger Enter Casting"));
		Trigger->Interact(this);;
	}
	
}


