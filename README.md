# LotC Remaster

An unofficial engine, written from scratch in C++17, that plays an unreleased 1998
point-and-click adventure from the player's own copy of its data files.
Targets: Windows 11 and Linux.

**This repository contains no game art, audio, scripts or executables.** You need your
own game folder. All rights to the game and its characters belong to their owners;
this project is not affiliated with them.

## Status

Not playable yet: there is no window, sound or video playback.

| Part | State |
|---|---|
| Resource libraries, bitmaps, fonts | working |
| Script VM, message bus, animations, buttons, timers | working; all 57 locations load in a headless smoke test |
| Walking, path finding, perspective scale | working in one location; links between zones untested |
| ADPCM audio decoder | written, untested |
| Save / restore | not started |
| Video decoder, window, renderer, audio mixer | not started |
| Widescreen, HD and pixel-art modes, lighting, reflections | not started |
| New menu, quality-of-life features, New Game+ | not started |

## Headless test

    g++ -std=c++17 -O2 src/*.cpp tools/headless.cpp -o headless
    ./headless <game folder> <output folder> "t120 c300,400 t40 sshot i"
