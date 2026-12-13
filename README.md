# Ninja Gaiden Recompiled

A native PC port of **Ninja Gaiden** (NES, USA), built with
[NESRecomp](https://github.com/mstan/nesrecomp). The game's own 6502 code is
recompiled to C and runs natively, cycle-accurate, at the speed of the real
console, with additions the NES could never do:

- **120 / 180 / 240 pictures a second.** In-between pictures for
  high-refresh and FreeSync / G-Sync monitors at 4x resolution, so things
  can move a quarter of a NES pixel at a time. The pictures are put
  together on the **graphics card**, which keeps 240 steady even on modest
  PCs.
- **Monitor or TV, one switch.** *High-refresh monitor* (240, VSync off) or
  *60 Hz TV* for a plasma or CRT (the TV's own 60, VSync on, whole-pixel
  scaling sized to the screen). Tested on an i5 with a plasma TV: every
  frame exactly one TV refresh.
- **Smooth scrolling.** The NES camera moves 1.5 pixels a frame as a
  1, 2, 1, 2 limp; here the scenery glides at an even speed, also at 60.
  **Camera easing** (Softest+ by default) lets it speed up and slow down
  over a sixth of a second instead of jumping from standing still to full
  speed in one frame, which the fine fences of Act 1 showed as a flash.
- **Steady lanterns and enemies.** The game places its objects with a
  camera rounded the other way from the scenery's, so on a NES the item
  lanterns wobble a pixel against the wall as you run. They are drawn where
  they belong.
- **Character glide.** Ryu, the enemies and the bosses glide between the
  game's positions instead of hopping in uneven steps, also while Ryu's legs
  change pose. Characters jumping up to the status bar stay in one piece,
  and enemies that keep changing their whole picture (the hawks of 4-2) are
  drawn exactly where the game puts them.
- **Still softening: easy on the eyes on LED/LCD monitors.** On a sharp
  monitor the picture looks a little soft while it scrolls and razor sharp
  the instant it stops, so every start and stop flickers between the two.
  Here the playfield is softened very slightly while the camera is still and
  the softening fades out as the camera speeds up (and back in as it slows),
  so the sharpness never jumps. The status bar stays sharp. See
  "Still softening" below.
- **A calm game over.** After the last life the game cycles the background
  through bright colours for three seconds; the background stays as it was
  (menu: Game over flash).
- **No sprite flicker.** Every sprite is drawn every frame (the NES can only
  draw 8 per line; up to 25 share a line in this game).
- The **cinema scenes** are shown exactly as the NES drew them, an **edge
  crop** hides the NES's scrolling garbage, an in-game **settings menu**,
  save states with pictures, PS3 / PS4 / generic controllers, and the mouse
  pointer hides itself while you play.

Everything above changes only the picture; the game itself runs exactly as
on a NES, slowdown included. Each feature can be switched off in the menu.

**You need your own ROM.** This repository contains no game data. You must
supply a dump of *Ninja Gaiden (USA)*
(SHA-1 `ca513f841d75efeb33bb8099fb02beeb39f6bb9c`); the program checks it is
the right one before it runs.

## Download

Get the latest version from the
[Releases page](https://github.com/gabbycat4/NinjaGaiden1Recomp/releases/latest):

- **Linux:** `NinjaGaiden1Recomp-x86_64.AppImage`. Mark it executable
  (right-click, Properties, Permissions, or `chmod +x`), then double-click it.
  It is built on CachyOS with a current SDL inside (native Wayland, better
  controller support), so it needs a current system: CachyOS, Arch, the
  latest Fedora and similar. On Ubuntu/Mint, build it yourself (see Building).
  The game keeps its `config.ini` **next to the AppImage file**, so give it a
  folder of its own.
- **Windows:** v1.0.0's `NinjaGaiden1Recomp-Windows-x64.zip` stays on the
  Releases page; newer versions are Linux only (they could not be tested on
  Windows). Fork the repository and build it yourself if you like.

The first time, the game asks for your ROM and checks it.

## Monitor or TV? One switch

In the menu (Escape): **Smooth motion -> Screen**. Pick what you play on and
the game sets everything else, then **restart the game** so the frame timing
follows too:

| Screen | What it sets | For |
|---|---|---|
| **High-refresh monitor (240)** | 240 pictures a second, VSync Off | an LCD / LED / OLED monitor of 120 Hz or more with FreeSync or G-Sync |
| **60 Hz TV (plasma, CRT)** | 60 pictures a second (the TV's rate), VSync On, Integer scaling On, Linear filter Off, the picture size that fits the screen in whole pixels; Even scrolling at 60 | a plasma TV, a CRT, or any 60 Hz screen |

**Why a plasma TV (or a CRT) wants 60, not 240.** A CRT or a plasma shows
each picture as a short burst of light, so motion stays sharp to your eye.
An LCD/LED monitor holds each picture until the next one and your eye smears
it; the 240 pictures a second exist for those monitors. A TV's HDMI input
takes 60 pictures a second, never 240: sending more with VSync off only tears.
So on a TV the game runs at 60 with VSync on, and the console is paced at the
TV's exact rate (60.00 or 59.94 instead of the NES's 60.0988), so no frame is
ever skipped.

**Even scrolling at 60** (on by default): the NES moves the camera 1, 2, 1, 2
pixels a frame, which reads as a stuttering background on a sharp plasma or
CRT. With it on, every frame shows the scenery at its even position (a
quarter-pixel grid on the 4x picture) and the characters glide the same way.
Turn it off for the NES's exact motion.

**TV resolution:** the Screen switch picks the largest picture size that fits
the screen's height in whole pixels: 4x (960 x 896) on 1080 lines, 3x (720 x
672) on a 768-line plasma.

**On the PC: no double VSync.** A desktop compositor that also syncs to the
screen (XFCE's, by default) makes every other picture wait two refreshes: the
game stutters at about 40 frames a second. On XFCE: *Settings -> Window
Manager Tweaks -> Compositor*, untick *Enable display compositing* (or tick
*Display fullscreen overlay windows directly* and play fullscreen with F11).

**On the TV itself:** use *Game* mode, turn off motion smoothing, and set the
picture size to *Just Scan* / *Screen Fit* (no overscan). Plasma screens can
keep a faint image of things that never move (the status bar): take breaks,
and turn on the TV's pixel shift if it has one.

## Still softening (easy on the eyes)

If starting and stopping on an LED/LCD monitor gives you a flash, a blur or
eye strain, this is for you.

**Why it happens.** A CRT or plasma flashes each picture briefly, so a
picture looks equally sharp moving or still. An LED/LCD *holds* each picture
until the next one. While the screen scrolls your eyes follow the motion,
and a held picture smears slightly across your retina: moving pixel art
looks a little soft. The moment the camera stops, the smear is gone and the
picture snaps to razor sharp. The switch, soft to sharp at every stop and
sharp to soft at every start, is what reads as a flash. Fine patterns (Act
1's fences) show it most.

**What the game does.** Most fixes try to remove the softness while moving
(strobing, black frames, more pictures per second); they help, but the jump
stays. Still softening works from the other side: when the camera is still,
the playfield gets a very light softening, close to how it looks while
moving. As the camera speeds up, the softening fades out (the monitor's own
motion softness takes over); as it slows down, it fades back in, over the
same sixth of a second as the camera easing. So the sharpness never changes
suddenly. The status bar never moves, so it stays sharp.

Menu **Picture -> Still softening**: Off / Light (30%) / **Medium (40%,
default)** / Strong (50%). It changes at once, so you can compare while
standing on the fences. It needs 120-240 pictures a second; the 60 Hz TV
mode leaves it off (a plasma or CRT doesn't need it). It works best with
Camera easing Softest+. First built for our Final Fantasy Mystic Quest
recomp.

## Recommended settings

**Pick your screen first:** menu **Smooth motion -> Screen** (see "Monitor or TV?"
above) sets pictures per second, VSync and scaling in one go.

The game starts with these already on, except two you set yourself:
**Pictures per second** starts at 60, because only high-refresh monitors
benefit from more, and the game opens in a window (press **F11** for
fullscreen). In game, press **Escape** (or the right shoulder button) for the
menu:

| Menu | Setting | Recommended |
|---|---|---|
| Smooth motion | Screen | **High-refresh monitor** or **60 Hz TV** (sets the rows below and VSync) |
| Smooth motion | Even scrolling at 60 | **On** (at 60 pictures a second) |
| Smooth motion | Pictures per second | **240** or **180** on a 240 Hz FreeSync/G-Sync monitor; your monitor's rate or lower otherwise; **60 (off)** on a 60 Hz monitor |
| Smooth motion | Camera easing | **Softest+** (Softest or Gentle follow the game a little closer, Quick for the game's instant starts) |
| Smooth motion | Character glide | **On** |
| Smooth motion | Second core | **On** |
| Picture | No sprite flicker | **On** |
| Picture | Still softening | **Medium (40%)** on an LED/LCD monitor (Light if it looks too soft, Off for always-sharp) |
| Picture | Game over flash | **Steady** (the background stays calm after the last life; As the game: the bright colour cycling) |
| Picture | Edge crop | **Standard** |
| Graphics | VSync | **Off** with FreeSync/G-Sync; **On** without |
| Display | Fullscreen | On (**F11** toggles) |

Settings are saved in `config.ini` beside the program (beside the `.AppImage` file for the AppImage).

## Troubleshooting

- **Stutter at 120/180/240:** check that VSync is Off and your monitor's
  FreeSync/G-Sync (on KDE: Adaptive sync *Always*) is on, and that
  **Second core** is On. Close busy programs. On Linux the game keeps its
  two busy threads on separate CPU cores by itself (`CYC_PIN=0` turns that
  off); on Windows, try 180 if 240 isn't steady.
- **Starting and stopping looks like a flash on fine patterns:** set
  Camera easing to Softest+ and Still softening to Medium (both the
  defaults); try Strong if you still see it.
- **The controller stops responding:** a controller that was connected for a
  long time can stop sending input: unplug it and plug it back in.
- **The sound comes out of a PS4 controller:** a wired PS4 controller is also
  a sound card. Pick your speakers in your system's sound settings (Linux:
  set the controller's audio profile to *Off*).
- **The AppImage won't start:** it needs a current Linux (CachyOS, Arch,
  the latest Fedora). On older systems (Ubuntu 22.04/24.04, Mint) build it
  yourself (below). If FUSE is missing, run it with
  `--appimage-extract-and-run`.
- **The AppImage starts with different settings, or stutters at 240:** it
  keeps `config.ini` next to the `.AppImage` file, and a fresh one has VSync
  On. Give each game its own folder, and pick your Screen in the menu.
- **On a plasma / CRT the game stutters at about 40 frames a second:** a
  desktop compositor is syncing a second time; see "Monitor or TV?" above.
- **Wrong ROM:** the game only accepts the USA release; other dumps are
  refused before the game starts.

## Building

Only needed if you want to change the code. You need Git, CMake 3.20+, a
C/C++ compiler, Python 3.11+ and SDL2.

**Linux** (Arch/CachyOS: `sudo pacman -S git cmake ninja sdl2 python`;
Debian/Ubuntu: `sudo apt install git cmake ninja-build build-essential libsdl2-dev python3`):

```sh
git clone --recursive https://github.com/gabbycat4/NinjaGaiden1Recomp.git
cd NinjaGaiden1Recomp
cp /path/to/your/rom.nes ninjagaiden.nes
cmake -S . -B build-play -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-play --parallel
./build-play/ng1recomp ninjagaiden.nes
```

To make your own AppImage of it (CachyOS/Arch, with SDL inside):
`bash tools/release/make_appimage.sh` (needs `patchelf`, `sdl2-compat`, `sdl3`).

`--recursive` also downloads the engine and the menu (they are submodules).
If you cloned without it, run `git submodule update --init --recursive`.
The first configure takes a while: it builds the recompiler and translates
the game.

## Controls

Keyboard and controllers are rebindable in the launcher's Controls page.

| | |
|---|---|
| Escape / right shoulder | Menu |
| F7 | Save states |
| F8 | Rewind (off by default; turn on in the menu) |
| F11 | Fullscreen |
| Tab | Fast forward |
| F12 | Screenshot |

## Command line

Every menu setting also has an option for one run (it does not change
`config.ini`): `--present-rate N`, `--camera-easing 0|1|2|3`,
`--char-glide 0|1`, `--emu-thread 0|1`, `--screen-shake 0|1`,
`--no-sprite-limit 0|1`, `--sprite-order 0|1`, `--overscan T,B,L,R`.
`--plain 1` shows the engine's own picture for comparing. Developer logs:
`--scroll-log FILE`, `--oam-log FILE`, `--ppu-log FILE`;
`CYC_PACING_LOG=FILE` for picture timing, `NG1_LAYER_CHECK=1` compares the
graphics-card pictures with the CPU's (slow: only for testing),
`CYC_GPU_LAYERS=0` draws every picture on the CPU as before.

## How it works

The NESRecomp engine runs the recompiled game cycle by cycle. This project
adds a presentation layer (`src/ng1_extras.c`) through the engine's
`HOST_EXTRAS` interface:

- each frame the screen is split into **scroll bands** from the PPU's
  per-line scroll (the status bar and the playfield, split at line 56 by
  the game's sprite-0 hit); the playfield follows a moving average of the
  game's camera (6 / 8 / 10 frames for Gentle / Softest / Softest+) or a
  4-step average (Quick), and is redrawn from the background alone at its
  smoothed position;
- sprites are matched frame to frame (by tile, flips and palette, then by
  position when a character changes its picture) and grouped into
  characters. Objects the game places with its other-rounded **sprite
  camera** (worked out from the lanterns: it matches 99% of frames) are
  moved to where the scenery's camera puts them, and never grouped with
  Ryu;
- the **cinema scenes** switch graphics banks halfway down the screen; a
  self-check compares the redrawn picture with the NES's own every frame
  and shows the NES's picture whenever they differ;
- with a picture rate above 60, the next NES frame runs on a second core
  while the in-between pictures are shown, so they stay evenly spaced;
- **GPU layers:** once a frame the CPU builds a few native-size layers (the
  scenery per scroll band, the sprites per gliding group, front and behind)
  and the graphics card places them for every picture, so nothing is
  redrawn 240 times a second;
- the console is paced at its own 60.0988 frames a second on a monitor and
  at the TV's exact rate (60.00 / 59.94, VSync as the clock) on a TV.

`notes.txt` has the measurements behind each feature, and the harnesses in
`tools/` (`glide_harness.c`, `split_harness.c`, `bird_harness.c`,
`dup_harness.c`) replay the smoothing on recorded play without a window,
which is how every change was checked.

## Help wanted

Emulating one NES frame takes about 10 ms on a Ryzen 7 2700, which is why
the second core is needed above 60. Optimizations in the engine are welcome.

## Credits and licences

- [NESRecomp](https://github.com/mstan/nesrecomp) and
  [recomp-ui](https://github.com/mstan/recomp-ui) by Matthew Stanley; their
  own licences apply (see the `nesrecomp` and `recomp-ui` folders). The engine
  submodule points at a fork with window additions (in-between pictures, the
  second-core option and its thread placement, GPU layers, 60 Hz TV pacing,
  generic controller layouts, display-sized windows, a VSync menu row).
- This project's code is licensed under the PolyForm Noncommercial License
  1.0.0 (`LICENSE`): free to use, share and change; not to be sold.
- *Ninja Gaiden* is © Koei Tecmo. This project is not affiliated with Koei
  Tecmo and includes none of the game.
