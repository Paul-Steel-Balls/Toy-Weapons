# Developer handoff

Read AGENTS.md, PROGRESS.md and KNOWN_ISSUES.md first. Build and launch commands are in README.md.

- Source/ToyWeapons/Seed.h contains fixed-step duel rules, people and both economies. Tests/Rules.cpp exercises this header with MSVC independently of the engine.
- AMakerGameMode selects AMakerHUD on the engine Entry map. Maker.cpp owns the transient scene, instanced geometry, camera, HUD and input. Capture mode is opt-in via -ToyCapture.
- Content/Illuminations contains the four procedural card faces, sky and native Unreal materials. The PNGs are loaded at runtime. Register runtime dependencies and cook all required assets before attempting a distribution build.
- Use the project build and launcher scripts within this permission profile. Never redirect the user profile or change the engine installation.
- No remote was requested. Do not upload project data. Git metadata writes need owner help in this sandbox.
