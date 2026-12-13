#include "ROCVehiclePawn.h"

#include "Camera/CameraComponent.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "Gameplay/Player/ROCPlayerCharacter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Components/SkeletalMeshComponent.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"

AROCVehiclePawn::AROCVehiclePawn(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = ChaseCameraDistance;
	CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, ChaseCameraHeight));
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bInheritYaw = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 7.0f;

	ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleChaseCamera"));
	ChaseCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	ChaseCamera->bUsePawnControlRotation = false;
}

void AROCVehiclePawn::PawnClientRestart()
{
	Super::PawnClientRestart();

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!IsValid(PlayerController) || !VehicleMappingContext)
	{
		return;
	}

	ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer();
	if (!IsValid(LocalPlayer))
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	if (IsValid(InputSubsystem))
	{
		InputSubsystem->AddMappingContext(VehicleMappingContext, 1);
	}
}

void AROCVehiclePawn::UnPossessed()
{
	APlayerController* PreviousPlayerController = Cast<APlayerController>(GetController());
	if (IsValid(PreviousPlayerController) && VehicleMappingContext)
	{
		if (ULocalPlayer* LocalPlayer = PreviousPlayerController->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				InputSubsystem->RemoveMappingContext(VehicleMappingContext);
			}
		}
	}

	Super::UnPossessed();
}

void AROCVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(EnhancedInput))
	{
		UE_LOG(LogTemp, Error, TEXT("ROCVehiclePawn requires Enhanced Input to be enabled."));
		return;
	}

	if (ThrottleAction)
	{
		EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Triggered, this, &AROCVehiclePawn::ApplyThrottle);
		EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Completed, this, &AROCVehiclePawn::ApplyThrottle);
		EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Canceled, this, &AROCVehiclePawn::ApplyThrottle);
	}
	if (BrakeAction)
	{
		EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Triggered, this, &AROCVehiclePawn::ApplyBrake);
		EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Completed, this, &AROCVehiclePawn::ApplyBrake);
		EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Canceled, this, &AROCVehiclePawn::ApplyBrake);
	}
	if (SteeringAction)
	{
		EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Triggered, this, &AROCVehiclePawn::ApplySteering);
		EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Completed, this, &AROCVehiclePawn::ApplySteering);
		EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Canceled, this, &AROCVehiclePawn::ApplySteering);
	}
	if (HandbrakeAction)
	{
		EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Started, this, &AROCVehiclePawn::EngageHandbrake);
		EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Completed, this, &AROCVehiclePawn::ReleaseHandbrake);
		EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Canceled, this, &AROCVehiclePawn::ReleaseHandbrake);
	}
	if (ResetVehicleAction)
	{
		EnhancedInput->BindAction(ResetVehicleAction, ETriggerEvent::Started, this, &AROCVehiclePawn::ResetVehicle);
	}
	if (ExitVehicleAction)
	{
		EnhancedInput->BindAction(ExitVehicleAction, ETriggerEvent::Started, this, &AROCVehiclePawn::ExitVehicle);
	}
}

UChaosWheeledVehicleMovementComponent* AROCVehiclePawn::GetWheeledMovement() const
{
	return Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
}

void AROCVehiclePawn::ApplyThrottle(const FInputActionValue& Value)
{
	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetThrottleInput(FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f));
	}
}

void AROCVehiclePawn::ApplyBrake(const FInputActionValue& Value)
{
	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetBrakeInput(FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f));
	}
}

void AROCVehiclePawn::ApplySteering(const FInputActionValue& Value)
{
	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetSteeringInput(FMath::Clamp(Value.Get<float>(), -1.0f, 1.0f));
	}
}

void AROCVehiclePawn::EngageHandbrake()
{
	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetHandbrakeInput(true);
	}
}

void AROCVehiclePawn::ReleaseHandbrake()
{
	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetHandbrakeInput(false);
	}
}

void AROCVehiclePawn::ResetVehicle()
{
	const FRotator UprightRotation(0.0f, GetActorRotation().Yaw, 0.0f);
	const FVector ResetLocation = GetActorLocation() + FVector(0.0f, 0.0f, 120.0f);
	SetActorLocationAndRotation(ResetLocation, UprightRotation, false, nullptr, ETeleportType::TeleportPhysics);

	if (USkeletalMeshComponent* VehicleMesh = GetMesh())
	{
		VehicleMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
		VehicleMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	}

	if (UChaosWheeledVehicleMovementComponent* Movement = GetWheeledMovement())
	{
		Movement->SetThrottleInput(0.0f);
		Movement->SetBrakeInput(1.0f);
		Movement->SetSteeringInput(0.0f);
		Movement->SetHandbrakeInput(true);
	}
}

bool AROCVehiclePawn::CanInteract_Implementation(AActor* InteractingActor) const
{
	const AROCPlayerCharacter* Character = Cast<AROCPlayerCharacter>(InteractingActor);
	if (!IsValid(Character) || bIsOccupied || IsValid(StoredDriverCharacter))
	{
		return false;
	}

	return IsValid(Cast<APlayerController>(Character->GetController()));
}

void AROCVehiclePawn::Interact_Implementation(AActor* InteractingActor)
{
	AROCPlayerCharacter* Character = Cast<AROCPlayerCharacter>(InteractingActor);
	APlayerController* PlayerController = IsValid(Character)
		? Cast<APlayerController>(Character->GetController())
		: nullptr;

	if (!IsValid(Character) || !IsValid(PlayerController) || bIsOccupied)
	{
		return;
	}

	StoredDriverCharacter = Character;
	StoredDriverController = PlayerController;
	bIsOccupied = true;

	Character->SetActorHiddenInGame(true);
	Character->SetActorEnableCollision(false);
	PlayerController->Possess(this);

	if (PlayerController->GetPawn() != this)
	{
		// Fail closed: restore the character if possession did not succeed.
		Character->SetActorHiddenInGame(false);
		Character->SetActorEnableCollision(true);
		StoredDriverCharacter = nullptr;
		StoredDriverController = nullptr;
		bIsOccupied = false;
	}
}

bool AROCVehiclePawn::FindSafeExitTransform(FVector& OutLocation, FRotator& OutRotation) const
{
	if (!IsValid(StoredDriverCharacter) || !GetWorld())
	{
		return false;
	}

	const UCapsuleComponent* Capsule = StoredDriverCharacter->GetCapsuleComponent();
	if (!IsValid(Capsule))
	{
		return false;
	}

	const float Radius = Capsule->GetScaledCapsuleRadius();
	const float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	const FVector Directions[] = { GetActorRightVector(), -GetActorRightVector(), -GetActorForwardVector() };
	const FRotator ExitRotation(0.0f, GetActorRotation().Yaw, 0.0f);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ROCVehicleExit), false);
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(StoredDriverCharacter);

	for (const FVector& Direction : Directions)
	{
		FVector Candidate = GetActorLocation() + Direction * ExitDistance;
		Candidate.Z = GetActorLocation().Z + HalfHeight + 10.0f;

		const FCollisionShape CapsuleShape = FCollisionShape::MakeCapsule(Radius, HalfHeight);
		const bool bBlocked = GetWorld()->OverlapBlockingTestByChannel(
			Candidate, FQuat::Identity, ECC_Pawn, CapsuleShape, QueryParams);

		if (!bBlocked)
		{
			OutLocation = Candidate;
			OutRotation = ExitRotation;
			return true;
		}
	}

	return false;
}

void AROCVehiclePawn::ExitVehicle()
{
	if (!bIsOccupied || !IsValid(StoredDriverCharacter) || !IsValid(StoredDriverController))
	{
		return;
	}

	if (StoredDriverController->GetPawn() != this)
	{
		return;
	}

	FVector ExitLocation;
	FRotator ExitRotation;
	if (!FindSafeExitTransform(ExitLocation, ExitRotation))
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot exit vehicle: no safe exit location is available."));
		return;
	}

	AROCPlayerCharacter* Character = StoredDriverCharacter;
	APlayerController* PlayerController = StoredDriverController;

	Character->SetActorLocationAndRotation(ExitLocation, ExitRotation, false, nullptr, ETeleportType::TeleportPhysics);
	Character->SetActorHiddenInGame(false);
	Character->SetActorEnableCollision(true);
	PlayerController->Possess(Character);

	if (PlayerController->GetPawn() == Character)
	{
		bIsOccupied = false;
		StoredDriverCharacter = nullptr;
		StoredDriverController = nullptr;
	}
	else
	{
		// Preserve a valid occupied state if the possession transition fails.
		Character->SetActorHiddenInGame(true);
		Character->SetActorEnableCollision(false);
		PlayerController->Possess(this);
	}
}
