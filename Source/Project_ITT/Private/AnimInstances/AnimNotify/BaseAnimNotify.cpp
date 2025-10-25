// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/AnimNotify/BaseAnimNotify.h"

#include "NiagaraComponent.h"
#include "Characters/BaseCharacter.h"

void UBaseAnimNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	ABaseCharacter* Char = Cast<ABaseCharacter>(MeshComp->GetOwner());
	if (!Char)
	{
		return;
	}
	if (bLeftStep && Char->LeftFoot)
	{
		Char->LeftFoot->Activate(true);
	}
	else if (!bLeftStep && Char->RightFoot)
	{
		Char->RightFoot->Activate(true);
	}
}
