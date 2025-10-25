// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SplineMeshComponent.h"
#include "Components/TimelineComponent.h"
#include "Puzzle/Trigger/TriggerPlatform.h"
#include "SplineTrigger.generated.h"

class ABaseCharacter;
class UNiagaraSystem;
DECLARE_LOG_CATEGORY_EXTERN(LogSplineTrigger, Log, All)

class UPointLightComponent;
class USplineMeshComponent;
class USplineComponent;
class UNiagaraComponent;
/**
 * 
 */
UCLASS()
class PROJECT_ITT_API ASplineTrigger : public ATriggerPlatform
{
	GENERATED_BODY()

#pragma region Unreal Default Methods
public:
	ASplineTrigger();
protected:
	virtual void BeginPlay() override;
	
	virtual void Tick(float DeltaSeconds) override;

	virtual void OnConstruction(const FTransform& Transform) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Trigger", meta=(AllowPrivateAccess = "true"))
	UStaticMeshComponent* EndProp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Trigger", meta=(AllowPrivateAccess = "true"))
	UPointLightComponent* PointLight;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Trigger", meta=(AllowPrivateAccess = "true"))
	UBoxComponent* SparkGateCheckBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spline")
	USplineComponent* StartSplineComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spline")
	USplineComponent* EndSplineComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trigger")
	UNiagaraComponent* NiagaraComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	TEnumAsByte<ESplineMeshAxis::Type> ForwardAxis;
	
	UFUNCTION()
	void MakeSplineMesh(USplineComponent* SplineComponent);
	
private:
	UPROPERTY()
	USplineComponent* ActiveSplineComp{nullptr};

#pragma endregion

#pragma region Attributes
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trigger")
	bool InClosedLoopStartSpline{false};

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trigger")
	bool InClosedLoopEndSpline{false};

	// 이 아래는 BP에서 만들어도 됨.
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trigger")
	TEnumAsByte<ESplineMeshAxis::Type> InForwardAxis;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trigger")
	float ActivateSpeed{100};

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trigger")
	float EffectMovementDuration{10};
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Trigger")
	UStaticMesh* NewMesh;

private:
	UPROPERTY()
	ABaseCharacter* CachedCharacter;
#pragma endregion

#pragma region Timeline
protected:
	FTimeline MovementTimeline;

	FOnTimelineFloat TimelineCallback;
	FOnTimelineEvent TimelineFinishedCallback;
	
	UPROPERTY()
	UCurveFloat* MovementCurve;

	UFUNCTION()
	void UpdateVFX(float Value) const;

	UFUNCTION()
	void OnTimelineFinished();

	
#pragma endregion
	
#pragma region Trigger Methods
protected:
	virtual void OnTriggerEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	virtual void OnTriggerExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

	UFUNCTION()
	void OnCharacterInBox(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnCharacterOutBox(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
private:
	bool IsCharacterInBox;
	
#pragma endregion

#pragma region Interfaces
protected:
	virtual void Interact(AActor* InstigatorPawn) override;
	virtual void EndInteract() override;
#pragma endregion

#pragma region Replication
protected:
	virtual void OnRep_StateChange() override;
#pragma endregion

#pragma region DEBUG
public:
	UFUNCTION(BlueprintCallable, Category = "DEBUG")
	void ResetState();
#pragma endregion
};
