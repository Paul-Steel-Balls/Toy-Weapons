# Toy Weapons handoff

## Current milestone

Checkpoint 17 adds optional round pauses, clearer scoring, steadier paths and firelight, and a picture control. Choose Starfall Run and Briar. Press T, play 2 and 6 on Luma, Tab, 4 on Sable, Tab, then Space. Repeat on refill. Windows release target is playtest-17.

Latest verified game commit: `647104c934fb88dbba1c13f424a0a91aac9b8847`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Unreal 5.9 editor and Shipping builds passed. Inspected 54-scene capture sets on RX 7700 XT and checked the Windows ZIP at three resolutions. See PROGRESS.md for motion comparisons and the release digest. Verify live main and the private release before reporting publication.
- Keep Saved/SaveGames/Starfall16.sav and its journal version. Saves stay with the installation. Keep automation separate. Read DEVELOPMENT.md before changing the game loop.
- Next isolate sparse paused shimmer, check actual display pacing and observe a first run with round pauses. Compare Briar's 48/48 scripted wins with human timing before adjusting difficulty. Keep the 9.5 to 10 minute active duration. Physical mouse, speakers, display and laptop compatibility still need playtesting.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
