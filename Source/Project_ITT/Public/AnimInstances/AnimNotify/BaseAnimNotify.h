// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "BaseAnimNotify.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_ITT_API UBaseAnimNotify : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	// FootStep Notify
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = LeftStep)
	bool bLeftStep = false;
	
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
