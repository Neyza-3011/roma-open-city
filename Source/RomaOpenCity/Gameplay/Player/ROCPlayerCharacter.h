#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ROCPlayerCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UROCInteractionComponent;
class USpringArmComponent;
struct FInputActionValue;

/**
 * Initial single-player character foundation.
 * Input assets are assigned in a Blueprint subclass.
 */
UCLASS(Blueprintable)
class ROMAOPENCITY_API AROCPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AROCPlayerCharacter();

	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable, Category = "ROMA|Camera")
	void SetFirstPersonView(bool bEnableFirstPerson);

	UFUNCTION(BlueprintCallable, Category = "ROMA|Camera")
	void ToggleViewMode();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Camera")
	TObjectPtr<USpringArmComponent> ThirdPersonBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Camera")
	TObjectPtr<UCameraComponent> ThirdPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ROMA|Interaction")
	TObjectPtr<UROCInteractionComponent> InteractionComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> ToggleViewAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Movement", meta = (ClampMin = "100.0", Units = "cm/s"))
	float WalkSpeed = 450.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Movement", meta = (ClampMin = "100.0", Units = "cm/s"))
	float SprintSpeed = 700.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Camera", meta = (ClampMin = "100.0", ClampMax = "600.0", Units = "cm"))
	float ThirdPersonCameraDistance = 300.0f;

protected:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJump();
	void StopJump();
	void StartSprint();
	void StopSprint();
	void TryInteract();

private:
	bool bIsFirstPerson = false;
};
