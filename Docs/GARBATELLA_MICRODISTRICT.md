# Garbatella microdistrict blockout (M2)

## Reference location

The first playable greybox uses the area around **Piazza Benedetto Brin, Garbatella, Rome** as an urban-form reference. Roma Capitale's civic museums document a Garbatella urban-history route that includes residential typologies and the relationship with the Ostiense area.

- Google Maps search: https://www.google.com/maps/search/?api=1&query=Piazza+Benedetto+Brin%2C+Roma
- Google Maps Street View entry point (availability depends on imagery coverage): https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=41.8622%2C12.4822
- Roma Capitale / Musei in Comune educational catalogue: https://www.museiincomuneroma.it/sites/default/files/f_file/Catalogo%20Didattica_2022_interattivo_ok.pdf#page=124

The layout is an **original gameplay blockout**, not a survey-accurate replica. Use Maps and Street View for human observation of street width, low-rise building scale, sidewalks, frontage rhythm and the relationship between the small square and surrounding streets. Do not copy Google imagery, map tiles, 3D assets, or proprietary data into the game.

## Implemented source

The C++ actor AROCGarbatellaMicroDistrict creates a compact greybox using Unreal's built-in cube mesh and instanced static meshes:
- one primary street and one crossing street;
- raised sidewalk slabs and a small piazza-like paved space;
- low-rise residential building masses;
- simple facade windows and entrance doors;
- collision on road, pavement and building masses; no collision on facade details.

This is placeholder geometry only. It does not yet include photorealistic materials, terrain, traffic, parked cars, pedestrians, interiors, signage, exact surveyed dimensions, or a ready-made .umap level.

## Add it to the editor

1. Close Unreal Editor.
2. Pull the PR's merged changes into the local main branch.
3. Ensure Visual Studio's Unreal C++ toolchain and the .NET Framework SDK component required by the installed UE 5.9 build tools are installed.
4. Right-click RomaOpenCity.uproject in File Explorer and choose Generate Visual Studio project files (if the option is available).
5. Open RomaOpenCity.sln in Visual Studio.
6. Select Development Editor and Win64; build the RomaOpenCityEditor target.
7. Open the .uproject. In Content Drawer, look for C++ Classes > RomaOpenCity > World.
8. Drag ROCGarbatellaMicroDistrict into a level. Set its location to (0,0,0). Place a PlayerStart near the main street, add a light source and sky if the level has none, then press Play.
9. If the class does not appear, use the Output Log and build output to fix the first compile error before proceeding.

Do not mark this milestone verified until the module builds and the actor is visible and traversable in Play-in-Editor (PIE).
