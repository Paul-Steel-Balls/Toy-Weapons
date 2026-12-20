# Development reference

Start with AGENTS.md and HANDOFF.md. Git excludes editor binaries, caches and captures. On a new checkout use the matching Unreal installation and Visual Studio toolchain, then rebuild with README.md before launch. If restoring a verified ZIP, extract separately and compare changes before merging. Never overwrite active work.

## Checkpoint procedure

Review the working tree and target branch. Test code and inspect fresh output before committing. Record the tested game commit in HANDOFF.md after the code commit, then commit the updated handoff separately so no file must contain its own commit hash. Use Tools/Continuity.ps1 to compare game paths with the recorded revision. For documentation-only work keep the last tested game hash. Push verified commits to origin/main and compare git rev-parse HEAD with git ls-remote origin refs/heads/main. A verified local ZIP via Tools/Checkpoint.ps1 is the fallback. A source-only clone needs fresh captures before archiving.

## Windows playtest

Build the editor module first and run the README checks. From the project root use the following commands in PowerShell. Choose an unused version for each new archive.

```powershell
.\Tools\Build.ps1 -Target ToyWeapons
.\Tools\Package.ps1
.\Tools\WindowsZip.ps1 -Version 19.2
```

Package runs the installed cooker on Entry, the project materials and engine shapes. The module stages all 27 PNG dependencies. The Windows target uses DirectX 11. Use a clean checkout or review local configuration first. Inspect the stage and notices. WindowsZip excludes staging manifests and checks extracted hashes. Smoke-test the root launcher in Saved/Unpacked-19.2 using -ToyCapture -RenderOffscreen -Unattended -windowed -ResX=1280 -ResY=720 -NoSound -UseFixedTimeStep -FPS=30. Check the actual screenshots in ToyWeapons/Saved. Repeat at 1440x900 and 1920x1080. Confirm the asset digest matches the local archive after release upload.

## Focused checks

For slow software rendering only, -ToyQuickReview with -ToyCapture shortens the wait between screenshots but retains the live time to the next refill. Use a silent run with -UseFixedTimeStep -FPS=10. Verify the chosen adapter in the log. Never assume a machine-specific graphics adapter index. Use normal timing for mix checks. The cooker runs with -nullrhi.

Run Tools/Play.ps1 -Stability and then Tools/MeasureMotion.ps1 in a fresh PowerShell session to sample the village, pause and fast planet at a fixed 60 Hz. Archive Saved/Stability before comparing revisions. Each view uses 12 frames at 1440x900. The central 768x540 crop measures mean luma change, jumps above 18 and opposite consecutive changes both above 8. Count real motion as a confounder and inspect the frames. Check physical display timing separately.

Duel::preview simulates on a copy. Duel::changes compares both worlds before and after a legal play. Give stores the observed result for each card. Journal::restore can rebuild the final round's results without changing the save format. Verify FoodPreview, SunfruitPaid, FaithPaid and RainHistory in sequence. The tests set up a near-full store to exercise surplus and crossing 100 ideas.

Reactions.h observes accepted plays and normal simulation steps. The effects use presentation time. Inspect RainGarden, SunOrchard, VillageStar, SkyScore, RaisingHome, NewHome and NewFollowers. For a silent review use -ToyCapture -ToyReel -UseFixedTimeStep -FPS=24 -NoSound -Unattended -RenderOffscreen -windowed -ResX=1280 -ResY=720. Expect 312 PNGs in ToyWeapons/Saved/Reel. The scenario starts near full food and the first star. Keep captures out of Git.

Verify.ps1 checks all 65 scenes, including the time stop on the exact incoming fire tick at triple speed. Watch LessonSpent, LessonRain, LessonSafe, LessonFaith, LessonVeil, LessonSaved and Finish. The non-rendering tests exercise four opening timings with and without the festival defense.

For founder changes inspect PairReady, PipPower, Pip, PipBloom, StarWings, JunBloom and MiriBloom. Seed.h stores the pair in Duel independently of the used-card flags, so Reprise cannot erase a valid play or trigger a second payout. Journey copies the count only after a win. Maker.cpp maps the three Maker indices to Luma's first three residents.

The Starfall capture sequence runs the Maker selection, Twin Song, two reward choices, a temporary ninth card, a complete three-duel win, loss and reset. Capture seeds only the test run. Ordinary play shuffles skies and rewards. Name each runtime texture in ToyWeapons.Build.cs. The package step checks all 27 PNG files against the Windows manifest because an expanded wildcard had missed new art. Keep the three portraits after the three sky textures in the runtime array, followed by Moth, Nightingale and Owl. Regenerate only mask art with Tools/Illuminate.ps1 -MasksOnly.

Seed.h holds the mask schedule, counter effects and totals. Journal.h replays accepted moves, including multiple plays at a paused tick. Maker.cpp saves after picks, cards, every five simulated seconds and menu actions. Starfall16.sav lives in the game's Saved/SaveGames directory. Automation uses Automation16.sav in its own capture directory. The saved input format is local to this rules version. Verify the replay tests before changing rules, shuffle order or tick scheduling. Use a new version for incompatible changes.

Inspect SunMoth, FoodSafe, BirdSong, SongShield, StarOwl, OwlReply, ContinueRun and Resumed. Verify the last two show a usable Continue button and a paused game on Sable with 2 power and 9 seconds remaining.

## Earlier checks

Checkpoint 11 extends the capture after the mix recording with SpentRain, Wildfire, Grain and Timber. The extra scenes use paused snapshots from the rules. Run captures serially. The fixed recording ends at the original restart. Use both timing modes for portraits. Keep review media under Saved.

Checkpoint 08 adds DoubleVeil.png, Concord.png and Forecast.png to the capture run. Card previews run play on a copy of the live duel. Keep immediate outcomes in the rules layer and do not simulate future ticks on hover.

Checkpoint 07 adds crowd spacing. Route coordinates drive gameplay. Use drawX and drawY for the rendered positions, portrait tracking and cutaways. The approved Git workflow succeeded after restart. Keep using the live branch check below.

Read AGENTS.md, PROGRESS.md and KNOWN_ISSUES.md first. Build and launch commands are in README.md.

- Source/ToyWeapons/Seed.h contains fixed-step duel rules, people and both economies. Tests/Rules.cpp exercises this header with MSVC independently of the engine.
- AMakerGameMode selects AMakerHUD on the engine Entry map. Maker.cpp owns the transient scene, instanced geometry, camera, HUD and input. Capture mode is opt-in via -ToyCapture.
- Content/Illuminations contains the five procedural card faces, sky and native Unreal materials. The PNGs are loaded at runtime. Register runtime dependencies and cook all required assets before attempting a distribution build.
- Use the project build and launcher scripts within this permission profile. Never redirect the user profile or change the engine installation.
- The owner authorized verified project commits to https://github.com/Paul-Steel-Balls/Toy-Weapons on main. Checkpoint 06 (a881ea2, 2026-12-19) is the verified restart baseline. Local main and origin/main matched at resume with a clean working tree. This checkpoint includes timber routes, portrait cutaways and eleven match policies. Check live status before staging. Run Tools/Test.cmd, Tools/Build.ps1, Tools/Play.ps1 -Capture and Tools/Verify.ps1, then review screenshots. If Git or network access is denied, run Tools/Checkpoint.ps1. Keep Binaries, Saved, Intermediate, Builds and DerivedDataCache out of Git.

## Optional least-privilege profile for a future session

Before the Checkpoint 06 push, staging failed with the exact message below.

```text
fatal: Unable to create 'C:/GameDev/ToyWeapons/.git/index.lock': Permission denied
```

The previous workspace protected .git. A supported option, where managed policy permits, is a named Codex permission profile extending :workspace, used only for ToyWeapons. Request the project-specific metadata exception rather than Full Access. Keep hooks and local config read-only. Domain filtering requires the active network proxy. The following is an illustrative profile, not a file installed by the project.

```toml
[features]
network_proxy = true

[permissions.toyweapons]
extends = ":workspace"

[permissions.toyweapons.filesystem]
'C:\GameDev\ToyWeapons\.git' = "write"
'C:\GameDev\ToyWeapons\.git\hooks' = "read"
'C:\GameDev\ToyWeapons\.git\config' = "read"

[permissions.toyweapons.network]
enabled = true

[permissions.toyweapons.network.domains]
"github.com" = "allow"
```

Select the profile for the project when starting a new session. Use the existing authenticated HTTPS remote. Host filtering does not limit which repositories a credential can access. If a dedicated credential is needed, use a repository-scoped credential with only the Git permissions required. No credentials belong in the workspace. Do not disable sandbox protections. This example is untested here. Managed policy can restrict available profiles, and legacy sandbox_mode settings can override profile selection. See [Codex permission profiles](https://learn.chatgpt.com/docs/permissions) and [GitHub fine-grained access](https://docs.github.com/en/authentication/keeping-your-account-and-data-secure/managing-your-personal-access-tokens).
