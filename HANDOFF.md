# Toy Weapons handoff

## Current milestone

Checkpoint 15 adds three Starfall founders. Choose Briar and play Sweet Rain with Sunfruit in one round. Follow Pip with J. A third pair unlocks the halo. Windows release target is playtest-15.

Latest verified game commit: `b685d8125c94575dce48ab5ef14f283c6002e41f`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Unreal 5.9 editor and Shipping builds passed. Verified the 44-scene capture on RX 7700 XT, checked audio, then inspected the extracted Windows game at 1280 x 720. See PROGRESS.md for the ZIP digest and release checks. Confirm GitHub main and the release asset before reporting publication.
- Keep duels at 9.5 to 10 minutes and runs near 30 minutes. Check whether new players can discover their friend without reading Help, then test how often they vary their strategy during rest rounds. Inspect physical mouse input, speakers, actual frame rate and the laptop display. Next consider different rival plans and saving between duels. See ROADMAP.md.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
