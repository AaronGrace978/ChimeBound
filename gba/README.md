# Chimebound | Cartridge prototype

Chimebound is a short, original action platformer for Game Boy Advance. A silent Toller wakes in a city losing its memories. The first sound you make brings back Vesper, the last person who remembers the market.

## Play

**GBA** — Open `Chimebound.gba` in mGBA, or copy the ROM to a compatible GBA flash cartridge and select **SRAM 32 KB** if autodetection fails. The game uses one save slot. Back up saves before replacing a ROM. After saving, follow the flash cartridge's instructions for writing the battery save to its card.

**Browser** — Open `Chimebound.html` in a modern browser. Click Play theme if autoplay is blocked. Click Controls for the key layout or to transfer a save. Touch controls appear on touch devices. The browser and cartridge use the same C game logic, level data, key poses, tile art and dialogue. The browser software renderer and sound synthesis approximate the GBA hardware.

| GBA | Browser | Action |
|---|---|---|
| D-pad | Arrows or WASD | Move. Up uses a door or shrine. Down + A drops through a thin platform. |
| A | Z or Space | Jump, confirm or advance. Press again in midair after Echo Jump. |
| B | X | Ring. Tap for a combo, hold and release for a charged pulse. Back in menus. |
| Down + B | Down + X | Downstrike in the air. |
| R | C or Shift | Resonant Dash after the Red Loom. |
| L | V | Hold the shield to return projectiles once learned. |
| Down in air | Down | Subsonic Slam after the Falling Hour. |
| Start | Enter or Esc | Open or close the map. During the illustrated prologue, skips the sequence. |
| Select | Tab or J | Open the Bell Journal. |

### The first ten steps

1. Let the title play to hear the full recording. Use Start to begin.
2. Read with A. When the city holds its breath, press **B** to ring.
3. Stand under the first shrine and press Up. The blue bar refills.
4. Walk east. Hold A for a long jump. Use B to drive away the grey creatures.
5. In Market Square jump to the high balcony. Up enters the bell school.
6. Follow the upper road, climb onto the altar ledge, then ring the gold bell.
7. Take the right door back to the fork. The street to the east leads to the cracked arch.
8. Press R to dash through the stone. Look for hidden paths above the street.
9. Save before entering the tall door. In the nave, answer all three lights.
10. Ring the Great Chime with Up. Listen to the market, then take the next door.

Move left or right on the pause screen to visit the map, journal, items and Vesper's hint. A on the map travels to a saved district outside boss fights. The side rooms marked by doors near the second street and the boss approach hold eight small memories. Each new ability opens older paths too.

### Saves

Up at a shrine records the checkpoint. Major discoveries also commit to the slot. Continue returns to the last checkpoint with collected powers and memories. Death offers a room retry or a shrine return. Two alternating records inside the one SRAM slot reduce the risk of losing the journey during a write.

To move between the browser edition and an emulator, export `Chimebound.sav` from Controls. Close the emulator before copying a save into its configured save directory. Give it the same base name as the ROM. Import the emulator's raw 32 KB save using Controls in the browser. Save states are emulator-specific. The early JavaScript prototype used a different save format.

## Build from source

Run commands inside `gba/`. The included animation atlas and media are sufficient for a clean build. No commercial game files, network services or BIOS dumps are needed.

Tested tools on Linux were GNU Arm Embedded GCC 14.2, binutils for arm-none-eabi, [gbafix](https://github.com/devkitPro/gba-tools) 1.05, FFmpeg, ImageMagick with the convert command, Node 24, Clang 19 and wasm-ld 19. Put these on PATH. Only the browser target needs Clang and wasm-ld. The project links against the compiler's libgcc and uses its own startup and linker script.

```sh
./build.sh rom
./build.sh
```

The ROM and browser file land one directory above the source. Use `./build.sh art` to regenerate indexed assets after changing the artwork. To regenerate the Toller animation atlas, run `python tools/frames.py` using Playwright with Chromium at /usr/bin/chromium before the art rebuild.

| File | Role |
|---|---|
| src/play.c | Game state, checksummed save records, sound cues and main loop |
| src/boot.s, cart.ld, pcm.s | ARM entry, memory layout and title sample |
| src/system.h | Native tiled video, object and palette transfers, sound and browser renderer |
| src/levels.h | Room layout, joins, return routes and tiles |
| src/combat.h | Movement, hazards, enemies, bosses and interactions |
| src/story.h, draw.h | Narrative, menus, poses, shot staging and HUD |
| src/handheld.html | Browser input, audio, display and save transfer |
| tools/knight.js, frames.py | Pose definitions and animation export |
| tools/compile.mjs | Native tile packing, fonts, palettes, sprite bank and graphics |
| art/title.m4a | User-provided Video Project 42.m4a, unmodified |
| art/warden.png | Active Warden art. Overrides the unused lower-left cell in boss.png. |

### Test

Run `node tools/route.mjs`, `node tools/route.mjs all`, and `node tools/route.mjs links` after the dual build. They exercise the game via button inputs. The first two write input recordings for the sacrifice and chorus routes. The third checks the four return passages. To restore the normal recordings after testing links, rerun the first two.

The native replay harness requires a host C compiler and mGBA development headers/library. Set ARMROOT to the installation prefix holding bin/arm-none-eabi-nm, include/mgba and lib/x86_64-linux-gnu/libmgba.so. For Debian system packages set it to /usr. Then run `tools/replay.sh solo` and `tools/replay.sh all`. A final mode of 0x0c indicates credits. The harness synchronizes inputs to game updates, allowing extra scan frames during scene loads. The screenshots go to /tmp. The browser smoke test uses Playwright, Chromium and a local server at localhost port 8000 serving the browser build at its root. For its import check first run `tools/test.sh < tools/reset.keys` to write /tmp/check.sav.

### Release status

This is a playable short campaign with 53 named rooms across five regions, four boss encounters, eight little bells and two endings. Automated paths take minutes. There are no measured first-time completion or exploration times. Native testing used mGBA 0.10.5, including reset, both endings, and the full title loop. Physical hardware, a cartridge power-loss test, speaker balance on real hardware and blind playtests remain outstanding.

The 4 MiB ROM uses a 240×160 tiled display and hardware sprites. The cartridge title track is mono signed 8-bit PCM at approximately 21.8 kHz using Direct Sound. The browser uses the original stereo file. Gameplay uses original four-channel PSG sequences and effects. Mention of a platform describes compatibility. Confirm rights to all release assets, including the uploaded music, before distributing commercially.
