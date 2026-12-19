# Toy Weapons | The Last Seed

Double-click **Play Toy Weapons.cmd** on this Windows machine. It runs the game through Unreal Engine 5.9 in a window. The editor module in Binaries/Win64 is specific to this installation. Allow time for shader compilation on the first launch.

## First orbit

Press **1** within 18 simulation seconds to give Luma its first fire while the earth is damp. Press **B** to meet the people by the flames, **P** to see the town from orbit and **O** to see the two worlds. Switch to Sable with **Tab**. Use **4** to win followers there. Press **5** to shield the selected world from both Makers' card conversions until the next Herald return. The Herald returns every 30 simulation seconds, refreshing all cards and restoring power to three.

| Input | Action |
| --- | --- |
| Click a card or use 1 through 5 | Give it to the world named at top left |
| Tab | Switch between Luma and Sable |
| Mouse wheel or O / P / V / B | System, planet, village, hearth |
| A / D | Orbit the settlement |
| C / V | Follow the next person or leave follow mode |
| G / M | Open the rules and pause time, or toggle all game audio |
| Space / F | Pause time or toggle triple speed |
| H / R / Esc | Hide interface, restart duel, quit |

Hover a card to preview the immediate outcome. Compare the changes in followers, then press Tab to check the same card on the other world. Pause to consider a card. Commands still resolve while time is stopped. Observe the target and the fire danger at top left. See GAME_DESIGN.md for detailed rules.

The flame above the unlit hearth matches First Fire. The drop above a burning hearth points to Sweet Rain when it can still be played. The frame around a card is a suggestion. Other legal cards remain available. A lit hearth adds one food per grain delivery up to storage capacity.

## Build and verify

From Windows PowerShell at the project root, use the following commands. Close the running game before relinking.

```powershell
.\Tools\Test.cmd
.\Tools\Build.ps1
.\Tools\Play.ps1 -Capture
.\Tools\Verify.ps1
.\Tools\Play.ps1
```

The launcher looks up 5.9 in the current user's Unreal Engine Builds registry key. UE_ROOT may point to the installation containing Engine. The local test command uses Visual Studio 18 Community, MSVC 14.50. See KNOWN_ISSUES.md for the specific build export warning. A successful wrapper finishes with Completed N local actions and exits 0. The editor smoke test uses -Smoke. The capture run exits automatically. Game output is in Saved/Play/Game.log. Images go in Saved.

For an audio pass, use `.\Tools\Play.ps1 -Capture -Mix` instead of silent capture. Run `.\Tools\Verify.ps1` and `.\Tools\VerifyMix.ps1`. The offline Unreal master is Saved/ToyMix.wav. Check the first gift, the intentional two-second mute near 14 seconds, the return to orbit, both cultures and restart. Listen separately on real hardware. Run `.\Tools\Continuity.ps1` after updating HANDOFF.md for the verified revision.

Tools/Illuminate.ps1 and Tools/Sky.ps1 regenerate original art with Windows PowerShell and System.Drawing. Run each in a fresh PowerShell session. Tools/Bake.ps1 runs Tools/Materials.py through the installed Unreal Python commandlet. It creates any missing lantern and sky materials. No regeneration is needed to play.

AGENTS.md preserves the owner's brief and development directive. Check PROGRESS.md before resuming work.
