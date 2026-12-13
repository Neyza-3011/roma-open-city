#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ROCInteractable.generated.h"

/**
 * Contract for actors that can be used by the player.
 * Implementations may be native C++ classes or Blueprint classes.
 */
UINTERFACE(BlueprintType)
class UROCInteractable : public UInterface
{
	GENERATED_BODY()
};

class IROCInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ROMA|Interaction")
	bool CanInteract(AActor* InteractingActor) const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ROMA|Interaction")
	void Interact(AActor* InteractingActor);
};
