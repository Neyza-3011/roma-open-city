#include "ROCInteractionComponent.h"

#include "ROCInteractable.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

UROCInteractionComponent::UROCInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

AActor* UROCInteractionComponent::RefreshTarget()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	UWorld* World = GetWorld();

	if (!IsValid(OwnerPawn) || !IsValid(World))
	{
		SetCurrentTarget(nullptr);
		return nullptr;
	}

	const FVector TraceStart = OwnerPawn->GetPawnViewLocation();
	const FVector TraceEnd = TraceStart + (OwnerPawn->GetViewRotation().Vector() * TraceDistance);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ROCInteractionTrace), false);
	QueryParams.AddIgnoredActor(OwnerPawn);

	FHitResult Hit;
	AActor* NewTarget = nullptr;

	if (World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, TraceChannel, QueryParams))
	{
		AActor* HitActor = Hit.GetActor();
		if (IsValidInteractable(HitActor))
		{
			NewTarget = HitActor;
		}
	}

	SetCurrentTarget(NewTarget);
	return CurrentTarget;
}

bool UROCInteractionComponent::TryInteract()
{
	// Re-trace on activation to avoid acting on a stale target after the view moved.
	AActor* Target = RefreshTarget();
	AActor* OwnerActor = GetOwner();

	if (!IsValid(OwnerActor) || !IsValid(Target))
	{
		return false;
	}

	if (!IROCInteractable::Execute_CanInteract(Target, OwnerActor))
	{
		SetCurrentTarget(nullptr);
		return false;
	}

	IROCInteractable::Execute_Interact(Target, OwnerActor);
	return true;
}

bool UROCInteractionComponent::IsValidInteractable(AActor* Candidate) const
{
	if (!IsValid(Candidate) || Candidate == GetOwner())
	{
		return false;
	}

	if (!Candidate->GetClass()->ImplementsInterface(UROCInteractable::StaticClass()))
	{
		return false;
	}

	AActor* OwnerActor = GetOwner();
	return IsValid(OwnerActor) && IROCInteractable::Execute_CanInteract(Candidate, OwnerActor);
}

void UROCInteractionComponent::SetCurrentTarget(AActor* NewTarget)
{
	if (CurrentTarget != NewTarget)
	{
		CurrentTarget = NewTarget;
		OnTargetChanged.Broadcast(CurrentTarget);
	}
}
