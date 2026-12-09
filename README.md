# Strike Remastered Collection HD

Native PC versions of the three Sega Genesis Strike games: *Desert Strike: Return to the Gulf* (1992), *Jungle Strike* (1993) and *Urban Strike* (1994). They are static recompilations, with modern features added:

- **The original game code, recompiled to C.** It is verified instruction-exact against a reference 68000 emulator (the Musashi core) in lockstep tests. Sound is the real YM2612/PSG hardware, emulated with ymfm.
- **Widescreen**: 16:10, 16:9, 21:9 and 32:9, plus "Match window". The battlefield is drawn from each game's own map data beyond the console's 512-pixel limit. Menus, maps and cutscenes stay 4:3.
- **HD graphics packs**, with a one-click builder. The game extracts its own graphics, upscales them 4× with xBRZ (keeping dithered textures crisp), and loads the result.
- **Status HUD**: armor, fuel, load, lives and ammo.
- **CRT display** (Settings → Picture → CRT): the picture through [Lola Retro](https://github.com/zoran123456/lola-retro), a simulation of the whole analog TV chain, as a composite TV, an S-Video TV or an RGB monitor, flat or curved. Needs OpenGL and a graphics card. See `docs/16-crt.md`.
- **Minimap and status HUD**: each in any corner and at any size. The minimap is the pause map, live, with the objectives (and, optionally, nearby enemy guns); LB / RB (Q / E) step through them like the pause menu.
- **Pause menu**: save/load slots with thumbnails, full keyboard and gamepad rebinding, display, picture, audio and system settings.
- **Cheats**: god mode, unlimited fuel, ammo and lives, campaign select.
- **Rewind** (hold the left trigger), **autosave** on mission start and each completed objective, **gamepad rumble**, and **career stats**.
- **Game Speed**: Smooth (no slowdown) or Original (the console's slowdown).
- **Difficulty** (all three games): chosen on New Game and kept with each save. *Remastered* keeps the full speed and every bullet on screen but rebalances the damage (bullets sting less than missiles, and a crossfire can't empty your armour in an instant); *Recruit* is gentler; *Original* is the Genesis as shipped, slowdown included. With it: **threat markers** (arrows at the edge of the picture toward enemy guns just off screen) and a **low-armour warning** (the armour bar pulses, and with your Amiga disks the Amiga's computer voice says "Warning"). See `docs/14-difficulty.md`.
- **Launcher**: the highlighted game's intro plays live behind a gamepad-friendly game picker, and a Continue / Load Game / New Game screen picks up where you left off.
- **Custom music** (all three games): drop your own .ogg or .wav files into the music folder and they replace the songs they're named after. See `docs/15-custom-music.md`.
- **Amiga edition for Desert Strike**: add your own Amiga Desert Strike disks and the game can use the Amiga's sound effects (weapons, rotor that follows your speed, rescue calls, voice lines), its ProTracker music, its title photos, and its cutscenes, including the animated ones (the briefing room among them), which run as the original Amiga programs in a small built-in Amiga emulator. The Amiga's movie sequences that the Genesis has no scene for (the sunset pick-ups, the embassy, the madman's bomber) are under Settings → Audio → **Amiga Movies**. Pick Genesis, Amiga or a mix under Settings → Audio → Edition; the **Sound Lab** and `tools/amiga/sound_labeler.html` let you change any sound.
- **Installer**: Inno Setup, with a ROM page that checks your dumps.

**No game data is included.** You need your own ROM dumps. They are checked by SHA-1:

| Game | SHA-1 (USA/Europe) |
|---|---|
| Desert Strike: Return to the Gulf | `d7e7d8c358eb845b84fb08f904cc0b95d0a4053d` |
| Jungle Strike | `7a7568e39341b1bb218280ee05c2b37c273317b5` |
| Urban Strike | `897a8f6a08d6d7d6e5316f8047532b3e4603e705` |

The recompiled C (`generated/`) is produced from your ROM on your machine and is not part of this repository.

## Screenshots
| | |
|---|---|
| ![Widescreen gameplay](docs/screenshots/gameplay-widescreen.png) | ![A strike on an air base](docs/screenshots/gameplay-airfield.png) |
| ![Hellfire strike](docs/screenshots/gameplay-strike.png) | ![Campaign briefing with the Amiga briefing room](docs/screenshots/briefing-amiga-room.png) |
| ![Amiga cutscene: the frigate](docs/screenshots/cutscene-amiga-frigate.png) | ![Amiga cutscene: the refinery](docs/screenshots/cutscene-amiga-refinery.png) |
| ![Amiga cutscene: game over](docs/screenshots/cutscene-amiga-game-over.png) | ![Amiga cutscene: the ending](docs/screenshots/cutscene-amiga-ending.png) |

Gameplay is 16:9 widescreen with the status HUD and minimap. The Amiga pictures need your own Amiga disks.

## Download
The Windows installer and a portable zip are on the [Releases](https://github.com/Icedomega13/StrikeHDCollection/releases) page. Both need your own ROMs.

## Playing
1. Run the installer, or `StrikeCollectionHD.exe`. Point it at your ROMs; they are copied to `%APPDATA%\DesertStrikeHD\DesertStrikeHD\roms\`.
2. Pick a game. **Settings** on the game picker, or **Esc / Back** in game, opens the menu.

Gamepad (the default layout, the same in all three games):

| | Gamepad | Keyboard |
|---|---|---|
| Fly / turn | Left stick | Arrows / WASD |
| Strafe left / right | Right stick | Left Shift + left / right |
| Guns | Right trigger (hold) | L or C (Genesis C) |
| Hydra | Left trigger | K or X (Genesis B) |
| Hellfire | Right bumper or A | J or Z, tapped (Genesis A) |
| Fast forward (hold) | B | Tab |
| Rewind (hold) | X | Backspace |
| Minimap on / off | Y or D-pad down (or hold Back) | M |
| Step through the objectives | LB / D-pad left, D-pad right | Q / E |
| Game pause and map | Start | Enter |
| Menu | Back / View | Esc |
| Quick save / load | | F5 / F7 |
| Fullscreen | | F11 or Alt+Enter |

You can strafe and fire everything at once: guns, Hydras and Hellfires all fire while the right stick strafes (a Hellfire is a short tap of the Genesis A button, which the game also uses to strafe, so the strafe carries on). **Strafe Speed** (Settings > System) makes the sidestep 1.5x or 2x faster.

**Everything can be rebound** under **Controls**: two keys and two gamepad inputs per action (buttons, triggers or stick directions), with the weapons by name (Fire Guns, Fire Hydra, Fire Hellfire, Strafe Left / Right) as well as the raw Genesis A, B and C. **Classic Gamepad Layout** there puts back the layout from before 1.1 (Genesis A B C on the face buttons, Y strafes, RT fast-forward, LT rewind). Bindings are kept in `controls.ini` in the settings folder.

**Amiga edition:** Settings → Audio → **Add Amiga Disks**, and choose your Amiga *Desert Strike* `.adf` files (they are copied to `%APPDATA%\DesertStrikeHD\DesertStrikeHD\amiga\`). Nothing from the Amiga version is included. See `docs/13-amiga-ultimate.md`.

**HD graphics:** Settings → System → **Build HD Pack**, once per game. It takes a few minutes. See `docs/09-hd-packs.md`.
On Linux, choose the rendering backend in Settings → Display → **Renderer (restart)**. OpenGL (GPU) is the default; enable **Show FPS** to see the active SDL renderer. Software rendering remains available as a fallback.

## Building
### Linux (Ubuntu/Debian)

Install the compiler, CMake, SDL3 development files, and Python tooling:

```sh
sudo apt update
sudo apt install build-essential cmake python3 python3-venv python3-pip libsdl3-dev
```

Create a virtual environment for the ROM analysis tools and install their Python dependencies:

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install capstone pillow
```

Place your own supported ROM dumps in `rom/` as `desert_strike.bin`, `jungle_strike.bin` and `urban_strike.bin`. Then generate each game's C source and build the launcher:

```sh
python tools/trace.py --game desert
python tools/recomp.py --game desert
python tools/trace.py --game jungle
python tools/recomp.py --game jungle
python tools/trace.py --game urban
python tools/recomp.py --game urban

cmake -S . -B build -DDS_SYSTEM_SDL=ON -DDS_BUILD_TESTS=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The executable is `build/StrikeCollectionHD`; the HD pack upscaler is `build/hdpack_xbrz`. `DS_SYSTEM_SDL=ON` uses the installed SDL3 package. To let CMake fetch and build SDL3 instead, omit that option; this requires network access during configuration and SDL's Linux development dependencies.

The generated game sources are derived from the ROMs and are not committed. Keep the Python virtual environment active when running the trace and recompilation tools.

### Batocera (x86_64)

Build a self-contained program on Linux (SDL built in, so it needs nothing from Batocera; the build machine's glibc must not be newer than Batocera's), then copy it with your ROM and the launcher:

```sh
cmake -S . -B build-batocera -DDS_SYSTEM_SDL=OFF -DDS_BUILD_TESTS=OFF -DCMAKE_BUILD_TYPE=Release "-DCMAKE_EXE_LINKER_FLAGS=-static-libstdc++ -static-libgcc"
cmake --build build-batocera --parallel --target StrikeCollectionHD
ssh root@batocera mkdir -p /userdata/system/strikehd/roms
scp build-batocera/StrikeCollectionHD root@batocera:/userdata/system/strikehd/
scp rom/desert_strike.bin root@batocera:/userdata/system/strikehd/roms/
scp tools/batocera/StrikeHD.sh root@batocera:/userdata/roms/ports/
```

Then Game Settings > Update Gamelists, and the game is in Ports. The log goes to `/userdata/system/logs/strikehd.log`.

On NVIDIA cards, Batocera's compositor (picom, with `unredir-if-possible = false`) keeps compositing fullscreen games and tears them: a band at a fixed height whenever the picture moves, and short sound cuts. `StrikeHD.sh` stops picom while the game runs and starts it again afterwards. Show FPS > Diagnostics reports a running compositor.

### Windows

Requirements:
- Python 3.10+ with `capstone` and `pillow`;
- CMake 3.16+;
- a C/C++17 compiler (Visual Studio 2022, MinGW/llvm-mingw, gcc or clang).

```
copy "<your roms>" rom\desert_strike.bin, rom\jungle_strike.bin, rom\urban_strike.bin
python tools/trace.py  --game desert   (and jungle, urban)
python tools/recomp.py --game desert   (and jungle, urban)
cmake -S . -B build
cmake --build build --config Release
```

- CMake downloads SDL3 if `third_party/SDL3` is missing.
- Outputs:
  - `StrikeCollectionHD`: the game.
  - `hdpack_xbrz`: the HD pack upscaler.
  - `ds_test` and `ds_ref` (with `-DDS_BUILD_TESTS=ON`): the headless recompiled build and the Musashi reference.
- **Cross-compiling for Windows from Linux:** add `-DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64-x86_64.cmake -DMINGW_ROOT=<llvm-mingw>`.
- **Installer:** install Inno Setup 6, put the built programs in `dist\`, then run `installer\build_installer.bat`.

## Testing
```
tools/lockstep_suite.sh build      # every game and scenario, recompiled vs Musashi, frame by frame
```
For headless runs of the game: `StrikeCollectionHD <rom> --frames N --inputs file --shot-every N dir`. To extract graphics for all games: `--extract`.

## Layout
```
games/<id>/        per-game config (game.json, hints.json: jump tables, patches) and module
games/strike_*     shared Strike-engine code: playfield test, ultrawide map painter, HUD, cheats
src/hw/            Genesis hardware: bus, VDP + renderer (incl. HD compose), Z80, YM2612, PSG
src/runtime/       CPU state, dispatch, interrupts, frame stepping, test runner
src/host/          SDL3 program: launcher, menus, input, settings, HD packs, extractor
tools/             tracer, recompiler, lockstep tools, xBRZ pack tool, helpers
harness/           Musashi reference runner + input scripts
installer/         Inno Setup script
docs/              design notes and findings (start with docs/HANDOFF.md)
```

## How it was made
This project was developed with heavy use of AI: the reverse engineering, recompiler, PC host and features were written by Anthropic's Claude, working with the project's maintainer, who directs, tests and plays it. The recompiled code is checked instruction for instruction against an independent 68000 emulator (see Testing), so the games run exactly as on the console.

## License
The project's own code is under the MIT license (`LICENSE`). Third-party components keep their own licenses (below).

## Third-party
- Musashi 68000 core (MIT): the lockstep reference, and the CPU of the built-in Amiga that runs the Amiga cutscene programs.
- ymfm (BSD-3, Aaron Giles).
- z80 by Nicolas Allemand (MIT; one local fix: `BIT n,(HL)` no longer writes back).
- SDL3 (zlib).
- stb_image, stb_image_write, stb_truetype, stb_vorbis (public domain / MIT).
- Lola Retro CRT shaders (MIT, Zoki), `third_party/lola-retro`.
- Chakra Petch font (SIL OFL 1.1).
- Capstone (BSD), used by the tools only.
- xBRZ (GPL-3, Zenju). It is used only in the separate `hdpack_xbrz` tool; see `tools/xbrz/License.txt`.

*Desert Strike*, *Jungle Strike* and *Urban Strike* are trademarks of Electronic Arts. This is an unofficial fan project, not affiliated with or endorsed by EA or Sega.
