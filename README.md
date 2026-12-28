# Lord of the Clans - Remaster

![The main menu, moving: a camp by night](docs/menu.webp)

**Trailer** (90 seconds, on YouTube):

[![Watch the trailer on YouTube](https://img.youtube.com/vi/xNKv51zhS8k/maxresdefault.jpg)](https://youtu.be/xNKv51zhS8k)

[▶ Watch the trailer](https://youtu.be/xNKv51zhS8k)

An unofficial, from-scratch engine for *Warcraft Adventures: Lord of the Clans* (1998, unreleased), for Windows 10/11 and Linux.

**No game files are included.** The engine reads your own copy of the game: pictures, sounds, voices, videos and scripts stay in your folder and are never changed. This project is not affiliated with or endorsed by Blizzard Entertainment.

## Download

The complete packages for Windows 10 / 11 and Linux (64-bit) are on the [Releases page](https://github.com/slipciok85/lotc-remaster/releases).

## Install

1. Unpack the program anywhere.
2. Start `lotc-remaster.exe` (Windows) or `./lotc-remaster` (Linux).
3. If it does not find the game, drag the folder that contains `BOOK.INI` and `W4` onto the window. It is remembered.

Needs OpenGL 3.3. The Linux package needs a 64-bit system with glibc 2.38 or newer, for example Ubuntu 24.04, Debian 13 or Fedora 39.

Command line: `lotc-remaster --game <folder>`. With `--backgrounds <folder>` the program does not start the game but writes every background of your copy to that folder as it looks in 16:9, together with a page (`index.html`) that shows them all and compares the widened ones with the original 4:3. Settings and saves live in the user's own data folder (`%APPDATA%\LotCRemaster` or `~/.local/share/LotCRemaster`).

## What is new

- **16:9 on or off**, chosen in the options (off is the original 4:3); wider screens keep a 16:9 picture. Forty-five places of the original are only as wide as 4:3. In 16:9 they now go on to both edges of the screen: newly painted rock, walls, trees and sky in the manner of the old pictures, and ground, pillars and fences continued with parts of the place itself, put together on your computer from your own copy. Places that look otherwise later in the story (the airship on the mountain path, the dark council cave, the lookout with its tree in pieces) are just as wide. What the game lays over a place and used to be cut off at its old edge (smoke, mist, a wing, a cloak) is finished there as well. Nobody stops, vanishes or turns up at the old edge any more: whoever leaves a place or comes into it walks as far as the edge of the screen, or behind the wall, rock or tree that stands there, and the animations that broke off there (a leap at a rope ladder, a bird, a rat, bats, a spear) have been given the steps they were missing. Notices, maps and scrolls are shown whole: the board, the wall or the table behind them goes on, and so does the arm that holds a scroll. In the castle yard the ram stands farther to the right.
- **Three art styles**, switchable at any time (F2). *Original*: the painted pictures scaled up cleanly. *HD*: your own game pictures enlarged three times by a small neural network that runs on your computer; each picture is made once and kept (about 1.2 GB for the whole game, in the folder `HD` inside your folder of the original game, so that newer versions find them again; needs a processor with AVX2). The work begins in the main menu, as soon as the program starts, with the place of your last save and the next ones on the way; the others follow in the background while you play. A place that is not ready yet is shown in the Original style. *Pixel Art*: every scene redrawn live as chunky pixels with its own small palette.
- **Light and shadow:** light sources are marked by hand in every location. Characters are shaded by them and cast their own outline on the ground; flames flicker on everything around them. The side of a figure that is turned to a lamp, a doorway, a window or lava carries a thin edge of that light.
- **Soft glow** around fires, candles, lamps and molten metal, in the colour of their own light and trembling with the flame (*Picture, Glow*).
- **Painted detail in HD:** the enlarged pictures of all places get the fine surface that 640 dots could not hold: grain of stone on walls and floors, fibres along the boards, light strokes of a brush elsewhere. It lies in the picture itself, follows its light and leaves figures, flames and faces alone. Things that stand or lie on the ground get a soft shade of contact along their own lower edge, and torn threads of cobweb are drawn whole, along the dots of the original.
- **Things underfoot:** a few small things lie on the ground, as they suit the place: pebbles, leaves, straw, chips of wood, bones, lumps of snow, splinters of ice. When Thrall walks into them they roll away, fly up and sway down or crumble, and stay where they fell. They have no part in the story (*Effects, Things underfoot*).
- **Water that belongs to its place:** puddles, the moat, the shore and the swamp mirror what stands behind them, move a little and have damp edges that run into the stone. The flat green patches on the stairs of the first dungeon keep their place and outline, but are wet stone now, also while they are mopped and while a guard slips on them (*Effects, Water reflections*).
- **Shades of the same kind everywhere:** doors, crates, barrels, machines and icicles stand in the light of the painting, people and beasts are shaded as round bodies; painted shades stay with their things when somebody walks by.
- **Blasts with real smoke:** the explosions in the ogres' cave and of the three lamps on the ridge are the game's own drawings, in their own shape, colours and time. 256 colours could not hold thin smoke: it had hard dark rims and fell apart into dots. In HD the program works out how much of the background shows through each dot, so the cloud has a soft rim, thins out and drifts away, while the flying pieces stay sharp.
- **Film grain:** soft specks as on old film stock, new in every picture, set in steps of ten percent; a light touch of 10% is on from the start (*Picture, Film grain*).
- **Water, ice and weather:** rippling reflections on water, still ones on ice, light shafts, snow, embers, fog, dust, fireflies.
- **Made for modest computers too:** places are prepared ahead beside the game, and pictures that wait for HD are kept packed in memory; glow and particles are computed sparingly, and HD lowers the cost of its light and shadow by itself when the graphics card cannot keep up.
- **HD videos while they play:** a very small neural network, trained to imitate the large one, enlarges every video frame three times on the graphics card. Nothing is prepared or stored. Before that, slopes of colour that the old compression had cut into steps and blocks are made even again; outlines and the edges of shades stay sharp.
- **Living pictures:** birds cross the sky, bats the caves, moths circle the lamps, feet raise dust or splash, smoke rises from fires, rain passes, daylight changes, places melt into each other. Rain falls in four sheets, thin and close together far away, longer and faster near by. In the rain, drops leave rings on water and wet ground shines. Each can be switched off.
- **Smooth motion:** walking and camera follow the speed of the monitor; camera moves in the 12 fps videos are shown at 30. The drawings themselves are never altered.
- **Contextual interface:** the pointer shows what a click will do (walk, use, take, talk, open, leave), with the object's name above it (button hints are optional). Hold for an action wheel. The original parchment menus are available as the Classic interface. Subtitles and messages are written on parchment (optional), and saved games hang in painted frames with the name of the place.
- **Full gamepad support:** direct walking, automatic selection of nearby objects, vibration, Xbox and PlayStation symbols.
- **Pointer:** animated and fitted to what it touches: an eye to look, a book to read, a hand to use or take, a horn to talk, a door to open, weapons for beasts, an arrow for a way out, boots for ground you can walk on. A click always does what the sign shows, and the right button does the other thing (use what has an eye, look at the rest). The pointing hand bends its finger when a button is pressed. The name of the object stands above it. The size is set in the options (*Gameplay, Pointer size*).
- **A map of the journey:** when the hero reaches a new part of the world for the first time, a painted map shows the way he has come. It can be skipped with a click or turned off (*Gameplay, Travel map*).

  ![The map of the journey](docs/journey.webp)

- **A living menu that follows the story:** the camp lies in the night at first, later in falling snow, and at dawn near the end. Clouds drift past a moon with a soft, breathing glow, mist moves through the valley, and sky, mountains and camp shift against each other as the view slowly turns. The hero is lit by the fire as it flares and sinks.

  ![The moving pointers](docs/pointers.webp)

- **Sound:** the voices, music, steps and effects of the game are its own, only cleaned and levelled. The old recordings, those of the films as well, are brought to the speed of a modern sound card along a smooth curve, so the metallic rasp in the high notes is gone. Behind them lies the sound of the place, recorded for this project (made with ElevenLabs and PixelLab): single drops in a cellar, wind, fire, a stream, birds, crickets, rain, lava, a distant camp; each comes from where its picture is. *Added sounds* in the options turns all of that off. The game's own tunes were recorded in one channel: *Wide music* gives them a room around the listener without changing a note. Music flows from place to place; separate volume controls; in a pause a speaking voice waits and goes on where it stopped.
- **Actions that nobody recorded:** many things in the campaign happened in silence. Kicks and slaps, doors, ladders, jumps, torn cloth, a falling pencil, lightning, steps on stairs and in water have a sound of their own now, kept quiet beside those of the game.
- **Normal and Hard difficulty.** In Hard things have no name until you have looked at them, and there are no hints, no highlight and no quick saves.
- **No more jumps:** between two parts of the floor (doorways, steps) the hero of the original was simply on the other side at once, in almost every place; now he walks. The drawings of all figures are shown exactly as they were made.
- **The original title** stands over the main menu. It is read from the opening film of your own copy and enlarged on your computer; it is not part of this program.
- **The hero waits in the camp of the main menu.** He stands beside the drum, scaled to it and lit by the fire, and every now and then he stretches, scratches his head, looks out over the valley or kneels down. Click him and he answers (eight lines in the voice made for this project). These are his own movements from the game: they are read from your copy, enlarged on your computer (once, in the background) and are not part of this program.
- **Subtitles** with size control, and a log of everything said so far. The films have them as well: the lines and their times lie in the files of the game, but it never showed them. A few films have no lines there; they are read from a file `campaign-films.txt`, if you have one (`film <tab> from <tab> to <tab> English <tab> Polish`, times in seconds).
- **Found in the files and brought back:** the first opening film, made from the first screenplay with its own voices, and now told as a memory inside the later one: a new game begins with one opening made of both, at one pace from beginning to end; more than thirty gestures of the waiting hero in two files that nothing opens (the game uses four); a pile of garbage in the first cell that can be searched; flies about the orc who drinks; one more round of the snow beasts on the pass, in which they leap and crack their heads together; seven recordings of the runaway mechanical chicken, one for each flight that was silent; five lines that nobody could hear or read (three of them were never recorded and have new voices, which imitate no actor). More than a hundred moments that were drawn but never got a sound have one now, set to the frame at which something happens: hands in a heap of garbage and the flies that leave it, a rat at its bone, a rope ladder, beasts that wrestle, hounds, a pig, lightning, a fall in deep snow. All of it is on from the start and has one switch: *Gameplay, Restored content*. With the switch off a new game begins with the later opening film alone.
- **Finished where the game was not:** closing titles over the sign of the clan and with drums, as the screenplay asks (the picture is taken from the last film of your own copy); quiet music written for six films that had none, each tune made for what its film shows and kept under the voices.
- **Revised gameplay**, on from the start, with one switch (*Gameplay, Revised gameplay*); the puzzles and their solutions stay as they were.
  - *The hero helps himself.* After three vain attempts, or at once with H, he says a thought about what is still to be done; first a hint, then a plainer one. Not in Hard.
  - *Every attempt is answered.* Here and there the game simply did nothing: no word, no movement. Now he says shortly that it was tried in vain, so that nobody has to wonder whether the click was heard.
  - *Less travelling back and forth.* T (or a press of the right stick, or *Travel* in the pause menu) opens the painted map with the known places that can be reached, each with a small picture; the hero goes there at once, by the game's own roads. Films on the way that you have not seen are still shown.
  - *The stomach of the dragon* explains itself: he says what he sees there, what the acid does, and why a thing did not work.
  - *People notice what has happened.* On a later visit they have new words for him: 26 lines in new voices, which imitate no actor.
- **Save anywhere**, also in the middle of a talk or a puzzle of New Game+: such a scene is there again from its beginning after loading, and nothing of it is lost.
- **Slips mended:** misspellings in the English subtitles of the campaign (seventeen of them), five sounds that the scripts call for but the files do not contain, and a way to lose the pointer for good by taking a thing from the bag while the hero walks out of the picture.
- **Text in English or Polish** (Options, Language): menus, interface, hints, puzzles and all of New Game+; voices stay English. The names of things and people in the original campaign are in Polish as well. Its conversations belong to the game, so they are not included: with a file `campaign-pl.txt` in the game folder (lines of `16 hex digits <tab> text`, see `src/lang.h`) they are shown in Polish too; the file is kept beside the settings, so it is needed only once.
  - *Po polsku:* menu, interfejs, New Game+ i nazwy przedmiotów są w grze od razu (Options, Language). Rozmowy z kampanii gra bierze z pliku `campaign-pl.txt`, jeśli go masz: wystarczy wkleić go do folderu programu albo do folderu gry; można go też przeciągnąć na okno gry.
- **The next line at a click:** while somebody speaks, a click goes on to the next sentence. Answers that were already given are paler in the list. *Walking pace* (options, 100 to 200%) makes the hero walk faster.
- **Played from the keyboard, if you like:** W A S D or the arrows walk, E uses the nearest thing, Q looks at it or puts an item away, R talks.
- **A highlight that tells more:** while Space is held, every thing shows the sign of what can be done with it, ways out have an arrow and, once you have been there, the name of the place they lead to; what was looked at already is paler.
- Quick save, autosave, ten save slots with pictures (writing over one takes a second click), videos that end only at a second press as long as they were never seen to their end, fast-forward, finish-walking.

## New Game+

*New Game* stays the original campaign. *New Game+* is the same campaign with a second story beside it, *The Drum of Names*: the search for the broken drum of a small, forgotten clan. All its places, characters, puzzles, texts, voices and music are new and made for this project.

* twelve painted places and seven new characters with voices, a narrator, seven painted story scenes between the chapters, a theme for the main menu (a night camp before a journey), two long pieces of music and ten short tunes
* people who move as smoothly as those of the campaign: thirty-five painted drawings for each, arms that travel from one gesture to the next, breath, a slight sway and nods that follow the voice
* twelve puzzles, each a close look at a painted place of its own (the cover of a locked book, a potter's bench at sunset, a frozen basin, a swamp by night), each with a harder variant in *Hard*
* answers to questions that the campaign leaves open: what the black ale does and who pays for it, why the child was spared, why the old warchief sat alone in the woods, how one leader was caught without a fight, and what became of the dragons
* choices that are remembered: helpers, second solutions, a camp that grows, different endings
* changes in known places of the campaign: visitors, traces and thoughts
* ten meetings on the road between places, each a moving painting with its own voice, sounds and tune; one of the ten even sings
* twenty-four names to find and a *Book of Names* that tells who they were
* characters who can be asked for help with a puzzle
* a journal, hints, travel by cairn and twenty-two achievements

![Twelve new places of New Game+](docs/places.jpg)

The people met on the road, all drawn and animated for this project:

![The ten meetings on the road, moving](docs/meetings.webp)

![Eight of the twelve puzzles, each in its own painted place](docs/puzzles.jpg)

In the new story the hero has an orc voice of his own, made for this project; it is not the voice of the original game and can be switched off (Options, Gameplay). His lines are listed in `assets/plus/me.txt`: line *n* is the recording `me<n>.mp3`, so your own recordings can take their place before `tools/pack-plus.py` is run. Open it from the glowing cairns in the campaign. After the last video of the campaign the story comes to its own end.

## Controls

| Action | Mouse and keyboard | Gamepad |
|---|---|---|
| Walk | Left click, W A S D or arrows | Left stick |
| Use / take / talk / open | Left click, E | A |
| Next line while somebody speaks | Left click, E | A |
| Look, or put an item away | Right click, Q | B |
| Talk | Hold left button, R | X |
| All actions | Hold left button | Hold A |
| Inventory | Bottom edge, right click on the ground, I, 1-9 | LB / RB |
| Show everything interactive | Space or Tab | Y |
| Next object | | D-pad |
| Finish walking | Double click | RT |
| Speed up | Hold F | LT |
| Quick save / load | F5 / F9 | L3 / menu |
| A thought of the hero (hint) | H, or *Hint* in the pause menu | *Hint* in the pause menu |
| Travel to a known place | T | R3 |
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
| `src/sides.cpp` `src/widen.*` `tools/panels.cpp` | Painted sides of the narrow places in 16:9 |
| `src/beyond.*` | What happens beside the old picture in 16:9: ways in and out, animations that go on, what stands in front there |
| `src/gallery.*` | All backgrounds in 16:9 as pictures with a page (`--backgrounds`) |
| `src/main.cpp` `src/hud.inl` `src/pad.inl` | Program, interface, gamepad |
| `src/hd.*` `tools/hd-weights.py` `assets/hd.dat` | HD pictures: network, cache, weights |
| `src/plus.inl` `src/puzzles.inl` `assets/plus/story.txt` `tools/pack-plus.py` | New Game+: engine, puzzles, story, packing |
| `src/plustest.inl` | Automatic playthrough of New Game+ |
| `src/title.inl` | The title over the main menu and the hero in its camp, read from the player's own copy |
| `src/boom.inl` `src/smoke.*` | The blasts: the smoke of the old drawings made soft and thin again |
| `src/ease.inl` | Next line, keyboard, films that ask before they end, walking pace, highlight |
| `src/atlas.inl` | Travel on the painted map |
| `src/road.inl` | The moving pictures of the meetings on the road |
| `src/vnet.*` `src/vnet_data.cpp` `tools/video-net.py` | HD videos: small network and its weights |
| `src/interp.h` | Smooth camera moves in videos |
| `src/montage.inl` `src/tween.h` | The opening made of two films, and the pictures between its drawings |
| `src/credits.inl` | Closing titles |
| `src/revise.inl` `assets/plus/revised.txt` | Revised gameplay: thoughts of the hero, travel, later words |
| `src/cue.h` | Sounds for scenes that have none |
| `src/patches.h` | Which drawings of moving mist, steam and glows have soft edges |
| `src/detail.inl` `tools/detail-tex.py` | Painted detail in HD, shade of contact, whole cobwebs |
| `src/litter.cpp` `src/litter.inl` | Small things that lie about and give way under the hero's feet: what lies where, their pictures, how they move |
| `assets/menu.dat` | Menu animation (original artwork) |

## Credits

SDL2 (zlib), stb (public domain), pl_mpeg (MIT), minimp3 (CC0), Real-ESRGAN compact models by Xintao Wang and contributors (BSD-3-Clause, half-precision copy in `assets/hd.dat`), fonts Metamorphous and Alegreya (SIL OFL). Menu and interface artwork and all pictures, voices and music of New Game+ were generated for this project with ElevenLabs and PixelLab and contain nothing from the game.
