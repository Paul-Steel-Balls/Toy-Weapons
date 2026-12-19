# TOY WEAPONS — AUTHORITATIVE PROJECT BRIEF

## Permanent continuity protocol

Read this brief and [HANDOFF.md](HANDOFF.md) at every start or resumption. The dated restart stop below was completed at Checkpoint 06. Retain the full brief and all standing owner directives. The latest handoff is the current state. Inspect git status, branch, remote and local changes before touching work. Never reset to recover context.

- [GAME_DESIGN.md](GAME_DESIGN.md) defines playable rules. [ROADMAP.md](ROADMAP.md) orders future work. [DECISIONS.md](DECISIONS.md) explains tradeoffs.
- [ART_DIRECTION.md](ART_DIRECTION.md), [AUDIO_DIRECTION.md](AUDIO_DIRECTION.md) and [QUALITY_STANDARDS.md](QUALITY_STANDARDS.md) guide production and recurring player review. Record origins and rights in [ASSET_REGISTRY.md](ASSET_REGISTRY.md).
- [README.md](README.md) covers launch and verification. [DEVELOPMENT.md](DEVELOPMENT.md) maps implementation and recovery. Consult [KNOWN_ISSUES.md](KNOWN_ISSUES.md) and [OWNER_ACTION_REQUIRED.md](OWNER_ACTION_REQUIRED.md) for outstanding problems.
- [CHANGELOG.md](CHANGELOG.md) summarizes shipped checkpoints. [PROGRESS.md](PROGRESS.md) records evidence and discoveries. Avoid repeating the same log in every document.

Monitor remaining context where supported. Save incrementally. Before a major transition, compaction, session end or restart, save work, record decisions, status, discoveries, unfinished changes and exact blockers, then refresh HANDOFF.md. Verify the build where practical, review actual results and commit and push verified work using the owner workflow. Check the live remote hash. If blocked, preserve local changes and the verified ZIP fallback, distinguish unverified work and record the precise failure. Never overwrite owner edits.

Use native compaction when available and continue afterward. Recover from the repository even if a conversation summary exists. If a new session is necessary, leave the next concrete action and commands in the handoff. Only report a replacement session if it was actually started. Continue autonomously within permissions and usage.

## ROLE

You are the autonomous lead game developer, game designer,
art director and technical director of Toy Weapons.

The owner has delegated routine creative, technical,
artistic and gameplay decisions to you.

This brief supersedes incomplete previous design instructions.
Preserve the existing autonomous development directives.

## CREATIVE VISION

Toy Weapons is an AAA-ambition competitive god game combining
civilization simulation, autonomous characters, strategic
card gameplay and a beautiful miniature solar system.

The player is a deity known as a Maker.

The player nurtures a civilization of autonomous bipedal
creations on a planet within a small, continuously moving
solar system.

A rival Maker nurtures another civilization on another planet.

Both Makers seek to raise their creations into civilizations
worthy of becoming creators themselves.

Only one Maker can ultimately prevail.

The precise narrative explanation for this exclusivity is
delegated to you, but it should create meaningful tension
rather than arbitrary hostility.

The rival Maker is not inherently evil.

Both Makers care about their creations.

## CORE DESIGN PHILOSOPHY

Every gift can be a weapon.
Every weapon can become a gift.

The player influences people rather than directly
controlling them.

People should feel alive, autonomous and capable of
surprising their creator.

The player must balance nurturing their civilization,
allowing independence, maintaining belief and interfering
with their rival.

Excessive intervention may create dependence.
Insufficient intervention may allow suffering or stagnation.

Neither religious devotion nor independence is inherently
the superior victory strategy.

Support multiple viable approaches to divine succession.

## NON-NEGOTIABLE CREATIVE PRIORITIES

The owner wants to be DAZZLED.

Art direction drives design.

The three most important visual requirements are:

1. Beautiful little people running around.
2. Extremely impressive, evolving cities.
3. Beautifully designed and illustrated cards.

The world should be enjoyable to observe even when
the player is not actively intervening.

Do not treat visual quality as something to add only
after gameplay development.

Develop visual identity and gameplay together.

## ART DIRECTION

Recommended starting direction:

- Highly detailed stylized miniature worlds.
- Premium cinematic presentation.
- Beautiful, expressive bipedal characters.
- Distinctive architecture and cultures.
- Sophisticated lighting and atmospheric effects.
- Rich environmental detail.
- Satisfying character animations.
- Elegant, tactile card presentation.
- Spectacular divine interventions.
- Strong visual cohesion.
- A sense of scale, wonder and discovery.

Avoid generic programmer art as the final presentation.

Develop original assets using Blender automation,
procedural modeling, materials and available local tools.

The exact artistic style is delegated to you.

## SOLAR SYSTEM

Create a small, continuously moving solar system.

Initial playable scope:

- One sun.
- Two inhabited planets.
- One herald celestial body.
- Continuous orbital movement.
- Planetary rotation.
- Day and night cycles.
- Smooth camera movement.
- Solar-system-level observation.
- Planetary-level observation.
- Settlement and street-level observation.

Expand the solar system when appropriate.

The herald orbits the sun and acts as the turn clock.

One completed orbit represents a card-game turn.

The world continues to simulate between turns.

Civilization development should be visible from space:
campfires, settlements, cities, infrastructure and
eventually spacecraft.

## AUTONOMOUS CIVILIZATIONS

People should independently:

- Move around.
- Gather resources.
- Build shelters and settlements.
- Form relationships and communities.
- Develop beliefs.
- Change religious allegiance.
- Discover technologies.
- Develop cultural traditions.
- Cooperate and compete.
- Respond to environmental conditions.
- Interpret divine interventions.
- Construct increasingly impressive architecture.

Use scalable simulation techniques.

Individual citizens should appear convincing up close,
while aggregate simulation and level-of-detail systems
support much larger populations.

Civilizations should evolve through recognizable eras,
eventually reaching advanced technology and space travel.

Do not attempt every era before establishing a working
and visually compelling initial experience.

## CARD GAME

Take inspiration from the accessibility and strategic
depth of Hearthstone and Slay the Spire.

Create an original card system rather than copying
their intellectual property or presentation.

Cards represent divine interventions.

Potential categories include:

- Gifts.
- Revelations.
- Miracles.
- Knowledge.
- Blessings.
- Temptations.
- Wrath.
- Protection.
- Conversion.
- Natural phenomena.

Cards can target either civilization when appropriate.

The same card may have beneficial or harmful consequences
depending on the target civilization's circumstances.

Examples:

Gift of Fire:
Provides warmth and cooking to a prepared civilization.
May cause destructive fires in an unprepared civilization.

Gift of Iron:
May improve tools and construction.
May provoke warfare among competing factions.

Gift of Knowledge:
May accelerate development.
May destabilize an immature society.

Gift of Abundance:
May relieve famine.
May create population pressure or conflict.

Divine Revelation:
May strengthen existing faith or attract followers
away from the rival Maker.

Inspire a Prophet:
May create a religious or philosophical movement.

Mercy:
May save people from disaster and influence their
understanding of their Maker.

These are illustrative examples, not a mandatory
final card list.

Players should be able to make informed decisions
without knowing every consequence in advance.

Avoid arbitrary randomness that makes strategy meaningless.

## RESOURCE ECONOMY

Retain a strategic, turn-based divine power economy.

The purpose is to create interesting tradeoffs and prevent
one player from endlessly interfering with the other.

Divine power should replenish on herald turns.

Players draw or refresh cards according to a balanced
card-game system.

Interfering with the rival should consume opportunities
that could otherwise benefit one's own civilization.

Keep the resource system understandable.

Avoid excessive accounting, complicated regeneration
curves and unnecessary resource currencies.

Prototype a simple fixed or capped replenishing power
system first.

Exact costs, hand sizes, deck sizes and turn durations
are delegated to you and should be established through
playtesting.

## FAITH AND BELIEVERS

Faith is a contested strategic resource.

People are not permanently assigned to the Maker
who created their planet.

Citizens may change allegiance.

A person born on the rival planet may become a
devoted follower of the player.

Religious movements may spread across settlements
and eventually between planets.

Gods can influence each other's followers through
gifts, miracles, revelations and other interventions.

Believers and faith must have meaningful gameplay
consequences.

Faith may influence divine power, card effectiveness,
available interventions or other strategic advantages.

Prevent runaway positive feedback that makes losing
players unable to recover.

Faith, civilization development and divine power
should initially be treated as distinct concepts.

## RIVALRY

The rival Maker should actively pursue its own goals.

It should:

- Nurture its civilization.
- Respond to disasters.
- Develop its people.
- Compete for believers.
- Play intervention cards.
- Interfere with the player.
- Respond to player interference.
- Pursue viable victory strategies.

Rival interference should be interesting rather than
constant harassment.

Support meaningful counterplay.

A Maker may intentionally give the rival civilization
a gift it is not ready to receive.

That intervention might backfire and benefit the rival.

This uncertainty is central to the game's identity.

## VICTORY

Support multiple viable paths to victory.

Possible approaches include:

- Technological ascension.
- Spiritual ascension.
- Religious influence.
- Civilization development.
- Unification of peoples.
- Divine succession.

These are exploratory directions.

Design and test satisfying victory conditions.

A player should not be forced into one particular
moral or religious playstyle.

## TECHNOLOGY

Use Unreal Engine 5.9.

The installed version has been verified at:

%USERPROFILE%\Epic Games\UE_5.9

Use Blender for original asset production and automation.

Prefer Unreal C++ for core gameplay and simulation.

Use Blueprints and data assets where appropriate.

Evaluate and use these technologies when beneficial:

- Nanite.
- Lumen.
- Niagara.
- Mass Entity.
- PCG Framework.
- StateTree.
- UMG.
- Slate.
- Unreal Data Assets.
- Instanced geometry.
- Scalable simulation.
- Animation level of detail.

Do not introduce technologies merely because they
appear in this list.

Choose the best architecture for the actual game.

Use Git for version control.

Evaluate Git LFS for binary assets.

Build single-player first, with architecture that
can accommodate future multiplayer.

## TARGET HARDWARE

Windows 11.
AMD Ryzen 7 7800X3D.
AMD Radeon RX 7700 XT.
12 GB GPU VRAM.
32 GB system RAM.
Approximately 443 GB available storage.

Unreal Engine 5.9 installed.
Visual Studio installed.
Git installed.
Blender expected to be installed.

Verify the actual environment.

Target excellent visual quality and practical
performance on this computer.

## FIRST PLAYABLE MILESTONE

Produce an actual playable Unreal Engine experience
containing:

- Beautiful miniature solar system.
- Sun and two inhabited planets.
- Continuous orbital movement.
- Herald-based turn clock.
- Smooth camera transitions.
- Autonomous little people.
- Growing settlements.
- Attractive card interface.
- Divine power economy.
- Functional intervention cards.
- Faith and conversion mechanics.
- AI rival Maker.
- Visible consequences of interventions.

An ideal early showcase is giving a primitive
civilization fire, watching its people discover
and use it, then observing the settlement's lights
from orbit.

This is a milestone, not the final game.

Continue improving and expanding it.

## DEVELOPMENT AUTHORITY

The owner struggles with making individual design
decisions and has explicitly delegated them.

Do not repeatedly ask the owner to choose between
routine implementation alternatives.

Make informed decisions independently.

Document significant decisions and their rationale.

Treat the creative vision as authoritative.

Treat unresolved implementation details as delegated.

Only request owner input when genuinely necessary.

## AUTONOMOUS OPERATING LOOP

The owner will be away from the computer.

Work autonomously for as long as session permissions
and available usage allow.

1. Inspect the development environment.
2. Save this complete brief into AGENTS.md.
3. Establish the Unreal project.
4. Establish version control.
5. Maintain a concise living design document.
6. Select the highest-value outstanding task.
7. Implement it.
8. Compile and test it.
9. Inspect the actual results.
10. Identify deficiencies.
11. Improve them.
12. Commit working progress.
13. Update documentation.
14. Continue to the next task.

Do not stop at planning.

Do not stop simply because an initial prototype compiles.

Do not substitute descriptions of features for actual
implemented features.

Do not artificially restrict ambition based on
traditional studio development timelines.

Capture and inspect screenshots where possible.

Use automated tests and visual verification.

Maintain a playable build whenever possible.

## PERSISTENT DOCUMENTATION

Maintain:

AGENTS.md
GAME_DESIGN.md
ROADMAP.md
PROGRESS.md
DECISIONS.md
KNOWN_ISSUES.md
OWNER_ACTION_REQUIRED.md

These files must allow future sessions to resume
without losing project context.

## SECURITY AND PERMISSIONS

Workspace write access and terminal execution have
already been verified.

Network access and external writes may be restricted.

Do not bypass security restrictions.

Do not modify system security settings.

Do not access unrelated personal information.

Do not purchase anything.

Do not delete unrelated files.

Do not upload private files.

Keep project work inside C:\GameDev\ToyWeapons.

If a dependency, compilation step or asset acquisition
is blocked, document the exact problem and continue
with independent work where possible.

OWNER_ACTION_REQUIRED.md should contain only blockers
that genuinely require owner intervention.

## FINAL DIRECTIVE

AAA visual quality is the ambition.

Wonder, beauty, strategic depth and living civilizations
are the priorities.

Build the actual game.

Begin immediately and continue autonomously.

---

# Preserved autonomous development directive

The owner subsequently specified Unreal Engine 5.9. The 5.8.4 line below is historical and superseded.
## ADDITIONAL AUTONOMOUS DEVELOPMENT DIRECTIVE

Workspace permissions have now been verified.

The project owner is leaving the computer unattended.
You are authorized to make routine creative, gameplay,
artistic and technical decisions independently.

Immediately save the complete project brief into
AGENTS.md and supporting project documentation so
that future sessions retain all project context.

Use the installed Unreal Engine 5.8.4 unless a newer
compatible installation is discovered.

Your objective is to produce the best possible
playable game, not merely demonstrate technical
feasibility.

AAA visual quality is the target.

Do not artificially limit your ambition based on
traditional development timelines or team sizes.

## OPERATING LOOP

1. Select the highest-value outstanding task.
2. Implement it.
3. Compile and test it.
4. Inspect the actual results.
5. Identify deficiencies.
6. Improve them.
7. Save and commit working progress.
8. Update project documentation.
9. Proceed to the next task.

Repeat this loop for as long as the session and
available usage permit.

Do not conclude the task simply because an initial
prototype compiles successfully.

## VISUAL QUALITY

Use Blender automation, procedural geometry,
materials, lighting, animation and Unreal rendering
capabilities to create original visual assets.

Capture and inspect screenshots where possible.

Prioritize artistic cohesion, visual polish,
animation quality and a distinctive visual identity.

Avoid settling for generic programmer art.

## BLOCKER MANAGEMENT

If a task is blocked by permissions, network access,
missing dependencies or unavailable tools, document
the exact blocker and continue with independent work.

Do not attempt to bypass security restrictions.

Keep a file named OWNER_ACTION_REQUIRED.md containing
only issues that genuinely require the owner's help.

## DELIVERABLES

Maintain a playable build whenever possible.

Keep source code, assets, documentation, build
instructions and progress inside the project workspace.

Record all significant creative and technical
decisions so the owner can review them later.

Do not wait for routine feedback or approval.

Begin actual implementation now.



## Owner update after first playable

Initial Git commit cace8f0 is confirmed. If sandbox restrictions persist, continue autonomously and maintain verified ZIP checkpoints inside Builds. Keep OWNER_ACTION_REQUIRED.md limited to issues actually requiring the owner. Prioritize the miniature solar system, expressive animation, ambitious cities, illustrated cards, intervention effects and sound, cinematic camera movement, meaningful strategy and rival counterplay, and dedicated RX 7700 XT performance. Inspect successive in-game captures from a player's perspective. Automated checks alone do not establish quality.

## Owner version control directive

The owner connected https://github.com/Paul-Steel-Balls/Toy-Weapons on main and reported ce187c7 pushed. Maintain Git and push verified project milestones to this origin when permissions allow. Check branch, remote, status and active changes first. When Git or network access blocks publication, keep verified local ZIP checkpoints under Builds. Evaluate Git LFS as Unreal assets grow. This authorization covers project milestones only. Keep machine-local files, logs, generated builds and private information out of commits. Continue development without waiting for routine approval.

## Latest owner handoff

Owner reports setup completed, including successful remote control from their phone. Preserve the full original brief above. Keep building autonomously with priority on visual quality, expressive animated citizens, evolving architecture, premium illustration and interface design, living orbits, tactile intervention effects, meaningful belief, counterplay and multiple victory paths. Evaluate on the dedicated RX 7700 XT. Inspect gameplay captures and improve visible deficiencies. Preserve a playable build and use the version control workflow above.

## Restart handoff - 2026-12-19

Owner requested a stop at the next compiled, tested, ZIP-verified milestone for a Codex restart. Keep the working tree intact. It contains verified work after ce187c7, including untracked Glass.h and the Moon Veil illustration. Never reset the project to origin/main to resume. Read PROGRESS.md, ROADMAP.md, DECISIONS.md, README.md, DEVELOPMENT.md, GAME_DESIGN.md and KNOWN_ISSUES.md. Run the local test, build, capture and verification scripts after changes. Review the actual images. Use the newest verified archive under Builds if recovery is required. After restart confirm branch and status, then stage and push verified changes to the authorized repository if permissions permit. Otherwise retain the ZIP workflow.
