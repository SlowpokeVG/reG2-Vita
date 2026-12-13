> [!WARNING]
> **Not tested much yet.** Expect bugs, and expect it to run **below 60 fps** at times: with the camera zoomed out, at night with many lights, in big fights, and with PEDESTRIANS or TRAFFIC above X1.

reG2 for PS Vita: the whole of GTA2 running natively on the Vita, with reG2's extras.

## New in 1.4

- Russian: the Buka release's text and styles, with the port's own menus translated.
- The camera zooms out further (to -6); each car's headlights light the road as one pool; PEDESTRIANS and TRAFFIC scale with how much of the city the camera shows.
- Fixes from reG2: turning on EXPLODING SCORES during a game no longer crashes; the arrows point at targets at every camera zoom; the MAP can be moved over the whole city; far 3D sounds are no longer louder than near ones; a car's emptied weapon no longer stays in the player's hand.
- A script command on a character or car the game had no room to create does nothing, where it crashed (as the 11.43 fan patch does for one of them).
- "Sink or Swim" (Residential): the job is no longer lost when the crane brings the taxi over the water from the side.
- A car dropped onto a crusher where nobody has seen it no longer crashes the game.
- A car blown up by another car's explosion counts for every car kill frenzy, as it did only for the explosives' ones: "20 cop cars with the electro gun" no longer wants each car shocked by hand.
- CHEATS: FRENZY TIME (a kill frenzy's time X1.5, X2 or X3) and FRENZY TARGETS (X0.75, X0.5 or X0.25 of what it asks for), its timer and counter with them.
- A church saves the game again for a player who walks out of it by any side and comes back; it did only after leaving to the west or the south.
- What is on the sides of the 16:9 screen counts as on screen, where only its 4:3 middle did: peds there see the player and go for him, and the scripts' "is it on screen" tests see items there (from reG2).
- The GTA2 logo no longer shows a line of its edge around the settings pages' title, on a screen bigger than 640x480 (the Vita's included).
- A church save keeps the armour, the jail card and the timed power-ups: the game read them back from a save but never wrote them.
- BLOOD EFFECTS (GAME, under BLOOD, on in ENHANCED; from reG2): cars keep the blood of the peds they run over, and tyres, feet and shots stain the ground. Footprints and stains are drawn one quad each, where reG2 draws them a quad a texel: a quarter of the quads in a massacre.
- GUN EFFECTS (GRAPHICS, on in ENHANCED; from reG2): guns throw out spent casings, and a machine gun smokes after a long burst. The smoke is drawn in one batch with the sprites, where reG2 draws each puff as a sprite of its own.
- CHEATS holds the original's cheat codes, named by what they do and switched on or off at any time: KEEP WEAPONS, ENDLESS AMMO (electro gun, flamethrower or both), DOUBLE DAMAGE, INVISIBILITY, NO LOSS IF BUSTED, FREE CAR SHOPS, OPEN ALL CITIES (from the main menu), ONLY ELVISES, MUGGERS EVERYWHERE, NAKED PEDS, MINI CARS. In a game its MONEY AND RESPECT page sets the money, lives, multiplier, wanted level and the gangs' respect.
- PEDESTRIANS and TRAFFIC moved to GAME, PROFILER and MULTICORE to GRAPHICS; CAMERA ZOOM and SHOW FPS are on DISPLAY only.
- A 16:9 main menu: the frontend across the whole screen, in new pictures drawn from the original's, sized for the Vita. The photo is at the left, the GTA2 logo in the middle, DMA's and Rockstar's logos in the corners, the red and blue bars out to the right edge; the credits and GAME COMPLETE have a picture at each side. DISPLAY, MAIN MENU: ORIGINAL brings back the 1999 menu in 4:3.
- A new pause menu: the game stays behind a dark shade, PAUSED with the district's name at the top, the menu in a column on the left and beside it what the chosen line opens: the city map at once (moved with the sticks once MAP is chosen), PROGRESS (the money against the city's target, jobs, kill frenzies and tokens with bars, lives, multiplier, wanted level, each gang's jobs and respect, the crimes so far), the mission messages, and SETTINGS and CHEATS under tabs (L and R change them). DISPLAY, PAUSE MENU: CLASSIC keeps the old list.
- The map shows the garages by what they sell: respray, car bombs, machine guns, oil slicks and car mines.
- The intro movie fills the 16:9 screen: its own black bars are cut, with eleven lines of the picture above and below and the edges of the logos.
- The intro movie is decoded ahead on a core of its own, where decoding, converting and showing each frame on the main core could take longer than the movie's 15th of a second, and the sound, queued as the pictures were shown, stuttered once they fell behind.
- The 16:9 main menu's photos dissolve into each other over a 6th of a second as the chosen line changes, where the fade ended in a frame or two and the old photo flashed.
- SOFT SHADOWS are blurred from the sprite itself, as on the PC, where the mip level their size on the screen picked was used.
- SOFT SHADOWS no longer jump a pixel or two under a car braking or speeding up (as the camera rises or falls): where the sprite's copy is in the sprite atlas reaches the shadow's pixels apart from the place in the sprite, where both were one number up to 2052 with the place in its last bits.
- Drowning no longer crashes the game: the minimap looked for the drowned player's body, which is gone until the restart.
- The d-pad's up and down bound to the radio's stations (or any other control) no longer stop DRIVING's pedals: the car went with neither R and L, Cross and Square nor the stick, as FORWARD and BACKWARD were left with no button.
- Downtown's tutorial phone stays dead in a save once the tutorial is done, where it rang again after a load and nothing came of answering it; RETRY JOBS takes no checkpoint before the tutorial, which could otherwise be had again (its car, gun and $20000).
- The MAP shows the job phones and the gangs' information phones from the start, where they waited, as the shops and cranes do, for the player to have been there: the HUD's arrows led to them already.
- CHEATS: WHOLE MAP, the MAP and the minimap as if you had been everywhere: nothing dark, every shop, garage, crane and station shown. Switched off, the places you found come back as they were; saves keep them.
- The pause menu opens without the wait for the MAP's gang territories: they are tinted once, as the level starts, where every pause tinted the whole map again and uploaded it.
- DISPLAY, SUBTITLES: the job briefs' TEXT COLOUR and HIGHLIGHT COLOUR, each any of the font's 10 colours (GOLD and TEAL are the original's) or a BRIGHT one, twice as light (BRIGHT GREY is nearly white); OUTLINE: a black SHADOW or OUTLINE around the letters; BACKGROUND: a dark box behind the brief. The pause menu's MESSAGES take the colours and the outline too. KEY WORDS ONLY (on at first; OFF is the original's): HIGHLIGHT COLOUR for a brief's key words only, also in the briefs the original highlights whole but them (the tutorial's and the gangs' phones' among them), which then take TEXT COLOUR.
- A settings page longer than the screen scrolls, with an arrow by its first and last lines while there are more above or under: DISPLAY, with SUBTITLES, ran off the bottom in the CLASSIC pause menu, its hints out of sight, and the other pages crowd closer before they scroll.
- FRAME LIMIT is 30 ORIGINAL or 60: the Vita's screen shows 60 frames a second, so 120, 144, 240 and UNLIMITED drew 60 too. A higher limit set before reads as 60.
- TWIN STICK: the right stick's reticle stays at one distance from the player, three quarters of the way to the screen's top or bottom edge, whatever the push: the push only turns the player, and shots and throws go as far as the weapon takes them, where the reticle went out to the screen's edge and got lost at the sides. R3 still looks further the more the stick is pushed.

## New in 1.3

- The game's sprites and their soft shadows drawn from one texture, in far fewer draw calls.
- The map's work handed to the other two cores with less traffic between them.
- PROFILER shows where the cars' time goes, for the slowdown with TRAFFIC at X8.

## New in 1.2

- The HUD's text and icons drawn in a few draw calls, where each letter was one.
- The other two cores also make the map's vertices ready for drawing, leaving the main core less to do.

## New in 1.1

- The map's lighting (tiles, sprites, shadows) spread over all three of the Vita's cores, where it was all on one, for the same picture. OPTIONS, CHEATS, MULTICORE switches it off to compare.

## Install

1. A Vita with HENkaku or Ensō, and VitaShell.
2. `libshacccg.suprx` in `ur0:data/` (extract it with ShaRKBR33D, as for other vitaGL ports).
3. The `data` folder of your GTA2 PC copy in `ux0:data/reG2/data/` (`fstyle.sty`, the `.gmp`, `.sty`, `.scr` and `.gxt` files, `GTAudio/`). The free 2004 release works. No game data is included.
4. Install the `.vpk` below with VitaShell.

The first start compiles the shaders for a few seconds; they are kept after that.

## What's in it

- CLASSIC or ENHANCED graphics (soft shadows, bloom, fire and smoke effects, true colour, headlights that light the road, new lighting, day and night).
- A 16:9 main menu in new pictures (DISPLAY, MAIN MENU: ORIGINAL for the 1999 one).
- A new pause menu with the city map open at once, PROGRESS, and SETTINGS and CHEATS under tabs (DISPLAY, PAUSE MENU: CLASSIC for the old one).
- Job briefs in the colours you pick, bright, outlined or on a dark box (DISPLAY, SUBTITLES).
- Twin stick on foot, driving on the stick, on R and L or on Cross and Square, every button rebindable.
- Autosave, job retry, frenzy respawn, infinite lives.
- OPTIONS, CHEATS: god mode, all weapons and the rest of the original's cheats, money, lives, wanted level and respect.
- Crowds and traffic up to X2 on GAME, the profiler on GRAPHICS, camera zoom and fps counter on DISPLAY.

## Known

- Can drop below 60 fps in heavy scenes, see above. Performance work continues: the versions are in the README.
- No multiplayer, no touch controls.

## Reporting

Open an issue with what happened and `ux0:data/reG2/reG2.log`; after a crash also the newest `ux0:data/psp2core-*.psp2dmp`. For a slow scene, switch on OPTIONS, GRAPHICS, PROFILER, play it for a minute and attach the log.

Based on reG2, https://github.com/reG2-project/reG2.
