#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "GameFramework/Actor.h"
#include "SplineActor.generated.h"

UCLASS()
class PROJECT_ITT_API ASplineActor : public AActor
{
	GENERATED_BODY()
#pragma region Unreal Default Methods
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Sets default values for this actor's properties
	ASplineActor();

	virtual void OnConstruction(const FTransform& Transform) override;
#pragma endregion
#pragma region Variables
private:
	UPROPERTY()
	AActor* AttachedActor;
	
	float ActorDistance{0};
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	USplineComponent* SplineComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	UStaticMesh* Mesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	TEnumAsByte<ESplineMeshAxis::Type> ForwardAxis;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	class UMaterialInterface* DefaultMaterial;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	class UMaterialInterface* AlternativeMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spline", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* TriggerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spline")
	UCurveFloat* MovementCurve;

	UPROPERTY(EditAnywhere,Category="Spline")
	FVector2D MeshScale;

	UPROPERTY(EditAnywhere,Category="Spline")
	float MeshHeight;
#pragma endregion
private:
	UFUNCTION(BlueprintCallable, Category="Spline")
	void SetAttachedActor(AActor* InActor);
	
};
