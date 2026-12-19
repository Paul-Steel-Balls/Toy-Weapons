# Toy Weapons handoff

## Current milestone

Checkpoint 11 makes the first hearth, worker loads and rescue options visible. It builds on the adaptive music and ambience in Checkpoint 10.

Latest verified game commit: `c4afc4cb0df40c30e7f364d6ec4f0408d6149312`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- UE 5.9 editor-hosted build passed on Windows with D3D11 RX 7700 XT. Eleven policies, eight cues, five score settings, sixteen scenes at fixed and variable timing and a stereo master passed. Pip faces the camera in both test runs. Sol carries a grain basket and Rio carries tied timber. The first light and rescue prompts echo card art above the hearth.
- Next follow Sol and Rio through a complete pickup, turn and delivery at 1x and 3x. Check for sliding, plants crossing the load, and hands losing contact. Add a visible handoff and distinct grain and wood sounds at the actual delivery. Keep social timing unchanged. Then review the rules panel and crowded HUD at 720p and 1080p.
- No owner action. See OWNER_ACTION_REQUIRED.md only for real blockers. Known limitations include portrait overlap, procedural geometry, untested physical mouse and audio, and no packaged build. See KNOWN_ISSUES.md for the UBA workaround.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
