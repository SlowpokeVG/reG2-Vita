<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/reg2_logo_black.svg">
    <img src="docs/images/reg2_logo_light.svg" width="160" alt="reG2">
  </picture>
</p>

# reG2 for PS Vita

**GTA2 on the PS Vita, natively.** An unofficial port of [reG2](https://github.com/reG2-project/reG2), the rebuilt
GTA2 (Grand Theft Auto 2): the original 1999 game, rebuilt function by function from its decompiled source. The game
logic is the original's own code, so it plays as it always did. Around it come reG2's comforts and extras, and this
port's Vita build, controls, menus and fixes.

You need your own copy of GTA2 for PC (the free 2004 release works) and a Vita that runs homebrew.

<p align="center"><img src="docs/images/vita/night.jpg" alt="GTA2 on the Vita at night, ENHANCED graphics"></p>

## Download

Get `reg2.vpk` from [Releases](../../releases), then see [Install](#install).

## At a glance

- The whole game at the Vita's 960x544 and 60 fps, the game itself at its original 30 steps a second.
- CLASSIC, the 1999 look, or ENHANCED: soft shadows, bloom, headlights that light the road, day and night.
- Twin stick on foot, GAS and BRAKE on R and L, every control on any button or stick direction.
- A 16:9 main menu, a new pause menu with the city map, a CHEATS page with every cheat of the original.
- Autosave, job retry, frenzy respawn.
- The game in your copy's language (English, French, German, Italian, Spanish) or in reG2's translations (Polish,
  Portuguese, Dutch, Russian, Ukrainian, Turkish); with the Buka release's files, its Russian as well.
- Crashes and bugs of the original fixed, reG2's and this port's.

<p align="center"><img src="docs/images/vita/day.jpg" alt="GTA2 on the Vita by day"></p>

## From reG2

[reG2](https://github.com/reG2-project/reG2) is the remaster for PC, Android, the web and the 3DS that this port is
built on. Everything that plays the game is reG2's:

- **The game itself**, from the CriminalRETeam's [gta2_re](https://github.com/CriminalRETeam/gta2_re): the
  original's logic at its 30 steps a second, with the frames in between interpolated, so it plays the same but
  smoother.
- **CLASSIC or ENHANCED** (GRAPHICS, PRESET). ENHANCED on the Vita: true colour, soft shadows, bloom, fire and smoke
  effects, car headlights and brake lights that light the road, new lighting, and the day and night cycle. Each can
  be switched on its own.
- **A real options menu** in place of GTA2 Manager, with every control rebindable.
- **Twin stick controls**, in the style of Hotline Miami: move with one stick, aim with the other, the camera leading
  a little the way you aim. The turrets of the fire truck, tank and gun jeep aim the same way.
- **Saves that don't punish you**: AUTOSAVE after each job, RETRY JOBS from the pause menu, FRENZY RESPAWN for a
  failed kill frenzy, INFINITE LIVES, a church save per city, LOAD GAME with a tab per city.
- **City map and minimap**: the whole city with its districts and gangs, the places you have found, a waypoint the
  arrow leads to; a minimap as a police scanner or a round radar.
- **Extras**: BLOOD EFFECTS (cars keep the blood, feet and tyres leave tracks, shots stain the ground), GUN EFFECTS
  (spent casings, a machine gun smoking after a long burst), camera zoom, HUD scale, an fps counter.
- **Fixes** of the original's crashes and bugs, some of them from the community's patches.

## New in the Vita port

What this fork adds to reG2:

- **The Vita build.** A renderer on [vitaGL](https://github.com/Rinnegatamante/vitaGL) with reG2's ENHANCED effects,
  and the work to run it at 60 fps on the Vita: the map's lighting spread over all three cores, the sprites and
  their shadows drawn from one texture, the HUD in a few draw calls. PROFILER (GRAPHICS) logs where a frame's time
  goes.
- **Vita controls.**
  - Twin stick on foot, attack on R, under the finger while the thumb aims.
  - GAS and BRAKE, controls of their own (R and L by default). In a vehicle their buttons are the pedals alone, so
    Cross, ATTACK's second button, fires a car's gun, and the d-pad's up and down change weapons. DRIVING: PEDALS,
    or CLASSIC to let the stick's up and down drive too, as in the original.
  - Every control on any button, d-pad direction or left stick direction, two per control (BUTTONS and ALTERNATE);
    Square clears one.
  - TOUCH LOOK (off at first): drag the front screen to look around, on foot or driving.
  - The player's name typed on the Vita's own keyboard, and the Vita's buttons pictured in every menu.
<p align="center">
  <img src="docs/images/vita/pause_controls.png" alt="The pause menu: Controls">
</p>

- **A 16:9 main menu**, in new pictures drawn from the original's: the photo at the left, the logo in the middle,
  the bars out to the edge. DISPLAY, MAIN MENU: ORIGINAL brings back the 1999 one.
<p align="center">
  <img src="docs/images/vita/main_menu.png" alt="Main menu">
</p>

- **A new pause menu.** The game behind a shade, the menu in a column, and beside it the city map at once (garages
  marked by what they sell), PROGRESS (the money against the city's target, jobs, frenzies, tokens, each gang's
  respect, the crimes so far), JOBS, CARS, the mission messages, and SETTINGS and CHEATS under tabs. Over it the zone,
  where you stand and the car you are in by name. DISPLAY, PAUSE MENU: CLASSIC keeps the old list.
<p align="center">
  <img src="docs/images/vita/pause_progress.png" alt="The pause menu: PROGRESS">
</p>

- **JOBS.** Every gang job of the district, a tab per gang with its logo, read from the district's script: the jobs
  you can take, those not yet open (with what opens them: the job before, or the respect missing) and those done.
  Pick one and the minimap's arrow points at its phone. MINIMAP ONLY: TARGET ONLY drops the arrows to every gang's
  phones and keeps those to the job's targets and to the job picked in JOBS.
<p align="center">
  <img src="docs/images/vita/jobs_menu.png" alt="The pause menu: JOBS">
</p>

- **CARS.** The cars of the district you are in, each with its sprite in its traffic colours (a gang's car in the
  gang's, with its logo), read from the game's own data, by name: in this district's traffic (one in how many cars at
  most), parked by the script, a gang's car, the police's. Under SPECIAL CARS, the cars this district's jobs ask for
  that are not in its traffic or parked, with how they come: the ambulance to the dead, the fire engine to fires, the
  SWAT van, the FBI and the army at wanted levels 4, 5 and 6, or the job itself. A car's page lists the districts it
  is found in and shows where on the map it comes up in the traffic around you, brighter where more often, the places
  it is parked, and the jobs that ask for it (their cars in yellow in the list); Enter puts the waypoint at the
  nearest place to find it.

<p align="center">
  <img src="docs/images/vita/pause_cars.png" alt="The pause menu: CARS">
</p>

- **CHEATS page.** Every cheat code of the original as a switch, named by what it does: GOD MODE, ALL WEAPONS, KEEP
  WEAPONS, ENDLESS AMMO, DOUBLE DAMAGE, INVISIBILITY, NO LOSS IF BUSTED, FREE CAR SHOPS, OPEN ALL CITIES, ONLY
  ELVISES, MUGGERS EVERYWHERE, NAKED PEDS, MINI CARS, and WHOLE MAP. FRENZY TIME and FRENZY TARGETS make kill
  frenzies easier; MONEY AND RESPECT sets the money, lives, multiplier, wanted level and each gang's respect.
<p align="center">
  <img src="docs/images/vita/pause_cheats.png" alt="The pause menu: CHEATS">
</p>

- **Job briefs your way** (DISPLAY, SUBTITLES): text and highlight in any of the font's colours or brighter ones,
  an outline or a dark box behind, and KEY WORDS ONLY to highlight just a brief's key words.
<p align="center">
  <img src="docs/images/vita/pause_briefs.png" alt="The pause menu: BRIEFS">
</p>

- **Busier streets.** PEDESTRIANS and TRAFFIC (GAME) up to twice the original's, scaled by how much of the city the
  camera shows, so zooming further out (to -6) doesn't empty the streets.
- **Russian twice**: reG2's translation, always there, and the Buka release's texts and styles when its files are in
  the game folder; the port's own menus are translated in both.
- **The intro movie** fills the 16:9 screen; FRAME LIMIT: 60, or 30 ORIGINAL.

## Fixes

The original's bugs fixed in this port, on top of reG2's:

- "Sink or Swim" (Residential) is no longer lost when the crane brings the taxi over the water from the side.
- A car dropped onto a crusher where nobody saw it no longer crashes the game.
- A script command on a character or car the game had no room to create does nothing, where it crashed.
- A car blown up by another car's explosion counts for every car kill frenzy: "20 cop cars with the electro gun" no
  longer wants each car shocked by hand.
- A church saves again for a player who walks out of it by any side and comes back.
- A church save keeps the armour, the jail card and the timed power-ups.
- Downtown's tutorial phone stays dead after a load, and RETRY JOBS takes no checkpoint before the tutorial.
- The MAP shows the job phones and the gangs' phones from the start, as the HUD's arrows already led to them.
- The GTA2 logo no longer shows a line of its edge around the settings pages' title.

Taken from reG2 after this port began: turning on EXPLODING SCORES in a game no longer crashes; the arrows point at
targets at every camera zoom; the MAP moves over the whole city; far 3D sounds are no longer louder than near ones;
a car's emptied weapon no longer stays in the player's hand; the sides of the 16:9 screen count as on screen (peds
there see the player, the scripts see items there); peds see the player as in the original at any CAMERA ZOOM, and
the scripts see all that is drawn; "Sink or Swim" sees the crane by its base; a second crusher crash; BLOOD EFFECTS
skip the blood off the screen.

## Not on the Vita

Multiplayer, the touch controls (the touch screen is for TOUCH LOOK and the keyboard), per pixel lighting, ambient
occlusion, anti-aliasing and heat haze.

## Install

1. A Vita with HENkaku or Ensō, and [VitaShell](https://github.com/TheOfficialFloW/VitaShell).
2. `libshacccg.suprx` in `ur0:data/`, extracted with ShaRKBR33D, as for other vitaGL ports. Without it, reG2 says so
   at start and quits.
3. GTA2's `data` folder from your PC copy in `ux0:data/reG2/data/` (`ux0:data/gta2/data/` works too): `fstyle.sty`,
   the cities' `.gmp`, `.sty` and `.scr` files, the `.gxt` texts, and `GTAudio/` for the music. Without it, reG2
   says where to copy it.
4. Install `reg2.vpk` with VitaShell.

The first start compiles the shaders, which takes a few seconds; they are kept in
`ux0:data/shader_cache/REGG00002` after that. Delete that folder if the graphics look wrong after an update.

Settings (`gta2_registry.ini`), saves (`player/`) and the log (`reG2.log`) go to `ux0:data/reG2/`.

## Performance

At the default camera the game is meant to run at 60 fps, and most of the time it does. It drops below that when
there is much more to draw than the original ever had on screen at once: the camera zoomed all the way out, a city at
night full of lights, a fight with many explosions, or crowds and traffic raised on GAME.

To help, switch on OPTIONS, GRAPHICS, PROFILER, play the scene that slows down for a minute, and attach
`ux0:data/reG2/reG2.log` to an issue. Every 5 seconds it writes where the time of a frame goes.

## Reporting bugs

Open an [issue](../../issues) with what happened, which release, and `ux0:data/reG2/reG2.log`. After a crash, also
attach the newest `ux0:data/psp2core-*.psp2dmp`.

## Building

Needs VitaSDK, clang 19 or later, CMake 3.20 and Ninja, plus SDL3 and vitaGL built with the scripts in `port/vita/`.
The steps are in [`port/docs/vita.md`](port/docs/vita.md), with how the port works.

```bash
cmake -S port/vita -B build_vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/port/vita/toolchain-vita-clang.cmake -DSDL3_DIR=<prefix>/lib/cmake/SDL3 -DGTA2_VITAGL_PREFIX=<prefix> -DCMAKE_BUILD_TYPE=RelWithDebInfo
```

```bash
ninja -C build_vita
```

The rest of the repository is reG2's, with its desktop, Android and web ports; see
[reG2](https://github.com/reG2-project/reG2) for those.

## Credits

- Based on reG2, https://github.com/reG2-project/reG2, by the reG2 contributors.
- reG2 is built on [gta2_re](https://github.com/CriminalRETeam/gta2_re) by the CriminalRETeam, and the credit for
  the game code goes to them: they rebuilt GTA2 (PC, version 10.5) function by function.
- [vitaGL](https://github.com/Rinnegatamante/vitaGL) and vitaShaRK by Rinnegatamante, [VitaSDK](https://vitasdk.org),
  [SDL3](https://libsdl.org).
- The Vita port's code is written with AI coding tools (Claude), directed and played on a Vita by SlowpokeVG.

## License

As reG2's: the port's own code (`port/`) and the workflows (`.github/`) are under the
[GNU AGPL 3.0 or later](port/LICENSE). If you share or host a modified version, share its source too, and keep the
"Based on reG2" attribution ([`port/NOTICE`](port/NOTICE)). The game code in `Source/` comes from gta2_re, which has
no license, and is not ours to license.

Grand Theft Auto and GTA2 are trademarks of Take-Two Interactive. Not affiliated with Rockstar Games, Take-Two or the
reG2 project. No game data included.
