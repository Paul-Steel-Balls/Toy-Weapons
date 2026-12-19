# Toy Weapons handoff

## Current milestone

Checkpoint 09 establishes continuity and production standards on the Checkpoint 08 game build.

Latest verified game commit: `a94902b1d17036f6ca538a285eadd96264964c89`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- UE 5.9 editor-hosted build passed on Windows with D3D11 RX 7700 XT. Eleven duel policies, eight signal checks and twelve offscreen scenes passed. Checkpoint 08 added card forecasts, double-shield guidance, Concord and restart checks.
- Next implement an original responsive musical phrase and a close-range environmental layer. Compare early and mature towns and both worlds. Verify signal levels, mute and restart. Keep physical listening explicitly pending until performed.
- No owner action. See OWNER_ACTION_REQUIRED.md only for real blockers. Known limitations include portrait overlap, procedural geometry, untested physical mouse and audio, and no packaged build. See KNOWN_ISSUES.md for the UBA workaround.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. Inspect Saved images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
