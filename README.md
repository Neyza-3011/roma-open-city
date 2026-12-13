# ROMA: OPEN CITY

A PC single-player open-world project set in a fictionalized, original interpretation of Rome, built with Unreal Engine 5 using C++ and Blueprints.

## Current status

**Documentation bootstrap only.** This repository does not yet contain a generated Unreal Engine project, compiled code, 3D assets, or a playable build.

## Product direction

- Platform: Windows PC
- Engine: Unreal Engine 5
- Gameplay: single-player, offline
- Controls: first-person and third-person exploration, driving, interaction, missions, traffic and pedestrians
- Development approach: small, testable milestones; no feature is marked complete without verifiable evidence

## Roadmap

1. **M0 — Project foundation:** create the Unreal project, establish repository conventions and validate a clean build.
2. **M1 — Character controller:** movement, camera modes, interaction trace and basic input.
3. **M2 — City blockout:** one compact, original Rome-inspired district with navigable streets and interiors selected for the vertical slice.
4. **M3 — Vehicle prototype:** enter/exit, driving, camera, collision and reset/recovery.
5. **M4 — Playable vertical slice:** a small district, one mission, basic traffic/pedestrians and a wanted/police prototype.
6. **Later:** persistence, world streaming, content expansion, performance and polish.

## Engineering rules

- Keep gameplay systems modular; avoid a monolithic player class or Blueprint.
- Prefer deterministic, reproducible steps and document Unreal Engine version/toolchain requirements.
- Never commit secrets, credentials, private data or copyrighted assets without appropriate rights.
- Use Git LFS for large binary assets when appropriate; do not commit generated build/intermediate folders.
- Every claimed completion must include build/test evidence. Distinguish implemented from verified.
- Keep the scope to the currently authorized milestone; do not add online multiplayer or unrelated systems.

## Repository layout (planned)

- `Source/` — C++ gameplay modules
- `Content/` — Unreal assets and Blueprints
- `Config/` — project configuration
- `Docs/` — architecture, decisions and verification notes
- `Tests/` — automated or manual test plans

These directories will be introduced with the Unreal project, not fabricated as empty placeholders.
