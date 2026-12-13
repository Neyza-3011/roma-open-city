# Rome-Inspired District Blockout

## Purpose

`AROCBlockoutDistrict` generates an original, editable greybox street grid for early traversal and scale tests. It uses Unreal's built-in basic cube mesh only; it does not reproduce a proprietary map or use external assets.

## How to use

1. Compile the C++ project.
2. Open a test level in Unreal Editor.
3. Drag an instance of `ROCBlockoutDistrict` into the level.
4. Adjust Blocks X/Y, Block Size, Road Width, Sidewalk Width, building height range, footprint ratio and random seed in Details.
5. Add a PlayerStart and use the project's configured player GameMode/character when available.
6. Play in Editor and inspect navigation, collision and camera clearance.

## Default scale

- Four blocks per axis.
- Each block is approximately 24 metres between road center lines.
- Roads are approximately 7 metres wide.
- Sidewalks are approximately 1.8 metres wide.
- Building masses vary between approximately 8 and 24 metres tall.

The default 4x4 grid is a small traversal test area, not a finished representation of Rome. Replace or augment the generated masses with original, licensed architecture and authored street layouts during art production.

## Design constraints

- Geometry is generated in `OnConstruction`, so changing settings in the Editor rebuilds the instances.
- Three instanced mesh components reduce actor/component count compared with spawning one actor per building.
- The generator has no runtime Tick and uses a deterministic seed for reproducible layouts.
- Keep generated output as component instances; do not save or commit generated build folders.

## Acceptance tests

- Actor can be placed in an empty level without external assets.
- Changing block counts, block size or road width rebuilds the grid.
- Repeating the same seed produces the same building heights/footprints.
- Roads and sidewalks have collision suitable for a CharacterMovementComponent pawn.
- The editor remains responsive at the configured maximum of 12x12 blocks.
- Player traversal reveals no unintended gaps caused by grid generation.

## Verification status

Source-level implementation only. The generator has not been compiled or visually inspected in the user's Unreal Editor. Collision, basic-mesh asset path and generated appearance must be confirmed locally before treating the blockout as verified.
