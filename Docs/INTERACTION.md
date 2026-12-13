# Interaction System

## Scope

This slice introduces a reusable actor contract and a bounded trace component. It does not bind a key or add a user-interface prompt; those are player-controller integration tasks.

## Runtime contract

- Implement UROCInteractable / IROCInteractable on an actor or Blueprint.
- Implement CanInteract(InteractingActor) to decide whether interaction is currently allowed.
- Implement Interact(InteractingActor) for the action itself.
- Add UROCInteractionComponent to the player pawn/character.
- Call RefreshTarget() when the UI needs to update its prompt.
- Call TryInteract() from the project's interaction input action.

The component traces from the owning pawn's view, ignores the owner, uses a configurable collision channel and distance, validates the interface, and re-checks eligibility immediately before interaction. It does not tick by default.

## Integration requirements

1. Ensure the project module compiles the new files under Source/RomaOpenCity/Gameplay/Interaction/.
2. Add the component to the active player character (native constructor or Blueprint).
3. Bind the project's interaction input action to TryInteract.
4. Bind OnTargetChanged to UI presentation if an interaction prompt is implemented.
5. Ensure target collision blocks the configured trace channel (Visibility by default).

## Acceptance tests (manual, in Unreal Editor)

- A non-interactable actor in the trace does not receive interaction.
- An actor implementing the interface becomes the target only when CanInteract returns true.
- Moving the view off the target clears the target and broadcasts the change once.
- Pressing interact after looking away does not invoke the previously targeted actor.
- An actor that becomes ineligible before activation is not interacted with.
- The owner pawn is never treated as its own target.
- Trace distance and collision channel can be configured per component instance.
- No per-frame component tick is required by the interaction component.

## Verification status

These source files and this test plan are proposed in a GitHub pull request. They are not build-verified until the actual .uproject and module files are present in the repository and a matching Unreal Engine toolchain compiles them. PIE acceptance tests require a local Unreal Editor session.
