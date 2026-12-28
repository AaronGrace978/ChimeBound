# Chimebound | From the cartridge prototype to a full game

## The promise

On a busy market day, eight children ring their bells together. Vesper remembers wishing for a little peace. Centuries later, she would give anything to hear them again. The last Toller has no speaking part. The player answers her with a cracked bell.

Keep that exchange at the center of the design. Each major action should change what the player can hear, where they can go, or how they understand the people who lived there.

## What is playable

The cartridge build contains 53 named rooms, four abilities for traversal and combat, a story-only Final Chime, four bosses, eight recoverable memories and both endings. The browser build shares the same C game logic. The art and dialogue introduce the city before the first jump. The Warden's bell is attached to his raised fist. The Toller carries the weapon from the coat, with the scarf drawn in front of the joint.

Two story choices in this draft are open for review. The Hollow King is Vesper's brother Ivo. The small bells hold ordinary memories of work, friendship and family. This gives the chorus ending a specific answer to his grief. Remembering people can bring back the day they walked you home, as well as the day you lost them.

A complete button-driven run of the short version in mGBA reached the solo credits in about 4 minutes. A second run returned for every bell and reached the chorus credits in about 6 minutes. These are fast regression tests with quick dialogue advances and known routes. They establish that the story can be finished. First-time player times have not been measured.

## First production milestone | The Underbell

Build and test this chapter at the intended level of detail before committing to the length of the other regions. Keep the end-to-end cartridge working as rooms are replaced.

| Target first visit | Playable beat | Work for the next pass |
|---|---|---|
| 0–4 min | A festival, an empty city, a bell | Let the first B press interrupt the hush. Play a child's answering note once. Give Vesper a listening pose before her eyes open. |
| 4–9 min | The Last Hearth | Add a safe stairway, a moving lantern and one low-stakes enemy. Let the player see the old toy shop across an unreachable gap. |
| 9–16 min | Market Square | Route the street through three visually distinct stalls. A baker's shutter opens when struck. The player learns that a bell can operate the world. |
| 16–23 min | The Bell School | Make the first room safe to practice. Add moving targets, a cracked panel at eye level and a short return route. Award Dash after the player has seen the barrier. |
| 23–30 min | The old tram line | Chain a ground dash, a jump and an air dash. Place the alternate market entrance below the third platform. A missed jump should reveal the route to it. |
| 30–36 min | The Empty Nave | Build a call-and-answer sequence out of the three lights. Let a deaf or muted player solve it by the same timing and symbols. |
| 36–40 min | The Market Chime | Restore the square in stages. A shutter bangs, a kettle whistles, footsteps return, and the child answers. Open the Pipeworks and a shortcut home. |

These are proposed budgets, not timers. If a section plays well in half the time, keep it short. Cut repeated walks and mandatory waits before adding another challenge.

### One route worth remembering

1. A brightly painted tin bird sits behind a broken balcony in the first market. Its two-note chirp ends halfway through.
2. In the Pipeworks the player learns Echo Jump. A familiar chirp comes up a vent beside a high door.
3. The door leads back to the toy shop. An Echo Jump clears the balcony. The little bell completes the chirp and restores the memory of who made the bird.
4. A latch opens directly into the market. The return trip takes seconds and the bird now sings when the player walks past.

The ability, older bell, high door and return passage are in the prototype. The bird, spatial audio, latch and persistent performance are proposed additions.

## Campaign pacing

| Region | Requested range | Design question | Main payoff |
|---|---:|---|---|
| Underbell | 30–45 min | Can you make the city answer? | Resonant Dash, Market Chime |
| Pipeworks | 45–60 min | Can you move between the beats of a machine? | Echo Jump, Rust Choir |
| Mycelium Vault | 45–60 min | Can an enemy's sound open a route? | Bell Shield, Spore Matriarch |
| Clocktower Atrium | 45–60 min | Can you restart one gear without moving the rest? | Subsonic Slam, Pendulum Warden |
| Surface Ruins | 60–90 min | What does the King remember when the sound comes back? | Hollow King, the final choice |

The stated ranges total **3 h 45 min to 5 h 15 min**. Treat four hours as a reasonable first target. Seven to eight hours for completion is a stretch goal. Each optional branch would need substantial new play, such as a short rescue, a route that changes after restoration or an optional duel. Eight pickups by themselves will not create those hours.

### Give every district a different shape

- **Pipeworks** climbs a single vertical boiler with two pressure routes. Opening the second valve lets you ride steam back to the shrine.
- **Mycelium Vault** curls around a nursery. A reflected spore germinates a bridge, and another bridge becomes a path through the ceiling after the Chime.
- **Clocktower Atrium** has two versions of the same hall. Tick the clock forward to align doors. Freeze it again to cross the suspended gears.
- **Surface Ruins** opens onto a skyline where the player can see the entire climb. Each restored region supplies one audible guide on the ascent. Place the last shrine before the King and preserve the opportunity to leave and collect the missing bells.

## Animation and combat pass

| Actor | Author next | Test |
|---|---|---|
| Toller | Separate leading and trailing hand poses, a short stopping skid and side-specific recoil | Inspect the hand, scarf and eyes on every pose at 240×160. Holding a direction should never move a planted boot backward across a step. |
| Vesper | Listen, recoil, point and fade cycles with a unique loop for remembering | Cover the text box and identify which direction she is suggesting. |
| Rust Choir | Each bell inhales, tilts, strikes and settles at a different pitch | A player can identify the next source of a note with sound muted. |
| Spore Matriarch | Draw a cap contraction, exposed face, released cloud and stunned recovery | A reflected spore should visibly stagger the boss before damage. |
| Pendulum Warden | Draw wrist rotation and foreshortened hand poses for the outbound chain and its recovery | The hand, weapon and slam window stay readable on a dim handheld screen. |
| Hollow King | Reuse a recognizable Toller stance just before the silence phase | The player can infer his former role before Vesper names him. |

The current ROM has 32 bytes of unused resident object tile storage. Stream boss-specific banks when a room loads, and share the existing player frame slot. Avoid loading every new enemy frame at once. Check the most crowded horizontal scanline in every boss room on hardware.

## Playtest and hardware gates

Run a blind test with five players once the Underbell pass is ready. Watch without explaining controls. Record time to first intentional ring, first shrine, first secret noticed, first successful dash and the first Chime. Mark every time someone backtracks because a door looked like decoration. Ask players to explain why Vesper wants to hear the market again.

Advance to the Pipeworks when at least four of five players can find the school, use Dash, open the nave and return to a saved game without coaching. Repeat with audio muted. If the sample is faster than budgeted, ask which choice or encounter felt missing before adding rooms.

Before a cartridge release, test cold boot, repeated saves, reset, restore and shutdown on an actual GBA and a compatible flash cartridge. Inspect the screen under different light, compare the title with the PSG effects through the small speaker, and check rapid inputs during fades. The current test coverage is emulator and browser only.
