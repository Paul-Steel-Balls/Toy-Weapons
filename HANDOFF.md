# Toy Weapons handoff

## Current milestone

Checkpoint 14 adds Starfall Run, three Makers, 13 new cards and the longer star-scored duel. Start Starfall Run for the new experience. The private Windows release is playtest-14.

Latest verified game commit: `9ea0acc1c7f79b92efff632f466626b9ed9fda18`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- UE 5.9 editor and Shipping builds passed. Tested 37 scenes including a complete run and a loss reset. Confirmed RX 7700 XT in the editor log. The first package missed new art because an old target receipt cached the expanded wildcard. Rebuilt both targets with explicit paths, verified 24 staged textures, extracted the ZIP and inspected the corrected screens.
- The owner picked 8 to 10 minutes at 1x and about half an hour per run. Respect reading preferences. Check the first real run, how the player notices stars, how often they use temporary cards and how to recover when behind. Next evaluate Aster's faith defense and in-run saving. Keep Quick duel available. See PROGRESS.md, GAME_DESIGN.md and KNOWN_ISSUES.md.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
