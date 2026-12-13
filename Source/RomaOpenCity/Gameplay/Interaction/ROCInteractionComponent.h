#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "ROCInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FROCInteractionTargetChanged, AActor*, NewTarget);

/**
 * Performs a bounded view trace and invokes the ROMA interactable contract.
 * The owning character/controller binds input and may refresh the target for UI.
 */
UCLASS(ClassGroup = (ROMA), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class ROMAOPENCITY_API UROCInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UROCInteractionComponent();

	UFUNCTION(BlueprintCallable, Category = "ROMA|Interaction")
	AActor* RefreshTarget();

	UFUNCTION(BlueprintCallable, Category = "ROMA|Interaction")
	bool TryInteract();

	UPROPERTY(BlueprintAssignable, Category = "ROMA|Interaction")
	FROCInteractionTargetChanged OnTargetChanged;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Interaction", meta = (ClampMin = "50.0", ClampMax = "1000.0", Units = "cm"))
	float TraceDistance = 250.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ROMA|Interaction")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

private:
	UPROPERTY(Transient)
	TObjectPtr<AActor> CurrentTarget = nullptr;

	bool IsValidInteractable(AActor* Candidate) const;
	void SetCurrentTarget(AActor* NewTarget);
};
