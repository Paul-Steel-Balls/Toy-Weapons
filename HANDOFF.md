# Toy Weapons handoff

## Current milestone

Checkpoint 19 adds field growth, animated construction, villager reactions and a celebration above the scoring world. Test as Briar in Village. T pauses, H hides the interface, then try 2, 6, Tab and 4. The public target is playtest-19 with the Windows 19.2 ZIP.

Latest verified game commit: `e7220be4b4545fbcc3254e5f72892cbaa7b85031`

This identifies the tested gameplay revision. Documentation commits can follow it. Check the current tip with `git log -1 --oneline`, `git status -sb` and `git ls-remote origin refs/heads/main` before publishing. Preserve any local work.

## Status and next action

- Editor and Shipping passed. After an interrupted session we restaged and verified the Windows 19.2 archive. Ignore 19 and 19.1. Checked 65 editor and 65 standalone scenes. See PROGRESS.md for evidence and digest. Check live main and the published asset before reporting availability.
- Keep Saved/SaveGames/Starfall16.sav and its journal version. Saves stay with the installation. Keep automation separate. Read DEVELOPMENT.md before changing the game loop.
- Next observe whether a player can recognize a conversion, a harvest, the next house and a star with the interface hidden. Check small screens, physical input, speakers and frame pacing. Keep the current scoring and timing for comparison.
- No owner action required. Leave local editor settings and launcher formatting untouched. Review local configuration before archiving. Use a clean checkout for continuity and source recovery if the editor added machine-specific settings. The owner confirmed public GitHub distribution. Publish only the reviewed project and its Windows playtest ZIP. Keep generated files out of source history.

## Resume

Read AGENTS.md first. Follow README.md **Build and verify** from the project root, including Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1. Rebuild on a fresh checkout before launching. For mixer review run Tools/Play.ps1 -Capture -Mix, Tools/Verify.ps1 and Tools/VerifyMix.ps1. Inspect Saved/ToyMix.wav, images and the log. Use Tools/Continuity.ps1 before handoff. See DEVELOPMENT.md for recovery.

Source/ToyWeapons/Seed.h owns fixed-step rules. Maker.cpp and Maker.h own the scene, HUD, input and playback. Glass.h synthesizes cues. SeedSong.h generates music and ambience. Tests/Rules.cpp exercises rules and audio outside Unreal. Preserve indirect influence, autonomous people, fair counterplay, both victory routes and readable hand-illustrated miniatures. Keep audio timing independent of simulation. See ROADMAP.md for remaining work.
