#include "ROCBlockoutDistrict.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AROCBlockoutDistrict::AROCBlockoutDistrict()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	RoadInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("RoadInstances"));
	RoadInstances->SetupAttachment(SceneRoot);

	SidewalkInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("SidewalkInstances"));
	SidewalkInstances->SetupAttachment(SceneRoot);

	BuildingInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BuildingInstances"));
	BuildingInstances->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		RoadInstances->SetStaticMesh(CubeMesh.Object);
		SidewalkInstances->SetStaticMesh(CubeMesh.Object);
		BuildingInstances->SetStaticMesh(CubeMesh.Object);
	}
}

void AROCBlockoutDistrict::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (!RoadInstances || !SidewalkInstances || !BuildingInstances ||
		!RoadInstances->GetStaticMesh() || !SidewalkInstances->GetStaticMesh() || !BuildingInstances->GetStaticMesh())
	{
		return;
	}

	RoadInstances->ClearInstances();
	SidewalkInstances->ClearInstances();
	BuildingInstances->ClearInstances();

	const int32 SafeBlocksX = FMath::Clamp(BlocksX, 1, 12);
	const int32 SafeBlocksY = FMath::Clamp(BlocksY, 1, 12);
	const float SafeBlockSize = FMath::Max(BlockSize, RoadWidth + (2.0f * SidewalkWidth) + 300.0f);
	const float SafeRoadWidth = FMath::Clamp(RoadWidth, 400.0f, SafeBlockSize - 2.0f * SidewalkWidth - 100.0f);
	const float SafeSidewalkWidth = FMath::Max(100.0f, SidewalkWidth);
	const float TotalLengthX = (SafeBlocksX * SafeBlockSize) + SafeRoadWidth;
	const float TotalLengthY = (SafeBlocksY * SafeBlockSize) + SafeRoadWidth;
	const float FirstRoadX = -0.5f * SafeBlocksX * SafeBlockSize;
	const float FirstRoadY = -0.5f * SafeBlocksY * SafeBlockSize;

	// Continuous road slabs along each grid line.
	for (int32 XIndex = 0; XIndex <= SafeBlocksX; ++XIndex)
	{
		const float X = FirstRoadX + XIndex * SafeBlockSize;
		AddBoxInstance(RoadInstances, FVector(X, 0.0f, -10.0f), FVector(SafeRoadWidth, TotalLengthY, 20.0f));
	}
	for (int32 YIndex = 0; YIndex <= SafeBlocksY; ++YIndex)
	{
		const float Y = FirstRoadY + YIndex * SafeBlockSize;
		AddBoxInstance(RoadInstances, FVector(0.0f, Y, -10.0f), FVector(TotalLengthX, SafeRoadWidth, 20.0f));
	}

	// Sidewalks are split by block to keep intersections open.
	for (int32 XIndex = 0; XIndex <= SafeBlocksX; ++XIndex)
	{
		const float RoadX = FirstRoadX + XIndex * SafeBlockSize;
		for (int32 YIndex = 0; YIndex < SafeBlocksY; ++YIndex)
		{
			const float CenterY = FirstRoadY + (YIndex + 0.5f) * SafeBlockSize;
			const float SegmentLength = SafeBlockSize - SafeRoadWidth;
			for (const float Side : {-1.0f, 1.0f})
			{
				const float X = RoadX + Side * (SafeRoadWidth * 0.5f + SafeSidewalkWidth * 0.5f);
				AddBoxInstance(SidewalkInstances, FVector(X, CenterY, 12.5f), FVector(SafeSidewalkWidth, SegmentLength, 25.0f));
			}
		}
	}
	for (int32 YIndex = 0; YIndex <= SafeBlocksY; ++YIndex)
	{
		const float RoadY = FirstRoadY + YIndex * SafeBlockSize;
		for (int32 XIndex = 0; XIndex < SafeBlocksX; ++XIndex)
		{
			const float CenterX = FirstRoadX + (XIndex + 0.5f) * SafeBlockSize;
			const float SegmentLength = SafeBlockSize - SafeRoadWidth;
			for (const float Side : {-1.0f, 1.0f})
			{
				const float Y = RoadY + Side * (SafeRoadWidth * 0.5f + SafeSidewalkWidth * 0.5f);
				AddBoxInstance(SidewalkInstances, FVector(CenterX, Y, 12.5f), FVector(SegmentLength, SafeSidewalkWidth, 25.0f));
			}
		}
	}

	// One varied mass per block. Geometry is deliberately simple and editor-time only.
	const float InnerBlockSize = SafeBlockSize - SafeRoadWidth - (2.0f * SafeSidewalkWidth);
	const float FootprintSize = FMath::Max(200.0f, InnerBlockSize * FMath::Clamp(BuildingFootprintRatio, 0.5f, 0.95f));
	const float MinHeight = FMath::Max(300.0f, FMath::Min(MinimumBuildingHeight, MaximumBuildingHeight));
	const float MaxHeight = FMath::Max(MinHeight, FMath::Max(MinimumBuildingHeight, MaximumBuildingHeight));
	FRandomStream Random(RandomSeed);

	for (int32 XIndex = 0; XIndex < SafeBlocksX; ++XIndex)
	{
		for (int32 YIndex = 0; YIndex < SafeBlocksY; ++YIndex)
		{
			const float CenterX = FirstRoadX + (XIndex + 0.5f) * SafeBlockSize;
			const float CenterY = FirstRoadY + (YIndex + 0.5f) * SafeBlockSize;
			const float Height = Random.FRandRange(MinHeight, MaxHeight);
			const float WidthVariation = Random.FRandRange(0.85f, 1.0f);
			const float DepthVariation = Random.FRandRange(0.85f, 1.0f);
			const FVector BuildingSize(FootprintSize * WidthVariation, FootprintSize * DepthVariation, Height);
			AddBoxInstance(BuildingInstances, FVector(CenterX, CenterY, Height * 0.5f), BuildingSize);
		}
	}
}

void AROCBlockoutDistrict::AddBoxInstance(
	UInstancedStaticMeshComponent* Component,
	const FVector& Center,
	const FVector& Size) const
{
	if (!IsValid(Component))
	{
		return;
	}

	// The engine basic cube is 100 cm on each side.
	const FVector Scale(Size.X / 100.0f, Size.Y / 100.0f, Size.Z / 100.0f);
	Component->AddInstance(FTransform(FRotator::ZeroRotator, Center, Scale));
}
