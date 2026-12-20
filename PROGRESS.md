# Progress | 2026-12-19

## Checkpoint 19 - Living harvest

Game revision e7220be4b4545fbcc3254e5f72892cbaa7b85031. Windows 19.2 ZIP SHA-256 e39fd769858f0f9fd339f22fc07d35907179028062f2272cea5d4a95195a18fc.

- The rules suite passed including two-world scoring, overlapping gifts, shielded followers, 366 legal card outcomes and 96 journeys. The editor and Shipping builds passed on UE 5.9. Inspected scenes with and without the HUD. Moved the harvest result and star to keep both visible. Stereo mix 52.01 seconds at 48 kHz, peak 2654.
- After an interrupted session the 19.1 ZIP was unreadable and the staged executable failed comparison. Git objects verified. Restaged from the compiled game. Use only 19.2 for release. Verified 27 textures, all 20 archive files, 65 editor scenes at 1440x900 and 65 packaged scenes at 1280x720. The separate silent reel exported 312 frames. Defer other physical display and laptop checks.
- The release keeps all saved user runs and machine-local settings outside Git. Confirm the published asset digest and live branch and tag before reporting success.

## Checkpoint 18 - Cards and resources

Game revision d898d7428927d4cc5806a4b9bc3dd0b4e1877ccb. Windows ZIP SHA-256 74f06cd3aa10b7cc99acce119dd8f29162fde96cd2c2a6391b5974ee3980369a.

- The owner and a second player reported winning with Briar but losing sight of resource changes. Moved feedback to the hand and made each spent card inspectable. The owner confirmed intentional public access to the project and its game downloads.
- The rules suite passed. Tested 366 legal combinations across 18 card types, both targets, three Makers and four starting food values. Covered free cards, surplus, rival ideas, founder bonuses, power, score, saved history and clearing on refill. No rules or file format changes.
- Unreal 5.9 editor and Shipping passed. RX 7700 XT scene and input checks passed. Reviewed the preview and result at 36 food and 87 ideas. Sunfruit gave 4 stored food, 20 ideas and a star. Checked the Sable result after switching back, then inspected Rain again. Stereo mix 52.01 seconds at 48 kHz, peak 2654.
- Verified 27 staged textures and 20 ZIP files. Packaged copies produced 58 scenes at 1280x720, 1440x900 and 1920x1080. Check live main, tag and release digest after publishing. The gameplay captures use scripted input and still need human readability review.

## Checkpoint 17 - Picture and pace

Game revision 647104c934fb88dbba1c13f424a0a91aac9b8847. Windows ZIP SHA-256 a376971cf1bc65c3bf26a5921c6ce8e05200a4ef07be1e31dfe765ccab269449.

- UE 5.9 editor and Shipping passed. Verified 27 textures and 20 archive files. Extracted game exited cleanly with 54 scenes each at 1280x720, 1440x900 and 1920x1080. Reviewed the pause and picture controls. Automated input checked the exact refill at 3x, paused card play, resume and picture toggle. Offline mix 52.01 s stereo, peak 2654. Rules and audio checks passed.
- RX 7700 XT fixed-time sample before and after the full change. Village 1x rapid brightness reversals fell from 97,898 to 26,517, planet 3x from 59,415 to 34,651. Paused rose from 30 to 389 in 4,147,200 observations. Mean absolute changes fell from 2.668 to 1.615, 2.252 to 1.835 and 0.360 to 0.128 respectively. This measures motion as well as shimmer. No displayed frame rate or physical monitor result inferred.
- Temporary strategy test used seeds 0 through 47, the first choice each draft, Rain and Sunfruit at home then Chorus away at tick zero and every refill. All 48 runs won three duels. Also tested adding Veil at home or away where possible, 432 duels in total. Review balance with human timing.

## Checkpoint 16 - Masks and Continue

Game revision 103ae725314009cd3e6d91f9b8818e98a64034d9. Windows ZIP SHA-256 de227122333db85d99f2361dc59e41e551b0e635b1a70f2b0bfc11a474599a9e.

- Three Vesper masks shuffled across 96 seeded journeys. Guarded examples changed the Moth from 16 ideas to zero, Nightingale from eight followers to four and Owl from 22 ideas to 12. Exercised nine Maker and mask combinations, 12 timed policies, four mixed Aster games, the original 11 quick policies and three timed responses on seed 63. A player using Twin Song on mask rounds won the last duel 7 to 5. Playing it in every round after the opening lost 4 to 6. These are deterministic examples, not general balance evidence.
- Local journal tests restored simulated play during all three duels and at reward choices. Invalid moves, headers, sizes, draft slots and finished games were rejected. Scripted disk reload used only the automation file. The title reloaded the save, Continue restored 2 power and an active countdown on Sable, and defeat cleared the slot.
- Unreal 5.9 editor and Shipping targets passed. A local editor listener had attempted to start during capture despite the plugin flag. Added offscreen process settings to leave that listener inactive. Verified 52 scenes on the RX 7700 XT including three counters. The offline opening mix ran 52.01 seconds at 48 kHz stereo, peak 2654 and 2.01 seconds of quiet. All 14 cue and five score tests passed. Actual speaker response to the new signals remains untested.
- Verified all 27 runtime textures in the manifest and 20 extracted files. The Windows launcher captured 52 scenes at each of 1280 x 720, 1440 x 900 and 1920 x 1080 and exited successfully. Check live interaction, sound and presentation performance separately.

## Checkpoint 15 - Village friends

Game revision b685d8125c94575dce48ab5ef14f283c6002e41f. Windows ZIP SHA-256 e2057a5bb797b4049802298e73fdfbf45a44958a8db3bdebb7187e3140ba4257.

- The three named villagers stay autonomous. A pair played in either order earns the bonus. Two rounds of rest keep the hand open to other choices. Visual growth carries through a won duel. The test covers both orders, invalid plays, rival actions, crossing a refill, Reprise, rest, forecasts and run reset.
- Simulated 12 repeated pair policies across four skies, 4 mixed Aster games, 96 seeded journeys and 11 quick policies. Aster lost 4/4 with Forge and Compass alone. Using Chorus, Forge and Veil between shield rounds won 4/4 in the mixed test. These are deterministic examples, not a player win rate.
- Editor and Shipping built. At 1440 x 900 on the RX 7700 XT, reviewed the combo receipt, follow action, wings, halos and crowded village. Cleared sightlines through the crowd and let the Miri test wait for timber deliveries. An editor-only control listener conflicted on port 8000. Disabled that plugin for offscreen capture and smoke tests. All 44 scene checks passed on rerun.
- Eleven sound signals and five score scenes passed. The 52.01 s offline mix peaked at 2654 with 2.01 s of quiet around mute. It covers the opening sequence, before the new signals. Speaker playback and physical input remain unverified.
- Verified 24 textures staged. The extracted 20-file Windows build captured 44 scenes at 1280 x 720 and exited successfully. This checks startup and scripted play. It does not establish real display performance, laptop compatibility or player balance.

## Checkpoint 14 - Starfall Run

The owner wanted themed gods, more card variety and 8 to 10 minutes per duel. The long rules count stars from both ideas and faith. The original five cards stay in every hand. There are nine Maker cards plus four shared cards. A run starts with a signature and offers a choice of three after each of the first two wins. A borrowed card appears every third round.

The simulation covered 96 seeded journeys and 12 timed matches across three Makers and four skies. Nine ended at 570 simulation seconds, three at 600. Extra testing retained eleven short policies, eight audio signals and five music situations. A repeated passive harvest strategy struggled at the food cap. Overflow now produces ideas. The scripted forge-only strategy still lost when Vesper collected faith stars. These are specific scenarios, not a balance verdict.

UE 5.9 compiled both targets. RX 7700 XT editor capture passed 37 scene checks, including the guided duel, 3x warning pause, Maker selection, two rewards, nine-card hand, full victory and run loss. The offline stereo master check passed at 48 kHz, 52.01 s and peak 2654. Reviewed the new screens. The first standalone build rendered empty cards despite loading the interface. Set it aside under Saved/Pass14. Explicit runtime paths and a manifest check fixed the omission. Confirmed all 24 textures, verified 20 extracted files and reviewed the corrected 1280x720 game. Physical input, listening and wall-clock pacing remain player checks. The timing simulations exclude pauses.

Windows ZIP SHA-256 `008f70279da625a7edaf62a40db319e8080f6a32d41ffa58ce83d58b6e24e52e`.

## Checkpoint 13 - show the trade and the danger

Game fcec402. The previous lesson could end with a faith defeat despite leading on ideas. With 0, 30, 90 and 140 elapsed ticks before The Chorus, waiting led to a loss. The second fire on safe Luma drew seven people back and Moon Veil protected them. The guided defense now hands over a fresh hand with three power. No changes to the rival or card prices.

Eleven policies, eight audio cues and five score scenes passed. Editor capture used the Microsoft Basic Render Driver at 1440x900 with reduced 3D quality and a full resolution interface. The first short recording attempted the double ward before the next refill. Restored the live round interval for that part of the test. All 28 screenshots passed including the real triple-speed fire pause, unavailable rain, the rescue and the guided finish. Compared Lesson, LessonRain and Finish with Checkpoint 12. The starting power label now includes the cap and refill amount. The fire warning includes where, when and a response. The result shows the winning score and a replay lesson option. Verify comprehension with a first-time player.

The 20-file Windows archive was extracted and compared byte for byte. SHA-256 `eedc51bedfeda90043d49975046c4ee89ad0fcf8210cdf2a6dc4f386a766d7ca`. No physical input, speaker, laptop or displayed frame rate claims. This was a silent software run.

## Checkpoint 12 - the playable Windows duel

Game da81110 passed the editor and Shipping builds. Eleven match policies, eight cue tests and five score settings passed. The stereo mixer check covered 52.01 seconds at 48 kHz including 2.01 seconds muted. The 1440x900 editor capture on the RX 7700 XT exercised lesson targets, a blocked card, a Vesper Concord finish and replay. All 23 scene checks passed with screen messages enabled. The reported competing directional lights warning was absent. Primary and fill priorities are 3, 2 and 1.

Compared Village and Planet against Saved/Pass12/Before. The two old corner shortcuts listed 14 commands. The guided opening shows just Skip lesson in those corners. The nine action hints run from two to five words, counting 300 as one. The world marker and matching card carry the first step. Inspect legibility of small secondary text and how quickly people notice a rival threat when the lesson lets go.

The 248,215,350-byte ZIP verified all 20 extracted files against the stage. The extracted launcher exited successfully with 23 images each at 1280x720, 1440x900 and 1920x1080. Reviewed title, guided steps, hover, warnings, results and the new planetary relief across these sets. The packaging test was offscreen and silent. Physical input, speaker balance, presented performance, fresh-player comprehension and the laptop remain unverified.

Windows ZIP SHA-256 `9cf350aaa483fd8341f231fc4f90adc7c255f8617c220cdbf416aff664f2cf23`.

## Playable checkpoint 01 - The Last Seed

Use Play Toy Weapons.cmd. This is a Windows editor-hosted game for the verified local UE 5.9.0 installation. All game code, guides, source art generators and assets are in the workspace.

Implemented two moving inhabited globes, sun, Herald clock and four camera distances. The two settlements have animated bipedal citizens, gathering, food, timber, homes, farms, lanterns, a windmill, a timed day/night light cycle and architectural stages. Follow a named person with C. Friends can share belief after repeated meetings. Both Makers use the same power cap, four illustrated interventions and victory rules. Vesper acts independently and can respond to fire. G opens instructions. Chimes are synthesized in C++.

## Validation

- UE 5.9.0 CL 61469031 compiled and linked the editor module via the project-local executor. A second build found zero remaining actions. No changes to the engine, permissions, or drivers.
- DirectX 11 log confirmed D3D device creation on Radeon RX 7700 XT. Offscreen run exited 0. No engine errors found by Tools/Verify.ps1.
- In-engine synthetic key events gave fire, selected street view and rescued Luma from a later rival wildfire. Tools/Verify.ps1 checked seven 1440x900 captures. Visually inspected screenshots under Saved (Village, Hearth, Planet, System, City, Citizen, Sable). The scripted run jumps ahead between views.
- Tools/Test.cmd passed eight deterministic policies and assertions covering economy, rescue, damage, friendships, conversion, rival reactions and terminal state. Invention and Concord both won by the eighth return under different policies. This is initial viability evidence. More balance testing is needed.
- Initial commit cace8f0 confirmed. Git metadata remains read-only in this session. Continue to use Tools/Checkpoint.ps1 per owner direction. No owner action needed.

## Next

Address building overlaps, people crossing structures and citizen camera occlusion. Show a warning when a Maker is one orbit from Concord. Profile static geometry and separate the presentation from the simulation host. Listen to chimes, exercise mouse input, and evaluate standalone packaging once the editor-hosted experience is polished.


## Checkpoint 02 - The observatory

Compared seven views at 1440x900. Lowered the orbital camera, replaced orbital dots with marked tracks, added the sun texture and nebula, cached static geometry, adjusted the glow and moved labels off settlements. Added open building plots, Luma bell roofs, Sable domes, an armillary observatory, detailed card borders, blinking, head turns and raised arms. Current capture reveals observatory and follow-view cropping. The next pass addresses those and integrates the new tested Glass.h sound generator.

## Checkpoint 03 - Omens

Added a committed three-second warning for Vesper's opening interference, a Concord warning, animated card focus, a close-up Oracle capture, different effects for Chorus and Compass and seven generated audio cues. Refined arm motion, mouths and city camera. Tools/Test.cmd verifies the early-rain response, both victory paths, friendship rules and signal peak/decay. Eight offscreen checks passed, including the live key path for rain and fire. Offscreen tick median 2.00 ms, p95 2.46 ms in this run. These are not display performance numbers. Audio output is unverified. The latest Oracle shot shows a readable Star Compass and timing warning. The follow camera can still show a citizen's back. Improve character readability in this view.

## Checkpoint 04 - Moon Veil

Local main and origin/main resolve to ce187c7. No subsequent push possible because Git staging cannot create .git/index.lock. The original project brief was compared with the opening of AGENTS.md and matches in full. OWNER_ACTION_REQUIRED.md is empty.

Moon Veil shields either world for the remainder of an orbit for one power. The fifth illustration and a descending glass cue are integrated. Tests cover both Makers, the shield expiring and a committed Chorus being absorbed. Nine deterministic policies and eight synthesized signals passed. The offscreen game created its D3D11 device on the RX 7700 XT, exited 0 and passed nine scene checks. Inspected the enlarged card, the shield ring and HUD. The follow view shows more of Pip's face but a lamp overlaps the shoulder and the Oracle capture's notification overlaps the enlarged card as it retracts.

## Checkpoint 05 - Lantern galleries

Covered walkways, festival lights, flowering orchards and neighboring friends' gestures are in the game. The Oracle preview now displays the raised Moon Veil with its rule line clear. Rechecked all nine rendered views. Lamp lowering helps the follow shot but festival wires can still cross the subject. The ZIP tool now checks capture freshness, runs both validation suites and compares extracted bytes against the workspace using SHA-256.

## Checkpoint 06 - restart handoff, 2026-12-19

The owner requested a stop here to restart Codex. Current working tree is the authoritative local checkpoint, ahead of the last observed GitHub state ce187c7. Do not discard uncommitted files. Review branch, status and permissions before publishing. Git staging still failed with "fatal: Unable to create 'C:/GameDev/ToyWeapons/.git/index.lock': Permission denied". No push attempted. Profile guidance is in DEVELOPMENT.md. The owner authorized ZIP fallback. OWNER_ACTION_REQUIRED.md is empty.

- Added paired waypoints for both timber supply routes. Raised festival lanterns and introduced a portrait-only cutaway for occluding structures. The first render showed a roof filling the view. After the fix I inspected Citizen.png and City.png again. Pip is visible with the supply parcel, and the observatory remains intact in the village view.
- UE 5.9.0 editor module rebuilt and linked. DirectX 11 created its device on the RX 7700 XT. The final capture run exited 0, all nine 1440x900 scene checks passed, and the game log contained no errors. Offscreen tick delta median 2.03 ms, p95 2.51 ms across 17,953 samples. These are not GPU timings. No physical mouse or speaker test.
- Eleven deterministic match policies and eight generated audio signal tests passed. An invention policy won on return eight. Responsive Concord strategies won on returns six and eight. The original repeated festival pattern now loses after the route change. See DECISIONS.md.
- Run Play Toy Weapons.cmd for the editor-hosted game. For restore, choose the most recent verified ToyWeapons ZIP in Builds. The ZIP contains this handoff, native module, scripts, source, art and nine captures. Checkpoint creation reruns the audio, match and scene checks and verifies every archive entry against its workspace hash. Resume with ROADMAP.md after restart.

## Checkpoint 07 - room around the hearth

Resumed clean at a881ea2 and verified handoff d9c1669 on GitHub. Citizens pass around the fire pit, glance and wave toward friends and display their cargo in follow mode. Eleven match policies and eight signal tests passed. Across both towns the 25-unit overlap count fell from 535,640 raw route samples to 5,531 interpolated midpoint samples. Both victory paths remain viable.

UE 5.9 rebuilt successfully. Reviewed all nine 1440x900 captures on D3D11 RX 7700 XT. The follow shot keeps Pip visible, though projection still overlaps some figures at the right edge. Silent offscreen tick delta median 2.05 ms and p95 2.54 ms. Physical input and presented frame rate remain untested.

## Checkpoint 08 - intervention previews

GitHub confirmed Checkpoint 07 at da5d2e5. Hover shows the immediate result on the selected world. The Concord warning now accounts for Vesper needing four followers on Luma. The first Sable capture found both worlds shielded, then Vesper won on the next return. Both states are now regression tests. A keyboard restart, world switch and pause confirm that Chorus would gain three undecided residents on Sable, taking none from Vesper and spending one of three power.

MSVC tests passed for 11 match policies, eight signals, forecast edge cases, both Concord requirements and spacing. Unreal 5.9 rebuilt and all twelve 1440x900 views passed verification and visual review. D3D11 on RX 7700 XT, 24,556 offscreen tick samples, median 1.97 ms and p95 2.52 ms. The hover is simulated. Physical mouse, speaker playback and displayed frame rate remain open.

## Checkpoint 09 - continuity

The six new production documents and AGENTS links are in place. Tools/Continuity.ps1 checked the handoff against a94902b, the document index and the registered Content filenames. Revalidated the existing twelve captures and native suite. No game code changed. The next implementation is the first adaptive music and ambience pass.

## Checkpoint 10 - two answers

Game revision 183b900. UE 5.9 compiled. Eleven policies, eight cues, five score scenes and twelve views passed on D3D11 RX 7700 XT. Reviewed all views. Improve the rear portrait of Pip next.

Compared level-raised mono excerpts from the Unreal master before and after softening the busy fire crackle. Sustained harmony fills the gaps and the mature town adds a distinct plucked response. The final stereo 48 kHz master lasted 52.01 seconds, peak 2654/32767, intentional mute 2.01 seconds. No physical listening or real-time frame-rate claim.

## Checkpoint 11 - first light

Game c4afc4c compiled and linked with the UE 5.9 wrapper. Eleven policies retained both wins. Eight signal and five music settings passed, as did rain expiry, last turn, no power and shield checks. Verified sixteen 1440x900 scenes twice on D3D11 RX 7700 XT. The fixed offline stereo recording measured 52.01 s at 48 kHz, peak 2654/32767 with 2.01 s intentional mute. The plucked response is easier to distinguish than the two cultures by ear. Variable offscreen run recorded 29,508 tick samples, median 2.07 ms and p95 3.10 ms. Displayed performance, hardware listening, physical mouse and fresh-player testing remain open.

The first follow adjustment still lost Pip on a rapid reversal. Easing the visible turn fixed the sampled shot. Moving loads forward made the two deliveries distinguishable at follow distance. Reviewed the paired first light, village, Pip, timber, grain, spent rain and wildfire shots against Checkpoint 10. Ran the older renderer with the extra test scenes in isolation. Concurrent editors contested a local listener, so repeated the comparison alone without errors. Run capture sessions serially.

The local review in Saved/DirectorReview/FirstLight.html compares seven pairs and links the recorded mix. Five representative lines fell from 36 to 18 words excluding number keys, bonuses and timers. This was a focused pass on the opening and rescue. The rest of the interface still needs review.
