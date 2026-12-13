# Architecture — ROMA: OPEN CITY

## Current state
This document describes intended boundaries, not implemented code. The repository currently contains documentation only. No Unreal project, C++ module, Blueprint, asset, build, or gameplay system has been verified.

## Runtime boundaries

### Game module and startup
Own project-specific module startup and shared type registration. Keep startup deterministic; avoid doing asset loading or world simulation in module startup.

### Player character and camera
Own movement input, locomotion state and camera mode selection. Use Enhanced Input. Keep interaction logic separate from movement. Camera switching must not spawn duplicate pawns or lose input/possession state.

### Interaction
Define a small interaction contract for usable actors. Use a bounded trace from the active camera and validate the target before invoking interaction. Avoid hard-coded actor-name checks and unrestricted client-style RPC patterns in this offline project.

### Vehicles
Separate vehicle movement/physics from enter/exit orchestration. Enter/exit must manage pawn possession, input context, camera, collision and player placement as one guarded transition. Include a recovery path for overturned or unreachable vehicles.

### Mission state
Represent mission progress as explicit states and objectives, not a single growing collection of booleans. Define success, failure, cancellation and reset behavior. Keep mission logic independent of UI presentation.

### Traffic and pedestrians
Start with a small, bounded prototype. Use explicit spawn/despawn regions and caps. Do not simulate every agent at full fidelity across the whole city. Navigation and collision costs must be profiled before increasing population.

### Police / wanted response
Model wanted level and response state explicitly. Keep detection, escalation, pursuit and disengagement separate. Ensure the player can understand why the state changed; do not make behavior depend on frame-rate-sensitive ad hoc timers.

### Save/load
Use a versioned save schema and stable identifiers for supported persistent actors. Validate loaded data and handle missing/renamed actors. Never serialize transient runtime pointers as durable identity.

### World and district
Use a compact vertical-slice district before expanding the map. Choose world partition/streaming only after the actual map size and content needs justify it. Keep navigation, collision and level boundaries testable.

## Dependency direction
- Player -> interaction interface; not concrete mission/door/vehicle classes.
- Mission system -> objective/interaction events; not UI widgets.
- UI -> reads gameplay state and requests valid actions; it does not own authoritative mission or vehicle state.
- Traffic/pedestrian systems -> world navigation and bounded spawn management.
- Save system -> explicit persistence interfaces; gameplay actors do not directly manipulate save-file internals.

## Quality gates
1. Exact Unreal Engine version and target platform recorded.
2. Clean checkout opens in editor.
3. Development Editor build passes.
4. Core loop tests pass in PIE.
5. Packaged Windows build launches.
6. Performance measured before increasing simulation density.
7. Asset provenance/licensing recorded for external content.

## Non-goals until explicitly approved
- Online multiplayer or networking infrastructure.
- Microtransactions, accounts or backend services.
- Recreating proprietary GTA assets, missions, map data, branding or characters.
- Whole-city content production before the vertical slice is validated.
