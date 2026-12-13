# Player Character Foundation

## Scope

The C++ character provides basic movement, look, jump, sprint, and switching between first-person and third-person cameras. It uses Unreal Enhanced Input. This is a controller foundation, not a finished animation or locomotion system.

## Required Editor setup

1. Compile the project and create a Blueprint subclass of `AROCPlayerCharacter`.
2. Assign a skeletal mesh and compatible animation Blueprint to the character. The native C++ class does not assume a particular licensed mannequin asset.
3. Create an Input Mapping Context and five Input Actions:
   - Move: Value Type `Axis2D`
   - Look: Value Type `Axis2D`
   - Jump: Boolean/digital
   - Sprint: Boolean/digital
   - Toggle View: Boolean/digital
   - Interact: Boolean/digital
4. Map Move to WASD using the appropriate Enhanced Input modifiers so W/S drive the Y axis and A/D drive the X axis.
5. Map Look to mouse X/Y; configure Y inversion to taste.
6. Assign the actions and mapping context to the character Blueprint.
7. Map Interact to E (or another preferred key).
8. Set the Blueprint as the Default Pawn Class in the active GameMode. Ensure the current level uses that GameMode and has a PlayerStart.
9. Test in Play In Editor (PIE).

## Native behavior

- Movement is relative to controller yaw.
- Sprint changes the configured maximum walk speed while held.
- Jump is bound on action start and released on action completion.
- Third-person camera uses a spring arm; first-person camera is attached to the character root.
- Toggle View switches cameras and rotation behavior.
- Interact calls the interaction component, which re-traces the view and validates the target before invoking it.
- The full character mesh is hidden from the owning view in first person; a dedicated first-person arms mesh is not included.
- The mapping context is added when the locally controlled pawn restarts/possesses.

## Acceptance tests

- Character moves forward/back and left/right relative to view yaw.
- Mouse look updates yaw and pitch.
- Jump begins and stops according to the input action.
- Sprint speed applies while held and returns to walk speed on release or cancellation.
- View toggle can be repeated without losing possession or input.
- Input mapping context is applied after possession/restart.
- The character remains grounded/collidable and uses CharacterMovementComponent for movement.

## Verification status

This is source-level implementation only. It has not been compiled with the user's UE 5.9 installation or tested in PIE by this workflow. The input assets, mesh, animation Blueprint, GameMode and level assignment must be configured locally in Unreal Editor.
