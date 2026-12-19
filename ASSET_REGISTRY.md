# Asset registry

All paths below are relative to the project. The project scripts and synthesis are original work in this repository. Generated files live under Content/Illuminations. No external music, samples, character packs or fonts are bundled at this checkpoint.

| Asset | Source and provenance | Rebuild or use |
| --- | --- | --- |
| 0.png, 1.png, 2.png, 3.png, 4.png | Original seeded illustration code in Tools/Illuminate.ps1 | Run in fresh Windows PowerShell. Order is First Fire, Sweet Rain, Star Compass, The Chorus, Moon Veil. |
| 5.png, 6.png, 7.png, 8.png, 9.png, 10.png, 11.png, 12.png, 13.png | Original family illustrations in Tools/Illuminate.ps1 | Sunfruit, Grove, Windmill, Feast, Twin Song, Phoenix, Star Forge, Library, Fireflies. |
| 14.png, 15.png, 16.png, 17.png | Original shared card illustrations in Tools/Illuminate.ps1 | Reprise, Mirror, Eclipse, Comet. |
| 18.png, 19.png, 20.png | Original hooded Maker portraits in Tools/Illuminate.ps1 | Briar, Lyra, Aster. Use -RunOnly to refresh 5 through 20. |
| Sky.png, Halo.png, Sun.png | Original procedural panorama and glow textures in Tools/Sky.ps1 | Run separately. Inspect sky seams and solar exposure. |
| M_Firmament.uasset, M_Lantern.uasset, M_Relief.uasset | Project material graphs from Tools/Materials.py with Unreal nodes and engine default texture | Tools/Bake.ps1 creates missing graphs and preserves existing ones. |
| Globe relief, procedural coastlines and enamel panels | Original mesh and texture generation in Source/ToyWeapons/Maker.cpp | Unreal ProceduralMeshComponent, vertex colors and M_Relief. Panels are generated at runtime. |
| Citizens, houses, landscapes, orbits and effects | Original instancing and animation in Source/ToyWeapons/Maker.cpp | Engine BasicShapes meshes, default shape material and HUD font are Unreal dependencies. Keep engine content under its applicable engine terms. |
| Seed theme and local ambience | Original composition and synthesis in Source/ToyWeapons/SeedSong.h | 24 kHz mono stream. Eight bars, two answers, plucked and bell layers, wind, crackle and rain. Saved/ToyMix.wav is a generated Unreal master for review only. |
| Founder ornaments | Original animated geometry in Source/ToyWeapons/Maker.cpp | Headpieces, wings, sparks and orbit use existing engine shapes and project materials. |
| Moth.png, Nightingale.png, Owl.png | Original vector drawings in Tools/Illuminate.ps1 | Transparent engraved medallions for the draft, countdown and result. |
| Fourteen two-second signals | Original 24 kHz mono synthesis in Source/ToyWeapons/Glass.h | No samples. Fire, rain, compass, chorus, Herald, Vesper, warning, veil, Pip, Jun, Miri and three Vesper masks. Tests/Rules.cpp renders signals in memory. |

Before importing anything, record the exact path, creator, source URL or editable project file, license and commercial redistribution terms, evidence location, attribution and conversion steps. Do not ship assets of uncertain origin. Recheck cooking and attribution before packaging. Review Git LFS before adding large changing binaries. Keep generated review media outside Git.
