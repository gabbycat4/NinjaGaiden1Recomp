## What's new in v1.2.0

- **Still softening: easy on the eyes on LED/LCD monitors** (new, on by
  default). On a sharp monitor, scrolling pixel art looks slightly soft and
  snaps to razor sharp the instant it stops: a flash at every start and
  stop. Now, when the camera is still, the playfield is softened very
  slightly, and the softening fades out as the camera speeds up and back in
  as it slows, so the sharpness never jumps. The status bar stays sharp.
  Menu Picture -> Still softening: Off / Light / Medium (default) / Strong.
  Needs 120-240 pictures a second; the 60 Hz TV mode is unchanged.

## v1.1.0

- **Steadier 240 on the graphics card.** In-between pictures are now put
  together by the graphics card (GPU layers): the evenest picture timing so
  far, and room to spare on older PCs.
- **Monitor or TV, one switch** (menu Smooth motion -> Screen): *High-refresh
  monitor* (240, VSync off) or *60 Hz TV* for a plasma or CRT (the TV's own
  60, VSync on, whole-pixel scaling). Tested on an i5-4670K with a plasma
  TV: every frame exactly one TV refresh. *Even scrolling at 60* keeps the
  scenery gliding at 60 too.
- **Softest+ camera easing** (the new default): starts and stops ramp over a
  sixth of a second, so fine patterns like Act 1's fences don't flash on
  LED/LCD monitors.
- **Plain 60 timing at 240:** fixes lag and dropped pictures in Act 2-1.
- **Characters jumping up to the status bar** no longer split in half (the
  green ninja and Ryu in 4-2); the item icon stays put.
- **The hawks of 4-2** no longer look shaky or doubled.
- **Calm game over:** the bright colour cycling after the last life is gone
  (menu Picture -> Game over flash: Steady / As the game).
- **Controllers:** PS3 pads and other pads SDL doesn't know get a working
  layout. The mouse pointer hides itself while you play.
- Newer engine (NESRecomp fork, the same as Mega Man 2's).

## Download and play (Linux)

You need your own dump of **Ninja Gaiden (USA)**. This download contains no
game data; the game asks for your ROM the first time it starts and checks
that it is the right one.

1. Download **NinjaGaiden1Recomp-x86_64.AppImage** into a folder of its own
   (the game keeps `config.ini` and your settings next to it).
2. Make it executable: right-click, *Properties*, *Permissions*, tick
   *Allow executing as program* (or `chmod +x NinjaGaiden1Recomp-x86_64.AppImage`).
3. Double-click it and pick your ROM when asked.
4. In the menu (Escape): **Smooth motion -> Screen** - *High-refresh monitor*
   or *60 Hz TV* - then restart the game once.

The AppImage is built on CachyOS with SDL inside and needs a current Linux
(CachyOS, Arch, the latest Fedora). On older systems (Ubuntu 22.04/24.04,
Mint), build it yourself - see the README.

**No Windows build** for this version: it could not be tested. v1.0.0's
Windows zip stays available, and the code builds on Windows if you'd like
to try (see the README).

### Controls
Escape (or the right shoulder button) opens the menu. F11 fullscreen,
F7 save states, F8 rewind, Tab fast forward.
