# Toy Weapons | The Last Seed

[Download the Windows playtest](https://github.com/Paul-Steel-Balls/Toy-Weapons/releases/download/playtest-19/ToyWeapons-Windows-19.2.zip)

1. Download the Windows ZIP above.
2. Choose **Extract All** on the ZIP.
3. Open **ToyWeapons.exe** and choose **Starfall Run**.

Pick a Maker. Keep each card you earn. Win three duels in a row.

**Watch the village.** Pick Briar and press **T** to pause. Press **H** to hide the interface. Try **2** for rain and **6** for fruit. Switch with **Tab** and press **4** for the Chorus. Wait for the hearts. Press **H** to see your hand again and **Space** to let the builders work.

**Want time to think?** Press **T** to pause now and at each refill. Play your cards while paused. Press **Space** to continue.

**What did my card do?** Hover over a playable card to check its cost and gains. The matching counters light up. Hover over a spent card to see its last result until the refill.

**Try this with Briar.** At 36 food, Sunfruit fills the last 4 spaces. The other 10 food become 20 ideas. A full store turns all 14 into 28 ideas.

**Picture looks jagged?** Open **Help** and click **Picture Native** to try **Fine**. Click again to return to Native if the game slows down.

**Watch Vesper's mask.** The warning highlights a card you can play. Click a switch prompt to visit the other world.

**Taking a break?** Choose **Help** then **Save & leave**. Use **Continue** on the same installation. You return paused. Picking a Maker for a new run replaces your one local save.

**Try Pip first.** Choose Briar. Play Sweet Rain and Sunfruit in one round. Pip grows wings and gives you 1 power back. Click **Follow Pip** to see them up close. Switch to Sable for The Chorus, then switch back. Repeat **2, 6, Tab, 4, Tab** each round starting on Luma.

**Most stars wins.** Earn a star for 100 ideas or two rounds at 70% faith with four followers on Sable. A duel lasts 9½ minutes at normal speed. A tie adds 30 seconds. Pauses and choices take as long as you need.

**New here?** Choose **Learn as you play** for a guided single duel.

**Power buys cards.** You get 3 each round. People use food and timber automatically. Some special cards let you trade supplies.

**Wildfire warning?** Play Sweet Rain on Luma. Choose Resume when ready.

<details>
<summary>Controls and rules</summary>

The lesson continues into the same match. You can skip it or choose **Single duel** to play freely. Use **Help** for the two ways to win. Hover a card to see what it will change on the selected world. You can play cards while paused.

| Input | Action |
| --- | --- |
| Click or 1 through 9 | Play the matching slot |
| Tab | Switch worlds |
| Wheel or O / P / V / B | Sky, planet, village, hearth |
| A / D | Orbit |
| C / V | Follow a citizen or leave follow mode |
| C on the title screen | Continue your saved Starfall run |
| J | Find your Starfall friend on Luma |
| G or Esc during play | Goals, shortcuts, main menu and quit |
| M | Sound |
| T | Pause each round in a full duel |
| Space / F | Pause or change speed |
| H / R | Hide interface or restart a single duel |

See [game rules](GAME_DESIGN.md) for exact effects and scoring.

</details>

## Build and verify

For local development, **Play Toy Weapons.cmd** runs through the installed editor after a build. The download above runs independently of Unreal Editor.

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

Tools/Illuminate.ps1 and Tools/Sky.ps1 regenerate original art with Windows PowerShell and System.Drawing. Run each in a fresh PowerShell session. Tools/Bake.ps1 runs Tools/Materials.py through the installed Unreal Python commandlet. It creates missing lantern, sky and terrain materials. No regeneration is needed to play.

AGENTS.md preserves the owner's brief and development directive. Check PROGRESS.md before resuming work.
