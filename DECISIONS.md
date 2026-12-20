# Decisions

- Checkpoint 19 uses separate visual timers for fields, timber, individual allegiance changes, ideas and scoring. Animations finish while planning is paused. Keep the existing economics, rules and deterministic journal. Read the actual result on each planet, especially when an effect is blocked.

- Checkpoint 18 keeps the result beside the hand so a player can look in the same place before and after a play. Pair every symbol with a number and a name. Preserve the actual trade across later actions, switches and local resume. Use the last play per card until refill. Leave costs, timing and simulation unchanged.
- Reference study. [Hearthstone](https://hearthstone.wiki.gg/wiki/Mana) connects a price to its currency with a shared crystal. [Mega Crit](https://arstechnica.com/video/watch/war-stories-slay-the-spire-war-stories/) describes revealing intent to support decisions in Slay the Spire. [Digimon Alysion](https://www.digimon-alysion.com/en/faq/02.php) moves a shared memory counter by the cost. Here the equivalent is a live preview, a matching power diamond and movement toward affected counters. The games have different economies.

- Checkpoint 17 keeps simulation time and scoring stable. Offer a pause on every refill so a player can plan without watching a timer. Keep the goal visible above the score.
- Choose native resolution with quality 5 FXAA on Windows DX11 after comparing motion in the same scenes. Separate paths from the paving and soften the hearth pulse. Fine at 125% is optional because it increases pixel work and did not consistently improve motion.

- Checkpoint 16 gives Vesper three visible strategies with a fixed cost and a response in every starting hand. Counters use regular targeting. A preview can switch worlds but cannot spend a card. Repeating one player strategy lost the seeded final duel. Saving Twin Song for the Nightingale's rounds changed the result.
- A half-hour run warrants a local resume point. Replay accepted inputs from a seed instead of serializing engine state. Keep one versioned slot, validate before restoring, pause on return and isolate automation. Future rule changes require compatibility testing before reusing this version.

- Checkpoint 15 links card mastery to the villagers the owner liked watching. Use one existing founder per Maker, leave work and allegiance autonomous and let the player discover the pair directly in the hand. A two-round rest makes room for other choices. The visual upgrades carry forward without multiplying the bonus. Keep the standalone lesson and duel rules stable for comparison.

- Checkpoint 14 follows the owner's 8 to 10 minute preference. Keep a 30-second cadence and replace sudden endings in long duels with additive stars. Keep the original short rules under Quick duel. Maker-specific signatures and rewards let players specialize while retaining universal fire and faith defenses. Temporary shared cards introduce decisions during longer duels. Keep the run in memory for this playtest.

- Checkpoint 13 follows a playtest where leading on ideas made a faith loss confusing. Show the winning measure, thresholds and both totals. Teach the actual threat with one festival and one shield. Keep the three-power economy and rival unchanged. Auto-pause an incoming wildfire so the warning is usable even at 3x. Calculate card feedback from the actual town before and after the action so capped food and reduced ideas remain honest.

- Checkpoint 12 pairs the existing card illustrations with one instruction at a time. Keep strategy and keyboard details in optional help. Run the lesson inside the real duel so choices persist. Use a unique forward priority for each directional light and keep engine messages visible during editor verification. Distribute the Windows playtest as a private release asset to keep compiled files out of source history.

- 2026-12-19. The complete owner brief supersedes placeholders. Use 5.9.0 CL 61469031. Never edit the engine installation for this project.
- Begin with a deterministic fixed-step simulation, two permanent settlements, and a common intervention command for both Makers. Keep simulation data free of UObject references to enable fast offline testing and later replay.
- Treat the planets as miniature hand-crafted globes. Use an indigo sky, honey lights, enamel roofs and illustrated celestial cards. Prioritize readable citizens at the hearth.
- Git LFS 3.8.1 is present. Defer LFS tracking for small reproducible art until large source models or baked binary assets warrant it.

- DirectX 12 failed device creation (0x887A0005) before falling back to integrated graphics offscreen. Tools/Play.ps1 selects DirectX 11. Multiple 1440x900 test runs confirmed creation on RX 7700 XT. This rules out relying on Nanite or hardware Lumen for the first pass. Use dynamic lights and instanced geometry.
- A system-wide clock at 20 Hz lets both Makers intervene between orbital returns. An explicit eight-second grace period permits rescue. It also lets Vesper claim credit when the player sets an unsafe fire.
- A second safe fire became a festival after simulation showed that the original follower yields could not sustain Concord. Increase to 7 followers. Reward self-direction with an invention bonus at four houses with no dependence.
- Native Unreal materials are generated by an editor Python commandlet. Windows PowerShell draws the illustrated cards and procedural sky. Runtime C++ builds moving geometry from engine primitives. This keeps art production available without Blender.
- The project-local build wrapper uses the engine's action export. The standard UBA route requires a writable shared trace. Do not change global permissions, drivers, UBT or the .NET installation.

- The second camera pass uses a lower system angle, aphelion labels above the towns and eased travel with lift on long crossings. The previous high angle left the orbits hard to see. Burned-out campfire highlights and overlap between world labels and buildings required reducing the additive glow and lifting the labels.
- Instanced batches for the sky and orbital tracks are submitted once. The HUD samples game tick deltas in offscreen capture mode. These measurements do not represent presented frame rates or GPU timings.
- Vesper's opening interference has a three-second warning so that preparing for a gift and taking credit for a rescue can compete. Tests check that early rain preserves the incoming gift and awards its credit to the correct Maker.

- 2026-12-19. Local main and origin/main both resolve to ce187c7, matching the owner's reported upload to Paul-Steel-Balls/Toy-Weapons. The active session remains unable to create .git/index.lock. No new commit or push from this session. LFS 3.8.1 has no tracked files. The largest asset, Sky.png, is about 3.27 MB and is generated locally. Keep current small assets in Git. Review LFS before importing large changing Blender, texture, audio or map binaries.
- Moon Veil costs one power. It blocks the two Makers symmetrically for the remaining orbit. Social belief changes continue. The defender can wait for a revealed Chorus, shield Luma and waste the committed power, or leave the world open for a later conversion of their own. Physical benefits of rain and fire survive the shield.

- Checkpoint 06 routes citizens traveling to and from the timber terraces through paired waypoints beside the central observatory. Hide overhead festival strings only in the tracked citizen's settlement during portrait mode and raise their anchors in normal views. This reduces obstruction without changing city progression.
- Changing walking time changed social encounters. The previous repeated festival opening lost its Concord win. Keep routing and victory thresholds intact. Added two response policies that wait for rival intervention and direct festivals where at least six residents can be converted. They win Concord on returns eight and six. Keep the original failed policy for comparison.
- The owner requested a clean restart handoff at this checkpoint. No permissions were changed. Prefer a custom permission profile extending the workspace sandbox, allowing writes to only this repository's Git metadata and proxy-filtered HTTPS to github.com. Existing policy is managed and may require an administrator. Keep the verified ZIP workflow when that profile is unavailable.

- Visual verification caught the new path crossing a tower even though automated pixel checks passed. In citizen follow mode the renderer now checks the camera-to-face segment in planet-local coordinates and cuts away obstructing trees, towers, galleries and mill sails. A tower's foundation stays in place. The simulation and house count remain unchanged. Inspect other viewpoints for transient popping during travel.

- Checkpoint 07 separates visible body spacing from route timing because earlier route changes altered conversion outcomes. Six fixed-step separation passes keep hoods apart around a 43-unit hearth radius. Interpolate the same positions for cutaways and camera targeting. This approximation can still slide under heavy crowding.

- Checkpoint 08 uses a copy of the duel for card previews. Applying the same play function handles conversion caps, grain storage, rescue, shields and dependence without maintaining another rules engine. Report immediate outcomes only. Both Concord thresholds use the same margin in victory checks and warnings. Keep double shielding, the resulting victory and restart as separate rendered checks.

- Checkpoint 11 keeps navigation, conversion and costs intact. Ease the tracked citizen's visible turn and follow their rendered gaze. Use the same card image on the hand and hearth so a new player can connect the two. Report spent cards and missing power before suggesting a rescue. An orbit refresh coinciding with the final burn tick is too late because the town advances first.

- Checkpoint 09 records a verified game hash separately from later handoff-only commits. The continuity check detects missing documents, missing asset names and game changes since that revision. It cannot validate artistic quality, license terms or a remote push. Use the review standards and live Git checks too.

- Checkpoint 10 generates 50 ms blocks targeting 200 ms queued. The separate audio clock preserves pitch at triple speed. Unreal deterministic audio alone rendered 835 seconds for 52 seconds of gameplay. Use -UseFixedTimeStep -FPS=30 with -DeterministicAudio for mixer review only. VerifyMix checks duration, peak and mute timing.
