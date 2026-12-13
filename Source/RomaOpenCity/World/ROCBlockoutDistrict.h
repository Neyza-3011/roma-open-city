#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ROCBlockoutDistrict.generated.h"

class UInstancedStaticMeshComponent;
class USceneComponent;

/**
 * Editor-time greybox generator for an original, Rome-inspired street grid.
 * Uses Unreal's basic cube mesh; no external or copyrighted assets are required.
 */
UCLASS(Blueprintable)
class ROMAOPENCITY_API AROCBlockoutDistrict : public AActor
{
	GENERATED_BODY()

public:
	AROCBlockoutDistrict();

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout")
	TObjectPtr<UInstancedStaticMeshComponent> RoadInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout")
	TObjectPtr<UInstancedStaticMeshComponent> SidewalkInstances;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout")
	TObjectPtr<UInstancedStaticMeshComponent> BuildingInstances;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "1", ClampMax = "12"))
	int32 BlocksX = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "1", ClampMax = "12"))
	int32 BlocksY = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "1200.0", ClampMax = "5000.0", Units = "cm"))
	float BlockSize = 2400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "400.0", ClampMax = "1200.0", Units = "cm"))
	float RoadWidth = 700.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "100.0", ClampMax = "400.0", Units = "cm"))
	float SidewalkWidth = 180.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "300.0", ClampMax = "1000.0", Units = "cm"))
	float MinimumBuildingHeight = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "1000.0", ClampMax = "4000.0", Units = "cm"))
	float MaximumBuildingHeight = 2400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout", meta = (ClampMin = "0.5", ClampMax = "0.95"))
	float BuildingFootprintRatio = 0.78f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ROMA|Blockout")
	int32 RandomSeed = 2026;

private:
	void AddBoxInstance(UInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const;
};
