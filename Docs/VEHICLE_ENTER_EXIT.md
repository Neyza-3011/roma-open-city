# Vehicle Enter/Exit Interaction

## Scope

This follow-up extends the Chaos vehicle pawn with the existing `UROCInteractable` contract. A player character can enter an unoccupied vehicle; while driving, the configured Exit Vehicle action attempts to restore the saved character and controller.

## Editor setup

1. Configure the vehicle Blueprint as described in `Docs/VEHICLE_PROTOTYPE.md`.
2. Assign an Exit Vehicle Input Action (Boolean/digital) to the vehicle Blueprint and map it to F (or another key not used by the character).
3. Assign the character's Interact action to E through the player Blueprint described in `Docs/PLAYER_CHARACTER.md`.
4. Ensure the vehicle's collision blocks the configured Visibility trace channel and is reachable by the character's interaction trace.
5. Test with one local player in PIE.

## State transition

- Entry is allowed only for a valid player character with a PlayerController and an unoccupied vehicle.
- Entry stores the character/controller, hides the character and disables its collision before attempting possession.
- If possession fails, the character is restored and the occupied state is cleared.
- Exit tries three candidate positions (right, left, then behind) and checks the character capsule against the Pawn collision channel.
- If all candidate positions are blocked, exit is rejected and the player remains in the vehicle.
- The vehicle mapping context is removed when the vehicle is unpossessed.

## Acceptance tests

- Interacting with an unoccupied vehicle transfers possession to the vehicle.
- A second entry attempt is rejected while occupied.
- Exit restores character visibility, collision and possession at a clear position.
- A blocked exit does not leave the player hidden or unpossessed.
- Entering/exiting repeatedly does not accumulate the vehicle mapping context.
- Destroying or disabling the vehicle while occupied is not part of this first slice and must not be used as a gameplay action yet.

## Verification status

Source-level implementation only. This branch depends on the Chaos vehicle foundation and the player interaction input integration being merged. It has not been compiled or tested in PIE; verify collision behavior and possession transitions in the local Unreal Editor.
