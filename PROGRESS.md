# Progress | 2026-12-19

## Playable checkpoint 01 - The Last Seed

Use Play Toy Weapons.cmd. This is a Windows editor-hosted game for the verified local UE 5.9.0 installation. All game code, guides, source art generators and assets are in the workspace.

Implemented two moving inhabited globes, sun, Herald clock and four camera distances. The two settlements have animated bipedal citizens, gathering, food, timber, homes, farms, lanterns, a windmill, a timed day/night light cycle and architectural stages. Follow a named person with C. Friends can share belief after repeated meetings. Both Makers use the same power cap, four illustrated interventions and victory rules. Vesper acts independently and can respond to fire. G opens instructions. Chimes are synthesized in C++.

## Validation

- UE 5.9.0 CL 61469031 compiled and linked the editor module via the project-local executor. A second build found zero remaining actions. No changes to the engine, permissions, or drivers.
- DirectX 11 log confirmed D3D device creation on Radeon RX 7700 XT. Offscreen run exited 0. No engine errors found by Tools/Verify.ps1.
- In-engine synthetic key events gave fire, selected street view and rescued Luma from a later rival wildfire. Tools/Verify.ps1 checked seven 1440x900 captures. Visually inspected screenshots under Saved (Village, Hearth, Planet, System, City, Citizen, Sable). The scripted run jumps ahead between views.
- Tools/Test.cmd passed eight deterministic policies and assertions covering economy, rescue, damage, friendships, conversion, rival reactions and terminal state. Invention and Concord both won by the eighth return under different policies. This is initial viability evidence. More balance testing is needed.
- Git initialized. Repeated staging attempts were denied at .git/index.lock. No commit. Use the local ZIP under Builds for a checkpoint. See OWNER_ACTION_REQUIRED.md.

## Next

Address building overlaps, people crossing structures and citizen camera occlusion. Show a warning when a Maker is one orbit from Concord. Profile static geometry and separate the presentation from the simulation host. Listen to chimes, exercise mouse input, and evaluate standalone packaging once the editor-hosted experience is polished.
