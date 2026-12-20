# Known issues

- Reactions can finish while the player watches another world. Try Village for the clearest view. Close portraits omit large effects to protect the face. Continue restores the simulation and spent results without replaying celebrations.

- Card results show immediate changes. Resource movement after the play still requires watching deliveries and construction. The guided lesson retains its own prompts. Live feedback on the new hand and the smallest text at laptop size is pending.

- Some edges can still shimmer. In the fixed-time sample, rapid changes were less common in motion and slightly more common during pause. Check real display behavior separately. Fine renders at 125% per dimension and can cost performance. Picture and automatic pause settings last for the session.
- Briar with immediate Rain, Sunfruit and away Chorus won every tested seed in a 48-run trial. Check difficulty with players before changing power costs.

- Starfall has a single local slot per installation. There is no network sync or save migration. Continue restores the world and play state at 1x, paused. Camera, sound and speed preferences are session settings. An abrupt exit can lose time since the last autosave. The new slot uses version-specific deterministic replay. A fresh computer and different CPUs have not been checked.

- The old index.lock problem is resolved for approved commands. GitHub confirmed d9c1669. Use verified ZIPs per owner direction. No owner action pending.
- Blender absent from PATH, standard installation directories and uninstall records. Use procedural art until located.
- UE 5.9 default UBT launch rotates %LOCALAPPDATA%\UnrealBuildTool\Trace.uba before log setup. Log.BackupLogFile threw UnauthorizedAccessException (0xe0434352). The prior Log.txt predates this run. An explicit -Session GUID avoids rotating the trace. UE still pre-creates UBA even with -NoUBA. Its Init rejects recursive sessions. Tools/Build.ps1 checks for the specific post-export failure and executes the fresh -WriteOutdatedActions graph using MSVC in dependency order. Check the final script exit code. Do not use direct Build.bat here.
- Smoke launch triggered an AutoSDK validation subprocess with the same trace failure. Use multiprocess launch to avoid redundant validation. Initial offscreen run reported integrated graphics. Verify GPU in game log before judging performance.
- No system changes. Bundled net10.0 runtime 10.0.7, VS 14.50.35741 and SDK 10.0.26100.0 match this engine. CPU 7800X3D, Windows 11 26H2, 32 GB, RX 7700 XT 12 GB and 442 GB free checked.

## Follow-up

- Starfall keeps its state in memory. Leaving for the menu or quitting ends the run. Vesper still uses the five basic cards. The four skies change starting conditions on the existing pair of worlds. Maker balance, physical input and pacing need player testing. Auto-pauses and time spent choosing rewards extend wall-clock time.

- The original exception no longer prevents compilation using the wrapper. The ordinary unmodified engine entry point still attempts shared trace rotation. The project script's export log contains a handled UBA failure even on good builds. Rely on the final process result and the in-engine checks.
- The first DirectX 12 offscreen test reported D3D12CreateDevice 0x887A0005. DirectX 11 repeatedly created the device on the AMD Radeon RX 7700 XT. No driver changes needed to play. The project DDC is writable. The engine warns the filesystem backend is deprecated.
- The unsigned Windows ZIP ran here. A fresh laptop, prerequisites and actual presentation speed are unverified. Keep every extracted folder beside the launcher. A machine without the Microsoft Visual C++ x64 runtime may need it. Default capture is silent. -Capture -Mix records the offline master using fixed time. Physical speakers, headphones and mouse remain untested. The sampled portraits now show faces. Plants can cover feet at the field edge. Inspect camera turns, cargo intersections and foot contact in motion. The field and street views still use simple geometry.
- In a free match, the automatic fire pause remains in effect after Sweet Rain until Resume or Space. Other events can still move quickly at 3x. Check warning readability on small displays. Software captures can validate interface layout but cannot certify play speed.
- The editor can write machine-specific configuration to DefaultEngine.ini. Keep those changes out of Git and source archives. A local difference intentionally causes Tools/Continuity.ps1 to flag the checkout. Run the check on a clean copy of the same commit too.
- Expect occasional building intersections and camera occlusion. Hand-authored citizen motion uses a simple steering model without full navigation or a skeleton. The linked world lighting cycle, geometry and UI are early art direction. Eras, mass populations, migration and networking are future scope.
