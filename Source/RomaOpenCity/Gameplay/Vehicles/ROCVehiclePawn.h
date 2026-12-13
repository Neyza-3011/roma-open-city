#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "Gameplay/Interaction/ROCInteractable.h"
#include "ROCVehiclePawn.generated.h"

class APlayerController;
class AROCPlayerCharacter;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
struct FInputActionValue;

/**
 * Chaos-based vehicle control foundation with single-player enter/exit.
 *
 * A Blueprint subclass must provide a vehicle skeletal mesh, physics asset,
 * wheel setup, animation Blueprint, torque curve and Enhanced Input assets.
 */
UCLASS(Blueprintable)
class ROMAOPENCITY_API AROCVehiclePawn : public AWheeledVehiclePawn, public IROCInteractable
{
	GENERATED_BODY()

public:
	explicit AROCVehiclePawn(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void PawnClientRestart() override;
	virtual void UnPossessed() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	virtual bool CanInteract_Implementation(AActor* InteractingActor) const override;
	virtual void Interact_Implementation(AActor* InteractingActor) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Vehicle|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Vehicle|Camera")
	TObjectPtr<UCameraComponent> ChaseCamera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputMappingContext> VehicleMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> ThrottleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> BrakeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> SteeringAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> HandbrakeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> ResetVehicleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Input")
	TObjectPtr<UInputAction> ExitVehicleAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Camera", meta = (ClampMin = "250.0", ClampMax = "1200.0", Units = "cm"))
	float ChaseCameraDistance = 650.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Camera", meta = (ClampMin = "50.0", ClampMax = "400.0", Units = "cm"))
	float ChaseCameraHeight = 160.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Vehicle|Interaction", meta = (ClampMin = "100.0", ClampMax = "500.0", Units = "cm"))
	float ExitDistance = 260.0f;

protected:
	void ApplyThrottle(const FInputActionValue& Value);
	void ApplyBrake(const FInputActionValue& Value);
	void ApplySteering(const FInputActionValue& Value);
	void EngageHandbrake();
	void ReleaseHandbrake();
	void ResetVehicle();
	void ExitVehicle();

private:
	UPROPERTY(Transient)
	TObjectPtr<AROCPlayerCharacter> StoredDriverCharacter = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<APlayerController> StoredDriverController = nullptr;

	bool bIsOccupied = false;

	class UChaosWheeledVehicleMovementComponent* GetWheeledMovement() const;
	bool FindSafeExitTransform(FVector& OutLocation, FRotator& OutRotation) const;
};
