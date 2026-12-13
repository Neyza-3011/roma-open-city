#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROCGarbatellaMicroDistrict.generated.h"

class UInstancedStaticMeshComponent;
class USceneComponent;

/**
 * Small, original greybox inspired by the urban scale and low-rise residential
 * fabric around Piazza Benedetto Brin in Garbatella, Rome.
 *
 * This is a gameplay blockout, not a survey-accurate reconstruction. It uses
 * engine primitive meshes only and does not embed Google Maps/Street View data.
 */
UCLASS(Blueprintable)
class ROMAOPENCITY_API AROCGarbatellaMicroDistrict : public AActor
{
	GENERATED_BODY()

public:
	AROCGarbatellaMicroDistrict();

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<UInstancedStaticMeshComponent> RoadInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<UInstancedStaticMeshComponent> PavementInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<UInstancedStaticMeshComponent> BuildingInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<UInstancedStaticMeshComponent> WindowInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella")
	TObjectPtr<UInstancedStaticMeshComponent> DoorInstances;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella", meta = (ClampMin = "0.5", ClampMax = "2.0"))
	float DistrictScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Garbatella", meta = (ClampMin = "800.0", ClampMax = "1600.0", Units = "cm"))
	float BuildingHeight = 1100.0f;

private:
	void AddBox(UInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const;
	void AddResidentialBuilding(const FVector& Center, const FVector& Footprint, int32 Floors);
};
