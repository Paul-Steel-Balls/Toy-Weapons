# Toy Weapons handoff

## Current milestone

Checkpoint 16 adds Vesper's three masks, forecasts and a local Continue slot. Start Starfall Run, watch the next mask before drafting and try the marked counter in round two. Use Save & leave to return to the title. Windows release target is playtest-16.

Latest verified game commit: `103ae725314009cd3e6d91f9b8818e98a64034d9`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Unreal 5.9 editor and Shipping builds passed. Verified the 52-scene capture on RX 7700 XT, reviewed the offline audio checks and inspected the extracted game. See PROGRESS.md for the ZIP digest. Check the private release asset and main before reporting publication.
- Preserve the one local Starfall slot. Saved/SaveGames/Starfall16.sav is a versioned input journal. Automated capture uses a different file. Test journal replay when changing the rules. Read DEVELOPMENT.md before changing the game loop.
- Next check the first mask warning, legibility and whether the player sees Continue. Explore branching upgrades for existing cards. Keep the 9.5 to 10 minute timing and protect the low-reading interface. Physical mouse, speakers, real frame rate, laptop compatibility and player balance still need live play.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
