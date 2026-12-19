# Toy Weapons handoff

## Current milestone

Checkpoint 18 connects a card's price to the village and score. Start Starfall Run as Briar and press T. Hover Sweet Rain, play it, then hover Sunfruit. Check the surplus, Pip refund and any star before clicking. After playing Chorus on Sable, return to Luma and hover the spent cards. Windows release target is playtest-18.

Latest verified game commit: `d898d7428927d4cc5806a4b9bc3dd0b4e1877ccb`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Unreal 5.9 editor and Shipping builds passed. Inspected 58-scene capture sets on RX 7700 XT and checked the Windows ZIP at three resolutions. See PROGRESS.md for card tests and the release digest. Verify live main and the public release before reporting publication.
- Keep Saved/SaveGames/Starfall16.sav and its journal version. Saves stay with the installation. Keep automation separate. Read DEVELOPMENT.md before changing the game loop.
- Next watch a player predict Sunfruit before clicking and identify what changed after a rapid sequence. Consider a visible link from timber to the next house and food to the next delivery. Preserve the low-reading hand and both win routes. Check paused shimmer, physical display pacing, speakers, mouse and laptop play. Keep the current balance until more live runs.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The owner confirmed public GitHub distribution. Publish only the reviewed project and its Windows playtest ZIP. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
