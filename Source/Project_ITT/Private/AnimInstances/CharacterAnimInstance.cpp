// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstances/CharacterAnimInstance.h"

#include "KismetAnimationLibrary.h"
#include "Characters/BaseCharacter.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterAnimInstance::NativeInitializeAnimation()
{
	// 이 단계에서는 PawnOwner 가 있을 수도, 없을 수도 있으니
	// 여기서는 캐시만 해 두고, 본격 업데이트는 NativeUpdateAnimation 에서 작업
	OwningCharacter = Cast<ABaseCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
}

void UCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	APawn* Pawn = TryGetPawnOwner();
	if (!Pawn) return;

	ABaseCharacter* MyCharacter = Cast<ABaseCharacter>(Pawn);
	if (!MyCharacter) return;
	OwningCharacter = MyCharacter;

	if (!OwningMovementComponent)
	{
		OwningMovementComponent = MyCharacter->GetCharacterMovement();
	}
	if (!OwningMovementComponent) return;
	
	if (OwningCharacter)
	{
		CachedOwnedTags = OwningCharacter->GetCachedOwnedTags();
	}
	
	//캐릭터 이동속도 및 무브 컴포넌트 저장
	FVector Vel = MyCharacter->GetVelocity();
	Vel.Z = 0.f;
	GroundSpeed      = Vel.Size();
	bIsFalling       = OwningMovementComponent->MovementMode == MOVE_Falling;
	bSprint          = MyCharacter->bSprint;
	bGroundPound	 = MyCharacter->bGroundPound;
	bDash			 = MyCharacter->bDash;
	bSlide			 = MyCharacter->bSlide;
	DashCurrentCount = MyCharacter->DashCurrentCount;
	
	WallJumpStage	 = MyCharacter->WallJumpStage;
	bWallAttached	 = MyCharacter->bWallAttached;

	bPlayMontage = IsAnyMontagePlaying();
	
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0;
	
	// Direction
	FRotator ActorRot = MyCharacter->GetActorRotation();
	float NewDirChar = UKismetAnimationLibrary::CalculateDirection(Vel, ActorRot);
	
	DeltaDirection    = FMath::UnwindDegrees(NewDirChar - PreviousDirection);
	PreviousDirection = NewDirChar;
	Direction         = NewDirChar;
	Direction_Character = NewDirChar;
	
	float TargetDirection = (FMath::Abs(Direction) > 160.f) ? 0.f : Direction;
	DirectionForBank = FMath::FInterpTo(DirectionForBank, TargetDirection, DeltaSeconds, 10.f);

	// Jump
	JumpCurrentCount=MyCharacter->ReplicatedJumpCurrentCount;

	// Sprint
	if (MyCharacter->bSprint && GroundSpeed < 1.f)
	{
		MyCharacter->bSprint = false;
	}
	if (bIsFalling)	bSprint=false;
	
}
