# Lord of the Clans - Remaster

An unofficial, from-scratch engine for *Warcraft Adventures: Lord of the Clans* (1998, unreleased), for Windows 10/11 and Linux.

**No game files are included.** The engine reads your own copy of the game: pictures, sounds, voices, videos and scripts stay in your folder and are never changed. This project is not affiliated with or endorsed by Blizzard Entertainment.

## Install

1. Unpack the program anywhere.
2. Start `lotc-remaster.exe` (Windows) or `./lotc-remaster` (Linux).
3. If it does not find the game, drag the folder that contains `BOOK.INI` and `W4` onto the window. It is remembered.

Needs OpenGL 3.3. The Linux package needs a 64-bit system with glibc 2.38 or newer, for example Ubuntu 24.04, Debian 13 or Fedora 39.

Command line: `lotc-remaster --game <folder>`. Settings and saves live in the user's own data folder (`%APPDATA%\LotCRemaster` or `~/.local/share/LotCRemaster`).

## What is new

- **16:9 on or off**, chosen in the options (off is the original 4:3); wider screens keep a 16:9 picture. In 16:9 the scene's own picture fills the screen and the camera moves up and down with the hero, the pointer and whoever is speaking.
- **Two art styles**, switchable at any time (F2): *Original*, the painted pictures scaled up cleanly, and *Pixel Art*, where every scene is redrawn live as chunky pixels with its own small palette, flat colour clusters and dithering. Close-ups with writing keep finer pixels so they stay readable.
- **Light and weather:** shadows, glow, fire flicker, light shafts, snow, embers, fog, fireflies, water reflections.
- **Contextual interface:** the pointer shows what a click will do (walk, use, take, talk, open, leave), with the object's name and actions beside it. Hold for an action wheel. The original parchment menus are available as the Classic interface.
- **Full gamepad support:** direct walking, automatic selection of nearby objects, vibration, Xbox and PlayStation symbols.
- **Sound:** all spoken scenes, reverb that fits the place, ambience, music that steps back for speech, separate volume controls.
- **Normal and Hard difficulty.** In Hard things have no name until you have looked at them, and there are no hints, no highlight and no quick saves.
- **Subtitles** with size control, and a log of everything said so far.
- Quick save, autosave, ten save slots with pictures, skippable videos, fast-forward, finish-walking, highlight of everything you can interact with.

## Controls

| Action | Mouse and keyboard | Gamepad |
|---|---|---|
| Walk | Left click | Left stick |
| Use / take / talk / open | Left click | A |
| Look, or put an item away | Right click | B |
| Talk | Hold left button | X |
| All actions | Hold left button | Hold A |
| Inventory | Bottom edge, right click on the ground, I, 1-9 | LB / RB |
| Show everything interactive | Space or Tab | Y |
| Next object | | D-pad |
| Finish walking | Double click | RT |
| Speed up | Hold F | LT |
| Quick save / load | F5 / F9 | L3 / menu |
| Conversation log | L | Back |
| Menu, skip a video | Esc | Start |
| Art style / 16:9 / fullscreen / screenshot | F2 / F3 / F11 / F12 | |

## Build

Linux: `cmake -S . -B build && cmake --build build -j` (needs SDL2, OpenGL and a C++17 compiler).
Windows (cross-compiled): `SDL2=/path/to/SDL2-x.y.z/x86_64-w64-mingw32 tools/build-windows.sh`.
Packages for both: `tools/package.sh`.

| Path | Contents |
|---|---|
| `src/res.*` `src/smk.*` | Resource libraries, pictures, sound, video decoding |
| `src/vm.cpp` `src/engine.cpp` `src/walk.cpp` `src/state.cpp` | Script machine, stage, path finding, snapshots |
| `src/gfx.*` `src/audio.*` `src/scenes.*` | Rendering, mixing, per-location effects |
| `src/widen.*` `tools/panels.cpp` | Side panel experiments (not used by default) |
| `src/main.cpp` `src/hud.inl` `src/pad.inl` | Program, interface, gamepad |
| `assets/menu.dat` | Menu animation (original artwork) |

## Credits

SDL2 (zlib), stb (public domain), pl_mpeg (MIT), fonts Metamorphous and Alegreya (SIL OFL). Menu and interface artwork was generated for this project with ElevenLabs and contains nothing from the game.
