# Toy Weapons handoff

## Current milestone

Checkpoint 13 teaches the five cards through a live duel. Spend power, see the result, prevent a wildfire, then defend against a faith loss. The standalone Windows game is on the private playtest-13 release. See README.md.

Latest verified game commit: `fcec4027e45b5fd1f60eaf95575e433c79573a37`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Editor and Windows Shipping builds passed. Verified 28 scenes in silent software rendering. Tested four opening delays, the unattended loss, festival plus shield, automatic pause, the finish and replay. See PROGRESS.md. The player was using the graphics card so this pass used the CPU to render.
- The owner reported unclear costs and benefits, a missed wildfire and an unexpected loss while leading on ideas. Keep instructions short and tied to actions. Check whether the first independent round is now understandable. Look for competing panels and make later threats easier to anticipate. Preserve the tiny people. Retest physical controls, speaker playback and actual frame rate when available.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The private playtest ZIP belongs on GitHub Releases. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
