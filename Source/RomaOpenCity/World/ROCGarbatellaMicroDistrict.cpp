#include "ROCGarbatellaMicroDistrict.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AROCGarbatellaMicroDistrict::AROCGarbatellaMicroDistrict()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	RoadInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("RoadInstances"));
	RoadInstances->SetupAttachment(SceneRoot);
	RoadInstances->SetCollisionProfileName(TEXT("BlockAll"));

	PavementInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("PavementInstances"));
	PavementInstances->SetupAttachment(SceneRoot);
	PavementInstances->SetCollisionProfileName(TEXT("BlockAll"));

	BuildingInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BuildingInstances"));
	BuildingInstances->SetupAttachment(SceneRoot);
	BuildingInstances->SetCollisionProfileName(TEXT("BlockAll"));

	WindowInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("WindowInstances"));
	WindowInstances->SetupAttachment(SceneRoot);
	WindowInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	DoorInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("DoorInstances"));
	DoorInstances->SetupAttachment(SceneRoot);
	DoorInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		RoadInstances->SetStaticMesh(CubeMesh.Object);
		PavementInstances->SetStaticMesh(CubeMesh.Object);
		BuildingInstances->SetStaticMesh(CubeMesh.Object);
		WindowInstances->SetStaticMesh(CubeMesh.Object);
		DoorInstances->SetStaticMesh(CubeMesh.Object);
	}
}

void AROCGarbatellaMicroDistrict::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (!RoadInstances || !PavementInstances || !BuildingInstances || !WindowInstances || !DoorInstances ||
		!RoadInstances->GetStaticMesh() || !PavementInstances->GetStaticMesh() ||
		!BuildingInstances->GetStaticMesh() || !WindowInstances->GetStaticMesh() || !DoorInstances->GetStaticMesh())
	{
		return;
	}

	RoadInstances->ClearInstances();
	PavementInstances->ClearInstances();
	BuildingInstances->ClearInstances();
	WindowInstances->ClearInstances();
	DoorInstances->ClearInstances();

	const float S = FMath::Clamp(DistrictScale, 0.5f, 2.0f);
	const float RoadZ = 0.0f;
	const float SidewalkZ = 15.0f * S;
	const float RoadWidth = 1000.0f * S;
	const float SidewalkWidth = 220.0f * S;

	// Compact street network: a primary street, one crossing street and a small piazza.
	AddBox(RoadInstances, FVector(0.0f, 0.0f, RoadZ), FVector(24000.0f * S, RoadWidth, 20.0f * S));
	AddBox(RoadInstances, FVector(5200.0f * S, 0.0f, RoadZ), FVector(850.0f * S, 14000.0f * S, 20.0f * S));

	for (const float Side : {-1.0f, 1.0f})
	{
		AddBox(PavementInstances, FVector(-6500.0f * S, Side * (RoadWidth * 0.5f + SidewalkWidth * 0.5f), SidewalkZ),
			FVector(11000.0f * S, SidewalkWidth, 30.0f * S));
		AddBox(PavementInstances, FVector(8000.0f * S, Side * (RoadWidth * 0.5f + SidewalkWidth * 0.5f), SidewalkZ),
			FVector(8000.0f * S, SidewalkWidth, 30.0f * S));
		AddBox(PavementInstances, FVector(5200.0f * S + Side * (425.0f * S + SidewalkWidth * 0.5f), 0.0f, SidewalkZ),
			FVector(SidewalkWidth, 13500.0f * S, 30.0f * S));
	}

	// Piazza-like pedestrian space raised slightly above the road surface.
	AddBox(PavementInstances, FVector(-5600.0f * S, 0.0f, 20.0f * S), FVector(4700.0f * S, 3900.0f * S, 40.0f * S));

	const float H = FMath::Clamp(BuildingHeight, 800.0f, 1600.0f) * S;
	const float W = 2600.0f * S;
	const float D = 2100.0f * S;

	// Low-rise residential blocks frame the streets and piazza. These are original greybox masses.
	AddResidentialBuilding(FVector(-9800.0f * S, 2050.0f * S, 0.0f), FVector(W, D, H), 3);
	AddResidentialBuilding(FVector(-6200.0f * S, 3100.0f * S, 0.0f), FVector(W, D, H * 0.95f), 3);
	AddResidentialBuilding(FVector(-2600.0f * S, 2250.0f * S, 0.0f), FVector(W, D, H * 1.05f), 4);
	AddResidentialBuilding(FVector(1000.0f * S, 2050.0f * S, 0.0f), FVector(W, D, H), 3);
	AddResidentialBuilding(FVector(8900.0f * S, 2050.0f * S, 0.0f), FVector(W, D, H * 0.9f), 3);

	AddResidentialBuilding(FVector(-9800.0f * S, -2050.0f * S, 0.0f), FVector(W, D, H * 0.9f), 3);
	AddResidentialBuilding(FVector(-2500.0f * S, -2600.0f * S, 0.0f), FVector(W, D, H), 3);
	AddResidentialBuilding(FVector(1000.0f * S, -2050.0f * S, 0.0f), FVector(W, D, H * 1.05f), 4);
	AddResidentialBuilding(FVector(8900.0f * S, -2050.0f * S, 0.0f), FVector(W, D, H), 3);

	// Low curbs around the piazza; kept separate from the main building collision.
	AddBox(PavementInstances, FVector(-5600.0f * S, 2050.0f * S, 25.0f * S), FVector(4700.0f * S, 180.0f * S, 20.0f * S));
	AddBox(PavementInstances, FVector(-5600.0f * S, -2050.0f * S, 25.0f * S), FVector(4700.0f * S, 180.0f * S, 20.0f * S));
}

void AROCGarbatellaMicroDistrict::AddResidentialBuilding(const FVector& Center, const FVector& Footprint, int32 Floors)
{
	const float Width = Footprint.X;
	const float Depth = Footprint.Y;
	const float Height = Footprint.Z;

	AddBox(BuildingInstances, Center + FVector(0.0f, 0.0f, Height * 0.5f), FVector(Width, Depth, Height));

	const int32 SafeFloors = FMath::Clamp(Floors, 2, 5);
	const float FloorHeight = Height / static_cast<float>(SafeFloors);
	const int32 WindowCount = 4;

	for (int32 Floor = 0; Floor < SafeFloors; ++Floor)
	{
		const float Z = Center.Z + FloorHeight * (static_cast<float>(Floor) + 0.58f);
		for (int32 Index = 0; Index < WindowCount; ++Index)
		{
			const float X = Center.X - Width * 0.34f + (Width * 0.68f * static_cast<float>(Index) / static_cast<float>(WindowCount - 1));
			for (const float Side : {-1.0f, 1.0f})
			{
				AddBox(WindowInstances, FVector(X, Center.Y + Side * (Depth * 0.5f + 3.0f), Z), FVector(105.0f, 18.0f, 125.0f));
			}
		}
	}

	AddBox(DoorInstances, FVector(Center.X, Center.Y - Depth * 0.5f - 4.0f, Center.Z + 105.0f), FVector(115.0f, 20.0f, 210.0f));
	AddBox(DoorInstances, FVector(Center.X, Center.Y + Depth * 0.5f + 4.0f, Center.Z + 105.0f), FVector(115.0f, 20.0f, 210.0f));
}

void AROCGarbatellaMicroDistrict::AddBox(UInstancedStaticMeshComponent* Component, const FVector& Center, const FVector& Size) const
{
	if (!IsValid(Component))
	{
		return;
	}

	// Unreal's built-in cube is 100 cm on each side.
	const FVector Scale(Size.X / 100.0f, Size.Y / 100.0f, Size.Z / 100.0f);
	Component->AddInstance(FTransform(FRotator::ZeroRotator, Center, Scale));
}
