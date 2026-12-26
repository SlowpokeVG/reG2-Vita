reG2 for PS Vita: the whole of GTA2 running natively on the Vita, with reG2's extras.

## New in 1.0.6

- The messages stay with the save: MESSAGES in the pause menu shows after a load what you were told before it. In church saves, autosaves and RETRY's. Older saves load as before, without messages.

## New in 1.0.5

reG2 0.10.1 merged in, and the bugs players reported on reG2 fixed here too:

- More languages, reG2's translations of the whole game and its menus: Polish, Portuguese (Brazil and Portugal), Dutch, Russian, Ukrainian and Turkish. With the Buka release's files Russian comes twice: reG2's РУССКИЙ, and Buka's РУССКИЙ (БУКА) with its own text and fonts.
- The 9.6 scripts of the 1999 CD and the 2004 free release are read as Rockstar's V10.3 patch's, byte for byte: its Residential and Industrial job fixes with no files to copy (from reG2).
- From reG2: saves keep the day and night cycle's hour; a restored car of a gang not in the district no longer shows a kill frenzy icon; a remote-controlled car takes the in-car controls; a car's turret turns smoothly; a job's death or arrest fails it where the job runs.
- RETRY: the phone answers at once after the load, where it stayed silent about three seconds (reG2 issue 219).
- FRENZY RESPAWN: a frenzy started again keeps its first try's checkpoint, so a failed frenzy against the cops no longer comes back with more stars, less health and no armour at each try (reG2 issue 200).
- The pause menu's built letters (Polish, Portuguese, Cyrillic) are in the menu's colours, where they showed yellow and brown or dark on dark (reG2 issues 219 and 221).
- MAP: every district's name, as the HUD writes it (Downtown had 4 of its 13); the click that opens the MAP no longer drops a waypoint (reG2 issues 226 and 162).
- "Sink or Swim" (Residential): the crane's sound no longer plays on for good, dozens at once, once the taxi has waited under it (reG2 issue 170).

## New in 1.0.4

The pause menu tidied up:

- The top right corner names the car you are in: IN A CAR - and its name.
- PROGRESS: the money bar shows only the sums, no longer under the MONEY name; LIVES, MULTIPLIER and WANTED no longer touch their dividers.
- CARS: the SPECIAL CARS heading is drawn like the other headings, easy to read.

## New in 1.0.3

- CARS in the pause menu: every car of the game with its sprite, in the colours it has in the traffic (a gang's car in the gang's colour with its logo on the roof; on a car's page every colour the traffic paints it). The district's cars by name, each with how you find it there: in the traffic (at most one in how many cars), parked, a gang's car, the police's. Under SPECIAL CARS the cars its jobs ask for that are not in its traffic or parked, with how they come: the ambulance to the dead, the fire engine to fires, the SWAT van, the FBI and the army at wanted levels 4, 5 and 6, or the job itself. The cars a job asks for are in yellow. Cross opens a car's page: the districts it is found in, a line each (this one in yellow), what kind of car it is in the traffic, the jobs that want it, and the city map with the areas where it comes up in the traffic around you (brighter where more often) and the places it is parked. Cross again puts the waypoint at the nearest of them. Read from the game's own files and the district's script, as the game picks its traffic.

## New in 1.0.2

- JOBS in the pause menu: every gang job of the district, a tab per gang with its logo. On top the jobs you can take now, then those not open yet, grey, with what opens them (the job to do before, or the respect it wants against yours), then those done. Pick one with Cross and the arrow points at its phone (Cross again takes the arrow away). The list is read from the district's own script, so it is right in every district and with the 10.3 scripts.
- DISPLAY, MINIMAP ONLY has a third choice, TARGET ONLY: no arrows to the gangs' phones, only to the job's targets and to the job picked in JOBS.

## New in 1.0.1

Fixes and speed from reG2's latest work:

- Peds see the player as in the original at any CAMERA ZOOM: zoomed out, cops and gangs no longer spot you from across the screen; zoomed in, nothing off the screen spots you. The scripts' "is it on screen" tests see everything drawn, so a job that wants its target on screen passes when it is, at any zoom.
- "Sink or Swim" (Residential): the script sees the crane by its base, where it picks the car up, not only by its rotor.
- A car dropped onto a crusher: the last place that could read a car's shape before it was ever drawn is fixed too.
- BLOOD EFFECTS cost less: blood off the screen, and layers with no blood or only dried blood, are skipped.
- The MINIMAP's map is built a little faster as a level loads.

## Install

1. A Vita with HENkaku or Ensō, and VitaShell.
2. `libshacccg.suprx` in `ur0:data/` (extract it with ShaRKBR33D, as for other vitaGL ports).
3. The `data` folder of your GTA2 PC copy in `ux0:data/reG2/data/` (`fstyle.sty`, the `.gmp`, `.sty`, `.scr` and `.gxt` files, `GTAudio/`). The free 2004 release works. No game data is included.
4. Install the `.vpk` below with VitaShell.

The first start compiles the shaders for a few seconds; they are kept after that.

## What's in it

- CLASSIC or ENHANCED graphics (soft shadows, bloom, fire and smoke effects, true colour, headlights that light the road, new lighting, day and night).
- A 16:9 main menu in new pictures (DISPLAY, MAIN MENU: ORIGINAL for the 1999 one).
- A new pause menu with the city map open at once, PROGRESS, JOBS, and SETTINGS and CHEATS under tabs (DISPLAY, PAUSE MENU: CLASSIC for the old one).
- Job briefs in the colours you pick, bright, outlined or on a dark box (DISPLAY, SUBTITLES).
- Twin stick on foot with attack on R, driving on GAS and BRAKE (R and L, or any button), every control on any button, d-pad or stick direction, two per control.
- Autosave, job retry, frenzy respawn, infinite lives.
- OPTIONS, CHEATS: god mode, all weapons and the rest of the original's cheats, money, lives, wanted level and respect.
- Crowds and traffic up to X2 on GAME, the profiler on GRAPHICS, camera zoom and fps counter on DISPLAY.
- The game in English, French, German, Italian or Spanish, or in reG2's Polish, Portuguese, Dutch, Russian, Ukrainian or Turkish; with the Buka release's files, its Russian as well.

## In detail

- Russian twice: reG2's translation, and with the Buka release's files its text and styles; the port's own menus are translated in both.
- The camera zooms out further (to -6); each car's headlights light the road as one pool; PEDESTRIANS and TRAFFIC scale with how much of the city the camera shows.
- Fixes from reG2: turning on EXPLODING SCORES during a game no longer crashes; the arrows point at targets at every camera zoom; the MAP can be moved over the whole city; far 3D sounds are no longer louder than near ones; a car's emptied weapon no longer stays in the player's hand.
- A script command on a character or car the game had no room to create does nothing, where it crashed (as the 11.43 fan patch does for one of them).
- "Sink or Swim" (Residential): the job is no longer lost when the crane brings the taxi over the water from the side.
- A car dropped onto a crusher where nobody has seen it no longer crashes the game.
- A car blown up by another car's explosion counts for every car kill frenzy, as it did only for the explosives' ones: "20 cop cars with the electro gun" no longer wants each car shocked by hand.
- CHEATS: FRENZY TIME (a kill frenzy's time X1.5, X2 or X3) and FRENZY TARGETS (X0.75, X0.5 or X0.25 of what it asks for), its timer and counter with them.
- A church saves the game again for a player who walks out of it by any side and comes back; it did only after leaving to the west or the south.
- What is on the sides of the 16:9 screen counts as on screen, where only its 4:3 middle did: peds there see the player and go for him, and the scripts' "is it on screen" tests see items there; CAMERA ZOOM changes only the picture, not what peds see (from reG2).
- The GTA2 logo no longer shows a line of its edge around the settings pages' title, on a screen bigger than 640x480 (the Vita's included).
- A church save keeps the armour, the jail card and the timed power-ups: the game read them back from a save but never wrote them.
- BLOOD EFFECTS (GAME, under BLOOD, on in ENHANCED; from reG2): cars keep the blood of the peds they run over, and tyres, feet and shots stain the ground. Footprints and stains are drawn one quad each, where reG2 draws them a quad a texel: a quarter of the quads in a massacre.
- GUN EFFECTS (GRAPHICS, on in ENHANCED; from reG2): guns throw out spent casings, and a machine gun smokes after a long burst. The smoke is drawn in one batch with the sprites, where reG2 draws each puff as a sprite of its own.
- CHEATS holds the original's cheat codes, named by what they do and switched on or off at any time: KEEP WEAPONS, ENDLESS AMMO (electro gun, flamethrower or both), DOUBLE DAMAGE, INVISIBILITY, NO LOSS IF BUSTED, FREE CAR SHOPS, OPEN ALL CITIES (from the main menu), ONLY ELVISES, MUGGERS EVERYWHERE, NAKED PEDS, MINI CARS. In a game its MONEY AND RESPECT page sets the money, lives, multiplier, wanted level and the gangs' respect.
- A 16:9 main menu: the frontend across the whole screen, in new pictures drawn from the original's, sized for the Vita. The photo is at the left, the GTA2 logo in the middle, DMA's and Rockstar's logos in the corners, the red and blue bars out to the right edge; the credits and GAME COMPLETE have a picture at each side. DISPLAY, MAIN MENU: ORIGINAL brings back the 1999 menu in 4:3.
- A new pause menu: the game stays behind a dark shade, PAUSED with the district's name at the top, the menu in a column on the left and beside it what the chosen line opens: the city map at once (moved with the sticks once MAP is chosen), PROGRESS (the money against the city's target, jobs, kill frenzies and tokens with bars, lives, multiplier, wanted level, each gang's jobs and respect, the crimes so far), the mission messages, and SETTINGS and CHEATS under tabs (L and R change them). DISPLAY, PAUSE MENU: CLASSIC keeps the old list.
- The map shows the garages by what they sell: respray, car bombs, machine guns, oil slicks and car mines.
- The intro movie fills the 16:9 screen: its own black bars are cut, with eleven lines of the picture above and below and the edges of the logos.
- Downtown's tutorial phone stays dead in a save once the tutorial is done, where it rang again after a load and nothing came of answering it; RETRY JOBS takes no checkpoint before the tutorial, which could otherwise be had again (its car, gun and $20000).
- The MAP shows the job phones and the gangs' information phones from the start, where they waited, as the shops and cranes do, for the player to have been there: the HUD's arrows led to them already.
- CHEATS: WHOLE MAP, the MAP and the minimap as if you had been everywhere: nothing dark, every shop, garage, crane and station shown. Switched off, the places you found come back as they were; saves keep them.
- DISPLAY, SUBTITLES: the job briefs' TEXT COLOUR and HIGHLIGHT COLOUR, each any of the font's 10 colours (GOLD and TEAL are the original's) or a BRIGHT one, twice as light (BRIGHT GREY is nearly white); OUTLINE: a black SHADOW or OUTLINE around the letters; BACKGROUND: a dark box behind the brief. The pause menu's MESSAGES take the colours and the outline too. KEY WORDS ONLY (on at first; OFF is the original's): HIGHLIGHT COLOUR for a brief's key words only, also in the briefs the original highlights whole but them (the tutorial's and the gangs' phones' among them), which then take TEXT COLOUR.
- A settings page longer than the screen scrolls, with an arrow by its first and last lines while there are more above or under.
- DISPLAY, FRAME LIMIT: 30 ORIGINAL, a frame for each of the game's steps as in 1999, or 60, with the sprites and the camera interpolated in between.
- CONTROLS, TOUCH LOOK (off at first): drag the front screen to look around, on foot or driving, the player kept on screen; the view comes back when you let go. The screen is not read at all while it is off.
- CONTROLS: the left stick's four directions are inputs of their own, bound like the buttons and the d-pad's (FORWARD to RIGHT on the stick by default, the radio's stations on the d-pad's left and right), and each control takes a second input in the ALTERNATE column. Square clears a binding, Start cancels one being set, SELECT can be bound. A test build's controls, DRIVING and VIBRATION go back to their defaults once.
- GAS and BRAKE, a vehicle's pedals, are controls of their own (R and L by default): in a vehicle their buttons are theirs alone, so R is the gas and Cross, ATTACK's second button, fires a car's gun; L brakes, and is PREVIOUS WEAPON on foot (the d-pad's up and down change weapons in a vehicle). ATTACK is on R, under the finger while the thumb aims.
- DRIVING: PEDALS (the default), only GAS and BRAKE drive; CLASSIC, FORWARD and BACKWARD (the stick's up and down) drive too, as in the original.
- VIBRATION is off by default, for an external pad such as a PS TV's: the handheld has no motor.
- The player's name is typed on the Vita's keyboard (the Russian game takes Cyrillic), in place of picking each letter with the d-pad.
- TWIN STICK: the right stick's reticle stays at one distance from the player whatever the push, which only turns him: shots and throws go as far as the weapon takes them. R3 looks further the more the stick is pushed.

## Speed

- The map's lighting (tiles, sprites, shadows) spread over all three of the Vita's cores, which also make the map's vertices ready for drawing. OPTIONS, GRAPHICS, MULTICORE switches it off to compare.
- The game's sprites and their soft shadows drawn from one texture, the HUD's text and icons in a few draw calls: far fewer draw calls than one for each sprite and letter.
- PROFILER (GRAPHICS) writes where each frame's time goes to the log, for a slow scene.

## Known

- Can drop below 60 fps in heavy scenes: the camera zoomed out, night with many lights, big fights, PEDESTRIANS or TRAFFIC above X1. Performance work continues.
- No multiplayer; the touch screen only for TOUCH LOOK and the name's keyboard.

## Reporting

Open an issue with what happened and `ux0:data/reG2/reG2.log`; after a crash also the newest `ux0:data/psp2core-*.psp2dmp`. For a slow scene, switch on OPTIONS, GRAPHICS, PROFILER, play it for a minute and attach the log.

Based on reG2, https://github.com/reG2-project/reG2.
