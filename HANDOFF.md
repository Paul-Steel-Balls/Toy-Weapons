# Toy Weapons handoff

## Current milestone

Checkpoint 12 adds a standalone Windows playtest. Start with Learn as you play. The lesson opens a real duel against Vesper and waits for each action. See README.md for the download.

Latest verified game commit: `da811104e80f0dacce23d3d0ddd170e64570f5a5`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Editor and Windows Shipping builds passed. The warm sun now has the highest forward shading priority. Editor capture with screen messages enabled showed no light conflict. Verified 23 scenes, including the guided opening, loss and restart. Launched the unpacked ZIP at 720p, 900p and 1080p on this PC.
- Preserve the little people and the low-reading approach. Next check the first independent round after Keep playing. Can a fresh player spot a faith threat and save Luma? Review physical controls, actual display timing, speaker playback and laptop compatibility when possible. Continue with character deliveries, civic silhouettes and distinct sounds. See ROADMAP.md.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
