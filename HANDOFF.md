# Toy Weapons handoff

## Current milestone

Checkpoint 10 adds original adaptive music, environmental sound and offline mixer review.

Latest verified game commit: `183b900164ff0b588c8c66fdfc8f589c8a68426e`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- UE 5.9 editor-hosted build passed on Windows with D3D11 RX 7700 XT. Eleven policies, eight cues, five score settings, twelve scenes and a stereo master passed. M now mutes music and cues.
- Next improve follow framing in Maker.cpp UpdateView. Reproduce the rear view of Pip in Saved/Citizen.png with -Capture -Mix. Check another worker near farms and a timber route. Preserve simulation timing. Compare fixed and variable captures.
- No owner action. See OWNER_ACTION_REQUIRED.md only for real blockers. Known limitations include portrait overlap, procedural geometry, untested physical mouse and audio, and no packaged build. See KNOWN_ISSUES.md for the UBA workaround.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
