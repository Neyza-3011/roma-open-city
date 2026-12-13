#include "ROCVehiclePawn.h"

#include "Camera/CameraComponent.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Components/SkeletalMeshComponent.h"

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
