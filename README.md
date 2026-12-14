# Tomb Raider IV-VI Remastered VR Mod

A virtual reality mod for *Tomb Raider IV-VI Remastered* on PC. It plays
*Tomb Raider IV: The Last Revelation*, *Tomb Raider V: Chronicles* and
*Tomb Raider VI: The Angel of Darkness* in native stereo 3D through SteamVR,
with six-degrees-of-freedom head tracking. It also fixes the culling, camera,
sky, UI, FMV and shadow problems that a headset exposes.

In TR4 and TR5 you can switch between the original third-person camera and a
full first-person mode at any time:
- Lara's body is driven by your headset and controllers.
- Guns are aimed with your hands, with working laser sights and a VR scope.
- You can walk around your room, turn physically, crouch and jump for real.
- Levers, wheels, valves, buttons and keypads are operated with your hands.

TR6 runs on a different engine and is supported in third person.

The mod loads through a proxy DLL beside the game executable and does not modify
any game files. Settings are in `TombRaiderVR.ini`, which is written beside the
DLL on first run and fully commented, and in the in-game **Options > VR Options**
menu. TR1-3 are covered by the separate
[TombRaider123VR mod](https://github.com/Ashok0/TombRaider123VR).

[Features](#features) | [Controls](#controls) | [Development Notes](#development-notes) | [Installation](#installation) | [VR Options](#vr-options)

## Features

Unless a bullet says otherwise, first-person features apply to TR4 and TR5, and
controller-driven arms, weapons and interactions need Remastered graphics.
Every INI setting named here is under `[VR]` in `TombRaiderVR.ini`.

### Stereo rendering and presentation

- **Native stereo 3D with 6DOF in TR4, TR5 and TR6.** Each eye gets its own view
  rendered by the game. Head rotation and positional movement are both tracked,
  so in third person you can look around Lara and lean into the scene. TR6 uses
  its own full-scene replay path for its offscreen renderer, with AER as the
  automatic fallback.
- **VR culling fixes.** Rooms, objects and effects no longer vanish when you
  look away from where the game camera points. TR4/5 use a portal-culling fix
  driven from the eye's own room. TR6 has separate geometry, effects and
  small-object/pickup visibility fixes.
- **Camera fixes for tight spaces.** A world-space ceiling clamp stops your head
  going through low ceilings. Third-person startup is centred automatically and
  recentred when you leave first person. The game's own chase-camera wall
  handling is kept.
- **Decoupled pitch.** You look up and down with your head, not the stick. The
  right stick only turns. A chord (RT + RG + RS) temporarily hands pitch back
  to the stick; swimming and zoomed optics get their native pitch controls.
- **Sky at optical infinity.** The HD sky dome, Classic TR4/5 horizon meshes and
  cloud layers, and TR6's sky mesh are drawn at infinite depth instead of a few
  metres away. Ordinary scenery keeps normal stereo depth (`SkyAtInfinity=1`).
- **UI, HUD and menu fixes.** HUD, menus and subtitles are placed so they are
  readable in the headset. Flat-screen vignettes are removed, as are the
  scope/binocular masks and tints.
- **FMV fixes.** Pre-rendered videos are presented correctly in the headset.
- **TR6 support.** Native stereo, culling, projected shadows, effects visibility
  and pickup/scene-object retention all have dedicated TR6 paths. TR6 has no
  first-person mode.
- **Built-in TR4 effects enhancement.** The game's existing TR4 sunrays and
  smoke, fire, spray and splash sprites are enhanced in memory when they load.
  No replacement DDS pack is needed (`TR4Effects`, `TR4SunrayStrength`,
  `TR4EffectStrength`).
- **Chest physics for Lara in TR4/5**, ported from TR6's dynamic bones, with a
  landing response. Bounce direction is computed from the rendered frame, so
  turning never flips it to her back.
- **Classic or Remastered graphics.** Y + RT toggles them in gameplay and in the
  TR4-6 title menus. First person also works in Classic graphics, using the
  head-aim and native-body path.
- **Colour scheme.** Dark (default) or Brighter presentation, switchable live in
  VR Options.
- **Mirrors.** The six verified TR5 RICH2 restroom mirrors reflect Lara in either
  view. TR4's Sacred Lake and Coastal Ruins native mirrors work in first person.
- **Bullet holes.** Shots that hit walls, floors or ceilings leave a dark,
  chipped hole painted onto the real surface using scene depth, in first or
  third person. Holes show through the HK scope too. The oldest go first past
  `BulletHoleLimit` (default 64), and a hole disappears if its surface moves
  (`BulletHoles`).
- **Wet Lara.** After she leaves the water, Lara stays wet and drips from
  wherever she was submerged, drying over `WetDripSeconds` (default 30). Her
  skin and clothes have a wet sheen while she dries. In first person, hand drips
  follow your controllers (`WetDrips`, `WetDripAmount`, `WetSkin`).
- **Head-relative audio.** Sound panning follows the headset instead of the
  game camera, and looping sounds re-pan as you turn. In first person, gunshots
  come from the controller that fired and Lara's other sounds from your head
  (`HeadRelativeAudio`).
- **Louder, reliable gunshots.** Lara's gunshots play at `GunshotVolume` percent
  of the game's level (default 200). A shot that the game refuses or cuts short
  is forced to play to the end, including the HK's single sniper shots and
  their echo tails.
- **Steady world behind the menu.** The live 3D world behind the inventory is
  frozen on the current frame. Opening the menu mid-jump no longer makes Lara,
  the camera or the world shake.

### First-person movement (TR4/5)

- **Switchable first person.** Y + LT toggles first and third person in
  gameplay, the inventory and title menus. The game always starts in third
  person. Toggling also recalibrates your head and controller reference, so face
  forward when you switch.
- **Automatic third person where first person can't work.** Swimming,
  cutscenes and flybys, native switch-use animations, key and puzzle-item
  insertion, and TR5 X-ray sequences show Lara in third person. First person
  resumes on its own afterwards.
- **View-relative movement.** First person always uses Modern Controls, even if
  third person uses Tank Controls. LS up moves forward where you look; LS
  left/right sidesteps; LS down walks backward instead of turning Lara round.
- **Stick turning and physical turning share one heading.** Smooth RS turning
  and turning your real body both turn Lara. Movement stays aligned after either
  kind of turn, and stick turns pivot around your eye so the view never orbits.
- **Roomscale walking.** Walking around your play space moves Lara through the
  engine's own collision. Stepping off a ledge produces a normal fall.
- **Movement stabilisation.** Animation bob and sideways drift are removed from
  the camera while head tracking stays live.
- **Responsive jumps.** There is no preparatory crouch and only a short landing
  recovery. Native trajectories, clearance checks and hard falls are kept.
  Directional and armed back/side jumps keep their intended direction.
- **Running ledge-jump assist.** Holding A while running takes off on the last
  supported stride before a drop, for maximum-distance gaps.
- **Physical jumping.** In first person, jumping for real makes Lara jump; the
  stick still picks the direction. A detected jump waits up to 0.3 s for Lara
  to be able to jump. Clear the space around you first
  (`FirstPersonPhysicalJump`).
- **Physical crouching.** Squatting bends Lara's visible legs; a deep enough
  squat (about 55 cm) makes her crouch natively, and standing up releases it
  when there is clearance (`FirstPersonPhysicalCrouch`).
- **Landing dip.** Soft landings dip the camera and body by an amount scaled
  with impact speed, then rise back (`FirstPersonLandingDip`, 0-3).
- **Physical ledge mount.** While hanging, pull both controllers down together
  to climb up.
- **Ledge, ladder and monkey-bar cameras.** Close-geometry cameras are handled
  separately for these. The stop-to-hang turn follows Lara's animation to face
  her hands, mounts blend smoothly back to the standing camera, and ladder
  setback keeps her hands on the rungs.
- **Rolls.** B-rolls keep their native 180° turn and turn your view with them.
  The roll camera follows Lara's head down and up with floor clearance.
- **Wall and crate clearance.** The camera stops at crates and walls when you
  walk or after stick turns. `FirstPersonWallCollision=1` also stops physical
  leaning through walls.
- **Height calibration.** Holding the right System button, or pressing End,
  recalibrates Lara's standing height from your head. Height is only measured
  with your head level. A stale height (for example after standing up from a
  chair) corrects itself, so the camera always sits just above her neck.
- **Optional third-person backward hop.** With Hybrid Modern/Tank Controls on,
  RG + LS down makes Lara hop backward in third person (TR4/5).

### Full-body Lara (TR4/5 Remastered first person)

- **Full-body IK from headset and controllers.** No extra trackers are needed.
  Lara's torso, hips and legs are inferred; standing feet plant on the animated
  foot targets, and airborne legs keep the native animation.
- **Connected arms with full reach.** Shoulders stay attached while the hands
  follow your controllers exactly. Near full extension the arm bones lengthen
  instead of the hand stopping short, and a small shared chest/shoulder lean
  helps long reaches. **Arm Length** (80-120%) is set in VR Options.
- **Body Position.** The visible body can be moved 0-20 cm forward in VR
  Options; the default is 10 cm. It is a visual offset only.
- **Automatic body sizing.** Lara's size is fitted to your standing height, with
  about 25 cm of room below the eyes. It is measured once from a level head, so
  looking down never resizes her.
- **Planted stance and inferred steps and turns.** When your controllers don't
  move, Lara's body holds its place and facing while you look around. Coordinated
  head and controller travel is recognised as a real step or body turn. Body
  turns pivot around your eye like stick turns.
- **Torso and collar clearance.** The torso bends a little (at most 12°) to keep
  the chest out of your downward view. A clearance cutout trims nearby body
  surfaces, collar vertices follow the chest, and looking down is compensated
  for the neck-rotation arc.
- **Visibility rules.** The head and braid are always hidden. Hanging,
  shimmying and monkey bars show arms only; mounts show hands with opaque wrist
  caps; rolls and somersaults hide the body.
- **Sidearm draw and holster animations.** Arms visibly move to and from the
  holsters, blending back to tracking over 160 ms. Rendered holsters follow the
  fitted body.
- **Climbing hands.** Hands stay on their native ledge, ladder or monkey-bar
  contacts while climbing, with stable elbows. On release they blend back to the
  controllers.
- **Shadows and costumes.** Controller-driven arms update Lara's shadow, and
  costume cuffs are sealed at the wrist.

### Weapons, aiming and feedback (TR4/5)

- **Motion-controlled guns.** Guns follow your hands in first person:
  - Pistols and Uzis are aimed and fired independently with each hand; single
    weapons use the right controller.
  - Each controller has its own target acquisition, with a 12° assist; the HK
    scope is unassisted.
  - Native ammunition, fire rate and damage are kept.
- **Equip and holster by button or by hand.** LT draws, Y holsters. Or reach to
  a thigh holster (sidearms) or over the shoulder (long weapons), squeeze the
  grip and pull the weapon out; stow it the same way.
- **Laser sights in the world.** The revolver, Desert Eagle and crossbow with an
  attached sight project a collision-tested beam from the weapon.
- **TR5 HK VR scope.** Bring the HK's scope to your eye for a 3x magnified view
  inside the lens. The view is taken from the muzzle along the bullet's path, so
  the crosshair is where the shot lands at any range. Bullet holes are visible
  through it. The reticle has fine centre lines, thick outer bars and a red dot
  with a dark ring and glow so it reads in dark rooms. The game's own zoom also
  shows bullet holes.
- **Ammo switching.** Tap R3 with a weapon that has several ammo types.
- **Two-handed shotgun pump.** Lara's left hand holds the forend. After each
  shot, push the left controller briefly forward to pump before the next shot
  fires; a rumble confirms the rack (`FirstPersonShotgunPump`).
- **Flares.** A held flare and its light follow the left controller. Swing the
  left hand to throw a lit flare; no button is needed.
- **Haptics.** Gunfire rumbles the controller that fired. A mid-air ledge catch
  gives both controllers a 300 ms full-strength rumble, and physical button and
  keypad presses give a short buzz.
- **Live weapon calibration.** Ctrl + F1-F6 move the gun in your hand, Ctrl +
  Shift + F1-F6 rotate it, and Ctrl + F7 saves the result to the INI.

### Physical interactions (TR4/5 Remastered first person, weapons holstered)

- **Grab with the right grip:**
  - wall levers, including TR5 VCI levers
  - TR4 floor and rail levers, including the Desert Railroad
  - pegged cog wheels
  - TR5 wall valves
  - mechanism pulleys, chains and ropes
  - TR4 inserted-crowbar switches
  - TR5 drawers and cabinets
- **Touch with either hand:**
  - wall, sequence and elevator buttons
  - TR5 interactive monitors
  - TR5 numeric code keypads, whose keys light green when pressed
- **Partial travel is kept** when you let go and regrip.
- **Native controls still work.** Y and Action remain available for every
  interaction, and unsupported variants keep their native controls.

### Inventory, menus and controllers

- **Spatial inventory (TR4/5).** The ring opens at eye height ahead of you, with
  level text and a live stereo view of the paused world behind it. X opens it
  even with weapons drawn.
- **Native VR Options menu.** Open **Options > VR Options** from the title screen
  or in game. It has Controller Type, Color Scheme, Hybrid Modern/Tank Controls,
  Body Position and Arm Length, and changes save to the INI.
- **Meta Touch controllers by default; Valve Index optional.** Index uses
  SteamVR Input bindings with separate face buttons, squeeze grips and haptics.
  Select it in VR Options and restart.
- **Xbox-style gamepads** keep the game's native mapping.
- **D-pad from the controllers.** Hold R3 and move LS to send D-pad input for
  menus and Photo Mode.
- **Controller input keeps working when the game window loses focus.**
- **F7 controller diagnostic.** Records 20 seconds of raw controller input to the
  log for troubleshooting.
- **Live world-scale and IPD tuning** on the numpad, separately.
- **Retail and Definitive Edition builds** are supported alongside the build
  that shipped with PDBs.

## Controls

These are the default motion-controller bindings, with Meta Touch names:
- **A** and **B** are on the right controller; **X** and **Y** are on the left.
- **LS/RS** are the left and right sticks; **L3/R3** are those sticks clicked.
- **LT/RT** are the triggers; **LG/RG** are the grips.

On Valve Index, A/B are the right A/B, X/Y are the left A/B, and the triggers,
grips and sticks are the same. An Xbox-style gamepad keeps the game's native
mapping. "FP" means TR4/5 first person.

| Action | Control | Notes |
|---|---|---|
| Move | LS | In FP: forward where you look, sidestep, walk backward |
| Turn | RS (left/right) | Look up/down with your head; physical turning also turns Lara in FP |
| Walk | Hold RG + LS | Native walking |
| Sprint / dash | L3 while moving | |
| Jump | A | Combine with LS for directional jumps |
| Jump for real | Jump with your body | FP; `FirstPersonPhysicalJump=1` |
| Running ledge-jump assist | Hold A while running forward | Takes off on the last stride before the drop |
| Action / use / grab / push | Y, or both grips together | Both-grip Action is gameplay only |
| Roll | B | Also the mid-air reversal during forward/backward jumps |
| Crouch / duck | LG | In FP, squatting in real life also crouches |
| Ledge grab / hang | RT | Walk + RT enters stop-to-hang |
| Drop from a ledge | B | |
| Mount a ledge physically | Pull both controllers down together | FP, while hanging |
| Side backflip | LT + A + LS | |
| 180° front/backflip | LT + A + LS + B | |
| Swan dive | A + LS + B | |
| Backward hop (optional) | Hold RG + LS down | Third person only; needs Hybrid Modern/Tank Controls On |
| Sneak | RG + Y | TR6 only |
| Equip weapon | Hold LT (third person); press LT while unarmed (FP) | In FP, release LT before firing |
| Holster weapon | Y while armed | FP |
| Shoot | RT (third person); LT = left gun, RT = right gun or single weapon (FP) | Hold for continuous fire at the native rate |
| Draw / stow by hand | Reach to a holster, squeeze that hand's grip, pull away / release there | FP; thighs for sidearms, over the shoulder for long weapons |
| Change ammo | Tap R3 with a ready weapon | Weapons with several ammo types; hold longer than 350 ms for Look |
| HK scope | Raise the HK's scope to your eye | TR5 FP |
| Pump the shotgun | Push the left controller forward after each shot | FP; `FirstPersonShotgunPump=1` |
| Throw a lit flare | Swing the left controller | FP |
| Grab a lever, wheel, valve, pulley or drawer | RG on the handle, then move it | FP, weapons holstered |
| Press a button, screen or keypad key | Touch it with either controller | FP, weapons holstered |
| Toggle first/third person | Y + LT | TR4/5; also recalibrates the head/controller reference |
| Toggle Classic/Remastered graphics | Y + RT | Gameplay and TR4-6 title menus |
| Native menu (TR6, or FP disabled) | Hold Y + LT for 1 second | Sends Start/Menu |
| Open inventory / menu | X | Works with weapons drawn |
| Inventory navigate / select / back | LS / A / B | Release X before navigating |
| D-pad | Hold R3 + move LS | Menus and Photo Mode; does not move Lara |
| Look / zoom | Hold R3 with LS centred | |
| Photo Mode | L3 + R3 | |
| Adjust camera pitch | Hold RT + RG, move RS up/down | Temporarily hands pitch back to the stick |
| VR Options | Options > VR Options; Up/Down picks a row, Left/Right or Select changes it | Title screen or in-game menu |
| Recenter and recalibrate height | Hold the right System button | Runtime recenter; also measures standing height in FP |
| Recenter view | Numpad 5 | Also recentres the spatial inventory |
| Recenter and recalibrate FP | End | Stand upright and face forward |
| World scale up / down | Numpad + / Numpad - | |
| IPD scale up / down | Numpad * / Numpad / | |
| Reset world/IPD tuning | Numpad 0 | Back to the INI values |
| Controller diagnostic | F7 | 20 seconds; press again to stop early |
| Weapon position | Ctrl + F1/F2 (horizontal), F3/F4 (vertical), F5/F6 (back/forward) | FP motion guns; 6.35 mm steps |
| Weapon rotation | Ctrl + Shift + F1/F2 (yaw), F3/F4 (pitch), F5/F6 (roll) | 1° steps |
| Save / restore weapon calibration | Ctrl + F7 / Ctrl + Shift + F7 | |

## Development Notes

Everything below is reference material: installation, this month's changes,
dated change notes (newest first, older snapshots further down), the detailed
feature and control write-ups they were drawn from, and the engine, hooking
and build notes. Where an older note disagrees with [Features](#features) or
[Controls](#controls), the sections above are current.

### Installation

**1. Install the VR mod**
Download `TombRaider456VR.zip` and extract its contents into your game folder:
```
C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered
```

**2. Launch the game**
Start Tomb Raider IV-VI Remastered through Steam as normal.

### Recent updates

#### December updates (2026-12-06 to 2026-12-10)

This month's later work, newest last. All of it is confirmed working in the
headset. The 2026-12-04 to 2026-12-05 changes follow in
[the next section](#december-updates-2026-12-04-to-2026-12-05).

**Draw animation and shotgun pose (12-06).** The draw request timeout only
guards an outstanding request: once the game reaches the requested state, a
later grab starts a fresh clock. The shotgun's left hand keeps the authored
two-hand elbow bend and arm roll on the forend.

**Wet Lara (12-06).** `WetDrips.cpp` tracks which joints were under water while
swimming. After she leaves the water she drips from those joints and dries over
`WetDripSeconds`; in first person, hand drips follow the controllers.
`WetSkinShader.h` darkens and saturates the wet areas and adds a sheen scaled
by `WetSkin`, which takes effect after a restart. The TR1-3 glow limiting has
not been ported here.

**Audio (12-06, 12-07).** Lara's gunshots play at `GunshotVolume` percent from
their first sample. TR4-6 mix quieter sounds down much harder than TR1-3, so
the default is 200. Shots went missing, especially single HK sniper shots, and
were fixed as follows:
- **Early sounds.** A sound up to 30 ms before a shot also counts, and a sound
  caught at a shot twice is treated as a gunshot from then on.
- **Unpositioned sounds.** A sound with no position played right at a shot is
  moved to the muzzle and boosted.
- **Refused sounds.** A gunshot the game refuses because its previous copy is
  still playing stops that copy and plays.
- **Cut-off sounds.** TR5 stops HK sound 68 when firing ends and plays 69 as
  the echo tail. With single shots on the mod's timing, that stop could land
  before the shot was heard. A gunshot younger than 1.5 s now survives the stop
  call, and the following tail is boosted too.
- **Looping samples.** A looping fire sample plays once through.
- **Tracking loss.** In first person, a brief tracking loss keeps the last head
  position for up to 5 s instead of falling back to the game camera. That
  camera can sit in another room, whose room check drops the sound.

The log has `headaudio: gunshot sound N played … / REFUSED / game stopped
gunshot sound` lines for the first 1,000 shots.

**Landing pose (12-06).** With a weapon in hand every landing uses the canned
native animation, and landing meshes keep the view yaw instead of Lara's
lagging native heading.

**Calibration (12-06, 12-08).** Standing height and body size are measured
only from a level head:
- Automatic calibration waits for the head to be within about 10° of level.
- The System button and End keep the previous height when pressed while
  looking down, and re-measure once you stand upright.
- A level head held 10 cm or more above the stored height, or more than 3.5 cm
  below it, triggers a re-measure.
- Every recalibration re-measures Lara's size. She keeps her current size until
  the new measurement lands.

**Menu jitter (12-08).** TR4/5 use one value both to interpolate Lara and the
camera between simulation frames and as the inventory's animation timer. The
mod draws the live world behind the ring, so mid-jump the world and Lara shook:
- **Lara.** `InventoryScene.cpp` holds the value at 256 ("current frame")
  while the background is drawn.
- **Camera.** A new `S_InitialisePolyList` hook holds it at 256 while that
  camera is set up. The address is verified for all four game builds.
- **Ring.** The ring gets its timer back before it is drawn.

**Bullet holes in scopes and HK lens zeroing (12-08).** Bullet holes used to be
skipped while zoomed; they now draw in the game's zoom view. They are also
painted into the HK lens picture after it renders, including existing holes.
The HK lens camera now starts at the muzzle and looks along the calibrated
bullet line, not the hand's forward axis. Holes used to land above the
crosshair; now the crosshair is the point of impact at every range.

**HK reticle (12-09).** The reticle has fine inner lines, thick black outer
bars, a gap round a larger red dot with a dark ring and soft glow, and a
gradual edge vignette. The lens is still 512 px with no eye-relief shadow. A
1024 px lens with eye-relief shadow was tried on 12-08 but isn't in the tree.

**Default INI generation and ladder rung test (12-09).** `src/DefaultIni.h` is
generated from the repo's `TombRaiderVR.ini` by `tools/gen_default_ini.py`.
The template had fallen behind the header: bullet holes, wet effects,
head-relative audio, gunshot volume, landing dip and shotgun pump were missing.
Both are now in sync. Edit the template, then regenerate.

`LadderRungTest=1` is a diagnostic, off by default, that needs `BulletHoles=1`.
While Lara is on a ladder (states 56-61), it paints these markers on the wall:
- green bars every 256 units of height
- cyan bars halfway between
- yellow squares at the native hand positions (joints 10 and 13)

It also logs `rungtest:` lines. It showed the remaster's 3D rungs are evenly
spaced but not on the 256-unit climbing grid, and only some rungs line up on a
single ladder. Physical rung-gripping ladder climbing is therefore shelved.

**Physical jumping (12-10).** `PhysicalJump` in `BodyFollower.h` watches the
first-person neck drop (`VRSystem::FirstPersonNeckDrop`, which removes the
look-down arc both ways):
1. It arms after 0.2 s standing still and keeps a slowly following standing
   baseline.
2. A jump is a rise of 5 cm above that baseline with a peak upward speed of at
   least 0.9 m/s anywhere in the rise.
3. A detected jump is held for 0.3 s until `GroundJumpReady` allows it, then
   pressed as A for 0.15 s. The stick still chooses the direction.

Crouching disarms it. The log records `physical jump detected`, `delivered`,
`dropped` and `near miss` lines for tuning. `FirstPersonPhysicalJump=0` turns
it off.


#### December updates (2026-12-04 to 2026-12-05)

These changes apply to TR4 and TR5 in first person unless stated otherwise.
Automated suites pass with no new failures, and all of these changes are
confirmed working in the headset.

**System button calibrates Lara's height.** Holding the right System button in first
person now also recalibrates Lara's standing height from where your head is when you
press it, as the End key does. Previously it kept the old height, so standing up from a
chair or recalibrating after a slouched start left Lara crouched or too tall. Pressing
it while looking down at Lara does not make her shorter: the height is measured as if
you were looking straight ahead, using the same eye-to-neck model the crouch detection
uses. Lara's fitted body proportions and facing are unchanged.

**Head-relative sound.** Sound panning in TR4 and TR5 now follows the headset. Turning your
head keeps each sound where it is in the world, in first or third person, and looping sounds
re-pan as you turn. In first person, gunshots come from the controller that fired; Lara's
other sounds (footsteps, voice, reloads) are centred on your head. It is still the game's
left/right stereo pan, so there are no above/below or front/back cues. Zoomed optics and
photo mode keep the game's own panning. `HeadRelativeAudio=0` restores native panning.

**Louder gunshots.** TR4-6 turn quieter sounds down much harder than TR1-3, so
Lara's guns sounded thin. Her gunshots now play at `GunshotVolume` percent of the
game's own level (default 200, up to 400; the engine's maximum volume still caps it),
from the first moment and for as long as each shot rings. `GunshotVolume=100` is the
native level.

**Bullet holes.** Shots that hit walls, floors or ceilings in TR4 and TR5 now leave a
dark, chipped bullet hole, in first or third person. Each hole is painted onto the
surface the game actually draws, using the scene depth, so it lies flat on brick and
stone instead of floating in front. Holes stay until `BulletHoleLimit` (default 64)
is reached, then the oldest goes. A hole disappears if its surface moves, for example a
door that opens, and all holes clear on a level change. `BulletHoles=0` turns them off.

**Running auto-jump distance.** Holding Jump during a running jump now keeps
the native run-up and takes off on the last supported stride before the drop.
The earlier assist could leave the ground several strides early and fall short
of maximum-distance gaps. Stationary jumps still skip the preparatory crouch.

**Landing dip.** Soft first-person landings dip the camera and visible body and
then rise back with Lara, scaled by impact speed (up to 14 cm at the default
depth, about 0.4 s in
total). `FirstPersonLandingDip=1` is the default depth; `0` disables it and values
up to `3` give a heavier landing. Hard falls keep their native animation.

**Two-handed shotgun pump.** The TR4/5 shotgun now pumps like the native third-person animation. The left hand mesh holds the
shotgun's forend while the left controller is near it; there is no one-handed mode.
Move the left controller more than about 30 cm from the forend and Lara's left hand
lets go and follows it, while the shotgun stays in its two-handed hold; bring it
back within about 18 cm and the hand eases back onto the forend. Pumping only
counts with the hand on the forend.
After each shot the right trigger does nothing until you pump: make a brief,
deliberate forward push with the left controller (about 3.5 cm along the barrel
within 0.2 s; holding still or rotating the right wrist does not count). The
forend visibly slides back and forward, a short rumble confirms the rack, and
the next trigger pull fires. The first shot after drawing is already chambered.
`FirstPersonShotgunPump=1` is the default; `0` restores native firing.

**Walking up to walls and crates after stick turns.** After a large right-stick
turn, the stick could stop Lara well short of walls, crates and switches until a
first/third-person toggle, although roomscale walking still reached them. The
calibrated eye offset stayed fixed in the world during stick turns, so after
about 180 degrees it sat behind her collision body. Stick turns now turn that
offset with Lara and pivot her collision root around the eye through a normal
collision-swept move, so the view still does not orbit. Report any return of
the older crate-clipping problem. With `FirstPersonDriftLog=1`, the log records
`eye-root` lines (eye position relative to Lara's root) once a second while
walking and at each view toggle.

**Mid-air ledge catch rumble.** Catching a ledge in mid-air now gives **both
controllers a 300 ms full-strength rumble**, in first or third person. Any catch
after at least two airborne ticks qualifies, including short hops, up-jumps and
falls; the earlier minimum jump distance is gone. Hanging, shimmying, pulling up,
landings, ladders, monkey bars, water, death, scripted cameras, level changes,
recentering and teleports never rumble. This supersedes the [October 9 grab haptics](#jump-to-ledge-grab-haptics-2026-10-09). On TR4/5 it still requires controller input (`GamepadEnabled`) to be on, as before.

**Default body fit.** A missing INI, or an INI without these keys, now uses
`FirstPersonBodyForwardCm=10` (Body Position 10 cm forward) and
`FirstPersonArmLengthPercent=80` (Arm Length 80%). Existing INI values remain in
effect.

**Body yaw parity with TR1-3.** The visible body now turns from the same
world-space yaw as the TR1-3 port, including after stick turns.

#### Connected arms and hanging visibility (2026-11-04)

In TR4/5 first person, tracked arms now keep their shoulders attached to the
rendered torso, including during jump and landing smoothing. Hands and weapons
retain their controller positions and orientations. Reachable poses retain their
normal proportions; reaching beyond Lara's arm length extends the arm bones only
as required, preserving mesh thickness and hand/gun size. Close reaches fold
smoothly, and holster transitions preserve the connected arm shape.

Ledge hangs, shimmies and supported monkey-bar traversal use arms-only rendering
again: the camera-clearance cutout cannot seal the body's exposed interior.
The connected-arm fix remains active, and native grip contacts and climbing
physics are unchanged. Existing head hiding, mount/crouch restrictions and
somersault hiding remain. Changes are visual only; no INI reset is required.

#### Jump body centering after VR turns (2026-11-04)

In TR4/5 first person, jumping now keeps the visible body beneath the tracked
player after partial analog-stick turns and roomscale movement. Airborne placement
and Body Position use the current tracked facing instead of the native takeoff
heading. The HD palette is fitted from its actual pelvis each draw, preserving
native joint rotations, jump height, controller targets and gameplay collision.
This works with full-body IK enabled or disabled; it requires movement
stabilization and positional head tracking. No 360-degree turn or recenter is needed.

The following dated summary covers changes through **2026-11-02**
(October 26 to November 2). The [VR Mod Features](#vr-mod-features) and
[Controls](#controls) sections above take precedence over these older snapshots. The game starts in third person; **Y + LT** toggles first person
in TR4/5. Features below apply to TR4/5 unless a narrower game scope is given.

| Area | Current behavior |
|---|---|
| Hybrid Modern/Tank Controls | **Off by default.** With `HybridModernTankControls=0`, Walk + stick down retains native movement, walking towards the camera with Modern Controls. Set it to `1` to enable the **third-person-only** RG + LS down backward-hop shortcut in TR4/5. First-person movement and TR6 retain their existing controls. See [backward hop](#third-person-backward-hop). |
| Jump takeoff and landing | First person skips the preparatory knee bend/foot shuffle and ordinary landing recovery delay. Native clearance, airborne physics and hard-fall handling remain. Armed backward/sideways takeoffs keep their intended direction and sideways-jump cameras are stabilized. |
| Held running jump | Holding Jump while moving forward retains the ledge auto-jump assist through playable fixed/heavy camera changes. Actual cutscenes and loss of player control still cancel it. |
| Physical crouching | Enabled by default. A partial real squat bends the visible legs; a 55 cm headset drop requests native crouch and hides the body. Rising within 23 cm of calibrated standing height releases it, subject to ceiling clearance. Elevator/VCI crouch steering and tracked hands are fixed, as is delayed standing movement from a leftover crouch queue. |
| Climbing and body transitions | Ledge/monkey-bar arms preserve native hand contacts with stable elbows. Crate/ledge mount camera recovery is smoothed; actual mounts show hands with opaque black wrist caps. Arms return on the first standing or ground-movement frame, without waiting for recovery timers. Original arm-recovery timing is retained. |
| Classic graphics and roomscale | The Classic mesh follows physical turns and uses the corrected rendered-body origin after roomscale movement. **Y + RT** also toggles graphics in the TR4–6 title menus. See [Classic graphics](#classic-graphics-and-roomscale). |
| Sky and horizon depth | Classic TR4/5 horizon meshes and cloud layers now receive the same infinity-depth treatment as Remastered skies. TR6's dedicated sky mesh is covered in both graphics modes. Ordinary scenery retains normal stereo depth. Enabled by the existing `SkyAtInfinity=1` default. |
| Native VR Options | **Options > VR Options** contains Controller Type, Color Scheme, Hybrid Modern/Tank Controls and Body Position, with their current values visible. Hybrid controls stay Off by default and apply immediately. Dark remains the default color scheme. |
| Valve Index | Optional SteamVR action bindings separate face buttons from grip squeeze. `ValveIndexControllers=0` remains the default; selecting Index requires restarting and the shipped bindings folder. |
| Physical interactions | Grip-driven wall/floor levers, VCI levers, cog wheels, TR5 wall valves, pulleys/chains/ropes, TR4 crowbar sockets and TR5 drawers/cabinets; touch-driven buttons, elevator panels, monitors and numeric keypads. See the coverage table below. |
| Key and puzzle-item use | In TR4/5, using keys, moonstones, gemstones and other socket items temporarily shows Lara in third person for the native insertion animation, then automatically resumes first person. This includes custom puzzle-socket animations. Third-person players keep their selected view. |
| Flares and keypads | Swing the left controller to throw a lit flare in Remastered first person; left grip still crouches. TR5 code-entry keypads accept individual fingertip presses in the world, beep, and light the touched key green for 350 ms. |
| Mirrors | TR5's six verified RICH2 restroom panes reflect Lara in either view using the native pose, without first-person IK. TR4 Sacred Lake/Coastal Ruins native mirrors bypass first-person hiding and IK. See [reflection coverage](#tr1–6-reflection-audit-2026-11-01). |
| Aiming, calibration and inventory | Mesh-aligned world lasers, controller-arm shadows and costume cuffs, animated sidearm draw/holster, shared view-toggle recentering, spatial inventory backgrounds, roomscale ledge falls and water-exit camera handling retain the week's fixes. |

#### Current interaction coverage

Use first person with weapons holstered for physical grabbing and touching.
The Action icon does not need to appear. Grip interactions use the right hand;
touch interactions accept either controller. Native Y/Action remains available.
Each successful physical button activation or keypad key press gives a short
80 ms vibration on the **right controller**, even when the left hand presses.
This includes supported wall/sequence/elevator buttons and TR5 numeric keys,
Clear and Enter. Holding contact does not repeat the feedback. It uses the
existing Touch/Index haptics path automatically; no new INI setting is needed.
These are supported object families, not a claim that every decorative object,
wall switch or custom level is interactive.

| Object / game | Motion-controller interaction | Details |
|---|---|---|
| Ordinary wall levers, TR4/5; VCI up/down levers, TR5 | Hold RG on the handle and follow its arc. Release/regrab retains partial travel. | [Wall and floor levers](#physical-wall-and-floor-levers-in-vr) |
| Floor/rail levers, TR4, including Desert Railroad | Grab the end of the handle with RG and flip it forward/backward. | [Floor levers](#physical-wall-and-floor-levers-in-vr) |
| Pegged cog wheels, TR4/5, including Guardian of Semerkhet | Grip a peg, pull around the axle, release and regrip. The wheel's working-side pushback is relaxed so the hand can reach it; room/platform collision remains. | [Cog wheels](#physical-cog-wheels-in-vr) |
| Wall valves, TR5, including Trajan's Markets | Grip the rim and rotate; partial rotation survives regripping. | [Wall valves](#physical-wall-valves-in-vr) |
| Mechanism pulleys/chains/ropes, TR4/5 | Grip and pull down; repeat strokes when the native mechanism requires them. | [Pulleys](#physical-pulleys-mechanism-chains-and-ropes) |
| Inserted crowbar switches, TR4 | Insert the crowbar normally, then grip it in the socket and pry down. Crowbar doors and TR5 are excluded. | [Crowbar switches](#physical-crowbar-switches-tr4) |
| Searchable drawers/cabinets, TR5 | Grip a handle to open/close. Regripping retains the pose; native loot is collected once. | [Containers](#physical-drawers-and-cabinet-doors-in-vr) |
| Wall/sequence buttons, TR4/5; elevator panels, TR5 | Touch the button face. For the generic interior elevator panel, touch the panel and let the native lift logic choose the destination. | [Buttons and elevators](#touching-wall-and-elevator-buttons-in-vr) |
| Interactive TV/monitor screens, TR5 RICH1/RICH2 | Touch the glass to run its native interaction. | [Monitors](#touching-tvmonitor-screens-in-vr) |
| Numeric puzzle keypads, TR5 RICH1/RICH2 | In Remastered graphics, touch individual keys, Clear and Enter; pressed keys glow green. This is separate from generic elevator panels. | [Keypads](#physical-code-entry-keypads-tr5) |

Partial grip poses are session previews, not a new persistent savegame feature.
Native Action, recentering, mode/level changes and object-specific resets can clear
them; details differ by mechanism. Jump switches, underwater switches, horizontal
turn switches, climbable/swinging ropes, tightropes, trapped search chests and
unverified variants retain native interaction. TR6 does not receive these
first-person interaction paths.

#### Current defaults for the recent features

| INI setting under `[VR]` | Default | Purpose |
|---|---|---|
| `FirstPersonPhysicalCrouch` | `1` | HMD-height native crouch in TR4/5. Requires full-body IK and positional tracking; recenter while standing upright. |
| `HybridModernTankControls` | `0` | Hybrid Modern/Tank Controls: Off uses native walking; On enables the third-person Walk + back hop in TR4/5. TR6 remains native. |
| `ValveIndexControllers` | `0` | Legacy Touch-style input; `1` enables the Index-oriented action path after restart. |
| `ValveIndexGripPress` / `ValveIndexGripRelease` | `0.55` / `0.35` | Squeeze thresholds in Index mode. |
| `VRBrighterColors` | `0` | Dark presentation; `1` selects Brighter. Also available in VR Options. |
| `FirstPersonMirrorReflections` | `1` | Verified TR5 panes and TR4 first-person native-mirror compatibility. |
| `FirstPersonBodyForwardCm` | `10` | Body Position, 0-20 cm. Also in VR Options. |
| `FirstPersonArmLengthPercent` | `80` | Arm Length, 80-120%. Also in VR Options. |
| `FirstPersonLandingDip` | `1` | Soft-landing camera/body dip depth; `0` disables, up to `3`. |
| `FirstPersonShotgunPump` | `1` | Two-handed shotgun: pump with the left controller before each shot. |
| `BulletHoles` | `1` | Bullet holes where Lara's shots hit walls, floors and ceilings, in first or third person. |
| `BulletHoleLimit` | `64` | How many bullet holes stay (1-256); the oldest goes first. |
| `HeadRelativeAudio` | `1` | Sounds pan and fade from the headset's position and facing instead of the game camera. |
| `GunshotVolume` | `200` | Lara's gunshots as a percentage of the game's level (100-400); `100` is native. |

Defaults apply to new INIs and missing keys; existing explicit values remain in
effect. Physical object interactions, flare gesture, keypad lights and
Classic centering use existing feature gates; they add no separate INI toggles.
The detailed notes retain dated test results. Automated checks do not establish
a complete headset playthrough, and physical Index hardware validation remains
outstanding.

#### Third-person backward hop

**Hybrid Modern/Tank Controls is Off by default.** Under `[VR]` in
`TombRaiderVR.ini`, `HybridModernTankControls=0` leaves Walk + stick down to the
original game. With Modern Controls selected, Lara walks towards the camera.
The mod does not change the third-person control style selected in the game.

Set `HybridModernTankControls=1` and restart to opt in. In TR4/5 **third person
only**, hold **Right Grip (RG) + LS down** to request
Lara's short native backward hop. No Jump button is needed. The hop goes behind
Lara's current facing, rather than turning her toward the stick or headset.
Both armed and unarmed states are supported. Native floor clearance, animation,
gravity and wall collision still decide the outcome.

First-person movement is restored to its pre-shortcut behavior: LS back remains
continuous backward walking, including with RG held. Crouching and backward
crawling in vents are unchanged. Jump, Action, roll/drop, shifted D-pad input,
menus, vehicles and scripted control take priority. The shortcut does not activate
when a selected first-person view is merely suspended by a native camera.
The earlier proposed D-pad ledge-hang shortcut was reverted and is not included.
TR6 has no implementation of this backward-hop shortcut.

You can also change **Hybrid Modern/Tank Controls** in **Options > VR Options**.
The menu shows **Off/On**, saves the same INI key and applies immediately without
a restart. Its TR6 help text explains that the option affects TR4/5 only.

The corrected build passed focused third-person-hop/first-person-preservation
checks and existing ground-movement regressions for both mods. The original
first-person simulation, ground-gait and directional-jump paths were compared
against their pre-shortcut versions. Confirmed in the headset.

#### Classic graphics and roomscale

Classic first-person Lara now follows live physical headset turning rather than
reusing an old Remastered body-follow pose. The Classic draw origin also receives
the rendered-body offset, keeping the visible mesh centered after walking around
the play space. This is a rendering correction: Lara's collision position,
unrelated objects and native shadows keep their own transforms. It does not add
the Remastered full-body IK solver to the Classic mesh.

**Y + RT** toggles Classic/Remastered graphics from the title menus in TR4, TR5
and TR6, including when first person is disabled. Hold Y on the left Touch
controller and press the right trigger; release the chord before toggling again.
Classic graphics are separate from the Dark/Brighter color setting in VR Options.


### VR Mod Features

This section describes the current mod behavior as of **November 4, 2026**.
The dated development notes farther down record earlier implementations and
experiments; use this section and [Controls](#controls) for the current defaults.

#### Game and graphics support

| Capability | TR4: The Last Revelation / TR5: Chronicles | TR6: The Angel of Darkness |
|---|---|---|
| Stereo VR and positional head tracking | Supported in Classic and Remastered graphics | Supported through a separate renderer integration |
| Third-person play | Supported; the starting view | Supported; the only view mode |
| First-person play | Toggle during play; also available with Classic graphics | Not implemented |
| Controller-driven weapons, tracked arms and full-body IK | Remastered graphics; Classic retains the head-aim/native-body path | Not implemented |
| Physical object interactions and holster gestures | Supported interactions in Remastered first person | Native game interactions |
| Native VR Options menu | Available from the title screen and in game | Available; TR4/5-only settings are identified |

TR1–3 use the separate [TombRaider123VR mod](https://github.com/Ashok0/TombRaider123VR).
The controls and capabilities documented here belong to the TR4–6 mod.

#### Stereo rendering, head tracking and presentation

The mod uses OpenVR/SteamVR to render a separate view for each eye and supports six degrees of freedom:
head rotation plus positional movement. Third-person head tracking lets you look
around Lara and lean within the scene. World scale and eye separation can be
adjusted independently, with live keyboard controls for comparing settings.

VR-specific rendering fixes cover room and object visibility, camera offsets,
sky and horizon depth, shadows, HUD placement and supported optics overlays.
Skies remain at a distant depth instead of moving with nearby geometry. Menus,
subtitles and video presentation have dedicated handling so they remain readable
in the headset. TR6 has its own scene, effects and shadow integration rather than
using the TR4/5 first-person renderer.

The mod supports motion controllers and a conventional gamepad. Meta Touch-style
input is the default. An optional SteamVR Input profile provides Valve Index
buttons, sticks, triggers, squeeze grips and haptics. See
[Valve Index controllers](#valve-index-controllers) for setup and binding details.

#### First-person movement and camera behavior: TR4/5

Switch between third and first person with **Y + LT**. The game starts in third
person. Switching views also recalibrates the local head/controller reference,
so face your intended forward direction when changing modes.

First person combines stick movement, smooth stick turning, physical turning and
roomscale movement. It temporarily uses Modern Controls while preserving the
third-person control preference. Head movement remains live while ground-camera
stabilization reduces animation-driven bob and sideways drift. Roomscale movement
uses native collision checks; stepping beyond supported ground can produce a
normal in-game fall.

Jump preparation and ordinary landing recovery are shortened for responsive VR
movement. Native jump trajectories, collision checks and hard-fall behavior remain.
Directional jumps retain their intended direction, and holding Jump while moving
forward provides the running ledge-jump assist. Stick turns and roomscale movement
use a consistent airborne body position, without requiring a full turn to recenter.

Ledge and ladder cameras have separate handling for close geometry. The TR4/5
stop-to-hang transition turns the view with Lara's animated turn so it faces her
hands. Finishing a mount blends back to the standing camera while head tracking
stays responsive. Camera collision retraction keeps ledge hand contacts fixed.
Ladder chest clearance moves the chest and both shoulder sockets together only
as far as the native arms can reach, preserving rung grips and arm lengths.

Some sequences temporarily use third person: swimming, cutscenes, native
switch-use and key/puzzle-item insertion animations, and TR5 X-ray sequences.
First person resumes when the supported gameplay state returns. Physical
interactions use their own paths, described below.

#### Tracked body, connected arms and visibility: TR4/5 Remastered

Full-body inverse kinematics (IK) uses the headset and controllers to infer Lara's
torso, hips and limbs; additional body trackers are not required. Standing feet
use the animated foot targets, while airborne legs retain the native animation.
Unarmed hands keep their relaxed hand shape through running and jumping.

Physical turns use coordinated headset and both-hand movement to turn the body
around the same eye-relative pivot as stick turns. This keeps the mesh closer to
your facing when you turn your whole body, while retaining head-turn freedom for
looking around. Hand gestures alone do not turn the body. Without reliable
matching hand movement, the usual head-turn slack remains; this is an inference,
not waist tracking. `FirstPersonBodyHandYawWeight=0` disables this assistance.

Tracked arms keep their shoulder sockets attached while following full controller
reach. **VR Options > Arm Length** adjusts the arm fit from 80% to 120%, in 1%
steps; Select restores 100%. It applies immediately and is independent of body
height. This is a manual fit, not an automatic measurement of your real arms.
Start at 100%; increase it slightly if ordinary extended poses feel too short.

Hands follow the controllers exactly through ordinary reach and a small extra
allowance. Near full extension, the upper arm and forearm lengthen gradually,
without changing limb thickness, hand size, weapon size or controller orientation.
There is no outward reach cap or soft resistance: the arms extend as far as
required to reach the controllers. Very close shoulder-to-hand poses retain an
inner singularity guard. Arm Length sets the resting proportions, not a maximum
controller distance. Long reaches can visibly stretch the arms; this is deliberate.

Lara has no independent collarbones. During ordinary grounded full-body tracking,
the chest and both shoulder sockets can bend together slightly toward a long
reach (up to 8 degrees and 6 cm of shoulder travel). The hips and feet stay put,
and the correction preserves headset clearance. Any remaining extension is
shared in proportion to the upper arm and forearm lengths, with less extra
stretch near full reach. Hands still follow the controllers without an outward
reach limit. Guns, muzzle origins and flare lights use the same reach envelope.
The original arm reference is retained so repeated draws cannot compound the
extension. Hand poses remain unchanged.

Native holster animations, climbing contacts and the native landing-animation
handoff retain their existing behavior. This change does not adjust roomscale
movement inference, standing height or camera placement.

With the head hidden, shared collar vertices follow the final chest pose so
crouch-to-stand recovery cannot pull neck triangles toward the headset. The
correction changes only the rendered palette; camera motion, body fitting,
native shadows and the chest-physics input remain unchanged.

Sidearm equip and unequip animations visibly move the arms to and from the
holsters, with smooth transitions back to controller tracking. Physical holster
gestures retain direct hand control. Climbing hands stay on their native ledge,
ladder or monkey-bar contacts, rather than following free controller movement.

Body visibility depends on the action:

- **Ordinary movement:** the fitted body and tracked arms are visible, with the
  head hidden by default.
- **Hanging, shimmying and monkey bars:** arms and hands remain visible; torso and
  legs are hidden to prevent looking inside the mesh.
- **Ledge mounts and other close transitions:** hands-only rendering is used where
  required. Arms return as upright movement resumes; torso recovery has its own hold.
- **Crouching/crawling and directional jumps:** protective body restrictions apply
  while supported tracked hands remain available.
- **Rolls and running somersaults:** the body is hidden in first person.

**Body Position** in VR Options moves the visible first-person body from its
default fit up to 20 cm forward. Movement stabilization keeps the ground body from
sliding backward as Lara stops. This visual offset does not move the camera,
controllers or collision body. A local headset-clearance cutout trims nearby body
surfaces, but does not seal mesh interiors; hanging therefore keeps the visibility
restriction above.

Automatic body sizing also checks the visible collar with the legs fully
extended. It targets 25 cm of room below the standing eye position, reducing
the rendered body uniformly by at most 15% from its initial height fit. This
keeps the standing torso lower while preserving proportions and floor contact.
The fit stays fixed until recentering or a model change; looking down does not
repeatedly resize Lara. Camera height and controller targets are unchanged.
An explicit `FirstPersonBodyScale` value bypasses this automatic refinement.
Looking down uses the same neck-arc compensation while standing, running and
crouching, so the moving torso does not sink by the headset's neck-rotation arc.
Real crouching still lowers the body.
Ordinary jumps retain that calibrated visual size and the measured torso
clearance check. Native airborne leg poses scale with the body instead of
switching back to the larger mesh; standing foot planting stays off in flight.
Tracked hands remain connected, and the camera and gameplay jump path are unchanged.
Forward and reaching jumps keep the calibrated upright torso orientation to
avoid exposing the open collar; the hips and legs retain their native jump
animation. First-person head hiding also keeps the braid hidden during jumps.

Full-body IK measures the rendered torso mesh and checks clearance after
applying Body Position. The check includes the short space below the eyes, where
straightening the legs can bring the upper chest into the downward view even
when the eye itself is outside the mesh. A bounded upper-body bend (at most
12 degrees) preserves the hips, planted feet and standing height; shoulders
follow the torso and the arms solve back to the controllers. The correction
keeps up with the rising torso and eases back when clear. Extreme leaning can
still exceed this posture limit. Before mesh measurements are available, the
skeleton-based guard remains the fallback. The near-eye emergency trim stays at
3 cm while torso correction is active. No caps or opaque replacement surfaces
are added.

Physical crouching is enabled by default. Lowering the headset bends the inferred
body; a deeper crouch requests Lara's native crouch, and standing again releases it
when clearance permits. Recenter while upright to establish the intended standing
height. Full-body IK and positional tracking are required for this feature.

When both motion controllers stay in the same tracked positions, Lara's
horizontal body position and physical facing are held while you move or turn
your head. The view and controller hands remain fully tracked. Small independent controller drift does not release the hold. Coordinated
head and both-controller travel of roughly 2.5 cm can release the positional
hold after repeated directional evidence. Initialization starts planted; a
single coincident head/hand adjustment is insufficient. While looking aside,
the detector compares gaze with the controller-facing reference and requires
stricter agreement between the hands. It returns to the planted state when
step confidence expires or direction becomes ambiguous. A lower continuation
threshold preserves confirmed slow movement.
After 120 ms without that movement the body holds again.
Both controllers must travel together by comparable amounts, and physical
turns must rotate the line between them along with the headset. Unrelated
hand gestures and sideways head glances do not count as body movement.
The step detector discards incoherent displacement immediately. A confirmed
step consumes only its own neck-space travel; it cannot release a pending turn's
position reference. Position references that differ from the refreshed neck
observation by more than 8 cm are retired without moving the held mesh.
Accepted turn-position corrections are consumed continuously, limited to current
head travel plus 1.35 metres per second of catch-up. Unconsumed turn progress
remains in its original frame so limiting a correction does not redefine the
remaining displacement as an intentional lean. Capture-derived regression
inputs cover the intermittent large position jumps; confirmed in the headset.
A turn's pending body-position adjustment also needs fresh movement evidence.
A new head glance cannot combine with controller motion left over from a turn
or step to slide the mesh. Head-only travel retires the stale position sample;
real steps retain their separate movement test. Standing-height calibration and
normal headset tracking are unchanged.

Looking down around Lara's holsters also lowers your head as you lean around
your hips. Visual posture uses the calibrated torso length and the head's
horizontal displacement from the held body anchor to account for that arc,
so a side lean does not automatically lower the pelvis as though you crouched.
A vertical crouch retains its height change; camera tracking and standing-height
calibration remain independent of this visual correction.

Roomscale turning estimates whether your stance is planted using the headset
and both controller positions. Small hand adjustments during a head glance are
not enough to turn Lara. Starting a turn requires repeated coordinated samples,
at least 120 ms of evidence, roughly 13 degrees of controller-frame rotation,
and at least 7 cm of travel from each hand. Head movement must agree with that
rotation and the three tracked positions must remain consistent with a shared
body turn. The conservative onset deliberately favors a stable planted mesh.
Once a turn is established, facing blends each hand's calibrated bearing around
an estimated body center with the accepted controller-frame heading. Hand reach
sets the relative influence of the two arm hints. This reduces the effect of
asymmetric arm motion on torso facing. Head movement validates turn intent;
live gaze does not enter the facing blend during an established hold.
The lower body uses an angular lock: an accepted error exceeding 6 degrees
releases it, then elapsed-time smoothing follows the target continuously.
A short motion history tolerates a missed turn sample during arm articulation.
Unchanged controller samples end that permission promptly, and expired motion
cannot be revived by a later glance. Head-led glances with smaller hand motion
can also end a turn. Fresh coordinated evidence is required to begin again.
Hands closer than 5 cm still cannot authorize a new controller-frame turn;
turn detection can reacquire when they separate.
Walking has its own observation window, independent of turn updates. It compares
shared headset/controller travel after accounting for rotation, so a real step
can continue while turning and with modest opposing arm swing. Head-led glances
use stricter agreement checks. During a head-led glance, step estimation removes
the observed rotation of the controller pair before comparing translation.
It cannot ignore that aiming rotation or substitute headset yaw to obtain a
closer fit. This prevents small aiming arcs with extended arms from being
mistaken for sideways steps. With head and body facing together, alternate
fits still accommodate opposing arm swing during walking and turning.
For a planted, head-led glance with both hands raised, movement admission
compares the compensated
neck and both hands around the held body pivot. A torso swivel around that
stance does not automatically become a sideways step merely because the neck
moved. Residual shared displacement still permits a step in any direction.
The gaze evidence uses the raw headset forward vector even when locomotion yaw
is held near vertical; camera/body heading retains its stabilized yaw. Separate
raw-gaze and stabilized-yaw references prevent switching modes from combining
unrelated angles. Confirmed walking and whole-body turns retain their existing
movement transport, distance thresholds and timing checks. Lowered-hand
movement detection retains its previous behavior.
When looking steeply down with both hands raised, the detector also checks
whether their shared motion fits a torso lean around a point behind the head.
That evidence can keep the body planted when the hands are held closer to the
chest. A fitted pivot beside or in front of the head cannot block a step;
fresh shared translation releases the hold. This admission check does not
cancel an established roomscale step or turn. Recorded close-hand glances,
forward/backward steps, sidesteps and turns are covered by regression tests,
including final pelvis/chest placement in the TR4/5 renderer.
A combined turn and step applies shared travel once. These devices cannot directly measure feet, so stance remains an estimate
rather than foot tracking.
Facing and body position use separate movement references. Changing arm reach
cannot replay an old hand position as a forward or backward body jump when a
turn resumes. Once fresh headset/controller movement agrees, placement carries
the existing body-to-neck offset through the accepted turn and step, without
accumulating hand-fitting errors. During a confirmed curved step, stronger
three-device agreement allows one hand to travel less near the turning pivot.
The facing blend cannot reposition the body or inherit head-only sway.
The camera and tracked hand targets remain unchanged. Ordinary head motion
never transports that anchor. Physical steps and stick locomotion still release
the positional hold, independently of the angular stance decision.
The leg solver's footprint is transported with that accepted anchor before
rotation, keeping the feet and pelvis in the same frame through repeated turns.
The step detector compensates the eye-to-neck arc using the tracked headset's
horizontal forward-vector projection, including pitch. Looking down shortens
that horizontal offset; treating it as a level-head offset would manufacture
sideways movement during a downward glance. Each movement reference retains
its own neck projection so changes in pitch cannot rewrite an older sample.
Camera tracking and height calibration remain unchanged. Forward, backward and
sideways physical travel still use the shared head/controller displacement.
With `FirstPersonDriftLog` enabled, `body-input` records each processed tracked
pose's full anchor inputs and result; `body-input-reset` marks explicit resets.
These records support direct replay instead of reconstructing tracking from
sparse render samples. `tools/body_anchor_replay.cpp` replays a captured log
and checks the recorded anchor positions and movement flags.
Once the controllers confirm a step, gameplay movement uses the configured
roomscale deadzone rather than adding the body's larger lean deadzone. Native
wall, floor and ledge collision still owns the movement; initialization or a
head-only glance does not grant permission to move the gameplay root.
Physical movement carries only the detected travel; it does not pull the body
across an accumulated head lean. While held, horizontal posture and chest
clearance corrections also stay anchored, so looking down and around Lara
does not make the torso dodge your head. Vertical crouching and tracked hand IK
remain active.
Stick locomotion/turning still works. Tracking loss, recentering and game changes
clear the hold. Native jumps and vertical crouching remain available.

#### Weapons, aiming, flares and feedback: TR4/5 Remastered

Supported weapons follow the controllers in first person. Pistols and Uzis can be
aimed and fired independently with the two hands; single weapons use the right
controller. Native ammunition, reload/animation timing and weapon availability
remain in effect. Gunfire provides controller haptics.

Ordinary jumps clear any leftover body-hiding delay from an earlier landing or
ledge transition, preventing the torso from suddenly reappearing during flight.
The reaching animation keeps the same stabilized jump eye until Lara catches
the ledge. Forward, reaching and straight-up jumps retain the calibrated mesh
size through the contact frame where native collision clears gravity, avoiding
a brief switch to the larger native mesh. Temporary controller-tracking loss or
a hands-busy flag also keeps the airborne torso fit and its small near-eye trim;
hand tracking resumes when available. Hanging still hides the torso.
Straight-up jumps also keep the calibrated upright torso orientation through
ascent and descent, matching forward jumps so the open neck cannot tip toward
the eyes. The camera, native jump arc, leg motion and tracked wrists are preserved.

Weapons can be drawn with LT and holstered with Y, or handled through supported
physical holster zones. Sidearms use the thigh/hip holsters; long weapons use the
back location. The rendered holsters follow Lara's fitted body.

Attached laser sights on the revolver, Desert Eagle and crossbow project into the
world from the weapon. The TR5 HK has a working VR scope and does not project a
laser. Optics handling removes supported flat-screen masks/tints and provides
appropriate head positioning for the scoped view.

A held flare and its light follow the left controller. Swinging the left hand can
throw a lit flare with a physical trajectory; no release button is required.
Mid-air ledge catches give a strong 300 ms rumble in both hands. The shotgun
must be pumped with the left controller before each shot.

#### Physical interactions: TR4/5 Remastered

With weapons holstered, supported objects can be operated directly in first
person. **Right grip** grabs handles; **either hand** can touch supported buttons
and screens. The Action icon does not need to be visible, and native Y/Action
remains available for normal game interaction.

| Object | Physical action | Coverage |
|---|---|---|
| Wall levers | Grip the handle and move it through its arc | TR4/5, including TR5 VCI lever variants |
| Floor/rail levers | Grip the handle end and flip it through its travel | TR4, including Desert Railroad |
| Pegged cog wheels | Grip a peg, pull around the axle, release and regrip | Supported TR4/5 mechanisms |
| Wall valves | Grip the rim and rotate; regrip as needed | Supported TR5 valves |
| Mechanism pulleys, chains and ropes | Grip and pull down; repeat strokes as required | Supported TR4/5 mechanisms |
| Inserted crowbar switches | Insert normally, then grip and pry the crowbar downward | TR4 switch sockets; not crowbar doors |
| Searchable drawers and cabinets | Grip a handle to open or close | Supported TR5 containers; loot remains native |
| Wall, sequence and elevator buttons | Touch the button face or supported panel | TR4/5 buttons and TR5 elevator panels |
| Interactive monitors | Touch the screen | Supported TR5 RICH1/RICH2 screens |
| Numeric puzzle keypads | Touch individual keys, Clear and Enter | TR5 RICH1/RICH2; pressed keys light green |

Button and keypad activations give a short right-controller vibration, including
when the left hand presses. Supported mechanisms can retain partial travel while
you regrip, but these previews are not additional saved-game state. Unsupported
object variants, underwater/jump switches, climbable ropes and other native-only
interactions keep their normal controls. See [Current interaction coverage](#current-interaction-coverage)
for object-specific details and exclusions.

#### Inventory, VR Options and visual extras

TR4/5 can display the inventory ring at eye height in front of your horizontal
facing, with level text and a stereo view of the paused world behind it. Opening
the inventory establishes its placement; looking around does not tilt the text.

Open **Options > VR Options** from the title screen or in-game menu. Changes save
to the installed INI without requiring a return to the title screen.

| Setting | Choices | When it applies |
|---|---|---|
| Controller Type | Meta Touch / Valve Index | Restart required |
| Color Scheme | Dark / Brighter | Immediately |
| Hybrid Modern/Tank Controls | Off / On | Immediately; optional TR4/5 third-person backward hop |
| Body Position | Default (0 cm) to 20 cm forward, in 1 cm steps | Immediately; TR4/5 first-person body only |

Dark, Meta Touch, Hybrid Off and Body Position 0 cm are the defaults for new or
missing settings. Existing explicit INI values are preserved. The menu backs up
the previous configuration when saving. Further settings in `TombRaiderVR.ini`
control world scale, IPD, rendering resolution, turning speed, roomscale, body IK,
physical crouching and other optional features. See [VR Options](#vr-options).

Chest physics determines the front from the root and torso in the same rendered
frame. Turning or changing camera orientation cannot redirect bounce to the back
of the mesh. Spring strength and damping remain controlled by the existing INI.

Additional visual work includes TR4/5 chest physics adapted from TR6's dynamic
bones, TR4 sunray and smoke/fire/spray/splash enhancements, controller-arm shadow
support, and verified TR4/5 mirror handling. These are game- and renderer-specific
features; they do not imply that every effect or mirror in every level has been
validated in VR.

### Detailed control notes

These are the default **motion-controller** bindings. Face-button names refer to
Meta Touch: **A/B are on the right hand; X/Y are on the left**. **LS/RS** mean the
left/right stick; **L3/R3** mean clicking those sticks. **LG/RG** are the left/right
grips, and **LT/RT** are the left/right triggers. An Xbox-style gamepad retains the
game's native mapping; its face-button prompts are not a one-to-one description
of the physical Touch buttons.

#### Movement and common actions

| Action | Motion-controller input | Notes |
|---|---|---|
| Move | LS | First person uses view-relative movement with the default settings |
| Look / turn | RS | Horizontal input turns; look up/down with your headset |
| Walk | Hold RG + move LS | Native walking by default |
| Sprint / dash | L3 while moving | Subject to the game's movement state |
| Jump | A | Hold while moving forward for the TR4/5 running ledge-jump assist |
| Action / use / grab | Y, or both grips together | Both-grip Action applies during gameplay; physical grabs can take priority |
| Roll | B | Also performs the supported native midair reversal during forward/backward jumps |
| Crouch / duck | LG | Physical crouching is also available in TR4/5 first person |
| Ledge grab / hang | RT when the native grab action is available | Walk + RT can enter the supported stop-to-hang transition |
| Drop from a ledge | B | Native release behavior |
| Mount a ledge physically | Pull both controllers down together | TR4/5 first person, while hanging |
| Photo Mode | L3 + R3 | Opens the game's native Photo Mode |
| D-pad input | Hold R3 and move LS | Used for directional menu/Photo Mode selections; does not also move Lara |
| Look / zoom command | Hold R3 without moving LS | With ammo-switching weapons, hold longer than 350 ms; short taps change ammo |
| Adjust camera pitch manually | Hold RT + RG and move RS vertically | Temporarily releases decoupled pitch; Shoot/Walk remain active |
| Sneak | RG + Y | TR6 |

The game still decides whether a jump, backflip, dive, roll or climb is available
in the current state. For directional jumps, use LS with A; drawn weapons retain
the game's directional-jump behavior. B can add the supported midair turn.
Swimming and zoomed optics restore their required native pitch controls.

**Optional third-person backward hop:** enable **Hybrid Modern/Tank Controls** in
VR Options, then hold RG and push LS backward in TR4/5 third person. No Jump press
is needed. With Hybrid Off, Walk + backward retains native movement, including
walking toward the camera with Modern Controls. This option does not change
first-person controls or TR6 movement.

#### View, graphics and recentering

| Action | Input | Availability |
|---|---|---|
| Toggle first/third person | Y + LT | TR4/5; also recalibrates the local head/controller reference |
| Toggle Classic/Remastered graphics | Y + RT | TR4/5 gameplay; also supported in TR4–6 title menus |
| Recenter through the VR runtime | Use the headset/runtime recenter command | On supported Touch runtimes, hold the right System button; the mod follows the resulting origin reset |
| Recenter from the keyboard | Numpad 5 | Reanchors the view; also recenters the spatial inventory |
| Recalibrate first-person position/height | End | TR4/5 first person |

Stand upright and face forward when calibrating first-person height. The right
System button belongs to the VR runtime, so its exact gesture depends on the
headset/runtime. It is separate from the left-hand X inventory/menu button.
TR6 has no first-person toggle. In TR6, or with the first-person feature disabled,
holding Y + LT for the configured interval (1 second by default) sends the native
Start/Menu command instead.

#### Weapons and physical holsters

The first-person weapon controls below describe **TR4/5 Remastered motion-gun
mode**. Classic graphics and third person use the native/head-aim weapon path.

| Action | Input |
|---|---|
| Draw the selected weapon in first person | Press LT while unarmed; release before using it to fire |
| Holster through the normal animation | Press Y while armed |
| Fire the left pistol/Uzi | LT |
| Fire the right pistol/Uzi or a single weapon | RT |
| Continue firing | Hold the appropriate trigger; native fire rate still applies |
| Equip in third person | Hold LT with the default native control setup |
| Shoot in third person | RT |
| Change ammunition | Tap and release R3 with a ready weapon that supports ammo types (TR4/5) |
| Draw from a physical holster | Reach to a supported holster, squeeze that hand's grip, and pull away while holding it |
| Stow in a physical holster | Grip the weapon, return the hand to its matching holster and release the grip there |
| Throw a held lit flare | Swing the left controller; no release button |

Sidearm holsters are near the upper outside thighs; long weapons are reached over
the shoulder at the back. Each supported dual-wield hand can be drawn/stowed
separately; single weapons belong to the right hand. Physical holsters require
valid controller tracking and an eligible standing/moving state. LT/Y remain
available as the normal equip/holster controls.

#### Menus, inventory and settings

| Action | Input |
|---|---|
| Open inventory/menu | X, including with weapons drawn or during equip/holster animations |
| Navigate the spatial inventory | Release the opening button, then use LS |
| Select / use an inventory item | A |
| Back / close a menu | B |
| Send D-pad navigation | Hold R3 + move LS |
| Open VR settings | Choose **Options > VR Options** from the title or in-game menu |
| Select a VR Options row | Up/Down |
| Change its value | Left/Right or Select |
| Adjust Body Position | Left/Right changes 1 cm; Select restores 0 cm |

The TR4/5 spatial inventory pauses gameplay while rendering the world behind it.
TR6 keeps its native inventory presentation. Controller Type needs a restart;
Color Scheme, Hybrid Controls and Body Position apply immediately where supported.

#### Valve Index equivalents

Select **Valve Index** in VR Options, restart, and keep the shipped
`TombRaiderVRBindings` folder beside the DLL. Index uses the same actions, with the
following physical equivalents:

| Touch label used above | Valve Index equivalent |
|---|---|
| A / B | Right A / B |
| X / Y | Left A / B |
| LT / RT | Left / right trigger |
| LG / RG | Left / right grip squeeze |
| LS / RS and L3 / R3 | Corresponding thumbstick and click |

Trackpads are unbound in the supplied profile. Squeeze thresholds can be adjusted
in the INI; SteamVR's binding editor can remap the named actions. Physical Index
hardware validation remains outstanding. See [Controller troubleshooting with F7](#controller-troubleshooting-with-f7)
if input is missing or mapped incorrectly.

#### Keyboard tuning and diagnostics

| Key | Function |
|---|---|
| `Numpad +` / `Numpad -` | Increase / decrease the world-units-per-metre setting |
| `Numpad *` / `Numpad /` | Increase / decrease IPD scale independently of world scale |
| Numpad 0 | Restore world/IPD tuning to the INI values |
| Numpad 5 | Recenter the view |
| End | Recenter and recalibrate TR4/5 first person |
| F7 | Start a 20-second controller diagnostic; press again to stop early |
| Ctrl + F1 / F2 | Decrease / increase the tracked weapon's horizontal offset |
| Ctrl + F3 / F4 | Decrease / increase its vertical offset |
| Ctrl + F5 / F6 | Move the weapon mesh backward / forward |
| Ctrl + Shift + F1 / F2 | Decrease / increase weapon yaw |
| Ctrl + Shift + F3 / F4 | Decrease / increase weapon pitch |
| Ctrl + Shift + F5 / F6 | Decrease / increase weapon roll |
| Ctrl + F7 | Save the current weapon calibration to the INI |
| Ctrl + Shift + F7 | Restore the last loaded/saved weapon calibration |

Weapon calibration requires a supported weapon drawn in first-person motion-gun
mode, the game window focused, and calibration hotkeys enabled. Position steps are
6.35 mm; angle steps are 1 degree. F7 without modifiers records diagnostics and
does not change calibration. The log is `TombRaiderVR.log` beside the DLL; retain
it before relaunching because a new launch replaces it.

### VR Options

Open **Options > VR Options** from the title screen or the in-game menu. This uses the game's native menu, with no popup.
Use Up/Down to select a row, Left/Right or Select to change it, and Back to return.
All four rows display their current selected value on the native page.

- **Controller Type:** Meta Touch or Valve Index. Changes apply after restarting.
- **Color Scheme:** Dark (default) or Brighter. Changes apply immediately in the headset.
  Dark retains the original VR presentation. Brighter restores the native sRGB eye and scratch render targets from the
  October 26 color correction. This lets remastered rendering apply its normal
  color conversion before submission. Classic rendering retains its native
  conversion state. This changes neither game lighting nor saturation; final
  headset appearance still depends on the display.
- **Hybrid Modern/Tank Controls:** Off (default) or On. Changes save and apply
  immediately. Off retains native Modern walking towards the camera; On enables
  the third-person Walk + back hop in TR4/5. First-person controls stay unchanged.
  The row is also visible in TR6, with a note that TR6 retains native movement.

- **Body Position:** Default (0 cm) through 20 cm forward, in 1 cm steps.
  Left/Right adjusts the visible first-person body in TR4/5 immediately; Select restores
  the exact default. With movement stabilization enabled, ground movement and stopping
  keep the pelvis at this position without the native run/stop torso
  blend or idle settling. Upper-torso clearance can add a small bend above the hips. Real headset movement and physical crouching remain active. Camera, controller wrists
  and collision remain in place. The near-eye trim uses a 3 cm radius when
  full-body torso correction is active, with the existing 20 cm fallback otherwise.
  This trims nearby body surfaces; it does not seal exposed mesh interiors. Hanging
  uses arms-only visibility, and tracked arms/hands are excluded from the cutout.
  Shadows and third-person rendering stay native.

Changes save automatically to `ValveIndexControllers`, `VRBrighterColors`,
`HybridModernTankControls`, `FirstPersonBodyForwardCm` and
`FirstPersonArmLengthPercent` in the
installed INI. Existing INIs without a color setting keep Dark; new INIs include
`VRBrighterColors=0`. Other settings stay unchanged, and the previous INI is backed
up as `TombRaiderVR.ini.vr-options.bak`. Index mode uses the existing
`TombRaiderVRBindings` files beside the DLL.


### AI Usage
Claude Code was used heavily in the development of this mod.  AI was used to reverse engineer the game with Ghidra, explore strategies for porting the game to VR, and write code, and iterate on failures.  I used the AI to probe the game logic so I could debug the game in real-time and make architectural decisions when Claude was otherwise determined to make incorrect decisions. OpenAI Codex was used for adding VR support to Angel of Darkness which runs off a modified version of Core Engine. 

### Valve Index controllers

Set `ValveIndexControllers=1` under `[VR]` in the installed `TombRaiderVR.ini`,
then restart the game. Keep the shipped `TombRaiderVRBindings` folder beside
`TombRaiderVR.dll`; builds copy it to the output and deployment folders.
The default is `0`, which retains the existing Touch controller input.

This setting selects an input path, not a hardware lock. Touch controllers may
still work with `ValveIndexControllers=1` if SteamVR supplies compatible action
bindings; leave it at `0` for the normal Touch profile. The shipped action
manifest provides the Index binding, not automatic controller detection.

Index mode separates the A/B buttons from grip squeeze using SteamVR Input
actions. Thumbsticks, clicks, triggers and controller haptics are supported;
trackpads are unbound. The existing game controls and physical gestures receive
the same inputs as with Touch:

| Index input | Default control |
| --- | --- |
| Left stick / click | Move / Sprint |
| Right stick / click | Turn / D-pad shift with left stick |
| Right A / B | Jump / Roll |
| Left A / B | Inventory / Action, including existing view and graphics chords |
| Left / right trigger | Existing equip and per-hand shooting controls |
| Left / right squeeze | Crouch / Walk, or physical grabbing and holster gestures |
| Both squeezes | Action when available during gameplay |
| Both stick clicks | Photo Mode |

Grip uses squeeze force rather than finger contact. These adjustable thresholds
control when a squeeze engages and releases:

```ini
ValveIndexControllers=1
ValveIndexGripPress=0.55
ValveIndexGripRelease=0.35
```

Lower `ValveIndexGripPress` for a lighter squeeze; keep `ValveIndexGripRelease`
below it to prevent repeated presses near the threshold. These are starting
values and have not been calibrated on physical Index hardware.

SteamVR's controller binding editor can customize the named actions. Select the
default **Tomb Raider Index** binding if an older custom binding conflicts.
`TombRaiderVR.log` reports `Index actions ready` after successful initialization.
Missing bindings or input errors clear controller input and produce diagnostics.
`GamepadLogButtons=1` logs mapped button masks in this mode.

Validation: standalone `tools/index_input_test.cpp`, binding checks with
`python tools/validate_index_bindings.py --steamvr "<SteamVR installation>"`, and
a Release build. Physical Index hardware testing remains outstanding.

#### Controller troubleshooting with F7

After selecting **Valve Index** in VR Options, fully exit and restart the game.
Install the `TombRaiderVRBindings` folder beside `TombRaiderVR.dll`, including both
`actions.json` and `bindings_index.json`. Selecting Index alone does not prove
SteamVR has activated a controller binding. If a custom binding is selected,
try the shipped **Tomb Raider Index** binding in SteamVR's binding editor.

With the game window focused, press **F7** without modifiers to record a
**20-second controller diagnostic** in `TombRaiderVR.log` beside the mod DLL.
During the capture, move both sticks, click them, press A/B on each hand, pull
both triggers and squeeze both grips. Hold each input briefly; do not press
everything at once. F7 again stops early. The title menu is sufficient; no save
or working controller input is required. The game continues to receive normal
input, so a menu or clear safe spot is preferable. There is no popup.

Send the **complete log before launching again**, since each launch replaces it.
Look for `input-probe: BEGIN` and `input-probe: END`. Capture continues if desktop
focus changes after it starts. Ctrl+F7 and Ctrl+Shift+F7 retain weapon calibration.
No INI edit is needed to enable the probe; it also works with Index mode off or
Index initialization failing.

The capture reports the loaded build, saved versus running controller mode,
binding-file presence, exact initialization stage/errors, connected device types
and hand roles, pose validity, SteamVR input/focus state, live binding sources,
per-action activity/errors/values, short button presses and analog peaks, and
the final emulated gamepad state/poll count. It does not change bindings, inject
input, send test haptics, or perform additional action-state refreshes. Raw legacy
controller reads can be unavailable in action mode; that alone is not a failure.

### Engine and implementation notes

#### Earlier changes through 2026-10-28

This overview covers October 13–28. Unless stated otherwise, these changes
apply to TR4/5 VR. Dated notes below retain the implementation history;
the [recent updates](#recent-updates) above describe subsequent changes.

| Area | Current behavior |
|---|---|
| Controller arms and full-body IK | Rigid arm reach, elbow roll, shared pistol/body arm poses and model-bind pistol references reduce stretching and mismatched attachments. Later fixes prevent idle head glances from requesting native armed turns and remove body jitter from integer head queries and torso deadzone crossings. |
| Side/back VRIK arm stability | Sidestep/backpedal torso animation no longer rocks the tracked shoulders and elbows. Both empty hands and equipped weapons retain live tracking while stepping feet continue to animate. |
| Ordinary jump landings | First-person ground jumps keep a standing eye and upright VRIK body during the recovery clip; since 2026-12-04 a short speed-scaled camera/body dip (`FirstPersonLandingDip`) plays on soft landings. Drops and hard falls retain the native landing dip; third person keeps its normal animation. |
| Controls and flares | First person uses Modern Controls even when third person uses Tank Controls. VR controller polling survives desktop focus changes. Held flares and their lights follow the left controller; dropped flares cannot enter creature hit-testing and crash gun targeting. |
| Jump input and presentation | Brief A presses take priority over ordinary gait transitions. Holding A while moving forward queues the running ledge-jump assist. Unarmed side/back takeoffs retain the intended direction; backjumps use the collision-root arc, and airborne legs use native animation. Only backpedal jumps hide the body/hair. |
| Body transitions | Landing, drawing/holstering and the inventory background retain consistent first-person body placement. Button sidearm transfers animate to/from the holsters with a smooth 160 ms handoff; physical grabs stay tracked. Empty hands retain their resting finger pose. |
| Inventory and calibration | X opens the level, eye-height spatial ring even while armed; a short R3 tap cycles supported ammo types. LT+Y view changes recalibrate the shared tracking frame. |
| Roomscale and cameras | Physical steps can cross a ledge and start a native fall. The base first-person camera stops at crates/walls while physical head leaning can pass through them by default. Third-person startup waits for a loaded level before capturing tracking neutral; water exits use constrained climb handling. |
| Weapon aiming | Attached revolver, Desert Eagle and crossbow sights project collision-tested world beams. Mesh-calibrated firing remains aligned with attached sights or bare barrels. The HK retains its scope and firing calibration but has no world beam. |
| Shadows and costumes | Unarmed controller arms now update the shadow pose. Armed costume wrists preserve blended cuff surfaces instead of showing transparent gaps. |

The earlier October 13–25 arm, body, jump and flare changes already have detailed
notes below. The following additions cover subsequent work. Dark remains the
default; the restored brighter color presentation is now an optional VR Options
setting, as described above.

#### Armed directional jumps and sideways-jump comfort (2026-10-30)

First-person backward jumps with guns drawn now retain the requested direction.
Native armed standing control was adding a left/right turn bit before jump
selection, which selected a side jump instead. The first-person hook temporarily
suppresses analog steering for armed back/side takeoff requests, preserving the
digital jump direction, native clearance checks and subsequent airborne steering.
Third-person input remains native.

Left/right jumps now use the calibrated, interpolated collision-root camera
already used by backjumps. Authored neck sway no longer moves the view; physical
head tracking and the native jump trajectory remain live. Back/side jumps show
hands and weapons while hiding the animated body and hair from the first-person
view. Native shadows and third-person rendering retain the full body.

Regression tests reproduce the armed direction error and side-jump camera sway
before correction. The native-code probe reproduces the armed back-to-side jump
selection in both TR4 and TR5. Confirmed in the headset.

#### Auto-jump through playable camera changes (2026-10-30)

First-person sessions also retain the held request when reacquiring their view
heading after a native camera interruption. During a playable camera override,
the session keeps Modern Controls even if the saved third-person preference is
Tank Controls. Explicit view exit and noninteractive interruptions still restore
the saved preference. First-person regressions reproduce both cancellation paths
and verify that the original hold reaches the ledge after camera recovery.

Holding Jump while running in third person now keeps the ledge-jump assist
active through fixed/heavy camera triggers, controllable spot cameras and the
TR5 X-ray view. Camera ownership no longer cancels the held request. The game
keeps its own camera and normal third-person takeoff animation and timing.

The assist checks the native control-disable flag separately. Actual control
locks, cinematic playback, cutscene transitions and tutorial scenes still cancel
the request without creating another jump when gameplay resumes. Regression
coverage includes camera entry before and during a hold, return to chase view,
takeoff while the alternate view remains active, and control-loss cancellation.

#### Immediate first-person landing recovery (2026-10-30)

TR4/5 first person now leaves ordinary landing recovery as soon as native
collision confirms ground contact. Stationary landings return directly to the
idle loop, removing the sideways foot shuffle; running landings return to the
normal run. A fresh jump press after touchdown no longer waits for the recovery
animation. Cached recovery body poses are cleared without resetting headset or
controller tracking.

Collision position, fall damage and the native impact calculation are preserved.
Hard-impact recovery, death, interactions and third person keep their existing
timing. The shortcut also handles entering first person during a soft landing.
Regression tests cover immediate re-jumping, stationary recovery, both games,
third-person exclusion and protected states; all 55 installed landing animation
tables were verified. Confirmed in the headset.

#### Immediate first-person jump takeoff (2026-10-30)

TR4/5 first-person jumps now skip the feet-together compression and grounded
takeoff frames. An accepted jump reaches its existing airborne animation in the
same simulation tick. Native direction selection, takeoff velocity, gravity and
the following collision pass remain active. Low ceilings, missing support and
unsettled floor height retain the native handling. Third person keeps its normal
preparation animation and timing.

Running jumps keep their original leading-leg airborne clip. The held-forward
ledge assist now waits until the ledge is one running step away in first person,
matching the removed run-up. Brief presses still use the manual jump path.

Verified all 55 installed TR4/5 animation tables, 124 takeoff cases executing the
native animation code, and the first-person regression suite. Confirmed in the headset.

#### Upright first-person jump preparation (2026-10-30)

TR4/5 first person with movement stabilization enabled now keeps the calibrated
standing camera and upright VRIK torso/legs during grounded jump compression.
This presentation correction removes the knee squat and camera dip whenever
grounded compression still runs. Native foot contacts and live headset/controller
tracking remain active. The immediate-takeoff update above also removes the
normal preparation delay. Entering first person without a standing calibration
keeps the native pose until a standing reference is available.

#### Upright first-person jump landings (2026-10-28)

In TR4/5 first person with movement stabilization enabled, an ordinary ground
jump no longer ends in the deep camera dip and VRIK knee/torso crouch. Native
simulation is observed before and after each tick to distinguish a jump from
walking off a ledge, rather than treating every use of a landing clip alike.
The camera retains its standing eye offset. Full-body IK uses the pre-jump
upper-body reference and upright leg fitting while keeping native foot contacts,
live headset/controller movement, including during weapon draw/holster.

Hard landings and fast falls keep their native impact presentation. A jump
landing more than 128 game units below its takeoff height also counts as a
drop. Entering first person midair without a known jump, changing level/item,
grabbing a ledge or suspending first person cannot reuse an old jump decision.
Native animation timing, jump physics, collision, damage and third-person
rendering remain unchanged. This update is limited to the IV–VI project.

Regressions exercise the actual simulation observer and camera, both games,
armed/unarmed native and HD palettes, knee/torso recovery, foot contacts,
same-height and lower landings, hard impacts and third-person exclusion.
Removing the body correction reproduces the forward torso intrusion during
the crouched landing. Release build and 4,788,059 regression checks passed; confirmed in the headset.

#### VRIK sidestep and backpedal arm stability (2026-10-28)

With full-body IK and movement stabilization enabled, side/back gaits now use
the last ordinary ground upper-body pose as a reference in Lara's root/yaw
frame. The native gait's lateral torso sway previously reached the shoulder
and elbow solver even with steady controllers, in both armed and unarmed play.
The reference travels and turns with Lara; the body solver still responds to
actual headset lean and the hands remain directly controller-driven.

Animated feet remain targets for leg IK. Forward movement, crouches, jumps, interactions, shadows and gameplay physics
retain their existing paths. Leaving upright ground poses, losing tracking,
changing the model or recalibrating releases the reference.

The render-hook regression reproduces rocking torso/arm animation with fixed
controllers while the root and camera travel, for both games and 15/33-joint
palettes. It fails with the correction disabled. Coverage also checks animated
feet, live controller/head movement, repeated stereo draws and crouch reset.
Release compilation and 4,640,825 first-person regression checks passed; confirmed in the headset.

#### World-space laser sights and firing alignment (2026-10-27 to 2026-10-28)

`WorldLaserSight=1` enables stereo world-space beams for the TR4/5 revolver,
TR5 Desert Eagle and TR4 crossbow when a laser sight is attached. The beam works
without entering the scope and stops at room/static/object collisions. Scope
aiming can also supply its native hit position. Owning a loose sight does not
enable a beam; it must be combined with the weapon. Set the option to `0` to
disable the added beams.

First-person beams use the actual rendered weapon mesh and wrist transform,
with calibrations for all three hand/skin banks. This fixes the floating beam
origin and downward angle. Shots use that same calibrated axis, with native
spread retained. Separate bare revolver, Desert Eagle and crossbow calibrations
preserve iron-sight/barrel alignment after removing a sight. Firing calibration
continues to follow the live controller when the beam is disabled or between
weapon draws.

The October 28 update excludes the HK from world-beam rendering, including the
native zoom path: it has a scope, not a detachable laser. Its scope state,
collision queries for aiming and model-aligned firing remain intact.

#### Controller shadows and costume wrist visibility (2026-10-27)

Unarmed first-person arms now follow the motion controllers in Lara's shadow,
as equipped weapon arms already did. The shadow solve preserves the native
torso, head and legs and uses the shadow camera's reference frame. Tracking
loss, third person and native interaction poses retain their existing behavior.

Armed first-person body rendering now preserves mixed wrist/forearm surfaces
on alternate costumes. The previous visibility cutoff removed blended cuff
vertices along with the hidden native hands, producing transparent wrist gaps.
The correction keeps those connecting surfaces while still hiding fully masked
hand geometry. It was checked against 24 installed costumes, 250 wrist blend
weights and the shipped shader combinations.

#### Roomscale ledges and camera corrections (2026-10-26 to 2026-10-27)

Physical roomscale steps now move Lara past an unsupported ledge and hand off
to the native fall. The standing collision probe no longer treats the drop as
a wall or pushes Lara back while pausing between physical steps. The sweep
stops at the first unsupported step so it cannot carry Lara across a gap;
native gravity and fall handling take over. Walls, slopes, ceilings and normal
stick/Walk collision rules retain their checks.

`FirstPersonWallCollision=0` is the default: physical head leaning can pass
through walls without tracking pushback. The base camera's forward eye offset
and Lara's movement still receive collision checks. Set it to `1` to include
physical leaning in camera wall collision. Relevant crouch, roll
and landing floor/ceiling protection remains active at Lara's valid position.

October 28 correction: the initial free-lean implementation skipped the entire
camera sweep, allowing normal walking to put the forward eye anchor inside a
crate even though Lara's collision root stopped. The base-camera sweep now
always runs; physical head translation is included only when the setting is
enabled. The fitted body accompanies camera retraction so the torso does not
pop toward the eye. Regression coverage includes crate approach/impact/release,
jumping, both games, several headings/eye offsets and both lean policies.
The crate regression fails before the correction; the Release build and
4,780,070 first-person checks pass afterward. Confirmed in the headset.

Third-person tracking neutral is now captured only after the level rooms and
Lara are loaded, and resets when the game/level/room allocation changes. This
addresses camera displacement when starting directly in third person without
first toggling through first person.

Water climb-out is now treated as a constrained ledge mount through the end
of its animation, even after the native water flag clears. It uses the short
interaction eye offset and native grips, preventing premature first-person
body/camera handling from carrying Lara through the pool edge.

#### Level inventory placement and view-toggle calibration (2026-10-26)

Opening the spatial inventory captures the headset's current position and
horizontal heading, without pitch or roll. The ring is level at eye height:
opening it while looking at the sky places it straight ahead for when the
player lowers their gaze. It stays anchored while the player looks around;
reopening or recentering places it ahead again.

LT+Y switching between first and third person now recalibrates headset and
controller heading and positional neutrals together. Real headset pitch/roll
remain tracked. If tracking is temporarily unavailable, calibration waits for
the next valid pose. The runtime's Right System recenter remains supported.

Validation for the October 28 HK laser update: Release compilation, 4,333,417
first-person regression checks and 63 world-laser/OpenGL checks passed. The
tests include HK beam suppression without changing native scope state, other
weapon beams, firing alignment and physical-versus-button holster transitions.
These automated results do not substitute for in-headset confirmation.

#### First-person draw/holster and running somersaults (updated 2026-11-04)

Button-triggered sidearm drawing and holstering play Lara's native arm motion
on the stabilized first-person body. A 160 ms blend connects that animation to
the tracked arms at each end, including reversed/cancelled transitions. Both
full-body and arm-only modes keep the hand/weapon attachments on the same
animated wrists. Physical holster-zone grabs remain controller-driven. Native
weapon sequencing still determines when guns equip and fire. Temporary open empty-hand meshes use the standing hand descriptor,
including the matching glove/material bank; actual gun grips remain native.

First-person rolls, including TR4/5's running sprint somersault, hide Lara's
body even when controller weapon tracking is active. Native shadow and mirror
passes retain their existing rendering.

#### First-person body continuity during transitions (2026-10-26)

Weapon draw/holster statuses keep full-body positioning active instead of
briefly reverting to the native mesh placement. Ordinary draw/holster arms
retain their authored animation relative to the fitted chest; tracked physical
holsters keep their existing controller behavior.

The inventory ring's world-background draw also retains the fitted first-person
body. This rendering exception does not open the gameplay/input gate or apply
to ordinary menus. Landing completion discards the cached kneeling torso and
footprint when the camera returns to the standing eye, preventing that old pose
from briefly appearing in front of the player in the new camera frame.

Release build and 4,245,640 regression checks passed. Render fixtures cover
both games and native/HD palettes, weapon-status transitions, native arm
attachment, inventory render/input isolation, and landing-to-standing within
one tracking sample. Existing airborne poses, visibility and native shadows
retain their checks. Confirmed in the headset.

#### Unarmed first-person directional jump takeoff (2026-10-26)

Unarmed left/right/back jumps now retain the first-person facing direction at
takeoff, matching the armed behavior. Native `lara_as_compress` calls
`ModernControlsRotation` on the unarmed path before interpreting Left/Right/Back;
the VR controls had already set those directions relative to headset facing.
This applied the stick direction twice and launched Lara at an unwanted angle.

During unarmed directional compression only, a scoped override zeros the two
analog movement axes while keeping digital direction, Jump and Action intact.
Native clearance checks and jump dispatch still run, and the axes are restored
after the simulation call. Armed dispatch, forward jumps, airborne steering,
third person and the existing jump camera/body visibility behavior are retained.

The release build and 4,244,904 regression checks passed.
`tools/verify_directional_jump.py` also executed 216 native TR4/5 compression
cases on isolated memory: it reproduced the unarmed rotation and verified
corrected directions, armed parity and blocked takeoff. Confirmed in the headset.

#### First-person backjump camera arc (2026-10-26)

With movement stabilization enabled, backward jumps (state 25) use the saved
standing eye offset above Lara's interpolated collision root. The recorded
backjump has one root-height apex, but its animated neck rises again during
descent; following that neck made the first-person view feel like a second jump.
The camera now follows the native rise and fall directly, without smoothing or
changing jump input, physics, or animation speed. Headset tracking and eye
collision clearance remain active. The existing backward-jump body/hair hiding
and other jump visibility rules are preserved.

Entering first person midair without a standing reference falls back to the
native eye. Disabling movement stabilization also retains the native eye.
Landing animations and third-person cameras keep their existing behavior.
Regression coverage includes ascent/descent with reversing neck animation,
render interpolation, both games, rotated headings, calibration fallback,
tracking preservation, landing restoration and third-person exclusion.
Release build and 4,242,448 regression checks passed. Confirmed in the headset.

#### First-person airborne body animation (2026-10-25)

Forward, vertical and sideways jumps show Lara's body and hair, with the usual
head-mesh setting preserved. Only the backward/backpedal jump (state 25) keeps
the hands-only body mask and hidden hair; it restores normal visibility when
that state ends. Third-person rendering and native shadows retain the complete
body and hair.

Airborne rendering bypasses full-body IK and clears standing/mount pose history.
Hips, legs and torso use the current native animation rather than headset-fitted
or eased poses; arm-only IK retains tracked hands and weapons. Grounded full-body
IK resumes on landing. This changes the rendered pose, not animation timing,
jump physics or collision. The user's full-body IK setting remains enabled.

Validation includes exact native airborne hip/leg/chest palettes for both native
and HD skeletons, rapid animation changes across consecutive frames, tracked
hands, jump visibility, restoration and third-person/shadow rendering.
Release build and 4,176,178 regression checks passed. Confirmed in the headset.

#### Spatial inventory shortcut (2026-10-25)

In TR4/5 stereo VR, X opens the native paused inventory with weapons holstered,
drawn, or transitioning. The ring appears at the headset's current eye height
and horizontal heading, with pitch/roll removed so it stays level. Release X,
then use LS to navigate, A to select/use, and B to back out or close.

Ammo switching now uses a short R3 tap (release within 350 ms) while a supported
weapon is ready. The game's native ammo order, cooldown and feedback still apply.
Holding R3 longer retains native look/zoom; using R3 with LS for D-pad input or
with L3 for Photo Mode cancels the ammo tap. Opening a menu or changing weapons
also prevents a pending tap from acting on the wrong state. TR1-3 have no
alternate ammo types and retain their existing X menu controls.

The 3D item carousel and menu text stay anchored as the headset turns or leans.
Recenter places them in front again. The level is rendered freshly in stereo
behind the ring on every inventory frame, with live head tracking and the
first-person camera position preserved. This replaces the native black/captured
pause background. Gameplay simulation remains paused while inventory is open.
The scene is flushed before the ring, then only depth is cleared in both eyes,
so inventory meshes remain readable without erasing the world behind them.

`WorldInventory=1` enables this presentation by default, including existing INIs
that omit the key. Set it to `0` for the native inventory background.
Photo Mode, title screens, FMVs and TR6 retain their existing behavior.
The opening press is consumed after inventory opens until release; held menu
controls are also consumed on exit so they cannot become gameplay actions.

Validation: Release DLL build and 4,169,082 controller/first-person/anchor
regression checks passed. The scene harness passed 66 checks using real OpenGL
colour/depth buffers, repeated frames, native fallback and hook lifecycle.
`tools/verify_inventory_scene.py` verifies the hook bytes, relocation and native
initialize-before-background ordering in all four supported TR4/5 binaries.
`tools/verify_inventory_ammo.py` executes each binary's actual `DoHotkeys`
routine against isolated fixtures and verifies ammo cycles, wrap, cooldown,
feedback and readiness guards in both control modes. Controller regressions
check armed X suppression, one call per press, native input restoration,
stale requests and unarmed inventory entry.
The general self-test has one pre-existing failure:
it expects full-body IK enabled while the shipped template sets it to `0`.
Headset validation of the live background, placement and native item use is still
required. If the background hook cannot be verified, it logs a failure and keeps
the native background.

#### Session changes and current deployment (2026-10-04 to 2026-10-11)

This summary covers the October 4 work, the rollback/redeploy after midnight,
and the subsequent shadow, zigzag, controller-arm, monkey-bar, gun haptics and armed body corrections through October 11
(America/New_York). Changes below apply to TR4/5 first person unless noted;
jump priority also applies in third person.

| Change | Current status |
|---|---|
| Arms stretch away from walls while climbing | Ladder chest clearance is limited by both arms' native reach, with shoulders attached and hands fixed on the rungs. Camera retraction also preserves ledge grips. Body stays visible; no full-body IK setting change. |
| Torso/chest obstructs the view near walls | October 11 follow-up: preserve the rendered body relative to the collision-adjusted eye. The first attempt kept world placement fixed and let the camera retreat into the torso; it is superseded. See [wall proximity](#first-person-torso-at-walls-2026-10-11). |
| Looking straight down rotates the torso | October 11: hold the last reliable headset heading near vertical, with hysteresis when looking back up. Full camera pitch/roll tracking remains active. See [heading and height](#vertical-view-heading-and-system-height-calibration-2026-10-11). |
| Right System recenter height calibration | October 11: runtime seated/standing origin resets now recalibrate the shared headset/controller neutral, compensate origin yaw and preserve the standing body anchor. See [heading and height](#vertical-view-heading-and-system-height-calibration-2026-10-11). |
| Natural controller wrist rotation | October 11: tracked arms now follow full controller roll using the mesh's rest-pose forearm/hand relationship. The previous clamp and return toward neutral are bypassed for both armed and holstered arms. See [natural wrist rotation](#natural-controller-wrist-rotation-2026-10-11). |
| Body and IK arms with tracked guns | October 11: retain body and controller arms, including the forearms in separate weapon meshes. Gun position, rotation and pivot stay unchanged. Unarmed IK is enabled so holstering retains controller hands; full-body IK stays off. See [forearm and holster correction](#ik-forearm-rendering-and-holstered-hands-2026-10-11). |
| Crouched sideways clipping and bouncy movement | October 9: stable low eye, crouch-height wall/floor/ceiling clearance and smooth stance changes. Both IK modes disabled following rollback. See [crouch camera](#crouched-camera-collision-and-smooth-movement-2026-10-09). |
| A missed during walking/start/stop animations | October 9: port the TR1-3 jump-priority behavior to TR4/5 first and third person; retain quick taps until native simulation and restart ordinary gaits at standing jump dispatch. See [jump priority](#jump-priority-over-walking-animations-2026-10-09). |
| LS left/right/back launching Lara during forward movement | Retained: apply movement only when the native gait matches stick intent; preserve native stored speed. The user confirmed the launch fix. See [gait handoff](#forward-to-sideback-animation-handoff-2026-10-03). |
| Physical ledge pull-up | October 9: pull both hands downward while hanging still to request the native climb-up. Ledges only; no monkey-bar or ladder gesture. See [ledge gesture](#two-hand-ledge-pull-up-2026-10-09). |
| Sprinting turns sideways instead of sidestepping | October 9: sprint now uses first-person direction mapping, body following and stable-eye handling; native sprint clips can immediately hand off to side/back gaits. See [sprint sidestepping](#first-person-sprint-to-sidestep-correction-2026-10-09). |
| Delay entering sidestep/backstep | Extended October 5 to include returning to forward movement: ordinary gait changes use the native standing dispatcher immediately, with native collision checks. See [responsive entry](#responsive-sidestepbackstep-entry-2026-10-04). |
| Slow backpedal startup | Retained: shorten the initial backward animation while preserving normal top speed. See [backpedal startup](#faster-backpedal-startup-2026-10-04). |
| Unarmed Y intermittently fails at switches | October 8: first-person movement and head following now yield to native interaction alignment. Regression reproduced before the fix; confirmed in the headset. See [Action alignment](#first-person-y--switch-alignment-2026-10-08). |
| Weapon equip and holster | Retained: press LT while unarmed to draw; releasing or pressing LT again never holsters. Y holsters. The draw squeeze cannot fire. See [bindings](#first-person-drawholster-bindings-2026-10-04). |
| Jump-to-ledge grab rumble | October 9: one maximum-strength 80 ms burst in both controllers on a confirmed ledge catch after substantial airborne travel. See [ledge-grab haptics](#jump-to-ledge-grab-haptics-2026-10-09). |
| Gun controller rumble | October 9: confirmed tracked shots give the firing hand a strong 80 ms haptic burst; both guns and automatic fire are supported. See [gun haptics](#per-gun-controller-haptics-2026-10-09). |
| Trigger timing and repeated fire | Retained: LT/RT fire their respective guns on press; a tap no longer queues an extra RT shot. Holding either trigger repeats at native cadence and consumes normal ammunition. See [trigger behavior](#trigger-press-and-held-fire-2026-10-04). |
| B during a jump | Retained: first-person view follows the native midair 180-degree turn. See [midjump reversal](#first-person-midjump-b-reversal-2026-10-04). |
| TR5 X-ray sequence flickers in first person | October 9: force native third person while the X-ray effect is active, then automatically resume first person. See [X-ray camera override](#third-person-during-tr5-x-ray-sequences-2026-10-09). |
| IK hands rotate around the wrong physical point | October 9: preserve the floating-gun calibrated grip point after wrist constraints, then reconnect the arm to the corrected wrist. See [IK grip pivot](#ik-hand-grip-pivot-correction-2026-10-09). |
| Wrists remain twisted until view toggle | October 9: reproduced full-turn accumulation in TR4/5 and replaced it with limits based on the current controller pose. See [wrist recovery](#persistent-wrist-twist-recovery-2026-10-09). |
| Unarmed hands in the forward view | Extended October 7: walking and running share controller arm IK and resting-hand meshes; wrist bends and roll are constrained and forearms absorb most roll. The prior look-down-only animation remains the fallback when IK is disabled or tracking is unavailable. See [wrist correction](#consistent-walkingrunning-ik-and-wrist-limits-2026-10-07). |
| Jiggle physics broken by arm hiding | Retained: physics reads the complete captured body skeleton rather than the visibility-masked palette. New integration tests reproduce the old failure and compare visible/hidden-arm jump and landing physics. Confirmed in the headset. |
| Floor shadow displaced/split in first person | User confirmed the intact silhouette, but the October 5 placement changes did not resolve displacement/HMD movement. October 6 corrects the shadow projection camera origin and isolates the light-camera pass from headset injection. Automated checks pass; confirmed in the headset. See [shadow projection](#first-person-shadow-projection-origin-2026-10-06). |
| Neck/head visible during landings | October 8: follow the animated neck in all three axes during landing clips, bypass standing body fitting, and extend head/hair hiding to ordinary and running landings. Walking/running stabilization and native shadows remain intact. See [landing-neck camera](#first-person-landing-neck-tracking-2026-10-08). |
| Full-body VRIK | October 8: optional full-body mode now anchors its rendered eye point to the headset and follows headset plus stick yaw; **disabled in the installed INI**. See [body centering](#optional-full-body-centering-2026-10-08). Original October 7: headset/controller-only torso and hip inference, leg IK preserving animated foot targets, controller arms through ordinary jumps, native ledge grips, and body visibility while armed. See [full-body VRIK](#full-body-vrik-with-headset-and-controllers-2026-10-07). |
| Monkey-bar LS directions reversed | October 8: first-person stick intent reaches native hanging controls using the VR heading, with separate modern/tank mappings. See [monkey-bar input](#first-person-monkey-bar-stick-directions-2026-10-08). |
| Switch-use animations in first person | October 8: temporarily use the native third-person camera and complete Lara mesh; resume first person automatically when the switch animation finishes. See [switch camera](#third-person-during-switch-use-2026-10-08). |
| Camera jump after mounting crates | **Reverted:** the experimental 200 ms climb-to-standing camera transition was removed at the user's request. It is absent from current source and the redeployed DLL; the reported camera jump remains unresolved. |

The earlier LT+Y equip experiment and idle-only camera-calibration attempts also
remain reverted. Y+LT remains the view-toggle chord. The existing standing-eye
reference preservation and render-only mount body-fit correction remain in
place; those are separate from the reverted 200 ms camera transition.

**October 11 current deployment:** Release/x64 from `1f53e04` plus the closer
ladder stance and arm-reach limit below. This includes the wall-proximity correction,
armed body/controller-arm IK, forearm
rendering, natural wrist rotation, vertical-view heading and runtime System
height calibration. Earlier height-scaling and
physical ladder experiments remain reverted. `FirstPersonFullBodyIK=0`
and `FirstPersonUnarmedIK=1` are set in the repository and deployed INIs;
armed arm IK now activates automatically with ready tracked weapons.
Other installed settings and gun calibration are
preserved. Existing gun motion controls, jump priority, ledge gesture/haptics,
shadows, switches and monkey-bar corrections remain part of this checkout.

- Installed DLL SHA-256: `D9CA427317BB7A9FB209F87885DFE19DF069FE2A499870CEB18BDA88A0BEE49F`.
- Deployment record and previous DLL/INI backup location: [ladder reach manifest](build/fp-ladder-reach-deploy/manifest.json).
- Current regression runner: `build\run_first_person_tests.cmd`, including
  `tools/dynamic_bones_regression.cpp`. Confirmed in the headset.

#### Ladder torso clearance (2026-10-11)

Ladder states use the short interaction camera anchor (normally 16 units),
which can put the viewpoint inside the normally positioned upper torso.
The eye-view upper torso compensates for that retraction. The first version's
140-unit clearance prevented the chest obstruction but pulled Lara too far
from the wall and stretched her arms. Ladder clearance is now 80 units in
Lara's facing frame: roughly half the previous torso setback with the default
interaction anchor. Head-animation pitch does not rotate this clearance into
her chest, and the camera retains its original ladder position.

Shoulder displacement is separately limited to each arm's native reach before
reconnecting to the rung. A fully extended arm keeps its original shoulder
position; a bent arm uses only its available reach. Upper-arm and forearm
lengths remain unchanged, rather than stretching to accommodate torso clearance.

Both arm chains reconnect to their exact authored rung grips, preserving wrist
position and rotation, including separate hand meshes. Pelvis, feet and legs
retain their native climbing animation. Body visibility, chest physics and
native shadows remain active; the correction is scoped to ladder states 56–61
and clears on exit. This does not enable full-body IK or change the INI.

Validation: **1,690,239 first-person regression checks**, including **14 jiggle
integration cases**, and Release/x64 passed. Tests cover TR4/5, all six ladder
states, animated head pitch, looking down, multiple headings/anchors, entry/exit,
15/33-joint and partial hand meshes, exact rung grips, unchanged arm-segment
lengths at normal and extreme requested offsets, fully extended arms, unchanged legs/shadows,
and the existing wall, controller and camera regressions. Engine/VR calls are
stubbed; confirmed in the headset.

#### First-person torso at walls (2026-10-11)

The first attempt kept body placement fixed while wall clearance pulled the
camera backward. That let the eye retreat into the torso, leaving the chest
obstructing the view once proximity hiding was bypassed. Its world-offset test
missed the changing camera-to-body relationship. That attempt is superseded.

Standing calibration remains separate from collision clearance, but the entire
eye-view body now receives the same horizontal retraction as the scene camera.
The torso and chest therefore retain their distance from the eye at walls.
The correction is shared by all body bones, the chest's physics/render
palettes and attached IK arms; wrist conversion subtracts it so tracked hands
and guns retain their exact common position and pivot. Native gameplay roots,
wall collision and shadows are unchanged. Wall-impact animations retain the
stable horizontal eye/body reference while following native neck height.

The outer HD renderer's camera-proximity rejection is now bypassed throughout
active first person, independently of weapon state and controller/IK readiness.
Holstering, a tracking dropout or wall impact cannot restore that whole-body
hiding branch. Explicit animation visibility, third person and native shadows
retain their existing behavior. Gun/wrist calibration and the installed INI
are unchanged; unarmed arm IK stays enabled and full-body IK stays disabled.

Validation: the camera-relative regression fails when wall retraction is
omitted from the rendered body, reproducing the first attempt's mistake.
The updated implementation passes **1,667,440 first-person regression checks**,
including **12 jiggle integration cases**, plus Release/x64. The wall tests now
run production joint capture and chest physics, comparing the actual rendered
bones and deformed chest relative to clear/blocked cameras. Coverage includes
contact/release, impact/stop, varied headings/anchors, physical lean and exact
armed/holstered wrist-to-gun alignment with wall offsets. These use engine/VR
stubs; confirmed in the headset.

#### Vertical-view heading and System height calibration (2026-10-11)

The horizontal projection of the headset's forward vector becomes unreliable
when looking straight down and reverses after crossing vertical. Body following
previously used that heading directly. It now holds the last reliable heading
within roughly 20 degrees of vertical and resumes after moving farther away
from vertical. Separate entry/exit thresholds prevent boundary flicker. This
affects body/locomotion heading; the camera retains the full tracked orientation
and deliberate stick turning remains available.

The right System button's runtime recenter now also calibrates first-person
height. The mod listens for OpenVR seated/standing tracking-origin reset events,
waits for a valid pose in the new origin, and captures a common neutral for the
head and controllers. It compensates the origin's yaw change and preserves the
standing eye anchor, so recalibration does not turn Lara or move her body root.
World scale, gun calibration and the installed INI are unchanged. A short System
press that only opens/closes the runtime dashboard does not recalibrate height.

Validation passed **1,594,536 regression checks**, including steep pitch and
heading noise, looking back up, both runtime reset events, delayed valid tracking,
unchanged body/standing anchor, preserved world-space hand offsets, continued
physical height tracking, and **12 jiggle integration cases**, plus Release/x64.
The runtime event/pose tests use stubs; confirmed in the headset.

#### Natural controller wrist rotation (2026-10-11)

The preceding twist correction made the reported behavior worse and has been
superseded. Tracked arms now use a separate solve that preserves the controller's
full wrist orientation and calibrated position, for both armed and holstered
hands. It does not clamp roll at 90 degrees or turn the hand back toward neutral
at 135–180 degrees.

Forearm rotation follows the hand using the actual rest-pose relationship
between their joint axes. It rotates around the elbow-to-wrist axis, preserving
both endpoints and the elbow bend. The solve uses the current controller pose
without accumulating turns or borrowing independent gun/recoil animation roll.
Partial HD meshes recover missing rest bindings from the canonical skeleton.
Native ledge grips and leg IK retain their existing positional solve. The
floating gun transforms, firing, shadows and pre-IK jiggle skeleton are unchanged.

Validation passed **1,594,271 regression checks**, including mirrored arms,
different body headings/rest axes, continuous repeated full wrist turns,
partial meshes, gun position/pivot checks and **12 jiggle integration cases**,
plus the Release/x64 build. Confirmed in the headset. The installed
INI is unchanged: arm IK is enabled and full-body IK is disabled.

#### IK forearm twist correction (2026-10-11)

**Superseded:** the user reported worse results. Tracked arms now use the natural
controller rotation solve above; this earlier limiter correction was reverted.

The unarmed wrist limiter untwisted the forearm using the native hand's
rotation. Those two joints can rotate independently, and a missing hand joint
in a partial mesh is reconstructed with identity axes. Applying that hand's
inverse roll to the forearm could rotate it in the wrong direction and collapse
the blended wrist geometry into a knot. The correction now removes the
forearm's own animated roll before distributing the bounded controller twist.

A new regression reproduces the failure with independent native forearm and
hand rotations, including opposing rotations, and checks both the resulting
forearm orientation and wrist cross-section. **1,541,041 regression checks**,
including the existing repeated full-turn, gun position/pivot and **12 jiggle
integration cases**, passed alongside the Release/x64 build. Armed gun-hand
transforms are unchanged. The deployed INI is preserved: unarmed arm IK stays
enabled and full-body IK stays disabled. Confirmed in the headset.

#### IK forearm rendering and holstered hands (2026-10-11)

The first armed-body change left unarmed IK disabled, so holstering restored
native animated arms. `FirstPersonUnarmedIK=1` now enables the existing unarmed
controller arms, resting hands and wrist safeguards. `FirstPersonFullBodyIK=0`
remains unchanged. Active unarmed IK also bypasses the native camera/body
proximity rejection, just like armed tracked hands.

Native weapon meshes contain forearms as well as hands. The previous tracked
hand-only draw discarded those forearm vertices; restoring the main body draw
could not restore a separate mesh. The renderer now draws those forearms with
the articulated IK palette, then uses the unchanged rigid hand/gun passes.
The arm solve also handles partial body/attachment skeletons by recovering
missing shoulder, elbow or wrist points from native animation. Gun positions,
rotations, calibrated pivots and firing transforms remain unchanged. Periodic
logs now report actual arm IK palette successes and failures separately from
tracked gun draws.

Validation: **1,539,541 first-person regression checks**, **12 jiggle integration
cases**, **3,226 GPU shader checks** (including 480 compatible shipped shader
pairs), and the Release/x64 build passed. Added tests exercise the actual
forearm/hand draw split, partial skeletons and repeated equip/holster transitions.
Native game rendering is stubbed in the first-person tests; confirmed in the headset. Deployment changes only the DLL and the unarmed IK setting;
other installed settings and gun calibration are preserved.

#### Armed body and exact controller-arm IK (2026-10-11)

This initial deployment was followed by the forearm/holster correction above.

Ready tracked weapons now keep Lara's body and IK arms visible in TR4/5 HD first
person, including crouching and rolls. The native camera/body proximity test is
bypassed during armed first-person rendering so it cannot intermittently hide
the body and hands. Head hiding and native shadow rendering remain intact.

Arms reach the same calibrated wrist position, orientation and grip pivot as
the existing floating gun hands. Armed wrists bypass the unarmed wrist limits;
the separate floating hand/gun renderer, gun calibration and muzzle/aim transforms
are unchanged. Optional full-body IK also uses this exact armed wrist target
through traversal states. Unarmed ledge grips retain their native animation.
Arm reach follows the controller even beyond the natural reach of the rig.

This armed arm solve does not require enabling `FirstPersonUnarmedIK` or
`FirstPersonFullBodyIK`. Both remain disabled in the installed INI, which was
preserved byte-for-byte. Arm-only IK leaves the animated torso/legs in place,
and jiggle physics continues to read the complete pre-IK skeleton.

Validation passed: **1,524,030 regression checks**, **12 jiggle integration
cases**, the Release/x64 rebuild and address checks across all four supported
game DLLs. Tests compare the actual armed IK wrist palette against the floating
hand palette in both games, all six weapons, standing/running/jumping/crouching/
rolling/traversal states, wide controller rotations and reaches, and 15/33-joint
rigs. They also check calibrated pivots, unchanged gun poses and physics palettes,
body/hand visibility, and right-hand-only tracking for single weapons. Native
rendering is stubbed in these tests; confirmed in the headset.
The installed DLL hash matches the build.

#### Crouched gun visibility: draw-phase mask correction (2026-10-10)

The October 11 armed-body change supersedes the hand-only visibility mask
described below: ready tracked weapons now retain the body and IK arms as well.

The first visibility patch did not solve the reported invisible guns. The next
log confirmed that its hook installed but tracked hand draws stayed at zero.
An earlier native `LaraDrawPhase` check rejects the entire draw when Lara's
persistent mesh mask is zero. Crouch body hiding set exactly that zero mask, so
execution never reached the proximity override or the hand renderer.

While crouched with ready tracked weapons, the visibility update now retains
only the original hand bits (`0x2400`). The body/head remain hidden by the
existing per-pass filtering. The original full-body visibility snapshot survives
repeated frames and crouched equip/holster changes; standing/third person restores
it normally. Unarmed crouching and rolls still use a zero mask. Firing controls,
movement, animation, jiggle physics and disabled IK settings are unchanged.

Validation now starts at the **native zero-mask draw-phase guard**, then passes
through the outer proximity gate and actual modded hand-pass filtering. The
fixture reproduces zero draws with the old mask and both tracked hands with the
new mask, in both games and control schemes across all crouch states. It also
covers rearming, holstering, rolls, original-mask restoration and body hiding.
**1,468,557 regression checks**, **12 jiggle integration cases**, Release/x64 build
and all four DLL address/branch checks passed. The installed DLL hash matches
the build and the installed INI is byte-for-byte unchanged. Native rendering is
stubbed in tests; confirmed in the headset.

#### Crouched camera proximity override (2026-10-10)

This first visibility fix was insufficient on its own; see the draw-phase mask
correction above. It remains necessary once drawing reaches the HD renderer.

The October 9 firing change worked, but the hands could still be invisible.
The gameplay log showed ready tracked weapons and successful shots with zero
tracked-arm draws. Native `DrawLara__HD` performs a modern-control camera/body
proximity test before calling `DrawLaraHD`: a camera inside a body sphere rejects
the entire HD draw, including the floating hands. The lowered crouch eye triggers
this check before the existing hand-pass visibility logic can run.

A hook around this outer render routine now bypasses that proximity test only
for crouched first-person Lara with ready tracked weapons. It temporarily clears
the modern-control bit for this render call and restores it immediately afterward;
HD graphics and other flags remain intact. The crouched body remains hidden and
the normal hand/gun passes use their existing tracked transforms. Simulation,
crouch animation, input handling and the existing jiggle-render scope are unchanged.
Third person, unarmed, standing, rolls, tracking loss and native shadow passes
retain the normal rendering path.

Validation: **1,468,333 regression checks**, **12 jiggle integration cases**, and
Release/x64 build passed. The new test models the outer camera/body rejection
before submitting hand passes, covering both games, all crouch states, both
control schemes, restored flags/body memory and excluded render contexts.
`tools/verify_motion_guns.py` verifies the outer hook prologue, proximity branch
and downstream HD call against all four supported DLLs. Deployment hashes match;
the installed INI is unchanged and both IK settings remain disabled. Native game
calls are stubbed in tests; confirmed in the headset.

#### Floating weapons while crouched (2026-10-09)

First-person floating weapons can now draw, fire and holster while crouched or
crawling in TR4/5 remastered graphics. Existing controls apply: LT equips from
unarmed, Y holsters, and equipped dual guns use their matching triggers for a
single press or held repeat. Single weapons use RT. Native ammunition, recoil,
fire cadence, controller aiming and firing haptics remain in effect.

The native crawl controller requires free hands and writes a hands-busy status;
the weapon dispatcher also restricts long-gun drawing in crouch states. A scoped
override lets movement/collision see free hands, then restores weapon status and
equip/fire input before the native weapon update runs once. Only that weapon
update sees a temporary standing state. Crouch animation, camera, root and
collision stay crouched. Equip/fire input cannot accidentally request a crawl
interaction during the movement pass. Native draw/holster results persist.

This requires valid controller tracking and the floating-gun hooks. Third person,
classic graphics, flares/torches, required interactions and crawl-to-hang or
airborne transitions retain native restrictions. No IK is required or enabled.

Validation: **1,468,135 regression checks**, including crouched per-hand shots,
held repeats, no duplicate tap shots, draw/holster persistence, native movement
state preservation and excluded contexts; **12 jiggle integration cases**; and
Release/x64 build passed. `tools/verify_motion_guns.py` verifies the new hook's
exact prologue and RIP-relative relocation against all four supported DLLs.
Deployment hashes match and the installed INI is unchanged. Hook tests stub the
native engine; confirmed in the headset.

#### Crouched camera collision and smooth movement (2026-10-09)

Crouch/crawl states bypassed the first-person eye's wall-clearance sweep and
standing movement stabilization. The view followed the animated head directly,
so native sideways turns could swing it outside Lara's collision bounds and
through a wall, while crawl animations added camera bob. Right-stick input also
continued to native crouch steering after the VR turn was already sampled.

Crouched first person now anchors the view to Lara's interpolated root in the
VR turning frame. It uses a fixed low eye height, 336 game units above the root,
inside the native 400-unit crouch collision height. Crouching/standing height
changes are rate-limited independently of headset movement. Native head sway
and body yaw no longer orbit the camera; real headset movement remains immediate.

Wall sweeps now include crouch/crawl and use the correct crouched capsule height.
Floor and ceiling clearance also includes the physical headset offset. Under a
low ceiling, vertical clearance is resolved before the horizontal sweep so
raising the headset cannot retract the view and then pop it forward. VR consumes
right-stick turning once. The standing sidestep multiplier is not applied to
crouched movement. Standing calibration, shadows and jiggle physics are retained.
The follow-up LS correction below replaces the original native-only crouch
input path, which still stalled and steered against the old camera angle.

Validation: **1,418,421 regression checks** and **12 jiggle integration cases**
pass, plus Release/x64 build and installed DLL/INI hash verification. Crouch,
crawl, backward crawl and turn fixtures cover both games, violent head sway,
sideways wall contact, low ceilings, physical headset movement, 60/90/120 Hz
stance transitions and duplicate eye draws. Native collision fixtures verify
no speed boost and no movement after wall resolution. Tests stub native game
and renderer calls; confirmed in the headset.

#### Crouched LS stalls and incorrect direction while turning (2026-10-09)

The camera correction alone left crouch/crawl outside first-person LS steering.
It returned before capturing stick intent, leaving native controls to use the
old chase-camera heading. Sideways crouch inputs also requested turn animations
instead of the Forward/Back command needed to enter or sustain crawling.

Crouched LS now records the full stick vector, including diagonals. At each
simulation tick it rebuilds native steering from the current VR heading, so
headset or stick rotation between polling and simulation cannot leave movement
at an old angle. It selects native forward crawling along the requested vector;
an already-playing backward crawl retains its native Back command. Right-stick
turning is consumed once. Head-relative movement remains configurable through
`FirstPersonMoveWithHead`; the opt-out retains native camera-relative intent.

Native backward crawl clips have negative speed, including stopping clips 277
and 279 whose state is already crawl-idle. Steering accounts for this facing
convention and redirects the actual horizontal animation distance before the
native collision pass. It preserves vertical motion and native speed, does not
advance animation twice, and does not add movement after collision. Large
relocations, airborne transitions, required interactions, shifted controls and
third person bypass this correction. Native crawl-start clearance and animation
transition requirements remain in effect.

Validation: **1,463,925 regression checks**, **12 jiggle integration cases** and
Release/x64 build passed. New hook fixtures cover eight stick directions, both
games, modern/tank controls, stale camera angles, rotation between poll and
simulation, signed animation speed, wall stops and excluded contexts.
`tools/verify_crouch_controls.py` verifies forward/backward and stopping-clip
velocities and bounds against all **55 installed TR4/5 animation tables**.
The installed DLL hash matches the build; the installed INI is byte-for-byte
unchanged, with both IK options disabled. Native calls are stubbed in the hook
tests; confirmed in the headset.

#### First-person controller flares (2026-10-22)

Controller input correction: first-person trigger and physical-holster mapping
no longer depends on the desktop foreground window. Previously, losing desktop
focus bypassed trigger translation while controller aiming stayed active:
LT became native equip/holster and RT fired both pistols. LT/RT now retain their
matching hands and grip holsters remain available whenever their normal VR
gameplay gates allow them. Public input-entry regressions cover returning from
a flare to pistols/Uzis, both native equip styles, held fire and matching-hand
native shots without a foreground game window.

The engine also skips its entire controller poll when its desktop window is
inactive. TR4/5 VR now temporarily permits that poll after native window-message
processing, restoring the actual activation state as soon as polling returns.
This keeps face buttons, grips, sticks and button releases working across desktop
focus changes in either camera mode and menus. Window activation messages and
keyboard/mouse handling remain native. Disabled VR/gamepad mode and TR6 retain
native polling behavior. Hook prologues, relocation and the native focus gate
are checked by `tools/verify_gamepad_focus.py`; input regressions exercise
focus changes during message handling and press/hold/release for each button.

Crash correction: VR gun targeting now requires a loaded intelligent object
before passing an active item to native creature hit-testing. Dropped flares
have positive hit points but store packed flare data where creatures store an
AI pointer; targeting one as an enemy caused a crash in native `HitTarget`.
World-object shots retain their normal LOS handling. The regression reproduces
the reported flare's metadata and checks that it cannot intercept an enemy
target or enter creature sphere queries.

Held flares now use the left controller for hand position and orientation in
TR4/5 HD first person, with either arm IK or full-body IK enabled. The native
flare mesh and its light share the tracked wrist. The actual dynamic light
allocated by the native held-flare update is refreshed at render time, before
room/object lighting is collected. Both light interpolation endpoints use the
current tracked tip, removing the native 256-unit upward bias and simulation
lag behind the rendered hand. TR4 mirror reflections remain mirrored. Native
brightness, flicker, ignition, lifetime, equip/throw
animations and dropped flares remain native; flares do not enter gun trigger or
holster handling.

Full-body mode also falls back to ordinary body turning when its body follower
has no valid pose, fixing the frozen facing while holding unsupported items or
waiting for an IK solve. Held flares keep the full-body follower active.
Lost tracking, third person, classic graphics and native interactions retain
their original flare behavior. No INI change is needed. Regression coverage
checks both games, 15/33-joint meshes, actual flare attachment draws, moving and
rotating the left controller between simulation ticks, final dynamic-light
positions, mirrored lights, pool reuse by dropped flares/gun flashes, burnout,
turning and native fallbacks. The hook boundaries, native wrist/light calls and
returned dynamic-light layout are verified against all four
supported DLLs by `tools/verify_flare_tracking.py`. Confirmed in the headset.

#### Jump priority over walking animations (2026-10-09)

October 21 update: in VR with Modern Controls, **hold A while moving forward**
to queue a running jump at a ledge, in either first or third person. First person
already forces Modern Controls; third-person Tank Controls retain native timing.
The assist waits for a drop
greater than the native 384-unit step limit, using `GetFloor`/`GetHeight` along
the run-up. It accounts for the native seven-frame, 47-unit-per-frame jump
startup so takeoff occurs within the last supported running tick when approaching
straight ahead. It does not guarantee pixel-perfect timing after steering or
collision changes during the committed run-up.

Release A within 250 ms for a manual forward jump; releasing a longer hold
cancels it. Stopping, changing to sideways/backward movement, entering water or
changing level also cancels the queued jump. Release and press again to rearm
after landing. Standing jumps, Walk-modified jumps, directional jumps and sprint
dives retain their existing behavior. An ongoing hold survives beyond the
short-tap buffer. Native animation, collision, takeoff and gravity are retained.
Regression coverage includes both games/views, cardinal and diagonal approaches,
long holds, taps, cancellation, floor steps/walls and no repeated jump on landing;
the installed 55 Lara animation tables verify the run-up and takeoff commands.
Headset playtesting remains necessary.

TR4/5 now uses the TR1-3 jump-priority behavior in **both first and third person**.
Pressing A during ordinary forward walking, gait starts/stops, sidestepping or
backpedaling enters the native standing-jump dispatcher on the next simulation
tick instead of waiting for the outgoing walking animation. Brief grounded A
taps are retained for up to **250 ms**, so releasing A between controller polling
and game simulation does not lose the request. This is a maximum buffer lifetime,
not an added delay. The active jump/compression state consumes the request; merely
setting its goal does not.

The final standing-entry frame also needs special handling. Installed TR4/5
animation 11 dispatches to compression at frames 184-185, but native animation
increments the current frame before checking the transition. A request on frame
185 would otherwise miss that window. Restarting the verified standing entry at
184 lets the original animation dispatcher perform the handoff. Third-person
stereo draws preserve pending taps rather than clearing them with first-person
camera state.

The native running loop keeps its momentum and all-frame jump transitions;
sprint retains its native jump/dive controls. The change preserves the 64-bit
input mask, Action/Walk modifiers and native jump directions. Only synthetic
Jump is removed after the native tick. Collision, clearance, compression,
takeoff, gravity and landing remain native, with one animation/collision tick.
Airborne states, ledges, authored step-up/down and landing clips, required
interactions, switch alignment, vehicles, water, menus and scripted cameras are
excluded. Level/body changes and invalid contexts clear pending taps. A press
made in midair is not saved for landing.

Validation: the regression reproduced the missed walking jump before the fix.
**1,396,700 first-person regression checks** and **12 jiggle integration cases**
pass. New coverage exercises both games, both camera/control modes, ordinary
gaits, five directional inputs, held/released A, third-person eye renders,
last-frame stop handoffs, native clearance rejection, running momentum, sprint
exclusion, expired taps, press edges, context changes and invalid tables.
`tools/verify_jump_priority.py` verifies the idle-entry compression destination,
last-frame hazard and complete idle/run jump windows in **40 TR4 and 15 TR5
installed animation tables**. Native standing/walking handlers were inspected
in both PDB builds. Clean Release/x64 build and installed DLL/unchanged INI hash
checks pass. Full-body IK remains disabled. Confirmed in the headset; automated native consumers are stubbed.

Logs: `build/jump-priority-before-tests.log`, `build/jump-priority-tests.log`,
`build/jump-priority-native-tables.log` and `build/jump-priority-build.log`.

#### Jump-to-ledge grab haptics (2026-10-09)

> **Superseded 2026-12-05:** any mid-air catch after two airborne ticks now
> gives a 300 ms rumble; see [December updates](#december-updates-2026-12-04-to-2026-12-05).

In TR4/5 first person, catching a ledge after a substantial jump gives **both
controllers one maximum-strength 80 ms burst**. The effect observes Lara's actual
native airborne movement and the transition into ledge hang (state 10). A jump
qualifies after at least **512 native units (half a tile)** of horizontal travel
or vertical excursion. Distance is measured before collision so the game's
ledge-alignment snap cannot turn a nearby grab into a large-jump event.

The native catch may enter animation 29 before the hanging loop and retain its
gravity flag for one tick; the event therefore uses the confirmed hang state,
not animation 96 or a cleared gravity flag. Both hands share the existing gun
haptic scheduler: maximum 3999-microsecond OpenVR pulses with at least 5 ms
spacing, no sleeps, and no queued rumble tail. Only connected controller roles
receive pulses. Gun feedback keeps its existing behavior.

Small grabs, holding a ledge, shimmying, mounting, monkey bars, ladders and
ordinary landings do not trigger or refresh this effect. Death, water, disabled
first-person/controller input, scripted cameras, recentering and relocation
clear or reject pending jump feedback. Native movement, collision and ledge
input are unchanged. The installed INI and calibration are preserved; full-body
IK remains disabled.

Validation: **1,384,567 first-person regression checks** and **12 jiggle
integration cases** pass. New tests exercise horizontal and vertical jumps in
both games, catches with gravity still set or already cleared, catch animation
29, synchronized bounded maximum pulses, repeated hang/shimmy/mount ticks, small
grabs, ledge collision snaps, monkey bars, landing resets, context guards,
relocation and missing VR runtime. Native `LaraTestHangJump` was inspected in both
PDB builds. Clean Release/x64 build and deployed DLL/unchanged INI hash checks
pass; confirmed in the headset.

Logs: `build/ledge-grab-haptics-tests.log`, `build/ledge-grab-haptics-build.log`,
`build/ledge-grab-native-tr4.txt` and `build/ledge-grab-native-tr5.txt`.

#### IK hand grip pivot correction (2026-10-09)

The floating guns already anchor a calibrated local grip point to each physical
controller. Unarmed IK reused that wrist target, then constrained the hand's
rotation without recalculating the wrist position. Rotating a hand therefore
moved the visible grip off the controller, even though the wrist target still
matched the gun wrist. A new integration test comparing the actual grip points
reproduced the mismatch before the fix.

IK now preserves that same calibrated grip point after applying the existing
bounded hand orientation. It solves the elbow and forearm again for the corrected
wrist position and distributes twist around the reconnected forearm axis. The
shoulder stays anchored and reachable bone lengths are retained. Calibration is
shared with floating guns, including forward, side and vertical offsets. The
correction applies to arm-only IK and unarmed arms in optional full-body IK.
Floating gun transforms, armed wrist orientation, native ledge grips, shadow
palettes and the complete jiggle-physics skeleton retain their existing paths.
Full-body IK remains disabled in the installed INI.

Validation: **1,383,934 first-person regression checks** and **12 jiggle
integration cases** pass, including the formerly failing grip comparison.
New tests cover mirrored hands, yaw/pitch/roll sweeps, scale changes, connected
shoulder/elbow/wrist endpoints, reachable segment lengths, retained bounded hand
orientation, repeated eye draws, unchanged armed transforms, 15/33-joint palettes,
nonidentity bindings, walk/run transitions and full-body roomscale movement.
Clean Release/x64 rebuild and deployed DLL/unchanged INI hash verification pass.
Confirmed in the headset.

Logs: `build/ik-grip-pivot-before-tests.log`, `build/ik-grip-pivot-tests.log`,
and `build/ik-grip-pivot-build.log`.

#### Two-hand ledge pull-up (2026-10-09)

In TR4/5 first person, hang still from a ledge with LS neutral, then pull both
controllers downward together about **22 cm / 9 inches within 0.85 seconds**.
No extra button is needed for the gesture. Existing grab, climb and drop
controls continue to work. This requires a stationary ledge hang (native state
10, animation 96); it does not activate on monkey bars, ladders, during shimmying,
on the ground, in water or in third person. It works independently of arm IK,
full-body IK, controller-to-gun calibration and world scale.

Both controllers must move downward in tracking space AND relative to the
headset. One-hand movement, ordinary tracking jitter, crouching with the hands,
raising only the head and slow drift do not qualify. A recognized pull requests
native Forward + Action for at most 0.9 seconds, covering the hang animation's
native dispatch window. It stops when Lara leaves the hang or manual movement/
drop takes priority. For a blocked ledge, raise both hands at least 15 cm before
trying again. Tracking loss, invalid poses, long sample gaps, camera suspension,
recenter, level/body changes and relocation clear gesture history.

The existing LaraAboveWater hook scopes Forward + Action and the native camera
heading to the original movement call. Modern hanging controls therefore treat
this as movement toward the ledge regardless of chase-camera/HMD yaw. Native
collision, headroom and animation transition checks decide whether Lara mounts;
the gesture never writes her position, speed, animation or goal. The synthetic
input and heading are restored afterward.

Validation: **1,342,030 first-person regression checks** and **12 jiggle
integration cases** pass. New coverage includes 30/60/90/120 Hz samples, duplicate
polls, false-positive movements, tracking gaps/loss, bounded requests and retries,
all tested animation states, manual input priority, both games and control modes,
scoped native input, blocked climbs and recenter cancellation. Native hang
control/collision routines were inspected in both PDB builds;
`tools/verify_ledge_pull_entry.py` confirms the hang/mount states and dispatch
window in **40 TR4 and 15 TR5 installed animation tables**. Clean Release/x64
build and installed DLL/unchanged INI hash checks pass. Full-body IK stays disabled.
Tests stub native execution; confirmed in the headset.

Logs: `build/ledge-gesture-tests.log`, `build/ledge-gesture-native-tables.log`,
and `build/ledge-gesture-build.log`.

#### First-person sprint-to-sidestep correction (2026-10-09)

TR4/5 sprint state 73 was missing from the first-person ground-state handling.
That bypassed stick-to-sidestep conversion, body following and stable-eye/body
fitting. Native modern movement could therefore turn Lara sideways while the
headset still looked forward. The reported log contains sprint frames with
approximately 75 degrees of body/view divergence.

Sprint now participates in first-person ground steering and rendering like
ordinary forward running. Verified sprint loop/startup clips 223?225 can hand
off immediately to native side/back gaits through the existing standing terrain
checks. Forward walk/run/sprint goals count as the same travel direction, so
native sprint entry, full speed and exit are preserved. Directional speed
multiplication still applies only to a matching side/back gait, preventing
sprint velocity from being multiplied into a sideways launch. Sprint dives,
gravity, jump requests, required interactions and collision remain native.

Validation: the extended gait test failed on the old sprint path.
**1,337,891 first-person checks** and **12 jiggle integration cases** pass.
Coverage includes sprint loop/startups into left/right/back while sprint is
held, both games and input schemes, stabilized and legacy camera settings,
heading changes, native forward sprint speed, run/sprint goal transitions,
sprint-dive guards and stable camera anchoring during sprint animation sway.
`tools/verify_ground_gait_entry.py` verifies the new clip whitelist, native
82-unit sprint-loop speed and excluded dive clips across **40 TR4 and 15 TR5
installed animation tables**. Clean Release/x64 rebuild and installed
DLL/unchanged INI hash checks pass. Full-body IK remains disabled.
Logs: `build/sprint-sidestep-before-tests.log`, `build/sprint-sidestep-tests.log`,
`build/sprint-sidestep-native-tables.log`, and `build/sprint-sidestep-build.log`.
The reported log is preserved at `build/sprint-sidestep-reported-session.log`.
Confirmed in the headset.

#### Third person during TR5 X-ray sequences (2026-10-09)

The X-ray side-scroller section reported in **Escape with the Iris** now uses
native third person for the duration of the effect. Detection uses TR5's native
`lara.skelebob` byte at offset 350, which the X-ray floor trigger enables and
Lara's native renderers read. This keeps first person suspended even when the
camera type changes between fixed and ordinary chase/look/combat views. Other
parts of the level remain available in first person.

The existing camera suspension path restores the full body/head/hair, releases
tracked first-person rendering and clears pending movement, firing and equip
input. When the X-ray flag clears, first person returns automatically with the
player's viewing heading preserved. A player who selected third person stays
in third person. The override is TR5-only and requires no INI setting. Personal
settings remain unchanged, including disabled full-body IK.

Validation: the new X-ray camera regression failed before the fix.
**1,324,985 first-person checks**, **12 jiggle integration cases** and **808 native
address checks** pass. Cases cover sustained X-ray mode across camera-type
changes, full native body/hair rendering, the simulation's temporary flag
refresh, queued input cleanup, automatic recovery, TR4 isolation and retaining
a third-person preference. The flag's trigger writes and render reads were
verified in both the PDB build and the installed retail TR5 DLL. Clean
Release/x64 rebuild and installed DLL/unchanged INI hash checks passed.
Logs: `build/xray-thirdperson-before-tests.log`, `build/xray-thirdperson-tests.log`,
`build/xray-thirdperson-build.log`, `build/xray-address-tests.log`, and
`build/xray-native-audit.log`. The reported session log is preserved at
`build/xray-reported-session.log`. Confirmed in the headset.

#### Persistent wrist-twist recovery (2026-10-09)

A reported TR1?3 symptom also reproduced in the TR4/5 unarmed IK solver: after
rotating through a full turn, the wrist could remain pinned at its roll limit
although the controller had returned to neutral. Switching out of first person
cleared the accumulated angle, explaining why toggling views restored the hand.

TR4/5 still contained the full-turn accumulator. The local TR1?3 source already
had a correction, which was ported into the shared arm solver here. Defined
controller poses now use their current periodic twist rather than accumulated
turns. Normal roll and the 90-degree limit plateau remain intact; only extreme
135?180 degree twists soften toward zero to join continuously across the angle
boundary. The 55-degree bend limit and 80/20 forearm/wrist roll split remain.
The last twist is retained only where an exactly folded pose makes twist
undefined; returning to a defined pose recovers immediately without a view toggle.

Both unarmed arms use this correction, including the optional full-body solver.
Armed gun orientation, hand positions, running hand meshes and calibration are
unchanged. The installed INI is unchanged and full-body IK stays disabled.
The TR1?3 checkout was inspected read-only; this deployment updates TR4/5.

Validation: the new full-turn/neutral regression failed before the change.
**1,324,607 first-person checks** and **12 jiggle integration cases** pass,
including clockwise/counterclockwise repeated turns, immediate neutral recovery,
angle-boundary continuity, fresh-versus-history pose equality, repeated render
draws, different body reference orientations and recovery from a singular pose.
Existing walk/run, hand attachment, full-body, shadow and jiggle checks pass.
Clean Release/x64 rebuild and installed DLL/unchanged INI hash verification pass.
Logs: `build/wrist-recovery-before-tests.log`, `build/wrist-recovery-tests.log`,
and `build/wrist-recovery-build.log`. Confirmed in the headset.

#### Per-gun controller haptics (2026-10-09)

TR4/5 tracked gunshots now give the firing VR controller a strong, short rumble:
left gun to left controller, right gun to right controller, both for simultaneous
shots. Holding either trigger refreshes the burst at the weapon's native firing
cadence. Hits and misses both count as shots; empty-ammo attempts, consumed input
polls and shots blocked by tracking loss do not start a burst.

Long guns rumble the right controller. Shotgun pellets are aggregated into one
burst per volley. Projectile weapons rumble on confirmed projectile creation;
scoped revolver/Desert Eagle and HK shots use the native ammo-validated firing
path, so merely aiming through a scope remains silent.

The existing legacy OpenVR controller roles route 3,999 microsecond pulses over
an 80 ms burst, serviced once per rendered frame with at least 5 ms between
pulses on each hand. Bursts expire by elapsed time rather than accumulating a
rumble backlog; disconnected controllers are skipped and shutdown clears pending
feedback. No action bindings or INI changes are required. Full-body IK remains
disabled in the installed settings.

Validation: **1,256,966 first-person regression checks** and **12 jiggle
integration cases** pass. Targeted checks cover hand routing, simultaneous fire,
dry fire, tracking loss, pellet aggregation, projectile launches, scoped shots,
aim-only polling, pulse spacing, expiry and repeated-fire renewal. Native TR4/5
optic firing code was inspected for ammo/cadence validation. Clean Release/x64
rebuild and installed DLL/unchanged INI hash verification passed. Logs:
`build/gun-haptics-tests.log` and `build/gun-haptics-build.log`.
Physical rumble strength still needs confirmation on the user's controllers.

#### First-person landing neck tracking (2026-10-08)

The hard-landing camera previously followed only vertical neck movement, while
ordinary landing clips could retain the standing eye position. The standing
body-fit translation could also shift the rendered neck away from the animated
camera. Together these could expose Lara's neck during the impact/recovery pose.

TR4/5 first-person landing clips now use the interpolated animated head/neck
anchor in all three axes and bypass standing body fitting for their duration.
Headset look/lean remain active, and floor/wall/ceiling clearance still applies.
The standing eye reference is retained without capturing a kneeling pose;
normal walking/running stabilization resumes after recovery. The landing
head/hair override now covers these clips as well, including alternate head-only
geometry, while native third-person and shadow rendering remain unchanged.

Recognition matches both state and animation for clips 13, 24, 31, 82, 92 and
99. Clip 99 is a death animation in most TR5 levels but a landing in JOBY4, so
its state is essential. The installed INI and controller calibration were
preserved; full-body IK remains disabled. Switch camera and Action-alignment
fixes are included in this deployment.

Validation: a camera regression reproduced the separation before the fix.
**1,256,763 first-person checks** and **12 jiggle integration cases** pass,
covering full neck translation, standing-reference retention, physical ducking,
collision clearance, recovery, all landing clips, alternate head geometry,
third-person isolation and native shadow draws. The read-only
`tools/verify_landing_camera.py` check verified **40 TR4 and 15 TR5 installed
animation tables**, including native jump/fall exits and the clip-99 variants.
Clean Release/x64 rebuild and installed DLL/unchanged INI hash checks passed.
Logs: `build/landing-neck-before-tests.log`, `build/landing-neck-tests.log`,
`build/landing-neck-native-tables.log`, and `build/landing-neck-build.log`.
Confirmed in the headset.

#### Physical wall and floor levers in VR

In TR4/5 first person, holster your weapons, stand within arm's reach,
and bring the right controller near an ordinary wall lever. Press and
hold **Right Grip**, then move your hand along the lever's arc to the opposite
end stop. Lara's grip stays attached to the selected point on the lever.
You can stop or reverse partway through the pull. Release Grip before grabbing again.
Right Grip keeps its Walk binding when no eligible switch is within reach.

The controller selects the lever's pose directly; there is no timed lever
playback or Lara switch-use animation on this path. The native poses define
its mechanical travel, and the nearest pose to your hand is displayed. Releasing
early leaves both wall and floor levers at their current position without
activating anything. Move into reach and press Right Grip again to continue;
repeated releases and regrabs retain progress without a jump on reattachment.
Pulling off the arc, beginning to walk, or briefly losing tracking also releases
the hand at the retained pose. A fresh Right Grip press resumes the pull.
At the end
stop, native activation and completion commands run once in the same tick,
preserving level triggers and switch control without replaying the motion.
This supports ordinary wall levers, including compatible TR5 type-4 levers.
TR5's VCI up/down levers (`SWITCH_TYPE1_RICH1` and `SWITCH_TYPE1_RICH3`)
have dedicated contact on their moving horizontal grip bar. With weapons
holstered in first person, hold **Right Grip** on the bar and move it through
its arc to flip the switch up or down. No Action icon is required. Partial
flips remain in place after release; regrabbing another part of the bar moves
the palm attachment to that spot without resetting the lever. Both directions
use the original native completion and timer handling. Button faces and
keypads keep their separate touch controls; third-person use is unchanged.
`tools/build_vci_lever_tests.cmd` verifies both meshes, their installed poses
and native OCB-4 branches, then runs focused interaction regressions without
launching the game or the full self-test.
TR4 floor/rail levers, including the forward/backward lever in Desert Railroad,
also support Right Grip at the end of the handle. Move your hand through the
handle's arc to the opposite stop; either direction works. Standing, physical
crouching and the stationary crawl posture are supported without forcing Lara
to stand or play her native lever animation. The floor-mounted base itself is
not a grab point. Acquisition and pulling use the visible calibrated palm;
handle contact uses the same mesh inverse bind as the native renderer. The
attached palm stays on that handle point. These floor levers do not require an
Action icon either.
Turn switches, underwater switches, independent HD animation skeletons and
special animation-command variants retain their existing controls.
Using Y also retains the existing native interaction and camera behavior.

#### Physical crowbar switches (TR4)

Use the crowbar normally to begin inserting it into a `CROWBAR_SWITCH` socket.
In first person, the animation pauses once the tool is inserted. Bring the
right controller to Lara's grip on the crowbar, press **Right Grip**, and pull
down about **8 cm** to pry it. Release and regrab to continue a partial pry;
release keeps the current pose. The grab itself needs no Action icon. No new
INI setting is required. This supports the verified sockets loaded by
`TRAIN`, `HIGHSTRT` and `JOBY4A` in both graphics modes.

Insertion still requires the crowbar, native inventory selection and alignment.
The right arm/tool retain their authored contact with the socket; the left hand
keeps controller tracking in Remastered graphics. The camera retains its position
through Lara's bending animation while headset tracking remains live. The short
pry advances only forward, at no more than native animation speed. Removal,
sounds, mesh swaps and switch completion then run through the original code.
The switch's timer continues ticking while its animation waits for the pry.

Press native Action again to finish through the original animation. Sustained
controller tracking loss, leaving first person or recentering also yield to
native use without rewinding the animation or toggling the tool mesh. Failed
pries, unsupported animations, crowbar doors and TR5 retain their native behavior.

`tools/build_crowbar_tests.cmd` verifies both TR4 binaries and all three installed
animation sets, then runs focused interaction tests with native-engine stand-ins.
The checks cover both socket directions, four headings, both graphics modes,
partial regrabs, native cleanup, refusal/failure and mode/tracking interruptions.
No game DLL or full self-test is executed. Confirmed in the headset.

#### Physical pulleys, mechanism chains and ropes

Verified TR4/5 `PULLEY` mechanisms support **Right Grip** in first person.
This native family appears as a hanging chain in TR4 and a rope in TR5.
Holster weapons, stand beside it on its normal interaction floor, bring the
right palm to the visible chain/rope, hold Grip and pull downward about **35 cm**.
The Action icon need not be visible. Release and grab again for mechanisms
that need several pulls. No additional INI setting is required.

Partial pulls retain their position for regripping. A completed stroke counts
once, then returns after release before the next stroke. TR4's chain uses its
authored downward poses; TR5's native rope mesh is stationary and the hand
travels along it. Contact uses the rendered skeleton and inverse bind in both
graphics modes. Tracking loss, excessive sideways motion, other interactions
and leaving first person release the hand safely.

Native pulley collision and Lara's verified pull event preserve the original
pull count, resettable latch, one-use flags and achievement callback. Normal
floor triggers activate the mechanism; switch timers still run once per tick.
Native Action takes over without rolling back counters or linked mechanisms.
Locked chains, TR5's special scripted pulley flag, unknown meshes/animations,
climbable/swinging ropes, tightropes and animated trap chains retain native use.
Third-person interaction is unchanged.

`tools/build_pulley_tests.cmd` checks four supported native binary layouts,
both meshes and all 12 installed pulley animation sets, then exercises the
production interaction against native-engine stand-ins. It never launches the
game or the full first-person self-test. This is offline validation; confirmed in the headset.

#### Physical cog wheels in VR

TR4/5 cog switches now support **Right Grip** in first person, including the
large pegged wheel in Guardian of Semerkhet. Holster weapons, approach the
working side, put the right hand around a peg and hold Grip while pulling it
around the wheel. Release and grab another peg to continue. The Action icon
does not have to be visible. This is enabled with the existing first-person
tracked-hand controls; no new INI setting is needed.

The wheel's own body pushback is relaxed on its working side before grabbing,
so roomscale movement can bring the pegs into reach. Room, wall and platform
collision still apply. Contact follows the visible palm and the wheel's native
joint, including full-wheel and half-wheel models in Classic and Remastered
graphics. The wheel ratchets in its native pulling direction. Releasing,
pulling off its arc or losing tracking detaches the hand and retains its
current pose; a fresh Grip press resumes from there.

Physical rotation advances the authored wheel animation and native cog control.
Each peg advance supplies the normal timed door pulse; holding still, regrabbing
or reversing over the same movement does not repeatedly activate the door.
The linked door continues its original timing after release. Native Action,
recentring or leaving first person hands the wheel back to native control.
Third-person use is unchanged. Horizontal turn switches and other wheel-like
mechanisms with different handlers retain native controls.

Validation uses the installed TR4 ANG_RACE, CITNEW, CORTYARD and SEMER2 and TR5
ANDY3 animation tables, four peg meshes, and all four supported TR4/5 binary
layouts. `tools/verify_cog_wheels.py` performs read-only asset/address checks;
`tools/build_cog_wheel_tests.cmd` exercises grab, wraparound, native pulse
sequencing, release, tracking loss and cleanup against a native-engine stand-in.
These checks do not load game DLLs. Confirmed in the headset.

#### Touching wall and elevator buttons in VR

Supported TR4/5 push buttons can be pressed by touching their visible face
with either tracked controller in first person, with weapons holstered.
No Grip, trigger button or Action icon is required. Pull your hand away before
pressing a resettable button again; resting hands and small tracking jitter
cannot keep toggling it. Tracking loss, recentering and third-person mode do
not count as touches. Occluded buttons cannot be pressed through walls.

Coverage includes TR4's ordinary round and large wall buttons, its three
sequence-puzzle buttons, TR5's ordinary wall buttons, and the small VCI
push-button panels used for elevators and doors. Contact uses measured press
faces and each item's native joint/inverse-bind transforms in both graphics
modes. The matching TR5 sequence meshes/handler are supported as well, although
the installed TR5 levels do not load those objects.

The original collision handler activates each button and the game's normal
control loop advances its animation, timers, linked mechanisms and sequence
puzzle bookkeeping. Lara stays in her actual first-person pose. Used, disabled
or currently animating buttons obey their native availability rules; touch
does not force an elevator call or bypass a puzzle. TR5's keypad-shaped interior
elevator panel (`SWITCH_TYPE3_RICH2_RICH1`, OCB 5/6/7) now accepts a touch anywhere
on its front with either controller, without code entry or an Action icon.
OCB 5/7 use their normal switch triggers. Only OCB 6 starts a preset lift trip:
Lara must be inside that panel's native floor-trigger area, and the original
lift controller chooses the destination, runs the doors and releases its
travel control lock at arrival. Used panels and an ongoing trip
cannot be retriggered. Actual numeric code-entry puzzles use the separate
[physical keypad path](#physical-code-entry-keypads-tr5) in Remastered first
person; Y still opens their native entry screen.
Wall holes, levers, valves, jump switches and tool-operated mechanisms are not
touch buttons.
Existing physical grip interactions remain available. No INI change is needed.

`tools/build_button_tests.cmd` checks 22 mesh profiles, 20 installed animation
pivots and four native binary layouts, then runs focused interaction tests
using actual mod code with native/VR stand-ins. These cover both hands and
four orientations, native activation, used-button/sequence guards, tracking
loss, occlusion, re-arming and timer preservation. A live RICH2 capture found
OCB 5 and OCB 6 instances sharing the same keypad mesh; the original OCB-6-only
filter rejected the user's OCB 5 panel. The regression now exercises all three
variants and proves ordinary panels do not require a preset lift link or lock
Lara's controls. The corrected update passed 11,730 focused checks and a Release
build; native lift routing and arrival unlock were also checked in both
supported TR5 binaries. The full
first-person self-test is not run. Confirmed in the headset.

#### Touching TV/monitor screens in VR

TR5's interactive MONITOR_SCREEN televisions in RICH1/RICH2 can be activated
by touching the glass with either tracked controller in first person. Holster
weapons, bring the visible hand to the screen from the front, and touch it.
No Grip, trigger button or Action icon is required. The touch uses the screen
surface, not its stand or casing, and respects line of sight.

Touching runs the television's existing one-shot interaction immediately,
including its native level trigger or cutscene. Lara does not first slide into
place or play the scripted button-press animation. A hand resting on the
screen does not repeat the action; losing/reacquiring tracking or recentering
also cannot count as a touch. Classic and remastered graphics share the native
screen location, including the HD version whose TV mesh is part of the room.
Native Action remains available. No INI change is needed.

This supports the game's interactive monitors, not every decorative screen.
`tools/build_monitor_tests.cmd` verifies installed screen geometry and both
native layouts, then exercises either hand, rotated screens, touch direction,
tracking loss, occlusion and native script effects using engine/VR stand-ins.
It does not load a game DLL or run the full first-person self-test. Confirmed in the headset.

#### Physical drawers and cabinet doors in VR

TR5's searchable drawers and hinged cabinets support **Right Grip** in first
person with weapons holstered. Reach for the visible handle, hold Right Grip,
and pull the drawer out or swing the cabinet door open. Reverse the movement
to close it. The Action icon is not required. Releasing the handle leaves it
where you put it, so you can move and re-grab. Each cabinet door moves
independently, and the visible palm follows its handle.

This covers the SEARCH_OBJECT2 drawers in ANDY1, RICH2 and JOBY3/JOBY5, and
SEARCH_OBJECT1 cabinets in RICH1, RICH2, JOBY2 and JOBY5. Drawer models that
normally hide their handles during Lara's scripted search retain a visible
handle while being pulled. Both Classic and remastered graphics use the
physical joint poses. Opening far enough invokes the native search handler,
including inventory, pickup statistics and trophies, once; closing and opening
again does not duplicate the contents. Native Action hands control back to
the conventional search animation. No new INI setting is required.

Physical poses are temporary: recentering or leaving first person restores
the closed pose without restoring collected loot. Open positions are not a
new persistent savegame feature. Static furniture, open shelves and trapped
search chests are excluded. These searchable drawer/cabinet handlers are
TR5 objects; this does not add new furniture mechanics to TR4 or TR6.

`tools/build_container_tests.cmd` checks installed meshes, authored animation
paths and both supported binary layouts, then runs the actual interaction code
with native/VR stand-ins. It covers opening/closing, independent doors,
release/re-grab, tracking loss, pickup completion, native Action fallback and
stale item identities. It does not execute a game DLL or run the full
first-person self-test. Confirmed in the headset.

#### Physical wall valves in VR

The TR5 airlock-style wall valve in Trajan's Markets (ANDREA2), and the matching
JOBY3/JOBY5 variants, support **Right Grip** in first person. Holster weapons,
grab anywhere on the circular rim, and move your hand around the valve's axle.
The Action icon is not required. The native turn is approximately 300 degrees;
you can release and re-grab another point on the rim to continue, or reverse
your hand to unwind a partial turn. The visible palm stays attached to the rim.

Partial rotation is retained without activating the mechanism. At the end of
the turn, the native valve handler activates its linked items exactly once and
retains any authored post-use movement (including the falling-valve variants).
The hand detaches at completion. Conventional Action and third-person use keep
their original behavior. No new INI setting is needed. This valve object exists
in TR5; the installed TR4 assets have no corresponding airlock-valve object.
TR4 wall/floor levers and TR4/5 cog wheels retain their physical interactions.

Validation: `tools/build_valve_turn_tests.cmd` reads all three installed valve
animation tables; the focused `tools/build_switch_reach_test.cmd` also exercises
the actual physical-switch code with native calls and VR tracking stubbed.
Neither test executes a game DLL or runs the full first-person test suite.
Confirmed in the headset.
No held-camera switch logic is restored.

The Action icon does not need to be visible or active. Squeezing Right Grip
queries supported nearby levers directly using tracked hand proximity (18 cm to grab,
40 cm while holding), independently of the native horizontal Action zone.
Lara must remain within 90 cm horizontally of the lever's mesh, on its usable
side and within native floor-height limits. Native Action controls and
third-person behavior are unchanged. A clear line from the eye to the hand is
required. The pull updates on Lara's simulation tick even without a native
switch collision visit. The grip point follows a moving lever joint;
the arm IK uses that same point. Moving over 25 cm away from its path, loss of
reach, tracking jumps and stale samples release the hand while retaining progress.
Explicit resets and native Action takeover restore the native starting pose;
cached previews never overwrite a lever changed by a script.
The native handler retains activation, sounds and level-specific callbacks;
only its Lara alignment and animation changes are suppressed during a physical
commit. Native switch control runs once to retain code bits and timer handling;
the remaining animation commands are consumed without further timer ticks.
Hook and pose-function entry bytes are checked for each supported TR4/5 build.

Validation covers both directions and games, partial holds, reversal, grip
attachment, cancellation, native completion and timer behavior, viewport state,
grab distance, native body reach, backside rejection, special-switch fallback,
input priority and unchanged Lara/camera state. The actual pose-path builder
also passes 38 installed wall-lever animation paths; 16 special variants/states
retain native controls. Confirmed in the headset.

#### First-person Y / switch alignment (2026-10-08)

Unarmed Y already reaches native Action, but first-person head following and
locomotion could rotate or move Lara away while the game was automatically
aligning her to a switch. This can prevent the interaction from completing,
which looks like an ignored button press. The alignment can run while Lara's
animation state still says standing, walking or running.

First-person body turning, roomscale root movement and ground stick overrides
now yield while native `lara.IsMoving` owns interaction alignment, then resume
when it clears. Action and native steering inputs pass through unchanged. This
also respects other interactions using the same native alignment mechanism.
The existing temporary third-person switch animation behavior is retained.
Weapon equip/holster controls and view/graphics chords are unchanged; the
installed INI is unchanged and full-body IK remains disabled.

Validation: the new alignment regression failed before the fix and passes after
it in TR4 and TR5. **806,426 first-person checks** and **12 jiggle integration
cases** pass, including unarmed/hand-busy Y presses across both input schemes
and weapon styles, alignment during six ground states, stale input polling,
roomscale movement and resuming head following. Native switch collision and
alignment code were inspected in both games. Clean Release/x64 rebuild and
installed DLL/INI hash verification passed. Logs:
`build/action-alignment-before-tests.log`, `build/action-alignment-tests.log`,
and `build/action-alignment-build.log`. Confirmed in the headset.

#### Third person during switch use (2026-10-08)

TR4/5 temporarily suspend first person while Lara performs a native switch-use
animation. This includes ordinary on/off switches, jump/crowbar/block switches,
turn wheels, cog switches, rail levers and pulleys, plus TR5's crow/dove switch.
Underwater switches already use the swimming camera rule. The camera gate checks
the current animation state, so merely approaching a switch does not change the
view, and queuing the exit state cannot return first person before the animation
finishes. Native switch logic, animation timing and activation remain untouched.

The temporary view uses the native camera and restores Lara's full body/head/hair.
Pending first-person shots, equip gestures and movement are cleared through the
existing suspension path. First person resumes after the interaction, preserving
viewing heading with any native body turn. A player already using third person
stays in third person. No new INI setting is required; full-body IK stays disabled
in the installed personal settings.

Validation: new switch regression reproduced the previous failure; **806,134
first-person checks** and **12 jiggle integration cases** pass. Tests cover both
games, each switch state, early exit goals, repeated animation frames, restored
mesh/camera, cleared inputs, automatic return and third-person preference. Native
PDB control tables and switch collision routines were inspected for the state
IDs, including the TR5-specific switch. Clean Release/x64 rebuild and installed
DLL hash verification passed. Logs: `build/switch-thirdperson-before-tests.log`,
`build/switch-thirdperson-tests.log`, and `build/switch-thirdperson-build.log`.
Confirmed in the headset.

#### First-person monkey-bar stick directions (2026-10-08)

First-person stick correction previously handled grounded movement and supported
jumps, but skipped monkey bars. Native modern hanging controls therefore used
the hidden chase-camera heading, which could reverse forward/back and left/right
relative to the VR view. TR4/5 now capture the original LS intent while monkey
hanging and rebuild the native input immediately before simulation.

Modern controls steer using the VR heading plus the stick angle, retaining the
native swing/turn behavior. Tank controls select forward, backward half-turn or
side traverse relative to Lara's hanging direction. Native animations, ceiling
collision and grip checks still control movement; this does not overwrite Lara's
root, yaw, speed or animation state. `FirstPersonMoveWithHead=0` retains its
existing alternative movement reference. Stick deadzone, shifted controls,
Action/drop buttons, keyboard/D-pad input without LS, ledges, ladders, mounting,
water, death, menus and third person keep their existing behavior.

Validation: the new regression fails on the previous code; **686,617 first-person
checks** and **12 jiggle integration cases** pass after the fix. Coverage includes
both games, modern/tank modes, seven monkey states, opposing camera/head/body
headings, cardinal/diagonal input, native-state preservation and guarded exits.
`tools/verify_monkey_controls.py` verifies the seven native state-table entries
and their control routines in all four supported debug/retail game DLLs.
Clean Release/x64 rebuild and installed-DLL hash verification pass. Logs:
`build/monkey-input-tests.log`, `build/monkey-input-before-tests.log`,
`build/monkey-native-audit.log`, and `build/monkey-input-build.log`.

#### Full-body follow with yaw and lean slack (2026-10-11)

The current full-body mode uses a persistent pelvis facing and footprint,
separate from the headset. It supersedes the direct head-following centering
described in the historical October 8 section below. Enable it with
`FirstPersonFullBodyIK=1`; tracked unarmed hands also require
`FirstPersonUnarmedIK=1`. Stand normally and recenter to calibrate eye height.

Stationary legs retain their foot contacts and reference geometry rather than
being rebuilt from head movement every frame. The final standing filter absorbs
2 cm of residual horizontal noise; larger leans and physical crouching move the hips while feet
remain planted. Reach limits lower the hips instead of dragging the feet.
Native walking, airborne poses and mount transitions release the hold. Visual
roomscale catch-up carries the standing pose without lowering the hips.
This does not depend on detecting forward-facing controllers. Head and hand
targets remain exact. Regression tests check final 15- and 33-joint palettes
under sustained down-gaze, imperfect neck compensation and head tremor.
The held stance travels in the lazy body's position and facing, rather than
remaining tied to the native simulation root. Real steps in all directions
and physical quarter/half turns are tested through the same render hook.

Wall and mount transitions retain full-body IK: wall impact no longer swaps to
the native torso, and the native hands-busy mount status keeps authored grips.
Wall camera retraction moves the body and hands in the same frame and is
excluded from the inferred step target. The last wall sweep segment is refined
to integer precision, avoiding 16-unit camera jumps. Mount recovery handles a
root relocation even between draws sharing one headset sample. The calibrated
eye offset uses body-local coordinates after recentering. Regression probes
in `build/verify_vrik_transition_regressions.py` remove these fixes individually
and require the corresponding render/camera tests to fail before restoring them.

The inferred torso filters small tracking noise and retains its view-relative
pose through ledge/crate handoffs before easing into standing. Full-body room
movement uses actual HMD translation; yaw-only neck compensation cannot invent
a physical step. The follower uses the stable eye and simulation root.
New levels and water entry clear calibration and queue recapture after 250 ms
of steady standing on dry ground; End remains the manual recenter override.

Body size now calibrates on the first ordinary standing frame. The solver fits
the model's near-straight standing stature to the available rendered eye-to-foot
height, preserving the comfortable camera position. It scales the mesh and
bone spacing together about the feet before applying IK. Previously a tall
model had to lower its pelvis and keep its knees bent just to reach the eye.
The fitted size stays fixed while walking, leaning and crouching; it resets on
recenter, a new body/camera session, outfit object change or world-scale change.
It does not use a seated tracking origin as a floor measurement or change world
scale. Native collision, third-person models and shadows keep their usual size;
controller grips retain their existing calibration and holsters use the fitted
body palette. Native constrained-grip interactions retain their prior solver.

`FirstPersonBodyScale=0` selects automatic sizing (the default). Positive values
from 0.5 to 1.5 override it; 1 restores the original model size. Automatic sizing
waits for standing idle and will not capture a jump, crawl, landing or physical
crouch as standing stature. The chosen factor is written to the game log as
`standing body scale=...` to support further headset tuning.

Upright idle now explicitly supports the pelvis at nearly full leg extension.
The prior 99% reach target plus neck-height allowance still left a visible
standing knee bend; calibration now targets 99.995% reach and the standing
constraint prevents the neck allowance from lowering the hips. Tests require
less than two degrees of knee bend for symmetric standing contacts. Uneven
contacts use the lower feasible pelvis height so neither leg stretches.
Support is full within 10 cm of inferred upright posture and fades smoothly out
by a 20 cm physical drop; locomotion and inferred steps release it. Looking down
subtracts an estimated neck-to-eye arc from this **posture decision only**,
so inspecting the legs need not trigger a crouch. The camera and tracked eye
remain unchanged. Extreme manual sizing has a torso-clearance limit. With drift
logging on, `body stance` entries report posture drop, planted-contact state and the
two solved knee angles for headset diagnosis.

At rest, the neck owns the first 30 degrees of head turn; the torso only shares
excess twist. Head turns up to 45 degrees leave the hips fixed. Beyond that,
the body follows the excess angle in the same tracking sample, retaining the
45-degree head-turn margin. There is no timed catch-up after the head stops.
The footprint rotates around the eye with that change, so a quick roomscale turn
does not leave the body position trailing behind. Stick turns rotate the body about the headset
with the player. Locomotion follows HMD facing when `FirstPersonMoveWithHead=1`,
or movement direction otherwise. Two raised controllers held and aimed forward
in the **body's** frame hold the chest facing steady and suppress idle hip
rotation until an 80-degree head turn. Moving or lowering the hands releases
that support. Movement still overrides it; the optional hand weight supplies a
small facing bias during locomotion. Hands at the holsters do not steer the body.

Horizontal displacement within 15 cm is treated as leaning. Beyond it,
collision-checked room-scale movement catches up at up to 0.9 m/s until the
remaining offset is about 9 cm. The rendered footprint starts following after
at most 4 cm and settles within 2 cm at the same speed limit, so collision slack
does not leave the visible torso behind. Its eye-to-body offset rotates with
body facing to keep physical turns centered. Standing and wall-impact poses
retain upright support during this catch-up: synthetic step weight cannot
repeatedly bend the knees. Ordinary stick locomotion retains native walking
and running strides. There are no foot trackers or individual terrain probes.

Small positional changes (4 cm horizontally, 1.5 cm vertically) are absorbed by
the sparse neck rather than shifting the torso. Larger lean applies a bounded
20-degree bend to the authored spine shape. Head orientation is excluded from
this posture calculation: rotating the eye-to-neck offset cannot make the chest
fold toward the camera. The previous two-bone spine solve could reverse an
authored spine curve and put the chest into the view; it has been removed.

Physical lowering lowers the pelvis and bends the knees while
keeping reachable foot contacts planted. The eye remains exactly at the tracked
target; extreme poses may need supporting hip movement or release foot contact
instead of stretching legs. Lara has one torso joint and a head joint, so small
neck translations substitute for the missing neck chain. Arms and guns
retain their existing controller targets, and holsters follow the solved hips.
Ledges, climbing, swimming, vehicles, scripted interactions and native shadows
retain their existing state-specific handling.

`FirstPersonPhysicalCrouch=1` sends native Duck after lowering 55 cm
below calibration (with neck pitch compensated), releasing above the 23 cm threshold.
The visible legs bend through a partial squat before the native crouch hides the body.
Physical crouch uses hold semantics during simulation, including the crawl-to-stand
transition, even with toggle crouch selected. The normal button setting is restored
after each tick; native ceiling clearance still controls whether Lara can stand.
Its camera path avoids
adding the game's crouch height drop on top of the physical HMD drop. This option
defaults on, with full-body IK enabled in the stock INI. Set it to 0 to disable
automatic native crouch; physical squatting still bends the rendered body.

2026-10-30 physical-crouch correction (TR4/5): posture now enters the native
Duck mask inside the above-water simulation tick, rather than synthesizing an LB
button that the game's toggle/debounce path can latch. The temporary hold-mode
override remains active until the native crouch/crawl exit finishes. Third person
is unchanged. The corresponding posture behavior was subsequently ported to
TR3; TR1/2 use posture-driven body hiding because they have no native crawl.
The release build and 102 standalone
posture/input checks passed (`tools/physical_crouch_tests.cpp`); the crashing full
self-test was not run. Native TR4/5 crouch entry/exit branches were inspected; confirmed in the headset.

2026-11-01 crouch-transition correction (TR4/5): ordinary queued crouch/crawl
postures no longer disable headset-relative steering. Native crawling marks
Lara's hands busy even without a weapon; tracked hands now remain available in
these normal grounded crouch states. The queued posture and native hands-busy
flag are preserved, as are ceiling clearance and interaction/climbing guards.
This covers the observed elevator state (crawl with a pending return to duck).
The focused regression passed 3,226 checks (`tools/crouch_transition_test.cpp`),
without running the full self-test. Confirmed in the headset.

| Setting | Default |
|---|---:|
| `FirstPersonBodyYawSlackDegrees` | 45 |
| `FirstPersonBodyYawSpeedDegrees` | 120 (legacy; no longer limits physical yaw) |
| `FirstPersonBodyLeanRadiusMetres` | 0.15 |
| `FirstPersonBodyFollowSpeedMetres` | 0.9 |
| `FirstPersonBodyHandYawWeight` | 0.15 (0 disables controller support and hint) |
| `FirstPersonBodyScale` | 0 (automatic standing fit) |
| `FirstPersonPhysicalCrouch` | 1 |

State advances once per tracked pose, shared by both eyes and all skin/weapon
passes. Recenter, view/level changes and tracking gaps reset stale state.
Regression coverage checks deadzones, hysteresis, frame rates, artificial-turn
pivots, collision rejection, eye/controller alignment with real eye offsets,
fixed torso during small head motion with forward hands, curved authored spines,
leg lengths, standing size mismatch and knee extension, fixed size through
crouching/walking, planted feet, native crouch input, shadows and jiggle. Headset fit remains a
required practical check.

First-person draw masks hide the chest throughout landing clips and for at
least 350 ms of recovery. Ledge hangs show arms and hands; actual mounts show
only capped hands. On the first standing or ground-movement frame, complete
arms return while the torso retains its recovery hold until its pose settles.
These rules apply with full-body IK enabled and with guns drawn; hip
and back holster meshes are also suppressed in arms-only views. Normal body
visibility returns after recovery, and native shadows retain the full body.
Native crouch and crawl states show only hands (and equipped hand-held weapons),
including with full-body IK enabled; forearms, hair, torso, legs and holster
attachments stay hidden. The standing pose latch now refreshes when native
animation foot contacts settle after sprinting or sideways/backward jumps, so
an airborne transition pose cannot remain frozen after returning to idle.
This refresh uses native body-local contacts, not headset noise.
The eye-clearance sweep saturates continuously at its 512-unit reach instead
of snapping to Lara's root when tracked head displacement crosses that limit.

The armed head-movement jitter log exposed an incorrect landing classification:
state 7 / animation 13 is the native looping left turn. Armed modern controls
enter it when the head and VRIK body face different directions. Treating it as
a landing switched from the stable eye to the animated neck and back, producing
repeated 220-240-unit camera jumps with a stationary gameplay root. Turning now
keeps the stable eye and does not trigger landing visibility or recovery masks.
The actual landing clips and ledge/mount handling retain their existing rules.
The regression replays idle/left/right/fast-turn sequences with pistols, Uzis and
long guns in both games, with IK on/off and intermediate render fractions. It
fails with the old classification restored. All 55 installed PDP animation
tables verify the turning loops, their idle entries and fast-turn exits, plus
the real jump/fall landing transitions. The earlier test incorrectly assumed
that animation 13's state alone established it as a landing; that check is fixed.

With `FirstPersonDriftLog=1`, `fp-view` records
peak tracked-head, native-camera and draw-view rotation changes plus frame
intervals; `fp-eye` records unexpected positional changes and camera suspension.
These diagnostics do not smooth or modify the camera.
Validation for the turn-camera correction: 2,523,197 checks in both debug and
optimized regression builds and 14 jiggle integration cases per build. The new
fix-removal probe reproduces the camera jump. The Release/x64 DLL builds
successfully. Headset confirmation remains a separate practical check.

#### Optional full-body centering (2026-10-08, historical)

**At this update, full-body IK remained disabled (`FirstPersonFullBodyIK=0`).**
Arm-and-hand IK and the monkey-bar fix remain available. This update changes the
rendered body only when full-body IK is enabled; no setting was switched on.

The previous free-body solver left the feet on Lara's native footprint and
followed only a fraction of headset displacement. Hip reach limits and bounded
chest yaw could leave the torso behind during roomscale movement and turning.
Free grounded/airborne full-body mode now reconstructs its pose from the native
animation and current rendered eye every draw. The configured eye anchor follows
headset XYZ displacement, including height changes; body yaw follows headset plus
stick yaw, compensating for the native skeleton's interpolated yaw. It does not
accumulate last-frame corrections or recapture a moving animation as calibration.
Body heading is inferred from the headset, not measured by a waist tracker.

Animated stride is retained in the moving/rotating body footprint. Vertical leg
IK keeps foot height where anatomically reachable. At extreme heights, feet can
release contact instead of stretching legs or leaving the torso behind. There
are no new terrain probes or procedural stepping, so perfect floor contact at
all physical heights is not guaranteed. Ledge/hanging grips keep the existing
constrained pose behavior. Controller wrists retain the gun-calibrated targets.
Native collision, root positions, camera, shadow skeleton and the separate
jiggle-physics skeleton remain unchanged by this optional render correction.

Validation: **805,223 first-person regression checks** and **12 jiggle integration
cases** pass, with a clean Release/x64 build. The new rendered-anchor regression
fails on the previous implementation. Tests exercise both games, armed/unarmed,
15/33-joint palettes, nonidentity inverse binds, lateral movement, height changes,
combined stick/physical turns, delayed/interpolated native yaw across angle wrap,
controller positions and duplicate eye draws. Rendered eye/controller positions
stay within native integer-joint precision (two game units in these fixtures).
Independent constraints verify connected legs without stretching, reachable
floor contact and no duplicate displacement when native roomscale movement
consumes an offset. Existing disabled-mode, shadow and jiggle checks pass.
Logs: `build/body-centering-before-tests.log`, `build/body-centering-tests.log`,
and `build/body-centering-build.log`. Installed DLL and unchanged INI hashes were
verified. Confirmed in the headset; full-body mode stays off.

#### Full-body VRIK with headset and controllers (2026-10-07)

The initial October 7 implementation inferred torso/hips from the headset while
pinning the animated feet and limiting pelvis travel/chest yaw. That free-body
anchoring was superseded by the [October 8 centering update](#optional-full-body-centering-2026-10-08)
after the user reported body drift. Constrained ledge grips retain the original
solver. Foot stride still comes from native animation; there are no waist/foot
trackers, procedural steps or new terrain probes.

Controller arms remain active during ordinary jumps and falls as well as walking,
running, sidestepping and backpedaling. Unarmed hands keep the shared gun wrist
calibration, resting running meshes and anti-twist limits. During hanging and
ledge mounting, hands retain their native grip targets while the torso responds
to the headset. The earlier jump-state switch back to animated arms is removed; confirmed in the headset. Rolls, swimming, death and other scripted interactions retain their
existing presentation.

Armed first person now draws the torso, legs and connecting arm chains. Separate
tracked hand/gun passes retain their exact gun positions and orientations; the
body pass excludes duplicate hands. Equip/holster transitions and unsupported
weapons retain existing behavior. This does not change trigger timing, ammunition,
ballistics, scopes, native movement, collision or animation state.

`FirstPersonFullBodyIK=1` defaults on, including existing personal INIs. Set it to
`0` in `[VR]` and restart to restore the earlier arm-only/armed-hand presentation.
Unarmed full-body mode also requires `FirstPersonUnarmedIK=1`; both modes require
motion guns, positional/head translation tracking, and valid headset/controller
poses. This feature applies to TR4/5 HD, not classic graphics or TR6.

The eye-view render palette contains the full-body pose. Jiggle physics continues
to receive its separate complete native animation palette, and native shadow
passes bypass every body/controller IK transform. The landing-kneel head/hair
hiding correction remains active. No gameplay skeleton/root positions are edited.

Validation: **649,647 first-person regression checks** and general self-tests pass,
including real 15/33-joint palettes with reordered helper mappings and nonidentity
bindings, crouch/lean/stride sweeps, connected limb endpoints, physical headset
crouching, armed and unarmed wrist targets, native ledge grips, tracking loss,
third-person/NPC isolation, unchanged native state, and native shadow palettes.
All **12 jiggle integration cases** pass, including full-body IK on both skeleton
layouts. Four-DLL shadow and resting-hand audits pass; Release/x64 builds.
Logs: `build/fullbody-tests.log`, `build/fullbody-selftest.log`,
`build/fullbody-build.log`, `build/fullbody-shadow-audit.log`, and
`build/fullbody-hand-audit.log`. Confirmed in the headset.

#### Head hiding during the landing kneel (2026-10-07)

Extended October 8 by [landing-neck tracking](#first-person-landing-neck-tracking-2026-10-08); the original implementation is recorded below.

TR4/5 first person now explicitly hides Lara's head and hair during the native
hard-landing kneel (STOP state 2, animation 24), even if general head hiding is
disabled. In addition to the normal face list, the landing renderer rejects
alternate geometry whose complete joint mapping belongs to the head. Body
palettes containing a head joint are still drawn with that joint hidden, keeping
the torso, arms and legs available. This does not change the landing camera.

The landing override ends when the recovery animation leaves the hard-landing
clip, returning to the existing head-visibility setting. Third-person, fatal-fall
camera behavior and native shadow head/hair draws remain unchanged. General head
hiding was already enabled in the installed INI; the new behavior is an explicit
landing render guard, not an INI toggle.

Validation: **618,864 first-person regression checks passed**, including alternate
head-only draws, mixed body palettes, both games, both general head settings,
recovery, third-person landing and native shadow draws. The existing VRIK/wrist
checks and all ten jiggle-physics integration cases passed. Release/x64 built and
was deployed with hash verification and unchanged personal INI. Confirmed in the headset.

#### Resting hands while running in VRIK (2026-10-07)

Lara's fingers still clenched while running because `DrawLaraHD` selects a separate
`HAND_*_RUN` mesh, independently of the controller wrist pose. Unarmed VRIK now
substitutes the corresponding `HAND_*_REST` geometry for that eye-view hand draw.
Walking and running therefore use the same resting-hand shape as well as the
same wrist IK. Bare, glove and X-ray hand variants retain their own materials
and skeleton bindings, even when their mesh data is shared.

The original geometry descriptor is restored immediately after the draw. Armed
weapon grips, ledge interactions, third person, disabled/unavailable IK and native
shadow passes retain their original selection. No animation state or hand asset
is permanently changed, and missing resting-hand assets fall back to native.

Validation: **617,030 first-person checks passed**, including real draw-hook mesh
selection/restoration, both games, all three hand banks and single/combined hand
masks. Wrist-limit, shadow and all ten jiggle-physics integration cases passed.
`tools/verify_unarmed_hand_meshes.py` verified the hand tables, run/rest selection
and complete 120-byte geometry copies in all four supported DLL builds. Release/x64
built and was deployed with DLL hash verification and the personal INI preserved.
Confirmed in the headset.

#### Consistent walking/running IK and wrist limits (2026-10-07)

Extended October 9 by [persistent wrist recovery](#persistent-wrist-twist-recovery-2026-10-09), which removes accumulated full turns.

Walking and running both retain controller-driven unarmed hands. Wrist orientation
uses the same body-relative neutral reference for both gaits; the native running
animation cannot add its hand roll back into the IK forearm. Shoulders still follow
the body animation, while hands remain at the calibrated controller wrist targets.

Previously, all controller rotation went directly into the hand while the forearm
kept its animated roll, allowing the weighted wrist mesh to twist into a knot.
The solver now separates bend from roll: wrist bend is limited to 55 degrees and
total arm roll to +/-90 degrees, with 80% of that roll applied to the forearm.
At most 18 degrees of controller roll is assigned directly to the hand. Roll is unwrapped
across +/-180 degrees to avoid a sudden flip at that angle boundary. Twist history
resets when unarmed IK becomes inactive. These constraints apply to unarmed IK;
armed gun poses, firing and calibration controls retain their existing behavior.

Validation: **616,802 first-person checks passed**, including repeated walk/run
transitions on both skeleton layouts, removal of animated forearm roll, sweeps
from +270 to -270 degrees and back, extreme wrist bends, connected wrist endpoints,
and a blended wrist cross-section check. All ten jiggle integration cases and the
existing shadow regressions passed. Release/x64 built successfully. The DLL was
deployed with hash verification and the personal INI preserved. Confirmed in the headset.

#### Unarmed controller arm IK (2026-10-06)

TR4/5 HD first person now uses two-bone arm IK while Lara is unarmed during
ordinary standing, walking, running, sidestepping and backpedaling. Each wrist
uses the same controller position, world scale and live grip calibration as its
gun. Controller rotation is now constrained by the October 7 wrist correction above. In this earlier arm-only stage, elbows bend from the animated shoulders and
torso/legs retain native animation. It is now
superseded by the October 7 full-body mode above. Finger tracking is not implemented.

Tracked hands can be raised into view while looking straight ahead. The older
look-down-only visibility rule remains the fallback when IK or tracking is
unavailable. Both controllers must have valid poses. Draw/holster transitions,
armed firing, jumps, climbing, hanging, swimming and scripted interactions retain
their existing behavior. This update does not add a classic-graphics or TR6 path.
Within reach, the solver preserves arm lengths. Beyond reach it extends the
segments proportionally to keep the wrist at the calibrated controller target.

`FirstPersonUnarmedIK=1` is enabled by default, including existing INIs without
the key. It requires `FirstPersonMotionGuns=1`, positional tracking and first-person
head translation. Set `FirstPersonUnarmedIK=0` in `[VR]` and restart to restore the
previous unarmed presentation. The installed personal INI and gun calibration
were preserved; the repository INI documents the new switch.

IK edits only the eye-view arm palette. The skinning shader uploads that posed
palette, while jiggle physics receives a separate complete native animation
palette. Native shadow passes bypass both controller IK and body-fit offsets.
No collision, item position or gameplay animation state is changed by IK.

Validation: **604,924 first-person regression checks passed**, including the real
15/33-joint palette path, both games and controllers, custom gun calibration,
rotated wrists, body-fit offsets, connected arm segments, reach/fold singularities,
tracking loss, weapon transitions, third-person/NPC isolation and native shadow
palettes. All **ten jiggle integration cases** passed, including active IK on both
skeleton layouts. The general self-tests and four-DLL native shadow audit passed;
Release/x64 built successfully. Confirmed in the headset.

#### Continuous forward/sidestep zigzags (2026-10-05)

The immediate direction handoff previously accepted left, right and back but
excluded forward. Returning from a sidestep to forward therefore canceled
horizontal movement while the outgoing animation stopped. Forward now uses the
same immediate native standing dispatcher, allowing ordinary forward/left/right
zigzags to move on the first simulation tick in either direction.

The incoming gait supplies its own velocity; outgoing running speed is never
multiplied into a sidestep. Native floor/ceiling rejection, wall collision,
jump/interaction timing and the existing launch safeguards remain active.
This removes the animation handoff delay while retaining each gait's normal
speed and the existing LS deadzone.

Validation: a new repeated-zigzag regression failed on the prior code and passed
with the fix. **556,018 first-person checks passed**, including 2,160 consecutive
zigzag ticks across both games, control modes, headings and smoothing settings,
terrain rejection, wall collision and all eight jiggle integration cases.
`tools/verify_ground_gait_entry.py` also verified first-tick walk/run/side/back
entry in all **40 TR4 + 15 TR5** installed animation tables. Release/x64 built
and deployed with DLL hash verification and unchanged INI. Confirmed in the headset. [Deployment record](build/zigzag-deploy/manifest.json).

#### First-person shadow projection origin (2026-10-06)

The user reported that the October 5 native-position changes made no difference
to the remaining incorrect angle, displacement and HMD-relative movement.
Those tests covered shadow geometry but missed the projection onto the scene.

Native `DrawPhaseGame` calls `DrawToShadow` before `S_InitialisePolyList`.
`DrawToShadow` builds shadow matrix 0 using the interpolated third-person
camera origin. The first-person hook subsequently substitutes a different
scene-camera origin without updating that matrix. A fixed world point therefore
arrived in the shadow projection in the wrong coordinate system.

The new caster hook captures the native receiver matrix before the camera
replacement. Once the first-person camera is resolved, only the receiver
translation is rebased by `C_firstPerson - C_native`. For a world point `P`,
this preserves `M_new * (P - C_firstPerson) == M_native * (P - C_native)`.
The light angle, projection basis, caster geometry and intact silhouette stay
native. The next shadow build restores the original matrix before rebuilding,
and leaving first person restores native placement without accumulating offsets.
The TR4/5 light-camera scope also explicitly blocks headset/eye-view injection
in `validate_draw`; subsequent scene draws retain stereo projection.

Validation: **600,948 first-person regression checks passed**, including fixed
world-point projection under translated/rotated scene cameras, perspective and
orthographic light projections, repeated updates, third-person restoration,
silhouette, movement and all eight jiggle integration cases. The general
self-test passed. The binary audit verifies the actual caster hook bytes and
shadow-before-scene ordering in all four supported TR4/5 DLLs. Release/x64
built and deployed with hash verification; INI unchanged. This remains an
automated validation, not headset confirmation. The game log now records
`firstperson shadow: receiver origin native=... FP=...; light camera isolated`
once per binding so execution of the correction can be checked.
[Deployment record](build/shadow-projection-deploy/manifest.json).

#### Native first-person shadow placement (2026-10-05)

**User reported no improvement to displacement or HMD-relative movement.**
Native caster placement is retained, but the missing receiver-projection
correction is addressed by the October 6 change above.

The user confirmed that the shadow was back in one piece, but reported it was
still displaced and moved with the headset. The previous revision incorrectly
applied the head-dependent first-person visual body fit to the shadow body,
braid and floor anchor. Shadows need Lara's native world position, as in the
working third-person view.

The native shadow pass now returns the original joint palette before any
first-person body-fit correction, physics capture or controller transform.
Hair uses its untouched native render origin. The floor-shadow joint hook has
been removed entirely. The confirmed intact-silhouette fix remains: shadow
rendering retains native body/head/weapon/hair visibility and bypasses
first-person clipping and hand splitting. Eye-view body fit, arm visibility,
movement and jiggle physics retain their existing behavior.

Validation: the new position-invariance regression failed on the preceding
revision and passed with this correction. **584,748 first-person checks passed**,
including 15/33-joint native shadow positions under varying camera-fit offsets,
head/limb hiding and hand states, native braid position, third-person placement,
zigzag movement and all eight jiggle integration cases. The shadow audit passed
for all four supported TR4/5 DLLs. Release/x64 built and deployed with DLL hash
verification; INI unchanged. Confirmed in the headset.
[Deployment record](build/shadow-native-deploy/manifest.json).

#### First-person split-shadow correction (2026-10-05)

**Partially superseded:** the user confirmed this fixed the split silhouette.
Its body/braid/floor position corrections were subsequently removed as described
above because they made the shadow move with the headset.

The user reported that third-person shadows were correct but first-person
shadows split into separated pieces. Two defects were found: first-person
visibility and tracked-hand transforms were also applied during the native
light/shadow pass, and the floor-shadow hook used `GetJoints`' byte signature
instead of `GetJointAbsPositionLerp`'s. The live game log confirmed the latter
hook was rejected. The earlier audit checked a hardcoded expected signature
and failed to check the actual constant supplied to the installer.

Shadow rendering now uses the verified DLL `gRenderPass == 4` flag, rather than
mistaking `DrawCreatureHD`'s interpolation argument for the render pass. In that
pass, native body/head/weapon masks and poses stay intact; first-person hiding,
hand splitting and controller wrist transforms are bypassed. Every skinned
part receives the same horizontal visual-body offset. Hair builds its own
palette, so its draw gets the same offset through native `view_rel`, which is
restored immediately afterward. Third-person placement and eye-view hand
visibility retain their existing behavior. Shadow draws do not provide the
captured skeleton used for jiggle physics.

The floor hook now has its own correct signature. The audit reads the exact
signature passed to `Install` and verifies the shadow-pass global and hair
origin against all four supported TR4/5 DLLs. **563,716 regression checks passed**,
including complete 15/33-joint shadow geometry, masked weapon draws, independent
interpolation/shadow-pass selection, hair alignment/restoration, third-person
placement, zigzag movement and all eight jiggle integration cases. Release/x64
built and deployed with DLL hash verification; INI unchanged. Confirmed in the headset.
[Deployment record](build/shadow-split-deploy/manifest.json).

#### First-person floor shadow alignment (2026-10-05)

**Superseded by the split-shadow correction above:** the initial deployment did
not resolve the reported problem, and its floor hook failed to install. The
following records the original implementation and automated checks.

TR4/5's HD body palette receives a horizontal rendering correction to fit
Lara beneath the first-person camera. The native floor shadow obtains its torso
position separately, so it previously stayed at the uncorrected position and
could appear displaced ahead of her.

The shadow's joint-7 query now receives the same world-space X/Z correction
before `S_PrintShadowHD` samples floor height and builds its footprint. Native
height and floor-conforming geometry are retained. The hook is limited to that
exact caller and uses the body's eligibility checks; camera, muzzle, hit-test,
classic-renderer, NPC and third-person joint queries retain native results.
The full skeleton capture used by jiggle physics is unchanged.

Validation: **549,454 first-person regression checks passed**, including new
body/shadow alignment checks across headings, interpolation fractions, repeated
draws and visible/hidden arms, plus native-result guards. All eight existing
jiggle integration cases and the general self-test passed. Run
`python tools/verify_first_person_shadow.py` to verify the joint caller, hook
prologue and subsequent floor/height queries in all four supported TR4/5 DLLs.
Release/x64 built and deployment hashes matched. Confirmed in the headset.

**A VR mod for Tomb Raider IV–VI Remastered** (`tomb456.exe`, v1.0.2a),
driving an OpenVR runtime. It supports the retail Steam release, the HD
Definitive Patch and the 2026-01-17 build every address here was read out of;
see [Phase 22](#phase-22-retail-and-definitive-edition-builds).

The mod loads into the game, reads the head pose from an OpenVR runtime, and
composes it onto the game camera. Its development phases share one binary and
one set of hooks; settings select optional paths at runtime.

With `FirstPerson=1` (the new default), Y + LT selects first/third person in
gameplay, inventory and title menus; it never doubles as the graphics toggle.
Release and press the chord again to switch back. Selecting first person in a
menu takes effect when normal gameplay resumes. Startup is still third person:
the INI setting enables the feature, not an automatic first-person startup.
Y + RT toggles Classic/Remastered graphics from the title menus in all three
games, including TR6 and `FirstPerson=0`. On Meta Touch, hold Y on the left
controller and press the right trigger. TR6, or `FirstPerson=0`, also retains
the legacy Y + LT hold chord for graphics during gameplay.

Active TR4/5 first person now forces Modern Controls, ported from TR1/3.
The control mode selected on entry is restored when first person exits or is
suspended (including inventory, cutscenes and swimming), when the feature is
disabled, and on shutdown or a game switch. Only the controls bit is owned;
graphics and other flags keep their current values. No INI change is required.
The render-only crouch visibility workaround can still temporarily clear that
bit, without a camera/body state query re-enabling it during the draw.

In first person, LS up moves forward, LS left/right sidesteps, and LS down
backpedals instead of turning Lara to run toward the camera. The dominant stick
axis selects the directional gait. RS turns your view; physical head rotation
also changes your view, and Lara follows during supported ground movement.
R3's D-pad shift remains available. See [Phase 23](#phase-23-tr45-first-person)
for settings, gameplay exceptions and the current motion limitations.

In first person, **press LT while unarmed** to start drawing immediately;
release it and the guns stay equipped. LT never holsters. **Press Y** to
holster; Y keeps its normal Action binding when unarmed. Y+LT still switches
views and Y+RT still switches graphics. Drawing uses the normal weapon animation.

With `FirstPersonMotionGuns=1` in first-person remastered/HD gameplay, **press LT**
to fire the equipped left pistol/Uzi, and **press RT** to fire the right
pistol/Uzi or selected single weapon. Hold either trigger for continuous fire
at the weapon's native rate, or hold both to fire both dual guns. The LT squeeze used to draw cannot also fire the left gun.
Single weapons aim with the right controller. TR5 grappling still
requires native laser targeting and a valid attachment point. For calibration
keys and readiness/fallback rules, see
[Touch motion guns](#experimental-touch-motion-guns-tr4tr5).

TR4 HD sunrays and selected smoke, fire, spray and splash effects are enhanced
by the plugin by default. No New Effects texture installation is needed for
this TR4 enhancement. It retains the game's original artwork; it does not
reproduce the texture pack's redrawn sprites. TR5 and TR6 textures are unchanged.

#### TR1–3 first-person fixes ported on 2026-10-02

These changes apply to **TR4/5**. TR6 has no equivalent first-person/controller
weapon path and keeps its native stereo camera behavior.

- Bullet weapons acquire living targets per controller muzzle without Lara's
  native lock. Direct hit spheres take priority, then the existing 12-degree
  assist; the HK scope stays unassisted. Projectiles keep their native rules.
- Pistol animation can continue firing after native arm lock is lost. LT+RT
  sustains dual fire without holstering, and held RT resumes after tracking loss.
- Fixed/scripted camera handoffs preserve standing-eye calibration and rebase
  it for scripted body turns. Different Lara/level identities invalidate it.
- The rendered torso is fitted beneath the final collision-adjusted camera at
  intermediate physical-turn angles, without changing Lara's collision root.
- Zero health immediately selects the native death camera and restores body
  visibility; loading a living Lara restores first-person eligibility.
- HD body draws retain hidden bone transforms and trim fragments by visible
  skin weight. Shared shoulder/torso vertices no longer collapse at ledges.
  The shader supports TR4/5's 33-slot palettes and clears its mask for later draws.
- Eye clearance permits looking over empty crate/ledge drops while still
  rejecting walls and ceilings. Body dragging retains native ledge safety;
  collision pushback cannot accumulate as false roomscale travel.
- Saved personal hand height is `-0.06985 m`, **3.75 inches below the original
  `0.0254 m` setting**. Other calibration values and factory defaults are retained.

Automated validation: 325,669 production first-person regression checks; the
self-test suite including two-minute dual fire, camera handoffs, physical turns
at five-degree intervals and repeated ledge pushback; and 3,226 OpenGL checks
against 480 compatible shader pairs from the installed `tomb456.exe`.
The native motion-gun audit passes on both PDB and retail TR4/5 DLLs, including
new `AnimatePistols`, world-space `GetSpheres` and active-item dependencies.
These are offline/hidden-context checks, not an in-headset gameplay validation.

Confirmed in the headset: shooting moving bats without a body lock, sustained
LT+RT, tracking loss with RT held, fixed/scripted camera returns, physical
turns, death/reload and crate-edge hangs, releases and jump-offs.

The preceding first-person Release/x64 DLL was installed in
`C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered\`.
That preceding build had SHA-256:
`0679C4D797D1BCBA992A66B49BF0226360A297BF3E7C6F39407CC453EC61AFB5`.
The previous DLL, personal INI and log are backed up in
`build/before-tr123-fixes-20261002-042031/`. The installed INI matches the staged
profile in `build/tr123-fixes-deploy/`; only hand height changed.
The full address audit also passed 806 checks (one unavailable older
`tomb456.exe` build, timestamp `0x68639C21`, was skipped).

#### TR4 code-only effects added on 2026-10-02

The plugin enhances the game's existing TR4 `3115.DDS` sunrays and selected
`EFFECT.DDS` atlas cells in memory as the native loader uploads them. No DDS
files are embedded, copied or changed, and the `NeweefectsTR45` folder is not
needed at runtime. Sunrays use a brighter, slightly warm transfer curve;
smoke, fire, spray and splash use localized brightness gains. Original sprite
shapes remain, so this is an approximation of the supplied pack's appearance,
not a pixel-identical reconstruction of its redrawn artwork.

Settings in `[VR]`, requiring a game restart:

| Setting | Default | Meaning |
|---|---|---|
| `TR4Effects` | `1` | Enable the built-in TR4 enhancement; `0` restores native uploads |
| `TR4SunrayStrength` | `1.0` | Sunray strength, clamped to 0-2; 0 leaves sunrays original |
| `TR4EffectStrength` | `1.0` | Selected atlas-cell strength, clamped to 0-2 |

The native resource resolver gates this on the **game being loaded**, including
switches between titles. The named texture's layer is processed independently
inside shared arrays, across all six native mips. Original texture handles,
sampler state and neighboring layers remain intact. The GPU decodes and
recompresses BC7 in temporary textures during loading, with no per-frame effect
processing. Unsupported uploads retain the native data. Driver compression is
lossy: alpha changes are bounded to 2/255; blocks that exceed that bound, change
fully transparent pixels, introduce light into additive black, or touch an
unselected atlas cell retain their original compressed bytes.

Validation completed:

- Release/x64 build and existing self-test suite passed.
- 202 tests exercise the production loader/update detours, including disabled
  settings, exact filename matching, TR4/5/6 routing, nested loads and native
  calls/results preserved when no GL context is available.
- 14,657,711 hidden OpenGL-context checks on the installed original textures
  passed across all six mips. They verify adjacent-layer and unselected-sprite
  preservation, transparency bounds, additive black, repeated loads, strength
  zero, dimension/layer guards, and restoration of bindings, PBOs and pixel-store
  state. On this NVIDIA driver the total sunray RGB increased 2.088 times; the full
  atlas increased 1.081 times because most cells are intentionally unchanged.
- 25 native-path audit checks passed for stock `0x696B49A7` and installed retail
  `0x68C12FEB`. The older `0x68639C21` executable was unavailable for revalidation;
  its previously established shared code layout is retained with prologue guards.

Commands: `tools/run_tr4_effects_hook_tests.cmd`,
`tools/run_tr4_effects_gl_tests.cmd`, `python tools/verify_tr4_effects.py`, and
`tests/build_selftest.cmd`. These do not launch the game or verify headset
appearance. Still check bright/dark TR4 rooms, visible sunbeams, smoke/flames,
water spray/splashes and a TR4 to TR5 to TR4 switch in the headset. If replacement
textures are already installed and the combined result is too bright, disable
`TR4Effects` for comparison.

The preceding effects-only Release/x64 DLL had SHA-256:
`EB6B1823D99D53F561E039D7FDE56B03EF30946CFE0D35B2EE57EEDA3E6371A2`.
Deployment uses the existing Steam game folder above. Previous DLL, personal INI
and log: `build/before-tr4-effects-20261002-090035/`. Staged files and asset hashes:
`build/tr4-effects-deploy/manifest.json`. Only the three new effect settings were
added to the personal INI; controller calibration, including hand height
`-0.06985 m` (3.75 inches below the original setting), was preserved. Both original
TR4 DDS hashes are unchanged after installation.

#### Unarmed hands visible only when looking down (2026-10-04)

During first-person standing, walking, running, sidestepping and backpedaling,
unarmed arms are hidden from a forward-facing view. Looking down at least
15 degrees reveals the normal animated arms and hands; raising the view to
within 10 degrees of level hides them again. This small hysteresis band avoids
flicker during a downward glance. The rule applies across the entire gait
animation and both classic and HD rendering, including unmasked HD body passes.

Weapon drawing/holding/holstering, busy-hand interactions, climbing/grabbing,
flares and torches retain their existing visibility. The mesh override restores
native visibility when leaving first person and preserves unrelated native
mesh changes. This is a direct arm-visibility rule with no camera calibration
or positioning changes. The earlier idle-only camera capture attempt remains
reverted. Automated coverage checks both games, all ordinary ground gaits,
look-down/forward transitions, HD render passes and native mask restoration.
The user confirmed the hand-visibility rule works; the ensuing jiggle regression
and its correction are recorded below.

The subsequent jiggle regression came from physics classifying the native
palette after hidden arm/head joints had been zeroed. It now classifies and
samples the complete first-person skeleton already used by the skin renderer,
so visibility cannot reject the body or change its physics sample. A matching
joint count is required; other draws keep their native palette. The integration
regression in `tools/dynamic_bones_regression.cpp`, run by
`build\run_first_person_tests.cmd`, reproduces the old hidden-arm failure and
compares every spring state across takeoff and landing with visible/hidden arms
in both games and 15/33-joint layouts. It also checks third-person/attachment
fallback, tracked-hand scope exclusion, shader locking and non-world passes.
Automated tests pass; confirmed in the headset.

#### First-person midjump B reversal (2026-10-04)

Press B during a forward jump or backflip to perform the native midair 180 turn
in first person. The view now follows Lara's actual half-turn, including pending
movement and analog heading, so body-follow cannot undo it on landing. Native
jump timing, velocity, gravity and collision remain in control; the camera
stays upright and physical lean/height calibration is preserved.

The animation observer now includes forward-flip clips 207/210 and backflip 212
alongside ground rolls. Only an actual native 180-degree yaw change rotates the
VR frame; holding B or rendering another frame cannot rotate it again. The
animation whitelist is checked against all 55 installed TR4/TR5 PDP tables with
`python tools/verify_jump_roll.py <game-directory>`. Production-hook tests cover
both games and control schemes, wrapped headings, gravity, landing, held input
and camera/menu/death/water exclusions. Confirmed in the headset.

#### First-person B-roll reversal and floor clearance (2026-10-02)

TR4/5 first-person ground rolls now preserve the native 180-degree turn. The
existing `AnimateLara` hook observes the actual native half-turn while entering,
playing or leaving ground-roll states 45/23, matching the TR1-3 implementation.
Lara turns through her native animation; the plugin rotates the VR heading,
pending movement and analog heading once. Held forward then follows the new
view direction, and the camera's forward offset rotates into that direction.
Physical head orientation and world-space leaning remain continuous relative
to the new view; tracking is not recentered. Repeated render frames cannot
trigger extra turns. Two consecutive rolls restore the original heading.

The ground-roll camera follows the animated head height, so it drops and rises
with Lara's roll. Its horizontal forward offset remains aligned with the new
heading. Roll eye clearance includes a horizontal wall sweep, then floor/ceiling
clearance at the final rendered head position, including physical ducking.
The camera stops descending when it reaches floor clearance and resumes the
animated height as Lara rises; no standing-height lock is applied during rolls.
The 64-unit margin shrinks only when the vertical gap cannot accommodate both
margins. Collision corrections do not move Lara or alter saved eye/HMD
calibration. Other animation states, native third-person rolls, death and
scripted cameras retain their existing behavior; this adds no TR6 first person.

Validation: Release/x64 built successfully; **345,447** production first-person
regression checks passed, including TR4 and TR5, both stabilization settings,
wraparound headings, held-forward input without another input poll, consecutive
rolls, render interpolation, complete drop/rise profiles, physical ducking, slopes, low ceilings,
missing floor samples and camera/menu/death/water exclusions. Native symbol and
disassembly checks confirm both games' roll state IDs and `turn180_effect` yaw
update. The full address audit passed **806** checks (the unavailable older
`0x68639C21` executable was skipped). These are automated checks; confirmed in the headset.

Installed Release/x64 DLL SHA-256:
`8572E3ABD78CE7523962220C0F33F5FB823B0CC4D65E7632E6B491BC08715433`.
Previous DLL, personal INI and log: `build/before-fp-roll-drop-20261002-093737/`.
Deployment manifest: `build/fp-roll-drop-deploy/manifest.json`. The installed INI is
byte-for-byte unchanged, including the hand-height calibration and enabled
TR4 code-only effects. No game textures were replaced.

#### Defaults synchronized with the known-good Steam INI (2026-10-02)

`TombRaiderVR.ini.good` in the Steam game folder is the reference for defaults.
All **139 reference settings** now match in the repository INI, embedded INI
and repaired active Steam INI. Six newer settings absent from the reference
(interaction anchor, movement stabilization and four HK-scope settings) are
retained. The reference file itself is unchanged.

The five corrected template/active-INI values are:

```ini
FirstPersonDriftLog=1
FirstPersonMotionGuns=1
FirstPersonMotionGunGripForwardMetres=0.2032
FirstPersonMotionGunRaiseMetres=-0.06985
FirstPersonMotionGunPitchDegrees=-30
```

C++ fallbacks now agree too, including positional tracking enabled,
`EyeOffsetMode=3` and the first-person feature enabled (startup remains third
person). All 136 numeric/bool fallback fields present in the reference were
compared. Live gun calibration is initialized from those defaults even before
an INI loads; missing pitch keys no longer silently select zero degrees.

Validation: Release/x64 build, the self-test suite and 345,447 first-person
regression checks passed. New self-tests cover startup, empty/missing INIs,
freshly generated defaults, live calibration, explicit user overrides, and
preserving existing INIs. The default-file writer still never overwrites an
existing profile; this task explicitly repairs the active Steam INI.

Installed DLL SHA-256: `ED8935300227B3F1A101173C84C72DA8A7CC9FF2AC64E27D55D83CA5E0D7B329`.
Backup of the previous DLL, active INI, reference INI and log:
`build/before-good-defaults-20261002-162012/`. Deployment hashes: `build/good-defaults-deploy/manifest.json`.
Restart the game to load the corrected profile.

#### Crate/ledge mount torso transition (2026-10-02)

First-person pull-ups and gymnast mounts now retain the hanging arms-only mask
through states 19/54. This prevents the torso flashing into view while the
interaction camera uses the shorter forward anchor for wall clearance.

When the native state becomes grounded before the climbing skeleton has finished
interpolating, the HD body fit accounts for the current animated head offset.
The saved standing camera calibration remains unchanged. Once the head returns
to standing height, the temporary correction releases over 120 ms, allowing
normal running animation to resume. This changes only rendered body translation;
Lara's collision root, camera collision handling and tracked hands remain native
to their existing paths. Leaving gameplay, changing body/level or entering an
unrelated animation clears the transition. The body correction requires the
existing movement-stabilization setting; pull-up visibility applies independently.

Validation: Release/x64 build and **360,299** production first-person regression
checks passed. Coverage includes TR4/5, normal and gymnast pull-up visibility,
anchor offsets 80/100/144, multiple headings and interpolation fractions, a
stale climbing skeleton after the root mounts the crate, preservation of the
standing calibration, and timed release at 30/60/90/144 Hz. Confirmed in the headset.

Installed DLL SHA-256: `E5FC214D0165B4E799626B3454540755715ED77C4D2559EF585204B304D5F0A7`.
Previous DLL, personal INI and log: `build/before-mount-torso-20261002-235537/`.
Deployment manifest: `build/mount-torso-deploy/manifest.json`. The active INI is
unchanged, including `FirstPersonAnchorZ=144` and the known-good hand calibration.

#### Hard-landing camera dip ported from TR1-3 (2026-10-03)

Extended October 8 by [landing-neck tracking](#first-person-landing-neck-tracking-2026-10-08); the original implementation is recorded below.

After a large survivable fall, TR4/5 first person now follows Lara's animated
neck height through the impact kneel and recovery. Native `lara_col_fastfall`
uses standing state 2 with animation 24, so ordinary standing stabilization had
previously suppressed this motion. The exception is specific to that state and
animation. Horizontal centering remains stabilized, subject to existing wall
clearance; the kneeling pose never overwrites saved standing calibration.
Entering first person during the kneel also avoids capturing a crouched height.

The roll floor/ceiling guard now also covers hard landings, including physical
headset ducking. Recovery restores normal standing stabilization. Other landing
and vault animations retain their previous handling, and fatal falls still use
the native death camera. No new setting is required.

Validation: Release/x64 built successfully; **443,948** production first-person
regression checks passed. Landing cases cover TR4/5, stabilization enabled and
disabled, with/without existing calibration, multiple headings/interpolation
fractions, impact/recovery height, physical ducking, floor limits, horizontal
centering, unmodified tracking neutral/root position, ordinary animations and
fatal falls. The state/animation writes and ITEM_INFO animation offset were
verified in stock and retail TR4/5 DLLs (all four available builds).
Confirmed in the headset.

Installed DLL SHA-256: `64F38CB3BF61AAD2D01F38D23A71DF162F5F337A126D92ED7A9D7C87056E17A6`.
Previous DLL, INI and log: `build/before-hard-landing-20261003-012812/`.
Deployment manifest: `build/hard-landing-deploy/manifest.json`. The active INI,
including your camera offset and controller calibration, is unchanged.

#### Sidestep movement safety guards (2026-10-03, initial attempt)

First-person side/back movement now scales only the current grounded horizontal
displacement. It no longer writes boosted or smoothed speed into `ITEM_INFO`:
native TR4/5 gravity animation inherits that speed, allowing a ground movement
boost to leak into a fall. Root correction also checks gravity, current state
and requested state before and after animation, and rejects large displacements
before multiplying them. Jumps, falls, interactions and authored relocations
retain native movement. Native collision still runs after each animation tick.

Validation: Release/x64 build succeeded; **449,178** first-person regression
checks passed. Added coverage includes sustained left/right/back movement,
collision-triggered falls with inherited speed, gravity before state changes,
animation-triggered gravity/jump/interaction transitions and large relocations,
in TR4/5 with stabilization enabled and disabled. Native speed inheritance was
checked in both symbol-bearing game DLLs. Headset testing reported no improvement
for the forward-to-side/back launch; that handoff is addressed below.
Deployment details and the backup location are in
`build/sidestep-fix-deploy/manifest.json`.

#### Forward-to-side/back animation handoff (2026-10-03)

Changing LS direction while Lara was still walking/running forward applied the
new side/back direction and three-times multiplier to the outgoing forward
animation. Its forward collision routine still ran afterward. The previous
tests used fixed animation displacement and did not model this delayed gait
transition.

The movement hook now checks the resulting native animation state: forward
walk/run (0/1), back walk (16), right step (21), or left step (22). Until that
state matches LS intent, the outgoing/stopping animation advances in place.
The new gait starts moving on the tick the native animation actually enters it,
using its own speed. Speed-smoothing history is discarded during the handoff.
This also covers side/back-to-forward and left/right reversals. Physical
room-scale movement, vertical animation and subsequent native collision retain
their existing handling; jump/interaction/airborne exclusions remain in force.

Validation: the new handoff regression failed against the previous source.
After the fix, **462,786** first-person regression checks passed and Release/x64
built successfully. Coverage includes delayed outgoing/stop/new-gait frames,
TR4/5, classic/modern controls, stabilization on/off, multiple headings, wall
pushback, animation progression and vertical motion. The native run-to-stop
and side/back state selection were inspected in both symbol-bearing game DLLs.
Headset testing confirmed that this fixes the launch, with a minor gait-change
delay addressed below. Deployment and backup details:
`build/gait-handoff-deploy/manifest.json`.

#### Responsive sidestep/backstep entry (2026-10-04)

Ordinary side/back direction changes enter the native standing dispatcher
before the simulation tick. This skips the outgoing walk/run/side/back stop
frames, including release/re-press during a pending stop. Native standing
control still checks the destination floor/ceiling and selects the requested
animation. That new animation supplies its own speed and collision routine on
the first tick; the launch-prevention gait check remains intact. Holding an
active gait does not restart it. The [October 5 zigzag fix](#continuous-forwardsidestep-zigzags-2026-10-05)
extends this to forward entry as well.

The shortcut is restricted to known ordinary gait/idle animations. Landings,
step-up/down poses, jumps, interactions, gravity and pending required actions
retain native timing. Missing/invalid animation data uses the previous safe
handoff. Runtime animation-table addresses were checked against AnimateLara
in all four supported TR4/5 binaries; idle frame bounds are read from that table.

Validation: Release/x64 built successfully and **491,550** first-person checks
passed. `tools/verify_ground_gait_entry.py` verified first-tick side/back entry
and bounded native speed in all **40 TR4 + 15 TR5** installed animation tables.
Confirmed in the headset. Deployment and backup:
`build/responsive-sidestep-deploy/manifest.json`.

November 1 correction: a live TR5 VCI capture showed Lara standing in idle 103
with required state 71 (DUCK) still queued after crouching. The blanket required-
state guard disabled immediate gait entry and fast backpedal startup. First person
now permits those ordinary standing gait changes with a queued DUCK when neither
the input nor the physical posture requests crouching. The queue is preserved;
native standing control and collision still decide whether movement is possible.
Actual crouch goals, other required actions, authored transitions and third person
retain their previous behavior. This applies to both TR4 and TR5.

`tools/build_ground_queue_tests.cmd` reproduced the VCI failure before the fix
and passed 5,428 focused checks afterward, including four directions, reversals,
head-relative movement, wall/ceiling rejection and queue preservation. The prior
crouch regression passed 3,226 focused checks, the 55 installed gait tables passed
asset verification, and Release/x64 built successfully. No full self-test or game
DLL execution was used. Confirmed in the headset.

#### Faster backpedal startup (2026-10-04)

Native backward-start animation 41 holds a 2-unit step for 16 frames before
the ordinary 10-unit backward loop. First-person LS back now advances that
command-free startup four animation frames per simulation tick, reducing the
slow entry from roughly half a second to about 0.15–0.2 seconds. The normal
backpedal speed and existing speed smoothing are unchanged. Native animation
and collision still execute once per tick; stored speed is never multiplied.
Release, direction changes, gravity, pending interactions, other animations
and missing/invalid animation data retain their existing handling.

Validation: Release/x64 built successfully; **491,936** first-person checks
passed. Tests cover shortened startup, unchanged loop cadence/top speed,
smoothing on/off, wall collision, release and excluded animations in TR4/5.
All **55** installed animation tables confirm the command-free startup,
native speeds and four-tick transition. Confirmed in the headset.
Deployment and backup: `build/backpedal-start-deploy/manifest.json`.

| | | State |
|---|---|---|
| **Phase 1** | **Mono head tracking** — one image to the monitor, engine projection, nothing submitted to the compositor | The bring-up test. `Mode=mono` |
| **Phase 2** | **Native stereo with 6DOF** — per-eye matrices, double-wide target, positional tracking, compositor submit | Working. `Mode=stereo` |
| **Phase 3** | **UI fixes** — the flat 2D layer placed on a world-locked panel, and video cutscenes made fusable | Working. On by default in stereo |
| **Phase 4** | **FMV fixes** — cutscenes captured offscreen and replayed as real world geometry | Working. On by default in stereo |
| **Phase 5** | **VR controller support** — Touch controllers presented to the game as an Xbox pad | Working. On by default |
| **Phase 6** | **TR6 support** — alternate-eye fallback for Angel of Darkness's offscreen renderer | Working. Used when native stereo is disabled or unavailable |
| **Phase 7** | **Culling fix** — the missing geometry behind Lara, fixed inside the game DLLs | Working. TR4 / TR5 |
| **Phase 8** | **D-pad input** — hold R3 and the left stick becomes a D-pad | Working. On by default |
| **Phase 9** | **Inventory fix** — items no longer stack, by preserving the engine's own projection shear | Working. On by default |
| **Phase 10** | **Decoupled pitch** — the headset owns pitch; the right stick turns only, except when Lara needs vertical swim control | Working. On by default. TR6 swimming confirmed in-headset |
| **Phase 11** | **Ceiling clamp** — caps the tracked head so it cannot rise through low ceilings | Working. On by default |
| **Phase 12** | **Sky fix** — Classic and Remastered sky backgrounds drawn at optical infinity instead of their mesh radius | Implemented. TR4 / TR5 / TR6 |
| **Phase 13** | **Laser sight fix** — the dot and the bullet made to agree, by putting the head centre back on the aim line | Working. On by default |
| **Phase 14** | **Hide vignettes** — the binocular, scope and infra-red overlays stubbed out, keeping the aiming dot | Working. On by default |
| **Phase 15** | **The stick stops displacing you** — the head's offset integrated in world space, so only the headset moves your eye | Working. On by default |
| **Phase 16** | **TR6 Native Stereo Support** — the complete Angel of Darkness scene and postprocess chain rendered once per eye | Working. Confirmed in-headset |
| **Phase 17** | **TR6 Culling** — rooms, props and distant geometry retained independently of the third-person camera | Working. Confirmed in-headset. TR6 only |
| **Phase 18** | **TR6 projected-shadow fix** — character shadow maps kept on their light camera instead of inheriting headset-eye transforms | Working. Confirmed in-headset. TR6 only |
| **Phase 19** | **TR6 effects visibility** — dust particles and street-lamp lighting retained independently of the orbiting right-stick camera | Working. Confirmed in-headset. TR6 only |
| **Phase 20** | **TR6 pickup and scene-object retention** — candy bars, pickups, barrels and props survive preparation and the final paired bounds tests | Built. Awaiting in-headset revalidation. TR6 only |
| **Phase 21** | **TR4/5 chest physics** — TR6's dynamic bones reimplemented: a damped spring driven by Lara's own airborne state, applied per vertex in the HD skinning shader | Working. On by default. TR4 / TR5 |
| **Phase 22** | **Retail and Definitive Edition builds** — every game-DLL address set made per build, so the retail Steam release and the HD Definitive Patch get the DLL-side fixes too | Working. Confirmed in-headset on both ported builds |
| **Phase 23** | **TR4/5 first person** — directional movement, room-scale tracking, camera handoff, eye-room culling, wall clearance, all-weapon Touch tracking and cutscene suspension | Deployed and regression-tested; reported room-culling and earlier dual-gun setup confirmed working. New weapons/cutscene cases need headset testing. Head-aim fallback vertical tilt and motion polish remain open. No TR6 first person |

**Phase 1** is not a lesser version of Phase 2; it is the instrument that makes
Phase 2 debuggable. One image, the engine's own field of view, no compositor —
which isolates the view maths (tracking, handedness, scale) from everything
else. Those are the things hardest to get right and easiest to misdiagnose once
stereo rendering is in the way, and every difficult bug in Phase 2 was diagnosed
by first proving the same thing in Phase 1.

**Phase 2** is where it becomes VR: both eyes rendered natively by the engine,
positional head tracking, and live scale tuning in the headset. The mechanism
— including three plausible implementations that fail in instructive ways — is
in [Phase 2: native stereo with 6DOF](#phase-2-native-stereo-with-6dof).

**Phase 3** fixes the flat layer stereo leaves behind — HUD, menus, subtitles
and pre-rendered video, which double-vision until they are given the frustum
shear the 3D layer gets for free. See
[Phase 3: UI fixes for VR](#phase-3-ui-fixes-for-vr).

**Phase 4** finishes the cutscenes. Phase 3 made them fuse by shifting the
viewport, which is a fake transform; Phase 4 captures each video frame offscreen
and replays it as a real quad, so it keystones and rolls like anything else in
the room. See [Phase 4: FMV fixes](#phase-4-fmv-fixes).

**Phase 5** adds the controllers. The game resolves XInput through a function
pointer, so the Touch controllers can be presented to it as pad 0 with no driver
and no code patching — and the engine adopts the Xbox control scheme and prompts
by itself. See
[Phase 5: VR controller support](#phase-5-vr-controller-support).

**Phase 6** adds the original TR6 fallback. Angel of Darkness renders its scene
into offscreen textures and composites at the end, so per-draw duplication
cannot reach it. Alternate-eye rendering made that pipeline stereo-correct at
half the update rate per eye. See [Phase 6: TR6 support](#phase-6-tr6-support).

**Phase 7** fixes the void behind Lara. The engine only draws rooms its portal
traversal reaches from the game camera, so looking away from it finds nothing —
and the traversal is in the game DLLs, not the exe. See
[Phase 7: culling fix](#phase-7-culling-fix).

**Phase 8** gives the controllers a D-pad they do not physically have, as a
shift layer on R3. See
[Phase 8: D-pad input support](#phase-8-d-pad-input-support).

**Phase 9** unstacks the inventory. The engine lays that screen out through the
projection's shear terms, which Phase 2 was overwriting wholesale. See
[Phase 9: inventory fix](#phase-9-inventory-fix).

**Phase 10** is comfort: the headset already owns pitch, so the right stick is
reduced to yaw and the conflicting second source of vertical rotation goes away.
See [Phase 10: decoupled pitch](#phase-10-decoupled-pitch).

**Phase 11** stops the tracked head rising through low ceilings in tunnels and
crawlspaces, by capping its height rather than moving the camera. See
[Phase 11: ceiling clamp](#phase-11-ceiling-clamp).

**Phase 12** fixes the sky. `DrawSkyHD` in the game DLL already draws the dome
through a matrix it has zeroed the translation of, which is monitor-correct;
the stereo path then adds the per-eye translation back on top, and a dome of
finite mesh radius gets finite stereo depth. See
[Phase 12: sky fix](#phase-12-sky-fix).

**Phase 16** replaces TR6's AER path during normal play. The newly supplied
symbols identify a render-only function around Angel of Darkness's complete
offscreen scene pipeline, so that function can run once for each eye while the
game loop still advances once. See
[Phase 16: TR6 Native Stereo Support](#phase-16-tr6-native-stereo-support).

**Phase 17** addresses TR6's separate culling pipeline. Angel of Darkness was
still discarding rooms and individual room runs according to its third-person
right-stick camera, even though the headset rendered in another direction. The
final path submits every active room and keeps its render runs available to the
VR view. See [Phase 17: TR6 Culling](#phase-17-tr6-culling).

**Phase 18** fixes TR6's projected character shadows. Their depth atlas uses a
light camera, so allowing the generic offscreen stereo injector to treat it as
a player-camera pass distorted Lara's shadow differently for each eye. The
light-camera pass is now isolated while final shadow projection remains stereo.
See [Phase 18: TR6 Projected-Shadow Fix](#phase-18-tr6-projected-shadow-fix).

**Phase 19** fixes TR6's camera-dependent particle and local-light popping.
Room-attached effects had their own primary off-camera flag, emitter-distance
test and local-light bounds test after Phase 17's room geometry was already
accepted. Native stereo now keeps those effect decisions independent of the
orbiting right-stick camera. See
[Phase 19: TR6 Effects Visibility](#phase-19-tr6-effects-visibility).

**Phase 20** fixes small TR6 objects that could still vanish after their room
was retained. The first Parisian Backstreets candy bar exposed two causes:
over-broad Phase 17 room preparation disturbed the engine's object state, and
the final renderer could reject a prepared object at an AABB test before its
later OBB test. The clean fix leaves object preparation stock, forces only the
final room descriptors, and bypasses both bounds stages at five exact
render-only paths. See
[Phase 20: TR6 Pickup and Scene-Object Retention](#phase-20-tr6-pickup-and-scene-object-retention).

**Phase 21** adds chest physics to TR4 and TR5, reimplementing the dynamic
bones TR6 uses. A damped spring driven by Lara's own airborne state bounces her
chest on jumps and landings, and a patch to the HD skinning shader applies it
per vertex, so the back, backpack and shoulders stay still. See
[Phase 21: TR4/5 Physics Update](#phase-21-tr45-physics-update).

**Phase 22** makes the mod work on the builds people actually have. Everything
before it was reverse engineered against the one build that ships private PDBs,
and on the retail Steam release or the HD Definitive Patch every hook that lives
in a game DLL recognised no timestamp and switched itself off. The address
tables are now per build, ported structurally from the symbolised binaries and
checked against the shipped ones. See
[Phase 22: Retail and Definitive Edition Builds](#phase-22-retail-and-definitive-edition-builds).

**Phase 23** ports first person from TR1–3 to TR4/5, including its movement,
head/body alignment, aiming and room-scale behavior. It also records the TR5
vehicle-field regression, the first-to-third-person translation fix, the
headset-confirmed room-culling fix and remaining aiming and motion gaps. See
also the all-weapon motion controls, wrist/muzzle fixes, hands-only visibility,
trigger/equip fixes, calibration hotkeys and restored cutscene suspension in
[Phase 23: TR4/5 First Person](#phase-23-tr45-first-person).

**The repository's `TombRaiderVR.ini` is the configuration template.** The DLL
embeds it through `src/DefaultIni.h`, and the mod writes
`TombRaiderVR.ini` beside itself on first launch — ready to play, with
`Mode=stereo`, `EyeOffsetMode=3`, and every option from every phase documented
in place. The write is `CREATE_NEW`, so an existing file is never overwritten
and tuned settings are safe. To reset to defaults, back up or rename the installed
INI and relaunch. Updating the DLL does not add keys to an existing INI; merge
new settings into its `[VR]` section to retain your tuning.

The renderer was reverse-engineered from the shipped binary and its PDB. Every
address in `src/Engine.h` was read out of Ghidra and re-verified against the
decompiler before being written down. `docs/engine-map.html` is the full map of
how the renderer works and why the hooks sit where they do; `trace.txt` is the
session that produced it, summarised in
[Where this came from: the Ghidra trace](#where-this-came-from-the-ghidra-trace).

---

### Phase 1: what mono mode actually does

`Mode=mono` in `TombRaiderVR.ini`:

- **No stereo target, no `FBO_default` redirection, no GL objects created at
  all.** Mono allocates nothing on the GPU; it only needs poses.
- **No draw duplication.** Each draw is issued once, as the game intended.
- **No compositor submission.** OpenVR is initialised as a **Background** app,
  so SteamVR only has to be running and tracking — the game never becomes the VR
  scene application, and the runtime never waits on a frame from it.
- **The engine keeps its own projection.** Field of view is untouched, so
  anything that looks wrong is the view maths and nothing else.

The head pose is folded in at the one place every uniform reaches the GPU:

```
finalView = eyeView * gameView      (both row-major 3x4 affines)
```

`eyeView` is the centred head pose converted into engine space — OpenVR's Y-up
metres become TR's Y-down world units — with no per-eye offset, because there is
only one image and shifting it by half an IPD would just move the whole picture.

Mono also injects on **every** world-space pass rather than only
backbuffer-targeted ones. That is deliberate: the engine's frame graph is not
fully traced, and if the scene renders offscreen before compositing, a
backbuffer-only gate would produce no head-tracking at all and tell you nothing
about why.

`PositionalTracking=0` is the shipped default and the safe first test: the
translation column of the head pose is zeroed, so the camera can pivot but can
never be displaced. A wrong `WorldUnitsPerMetre` cannot put you inside a wall.
Turn positional on once looking around behaves.

`SeatedOrigin=1` matters more than it looks. Standing space is absolute room
coordinates: a head 1.6 m off the floor is ~680 TR units of camera offset at 423
units/metre, applied before the player has moved at all.

---

### Installing

Copy three files into the game folder, next to `tomb456.exe`:

| File | From |
|---|---|
| `winmm.dll` | `build\x64\Release\winmm.dll` (the proxy) |
| `TombRaiderVR.dll` | `build\x64\Release\` |
| `openvr_api.dll` | `SteamVR\bin\win64\openvr_api.dll` |

`TombRaiderVR.ini` is not copied — the mod writes it there itself on first
launch.

Then launch the game normally — from Steam, from a shortcut, however you like.
No injector. Put the headset on and load an actual level; a menu is not a test.

To uninstall, delete `winmm.dll`.

If OpenVR is unavailable or no headset is present, every detour early-outs and
the game runs exactly as it would without the mod. Two logs are written beside
the DLL: `TombRaiderVR-proxy.log` (did the shim load?) and `TombRaiderVR.log`
(everything else).

#### Reading the log

```
config: mode=MONO head-tracking ...
vr: initialised as a Background app
vr: head pose ACQUIRED
present: MONO head-tracking active (no stereo target, no submit)
inject: MONO -- view only, engine projection untouched
vr: head @ x=+0.031 y=+1.612 z=-0.204 m  (fwd -0.02 -0.11 -0.99)
```

The `head @` line prints every 120 frames. **If those numbers do not change when
you move, the problem is tracking, not the injection** — which is the one
distinction that is otherwise painful to make.

| Symptom | Try |
|---|---|
| View does not move at all | Check for `head pose ACQUIRED`; check the `head @` numbers change |
| Looking up looks down | `FlipViewY` |
| Turning your head turns the wrong way | `FlipViewY` (it conjugates rotation, not just translation) |
| World feels giant / tiny (positional on) | `WorldUnitsPerMetre` |

`WorldUnitsPerMetre` defaults to **423** — Lara is ~762 TR units tall and reads
as roughly 1.8 m. Raise it to shrink the world.

Almost every "it looks wrong" is one of two sign conventions, which is why they
are ini toggles rather than a recompile. The engine renders **Y-flipped**
(`ogl_setPerspAngles` writes `e11 = -1/tanY`, and `ogl_setScissor` flips Y
against `gTargetHeight`) and TR world space is **Y-down**, while OpenVR is Y-up
in metres. That is two independent flips.

#### OpenVR comes up on the first frame, not at load

`DllMain` starts a thread that installs the hooks and returns; OpenVR
initialisation happens inside `ogl_present` and retries every 120 frames, up to
ten times. So SteamVR can be started *after* the game, and a runtime that is
still coming up gets another chance instead of losing the session.

If a **Background** init fails with `VRInitError_Init_NoServerForBackgroundApp`,
the mod retries as an **Overlay** app. Background apps deliberately will not
start SteamVR — they attach to a server that is already running — whereas an
Overlay app will bring the runtime up and still does not own the scene.

---

### What it hooks

Six inline hooks, all installed together — all-or-nothing. In Phase 1 three are
active and the rest sit inert.

| Function | RVA | Role |
|---|---|---|
| `vid_setPass` | `0x0000C4C0` | **Phase 1.** Classifies each pass as world-space or 2D |
| `validate_draw` | `0x00011CC0` | **Phase 1.** Composes the head pose into the view matrix |
| `ogl_present` | `0x00012600` | **Phase 1.** Frame boundary; samples the next head pose |
| `ogl_draw` | `0x00012BD0` | Phase 2 — per-eye duplication |
| `ogl_drawVB` | `0x00012CF0` | Phase 2 — the other draw path |
| `fmvShow` | `0x00011350` | Phase 6 — an exact "a video is on screen now" signal, which TR6 needs to tell its cutscenes from its scene composite |

More hooks land **outside the exe**, in `tomb4.dll` / `tomb5.dll`. They are
installed lazily, because the game DLLs load after the mod does. `PrintRoomsList`
and `S_GetObjectBounds` are what [Phase 7](#phase-7-culling-fix) uses to extend
the visible set; `DrawSkyHD` is what [Phase 12](#phase-12-sky-fix) uses to mark
Remastered sky draws so stereo can put the dome at optical infinity. Classic
`SkyDrawPhase` and TR6's dedicated sky-mesh hook cover the other paths. Sky handling is
independent of `PortalCulling` — it installs whenever `SkyAtInfinity=1`.

`validate_draw` is the single choke point where every uniform reaches the GPU,
which makes it the right place to substitute matrices. The substitution is
snapshot → write → let the original upload → restore, so the engine never
observes it and the next pass composes from pristine state rather than
compounding. The upload is forced by hand (`vid_state.consts |= kView`), because
the engine's own dirty bit is set on a *pointer* comparison in `vid_setPass` —
writing new contents into the same `mView_packed` would not trip it.

`vid_setPass` is the only thing in the engine that distinguishes "3D scene" from
"HUD". It decides per pass whether `vid_state.proj` points at `mProj[0]` (the 2D
ortho layer: logos, menus, subtitles, fades) or `mProj[1]` (world space). Reading
that pointer *after* the original runs is the only correct way to classify a
pass — several cases never assign `proj` at all and inherit the previous pass's
value, so a static table of shader ids would get the sticky ones wrong.

#### Frame-graph tracer

`TraceFrames` plus `TraceKey` (F10 by default) log every render-target
transition and the world-space vs 2D draw counts against each. No extra hook is
needed — `validate_draw` already runs before every draw. Set `TraceFrames=2`,
get into **actual gameplay** (a menu frame has a handful of draws, gameplay has
hundreds, and the log says so if it looks like a menu), then press the key.

This is what answers the question Phase 2 depends on: where is the 3D scene
actually drawn? It is a Phase 1 tool for Phase 2's benefit.

---

### How the loader hook works

`tomb456.exe` statically imports `WINMM.dll` and uses exactly ten functions from
it (`timeGetTime`, `timeBeginPeriod`, `timeEndPeriod`, `timeGetDevCaps`, and six
`waveOut*`). A `winmm.dll` in the application directory is found before
System32's, so the loader maps ours and the game's own import table pulls us in
before it executes an instruction.

The proxy forwards all ten to the real winmm and side-loads `TombRaiderVR.dll`.

**The proxy exports all 180 winmm functions, not just those ten.** This is not
thoroughness for its own sake — a partial proxy is a real bug. The proxy takes
over the base name `winmm.dll` for the *whole process*, and the loader binds
every later module's winmm imports against it. SteamVR's `vrclient_x64.dll`
imports `timeSetEvent` and `timeKillEvent`; with those missing the import bind
failed, `LoadLibrary(vrclient_x64.dll)` was rejected, and OpenVR reported
`VRInitError_Init_VRClientDLLNotFound (102)` — which looks exactly like a broken
SteamVR install and sent the first round of debugging in the wrong direction.

The ten the game uses are real thunks (so the proxy's own init runs off them);
the other 170 are PE forwarders generated by `tools\gen_winmm_forwards.ps1`.
`tools\proxyvrtest.cpp` is the regression test: it loads the proxy first, exactly
as the game's import table does, then asks OpenVR to start.

**Why the thunks do not use PE export forwarders.** The tidy-looking version is
`#pragma comment(linker, "/export:timeGetTime=winmm.timeGetTime")`, but that is
circular: the loader resolves the `winmm` in the forwarder string by the normal
search order, finds *this* DLL first, and forwards to itself. The usual fix bakes
an absolute path into the forwarder string, which hardcodes `C:\Windows`.
Instead the proxy loads the real winmm by explicit path from
`GetSystemDirectory()` and thunks through function pointers — no hardcoded path,
no circularity, and it can be stepped through in a debugger.

The residual worry was that the loader also keys modules by base name, so a DLL
called `winmm.dll` asking for System32's `winmm.dll` might get handed back its
own handle and recurse to a stack overflow. `tests\proxytest.cpp` checks exactly
that: it confirms `timeGetTime` agrees with `GetTickCount` to within a few ms
(so the real winmm really was reached) and that **two** distinct `winmm.dll`
modules end up mapped. Loading by absolute path does not collide.

```
tests\build_proxytest.cmd
```

One ordering note: the proxy loads the mod lazily on the first forwarded call,
deliberately, because `LoadLibrary` under the loader lock is a documented
deadlock risk. In practice the game calls `timeBeginPeriod` during early startup,
long before the render loop, so hooks are installed well before anything draws.

---

### Building

Requires Visual Studio 2019 or newer with the C++ desktop workload. The project
uses `$(DefaultPlatformToolset)`, so it builds on whatever toolset is installed.

```
powershell -ExecutionPolicy Bypass -File tools\fetch_openvr.ps1
msbuild TombRaiderVR.sln /p:Configuration=Release /p:Platform=x64
```

Output: `build\x64\Release\TombRaiderVR.dll` and `build\x64\Release\winmm.dll`.

Only the OpenVR **headers** are needed to build. `openvr_api.dll` is resolved
with `LoadLibrary` at runtime, so the DLL has no static import on the runtime and
loads cleanly when no headset is attached. Verified imports: `OPENGL32.dll` and
`KERNEL32.dll`, nothing else — the CRT is linked statically so there is no
redistributable dependency inside a process we do not control.

#### Self-test

```
tests\build_selftest.cmd
```

Checks the inline hook end to end (install, detour, trampoline, prologue-mismatch
rejection, clean removal) and the matrix maths. The load-bearing assertion is
that a **symmetric** OpenVR frustum reproduces `ogl_setPerspAngles` byte for
byte, so the only difference between our projection and the engine's own is the
asymmetry VR asks for.

#### Diagnosing OpenVR: vrprobe

`tools\build_vrprobe.cmd` builds `vrprobe.exe`. Drop it in the game folder and
run it. It asks OpenVR exactly what the mod asks, in a plain x64 process, and
prints every answer — so it separates "OpenVR is unhealthy here" from "the mod
is broken" without launching the game.

```
cheap checks (these are advisory, not verdicts):
  VR_IsRuntimeInstalled              yes
  VR_IsHmdPresent                    yes

Background app (what mono mode asks for first):
  VR_InitInternal(Background)        OK
    IVRSystem                        OK (IVRSystem_026)

  sampling head pose for 3 seconds -- move the headset:
    valid  pos +0.512 -0.729 -0.361   fwd -0.80 +0.02 -0.60
```

**Move the headset while it samples.** A valid but frozen pose means the headset
is stationary or asleep, which looks exactly like "head-tracking is broken" from
inside the game.

The two cheap checks are labelled advisory on purpose. `VR_IsHmdPresent` is a
lightweight config probe that returns false in situations where init would in
fact succeed — a headset in standby being the usual one. An earlier version of
this mod treated it as a hard gate and refused to start on it, which threw away
the real `EVRInitError`. It no longer gates on either check; it attempts
initialisation and reports the runtime's own error symbol and description.

---

### Phase 2: native stereo with 6DOF

`Mode=stereo` turns on the rest of the code: per-eye matrices, real positional
tracking, and compositor submission. Both eyes are rendered natively by the
engine — no reprojection, no depth-buffer trickery, no shader edits.

Getting depth to actually appear took four attempts at one question — *where
does the per-eye transform go?* — and the three that failed are documented here
because each one fails in a way that looks like something else.

#### Why the obvious answer is wrong

The natural place for a per-eye offset is the view matrix. It does not work,
and the reason is specific: of the engine's **125 vertex shaders, 38 transform
position as `dot(uViewMatrix[i].xyz, p.xyz)`** — rotation only. They never read
the translation column at all; for those passes the camera offset is baked into
`uModelMatrix` on the CPU beforehand.

So a per-eye translation written into `uViewMatrix` is simply invisible to 38
of the 125 shader paths. The symptoms are misleading:

- no parallax, so everything sits at infinity — which reads as **oversized**,
  not as flat
- `IpdScale` and `WorldUnitsPerMetre` appear inert
- a per-eye **rotation** was always visible, because rotation-only shaders do
  honour the rotation — which is why a 20° yaw test passed while every
  translation test failed

That last point is what kept the bug alive: the view matrix demonstrably drove
rendering, so the injection point looked correct.

All three earlier placements fail, each differently:

| Mode | Where the translation goes | Why it fails |
|---|---|---|
| `EyeOffsetMode=0` | `uViewMatrix` translation column | Invisible to the 38 rotation-only shaders (above) |
| `EyeOffsetMode=1` | `uModelMatrix` translation column | Skinned geometry is transformed by `uJoints[72*3]`, not `uModelMatrix`, so characters do not move with the world and float outside the map |
| `EyeOffsetMode=2` | `uProjMatrix`, post-multiplied by `translate(d)` | Correct depth and working scale keys, but the world **swims when you rotate your head** |

Mode 2's swim is worth understanding, because it is the trap one level below the
first. The view-space delta it applies is `d = (R_e − I)·t_g + t_e`. The game's
own view translation `t_g` is on the order of **82,000 world units**, so any head
rotation at all makes the first term thousands of units and the world slides
away underneath you. Chasing individual transform paths is a losing game.

#### The fix: fold the whole eye transform into the projection

`EyeOffsetMode=3` leaves the view matrix **completely untouched** and composes
the per-eye transform into the projection instead:

```
clip = P · (R_e·v + t_e) = (P · E) · v        E = [ R_e | t_e ]
```

One multiply, rotation and translation together, applied to the one matrix
nothing in the engine can bypass — every one of the 125 shaders ends with
`uProjMatrix * vec4(viewpos, 1.0)`, skinned geometry included.

It is correct for **both** shader families by construction, and the proof is why
leaving the view matrix alone matters so much. With the game's own view matrix
in place:

- the full-dot shaders compute `R_g·w + t_g`
- the rotation-only shaders compute `R_g·p`, where the CPU already gave them
  `p = w + R_gᵀ·t_g`

which is the same `R_g·w + t_g`. **The two families agree exactly — and only
diverge once the view matrix is modified.** So don't modify it.

Mode 2's blow-up cannot happen here either: `E` is a metres-scale transform, so
there is no `t_g`-sized term to amplify.

In `validate_draw` this is a column-major `P · E` with `E`'s bottom row taken as
`(0,0,0,1)`, which is why column 3 picks up `P`'s own column 3. The `kProj`
dirty bit is forced by hand; `kView` deliberately is **not**, because in mode 3
nothing writes to the view matrix at all. `P` is restored after the original
uploads, so the engine never observes the substitution.

#### 6DOF

Positional tracking is now honoured in stereo, not just mono. It previously
applied only on the mono path, which meant `PositionalTracking=0` silently did
nothing once stereo was on — the head's translation went through regardless.
Both modes now zero it in the same place.

The full per-eye chain, in order:

1. **Head pose** from `WaitGetPoses`, inverted to tracking→head.
2. **Translation dropped** if `PositionalTracking=0` — a pure pivot about the
   game camera, so a wrong world scale cannot push you through the floor.
3. **Eye offset** — `eyeFromHead` from `GetEyeToHeadTransform`, with `IpdScale`
   applied to its translation only.
4. `eye ← head ← tracking` composed in OpenVR's own convention.
5. **Into engine space** — OpenVR's Y-up metres to TR's Y-down world units:
   Y-flip if `FlipViewY`, then × `WorldUnitsPerMetre`.

`SeatedOrigin=1` remains the default, and matters as much in stereo as in mono:
standing space is absolute room coordinates, so a head 1.6 m off the floor is
~680 TR units of offset before you have moved.

The eye-to-head offset is the entire source of stereo separation, so it is
logged at init and a zero one is called out explicitly — otherwise a headset
reporting no IPD looks exactly like a world-scale problem:

```
vr: eye 0 eyeToHead offset = (-0.0320, +0.0000, +0.0000) m
vr: WARNING eye 1 has a ZERO eye-to-head offset -- there will be no stereo
    separation regardless of WorldUnitsPerMetre
```

#### Live tuning: scale and IPD are separate controls

Scale is a perceptual judgement, so it is adjustable **in the headset** rather
than through an edit–rebuild–relaunch cycle. Every change is logged in a form
you can paste straight back into the ini.

| Key | Effect |
|---|---|
| numpad `+` | Raise `WorldUnitsPerMetre` — **smaller** world, **stronger** depth |
| numpad `−` | Lower it — bigger world, weaker depth |
| numpad `*` / `/` | `IpdScale` up / down |
| numpad `0` | Reset both to the ini values |

The two do different things, and confusing them wastes time:

- **`WorldUnitsPerMetre`** is the physically honest control. Apparent size and
  stereo depth are the same quantity — your IPD is fixed, so a world rendered
  too large leaves the eye separation proportionally too small, which reads as
  "enormous" *and* "no depth" simultaneously. One number fixes both.
- **`IpdScale`** is the cheat: it stretches eye separation without changing
  world size. Reach for it only when the scale feels right but depth still
  reads flat. `1.0` is physically honest.

Steps are multiplicative (`ScaleStep=1.25`, so three presses roughly double).
5% steps proved useless — scale differences only become obvious around 2×.
Values are clamped to 16–8192 units/m and 0.1–10× IPD. The log line reports the
resulting eye separation in world units for a 64 mm IPD, which is the number
worth sanity-checking:

```
tuning [world scale]: WorldUnitsPerMetre=528.8  IpdScale=1.000
                      (eye separation ~33.8 world units for a 64 mm IPD)
```

#### Per-eye projection: separating shear from parallax

Two independent things make the eyes differ, and only one of them is depth:

- **parallax** — the ±13.4-unit view offset. This *is* depth.
- **shear** — `proj[8] = ∓0.2425`, the asymmetric frustum. A constant sideways
  shift carrying **no depth at all**.

Confirming that the two halves *differ* proves nothing, because the shear alone
is enough to cause that. `PerEyeProjection` isolates them:

| Value | Frustum | Use |
|---|---|---|
| `0` | The engine's own projection | **Not a clean control** — it also drops the HMD field of view and feeds a 1.78-aspect frustum into a 0.93-aspect viewport, changing two things at once |
| `1` | The HMD's true asymmetric frustum | Correct, and the default |
| `2` | HMD field of view, symmetrised — same total extent per axis, shear forced to zero | The clean single-variable test: FOV and aspect stay exactly as in mode 1 |

Mode 2 exists because of a specific failure. The shear contributes a **constant
disparity** — the pedestal — of `(r+l)/(r−l)`, which for this HMD is 0.485 NDC,
about **326 px**. The headset optics are meant to cancel it exactly. The actual
depth cue riding on top is only ~32 px at 2000 units. If that cancellation is
not happening, the eyes converge on the pedestal and the scene collapses to one
plane: flat, oversized, and immune to `IpdScale`.

Symmetrising averages the tangent magnitudes, which preserves `(r−l)` and
`(b−t)` exactly — so scale and aspect are untouched and the shear is the only
variable that moved.

`PerEyeView=0` is the mirror-image test: keep the shear, drop the parallax. If
the halves still differ with it off, the difference was never parallax.

#### Live pass classification

The world/2D test now reads `vid_state.proj` **at draw time** rather than
trusting the flag cached by the `vid_setPass` hook. `vid_setPass` configures a
pass once and many draws follow, and anything that repoints `vid_state.proj` in
between — `vid_setOrtho3D` does exactly that — leaves the cached flag stale. The
pointer in `vid_state` at the moment of the draw is the actual truth about which
matrix is about to be uploaded.

Disagreements between the live and cached classification are counted and
reported. A histogram of every distinct `proj` pointer seen at draw time is
logged too, because the test assumes `proj` is only ever `&mProj[0]` or
`&mProj[1]` — if the engine points it somewhere else during gameplay, every
draw silently classifies as 2D and no per-eye matrices are applied anywhere:

```
proj pointers: mProj[0](ortho)=00000001..  mProj[1](persp)=00000001..
  proj=00000001..  draws=12043    perspective/world
  proj=00000001..  draws=1881     ortho/2D
```

An `UNRECOGNISED` row there is the explanation for a scene with no depth.

#### Instrumentation: proving where stereo breaks

Most of Phase 2's new code is measurement, because "the headset shows mono" has
about six possible causes and they are indistinguishable from the outside. The
checks form a ladder from our own memory out to the pixels, and each one
isolates the stage below it.

**1. Did our write land?** The injection logs the packed view translation read
straight back out of engine memory (floats 3, 7, 11 of `mView_packed`), plus
the `uViewMatrix` uniform location from `shaders[].uid[1]`.

**2. Is the separation non-zero?** Each eye is logged exactly once, then the
distance between them is reported. Identical translations mean both eyes render
the same view and no scale setting can help:

```
inject: SEPARATION between eyes = 26.83 world units (dx=26.83 dy=0.00 dz=0.00)
```

**3. Did the GPU receive it?** An in-memory write is not an upload —
`validate_draw` only uploads when `consts` has the dirty bit set *and*
`shaders[].uid[1] >= 0`. `glGetUniformfv` asks the GPU what it actually holds,
per eye. This is the load-bearing check: if the two match, the matrices never
reached the shader; if they differ, the fault is downstream in viewport, target
or submit. It is re-armed every report window rather than latched once, so it
tracks live tuning changes instead of only ever sampling frame 1.
`glGetUniformfv` forces a pipeline sync, so it runs twice per 1800 frames and no
more. A driver that does not export it loses the diagnostic, not stereo.

**4. Are the two halves actually different pixels?** `CompareHalves` samples a
5×5 interior grid from each half of the eye target with `glReadPixels` and
counts how many differ by more than a small threshold. It runs before `Submit`
and the clear, on the frame just rendered. Correct stereo at any sane IPD moves
most of those samples; identical halves move none.

**5. Do the halves map to the right eyes?** `EyeMarkers=1` burns a red bar into
the left half and a blue bar into the right, in the same place in each:

| What you see | What it means |
|---|---|
| Red in left eye, blue in right | Halves map to eyes correctly |
| Both bars in both eyes | Submit bounds are being ignored |
| The same colour in both eyes | Both eyes are getting the same half |
| No bars at all | What you are looking at is not this texture |

**6. Does the view matrix drive rendering at all?** `DebugEyeYawDegrees=20`
swings the right eye's view by an angle that cannot be subtle or misjudged. If
the halves stay identical under that, the injection point itself is wrong
however correct it reads.

**The health report** ties these together every 1800 frames, in deltas:

```
stereo health @frame 5400: world draws=14203  duplicated=7104
  injected eye0=7101 eye1=7101  (99% of world draws got per-eye matrices)
  offscreen-skipped=0  classify-mismatch=0
verify: uViewMatrix ON GPU  eye0=(...) eye1=(...)  separation=26.83 world units
halves: 23 of 25 sampled pixels differ between the left and right halves
```

Two deliberate choices in that report, both of which were bugs first:

- **Deltas, not totals.** A one-shot report at frame 300 only ever sampled the
  menus, where almost everything legitimately is 2D. It read "2 injections out
  of 725 draws" and looked like a serious bug when it was a title screen.
- **The denominator is total world draws, not duplications.** Dividing
  injections by duplications reads 100% by construction — both are gated on the
  same condition, so it could never detect the failure it was warning about.

#### How the frame is rendered

Each draw is issued twice into the two halves of one double-wide render target,
with different matrices and a different viewport. The scene is not re-run. That
matters because the engine creates a **GL 3.2 Core** context and ships **202
shader pairs**: `GL_OVR_multiview2` would mean editing 404 GLSL sources and
would still need driver support on a 3.2 core context. Duplicating draws needs
zero shader changes.

`validate_draw` cannot issue a draw — its two callers do, immediately after it
returns — so per-eye duplication happens one level up in `ogl_draw` /
`ogl_drawVB`. The engine's `FBO_default` global is overwritten with our eye FBO,
so every "return to the backbuffer" inside `ogl_setRenderTarget` lands in the
stereo target without hooking that function at all. Both halves go to the
compositor as one texture split by UV bounds.

#### Where this came from: the Ghidra trace

`trace.txt` is the captured reverse-engineering session that produced
`src/Engine.h`, run against the shipped `tomb456.exe` with its PDB. Five
functions were traced end to end — `validate_draw`, `vid_setViewMatrix` +
`ogl_setPerspAngles`, `ogl_setRenderTarget`, `init_ogl`, and `vid_setPass` —
and nearly every design decision above traces back to something in it.

**The headline: there is no camera object.** The database holds 1611 structs and
not one is a `Camera` or `Frustum`. Camera state is flat globals plus a
dirty-flag bitmask, centred on `RenderState` @ `vid_state` (240 bytes, 29
members) with `shader` at +16, `consts` at +96, and the four matrix pointers
`proj`/`view`/`shadow`/`model` at +104/+112/+120/+144.

**The trap that shaped everything: the view matrix is not uploaded via
`glUniformMatrix4fv`.** That symbol is a function pointer with only three xrefs
in the whole binary, and `validate_draw` holds the only two call sites. Inside
it:

```c
if ((consts & 1)       && uid[0] >= 0) glUniformMatrix4fv(uid[0], 1, 0, proj);
if ((consts & 2)       && uid[1] >= 0) glUniform4fv      (uid[1], 4,    view);   // ←
if ((consts & 4)       && uid[2] >= 0) glUniformMatrix4fv(uid[2], 6, 0, shadow);
if ((consts & 0x10000) && uid[5] >= 0) glUniform4fv      (uid[5], 4,    model);  // ←
```

View and model go up as 4×`vec4` through `glUniform4fv`; only projection and
shadow use `glUniformMatrix4fv`. Hooking `glUniformMatrix4fv` — the obvious
move, and the literal thing that was asked for — would have caught projection
and missed the view matrix entirely. `init_ogl`'s extracted GLSL confirms it is
by design rather than a decompiler artifact: `uniform vec4 uViewMatrix[4]` and
`uniform vec4 uModelMatrix[4]`, against `uniform mat4 uProjMatrix`.

That single fact is why per-eye stereo needs no shader changes at all: a plain
`vec4[4]` uniform can simply be overwritten per eye. The trace stopped there,
and its conclusion was optimistic — it extracted the uniform *interface* rather
than reading the 202 shader bodies, so the 38 rotation-only consumers of that
uniform went unnoticed until the depth bug forced a look at the GLSL itself.

##### What each trace established, and what it decided

| Finding | Where | What it decided in Phase 2 |
|---|---|---|
| `uViewMatrix` / `uModelMatrix` are `vec4[4]`; `uProjMatrix` is the only `mat4` every shader ends with | `init_ogl` GLSL | Draw duplication over `GL_OVR_multiview2`; and ultimately `EyeOffsetMode=3`, which targets the one matrix nothing bypasses |
| `uniform vec4 uJoints[72*3]` — skinned geometry has its own transform path | `init_ogl` GLSL | Why `EyeOffsetMode=1` (model matrix) leaves characters floating outside the map |
| `consts` dirty bits: `1`=proj, `2`=view, `4`=shadow, `0x10000`=model, `0x1000000`=joints; a shader switch forces `0xff07bf` | `validate_draw` | Which bits to force by hand after substituting a matrix |
| The proj dirty bit is a **pointer** comparison (`vid_state_prev.proj != vid_state.proj`) | `vid_setPass` | Why new contents in the same `mProj[1]` never trip it, so `kProj` is set manually |
| `vid_setPass`'s 202-case switch points `proj` at `mProj[0]` (ortho/2D) or `mProj[1]` (perspective/world) per pass | `vid_setPass` | The world-vs-HUD signal the whole injection gate is built on |
| Nine cases (`0x3F`, `0x40`, `0x48`, `0xC0`, `0xC1`, `0xC4`–`0xC7`) never assign `proj` and inherit the previous pass's pointer | `vid_setPass` | Why classification reads the live pointer instead of a static shader-id table |
| Every render target is a layered 2D array texture — `glFramebufferTextureLayer` + `GL_TEXTURE_2D_ARRAY`, `color_index` is the layer | `ogl_setRenderTarget` | Per-eye targets need no new plumbing; the engine already renders to layered targets natively |
| Exactly one `FBO_custom` exists, and every target change re-attaches colour + depth and runs a full `glCheckFramebufferStatus` | `ogl_setRenderTarget` | Why Phase 2 allocates its own FBO rather than fighting for attachments |
| `FBO_default` is latched from `GL_FRAMEBUFFER_BINDING` at init | `init_ogl` | The redirection trick: overwrite that global and every "return to backbuffer" lands in the eye target, with no hook on `ogl_setRenderTarget` |
| **Scissor test is globally enabled at init** | `init_ogl` | Per-eye viewport must set scissor too, or geometry clips across the eye boundary |
| `glCheckFramebufferStatus`'s return value is discarded — no branch, no log | `ogl_setRenderTarget` | A bad layer index fails silently, so a black screen is a plausible symptom of an unrelated mistake |
| Depth is `GL_DEPTH_ATTACHMENT` only, never depth-stencil | `ogl_setRenderTarget` | The eye target matches — no stencil |
| GL 3.2 Core, 202 `shader_init` calls, 404 GLSL sources, all `#version 150` | `init_ogl` | The multiview cost estimate: 404 files to edit, plus driver support on a core context |
| A shader id above 201 skips all configuration, and `validate_draw` then indexes `shaders[]` out of bounds | `vid_setPass` | The out-of-range warning in the `vid_setPass` detour |

##### The view and projection setters

`vid_setViewMatrix` takes a 3×4 **integer** matrix — TR's classic 16384 = 1.0
fixed point — scales rotation by 1/16384, passes translation through raw as
world units, and negates Z for the handedness flip into GL convention. It writes
two separate globals: `mView` (rotation only, a different consumer) and
`mView_packed`, which carries rotation plus translation at float indices 3, 7
and 11. That transposed, row-vector layout is exactly what a `vec4[4]` uniform
uploaded without a transpose flag wants — and indices 3/7/11 are the ones the
Phase 2 in-memory readback prints.

`ogl_setPerspAngles` builds a **symmetric** frustum by construction: it writes
`e00 = 1/tanX`, `e11 = -1/tanY`, and explicitly zeroes the shear terms `e02` and
`e12`. The self-test's load-bearing assertion — that a symmetric OpenVR frustum
reproduces this function byte for byte — comes straight from this trace.
`vid_setPerspOffset` does nothing *but* set those two shear terms, so the engine
already exposes an asymmetric-frustum lever as an API entry point.

Neither has a single call xref. Both are address-taken into the `app` struct @
`0x1405833E0` by `vidInit` / `init_ogl`, and the real call path is
**game DLL → `app.<fn>` vtable → setter → `consts` bit → `validate_draw`
uploads**.

##### The road not taken

The trace's own suggestion was to inject at that vtable — swap `app.setViewMatrix`
and `app.setPerspOffset` for per-eye control without touching the GL layer. It
is a clean idea and Phase 2 does not use it, for reasons only the later shader
analysis exposed:

- swapping `app.setViewMatrix` still routes the eye offset through
  `mView_packed`, i.e. `uViewMatrix` — the exact column the 38 rotation-only
  shaders never read. It would have hit the same wall from a tidier place.
- `app.setPerspOffset` controls the frustum **shear**, which is a constant
  sideways shift carrying no depth. It is the right lever for the asymmetric
  frustum and the wrong one for parallax.

Hooking `validate_draw` instead — the single choke point where every uniform
reaches the GPU, which the very first trace identified — is what made it
possible to substitute a matrix the engine has no API for at all.

##### Caveats recorded in the trace

- **`gTargetWidth` and `gTargetHeight` sit ~44 MB apart** (`0x143298680` vs
  `0x140698678`) even though the code writes them as a pair. The trace flagged
  this as likely a bad PDB symbol or a Ghidra artifact and said to confirm the
  real store address before hooking either; `src/Engine.h` carries the same
  warning next to the constant.
- **`ogl_rt` is a single latch with no stack.** Nested target changes do not
  restore correctly — the inner restore clobbers the outer's saved state.
  Relevant if eye passes are ever wrapped around existing effect passes.
- **`init_ogl` always returns 1.** There is no failure path: if
  `wglCreateContext` fails, every later GL call silently no-ops.
- The analysis ran against a **copy** of the Ghidra project (staged under
  `C:\dev\Ghidra\`), so annotations made during the trace do not appear in the
  original `.rep`.

#### Phase 2 settings

| Setting | Default | What it does |
|---|---|---|
| `EyeOffsetMode` | `2` | Where the per-eye transform is applied. **`3` is the working one** — see below |
| `PerEyeProjection` | `1` | `0` engine frustum, `1` HMD asymmetric, `2` HMD FOV symmetrised |
| `PerEyeView` | `1` | Per-eye view offset. `0` keeps the shear and drops the parallax |
| `PositionalTracking` | `1` in the ini | 6DOF. `0` is rotation-only |
| `IpdScale` | `1.0` | Eye separation only, world size unchanged |
| `ScaleStep` | `1.25` | Multiplicative step for the tuning hotkeys (clamped 1.01–4.0) |
| `EyeMarkers` | `0` | Red/blue eye-mapping bars |
| `DebugEyeYawDegrees` | `0` | Yaw the right eye by N degrees as a visibility test |

> **Note on `EyeOffsetMode`.** The `Config.h` fallback is `2` — the superseded
> mode that swims when you turn your head — but the generated `TombRaiderVR.ini`
> sets `EyeOffsetMode=3`, which is the working one. The fallback only applies if
> the ini cannot be written and none exists.

Sign-convention toggles, unchanged from Phase 1:

| Symptom | Setting |
|---|---|
| Upside down in the headset, fine on the monitor | `FlipSubmitV` |
| Upside down in **both** headset and monitor | `FlipProjectionY` |
| World tilts the wrong way when you lean | `FlipViewY` |
| Depth inverted / eyes crossed | `SwapEyes` |
| World feels giant or tiny; IPD wrong | `WorldUnitsPerMetre` |
| Suspect the duplication, not the matrices | `DuplicateDraws=0` |

---

### Phase 3: UI fixes for VR

Phase 2 makes the world stereoscopic. It leaves the flat layer behind, and that
layer is most of what you look at outside combat: the inventory ring, the map,
subtitles, load screens, and every pre-rendered cutscene.

The symptom is **double vision** — two copies of the HUD that refuse to fuse —
and it has a specific cause. The 2D layer is drawn with the engine's ortho
projection, which is *identical in both eyes*. The headset optics apply a fixed
per-eye correction that assumes an asymmetric render, roughly 15° each way here.
3D content carries that shear in its own projection and comes out aligned; the
ortho layer never had it, so the optics pull the two copies apart and your eyes
cannot converge on them.

Phase 3 addresses that in four parts: supply the missing shear, put the layer
somewhere sensible in space, get its Y convention right, and handle the passes
that no matrix can reach.

#### 1. Give the 2D layer the shear it never had

`VRSystem::HudNdcShiftX` computes the horizontal NDC shift the flat layer is
missing:

```
shift = −P02  +  s · P00 · halfSeparation / depth
        ↑                  ↑
        align with         converge to a
        the optics         comfortable distance
```

The first term is the pedestal from Phase 2 — `(r+l)/(r−l)`, the constant
disparity the optics expect and cancel. Supplying it is what makes the layer
fusable at all. The second term is genuine convergence, placing the panel at
`HudDepthMetres` (4 m by default) rather than at infinity. Half the physical eye
separation is read from the HMD's own `eyeToHead` transforms and honours live
`WorldUnitsPerMetre` and `IpdScale`, so the panel keeps its place while you tune.

#### 2. World-locked panel instead of a head-locked one

Shifting NDC per eye fuses the image but welds it to your face — the HUD swings
with every head rotation, which is uncomfortable to read and unpleasant to look
around. So by default (`HudLockToHead=0`) the 2D layer is turned into a **quad
fixed in the game camera's frame**: it stays where it is in the world while your
head turns, and you look around it the way you would a physical panel.

The pass's ortho matrix is replaced with

```
Q = P_persp · E · L · P_o
```

| Term | What it is |
|---|---|
| `P_o` | The engine's own ortho matrix for that pass — whatever it set, left intact |
| `L` | Lifts ortho NDC `(x, y, *, 1)` onto a plane in camera space, `(W·x, H·y, −Z, 1)`. **The z input is deliberately discarded**, so every 2D element lands on the one plane instead of scattering by draw order |
| `E` | The per-eye head transform. Head rotation lands *here*, which is exactly why the panel stays put |
| `P_persp` | The real per-eye projection — the same asymmetric frustum the world gets |

`Z` comes from `HudDepthMetres`; the panel's half-width `W` is `Z·tan(HudSizeDegrees/2)`
and its height follows the screen aspect. `HudSizeDegrees` defaults to **55°**
because the engine's 2D layer fills a flat screen edge to edge — mapped onto the
headset's ~94° field of view unchanged, it would be overwhelming and unreadable
at the edges. Near and far are inherited from the live perspective matrix and
widened if the panel would fall outside them.

`HudLockToHead=1` restores the flat per-eye NDC shift (valid because ortho output
has `w == 1`, so `m[12]` moves NDC x directly). It is kept deliberately: a few
passes — fades, full-screen colour effects — genuinely want to be screen-locked.

#### 3. `HudFlipY`, or: why the HUD disappeared

Getting the Y convention wrong here does not produce an upside-down HUD. It
produces **no HUD at all**, which is a much harder symptom to read.

The engine's ortho matrix already flips Y, because TR's 2D space is Y-down — so
`P_o` emits ordinary GL NDC with Y **up**. The per-eye projection is built with
`FlipProjectionY` and expects Y-**down** input. Feed it Y-up and it flips a
second time, which inverts the image *and reverses triangle winding* — at which
point backface culling silently removes the entire layer.

The signature is unmistakable once you know it: **the HUD vanishes except for the
one element drawn with culling off, and that one is upside down.** `HudFlipY=1`
(the default) cancels the extra flip.

#### 4. Pre-rendered video: the passes no matrix can reach

Some things stayed double-visioned after all of the above, and for a reason that
no amount of matrix work would have fixed: **five of the engine's shaders write
`gl_Position = vec4(aCoord, 1.0)`** — straight to clip space, no matrix
involved. Pre-rendered video cutscenes run through that path. They are identical
in both eyes, carry no shear, and there is no uniform to correct.

They are detected structurally rather than by shader id: `uid[0] < 0` means the
program has no `uProjMatrix` uniform at all.

Since no matrix can move them, **the viewport is shifted instead**. The same
`HudNdcShiftX` is evaluated at `VideoDepthMetres` (6 m) and converted to a pixel
offset, then `glViewport` is displaced for that one draw — `glDrawElements` runs
immediately after `validate_draw` returns, and the next draw's `SetEyeViewport`
puts it back. Scissor is explicitly re-enabled on the eye's own half so the
shifted quad cannot bleed into the other eye (`BeginFrame` disables scissor for
its full-target clear, so it cannot be assumed on).

The result is head-locked, and it fuses. Each bypass shader id is logged once,
so if something still refuses to fuse the log names the shader instead of
costing another play session:

```
bypass: shader 63 (0x3F) has no uProjMatrix -- writes clip space directly.
        Shifting its viewport per eye.
```

This was the first cut, and a shifted viewport is a fake transform — it cannot
represent size, keystone or roll. [Phase 4](#phase-4-fmv-fixes) replaces it with
real geometry and keeps this path only as a fallback.

#### Diagnostics corrected along the way

Three instruments from Phase 2 were lying once `EyeOffsetMode=3` became the
working mode, and a fourth was missing:

- **The GPU verification read the wrong uniform.** Mode 3 leaves `uViewMatrix`
  identical in both eyes *on purpose*, so sampling it reported zero separation
  and looked exactly like the failure it was built to detect. It now reads the
  `uProjMatrix` translation column (`uid[0]`) when mode 3 is active, and the log
  line names which uniform it sampled.
- **The `halves:` counter is not a depth measure**, and its alarm has been
  removed. It compares the *same pixel coordinate* in both halves, so it reports
  image **shift**: a large constant offset like the frustum shear lights it up,
  while correct parallax of a few pixels across smooth texture falls under the
  threshold and reads as zero. A low number there means nothing is wrong — the
  old "THE TWO HALVES ARE THE SAME IMAGE" warning was firing on healthy frames.
- **Silently ignored options now say so.** `WarnIgnoredOptions()` runs at
  startup and logs any ini setting the active `EyeOffsetMode` cannot act on —
  `PerEyeView=0` and `DebugEyeYawDegrees` are both inert under mode 3, which
  never writes the view matrix at all.
- **`shaders[]` indexing is bounds-checked.** `vid_setPass` assigns
  `vid_state.shader` *before* its own range check, so any code reading
  `shaders[vid_state.shader]` has to clamp first — the array is only `0xCA`
  entries and the bypass detection reads it on every draw.

#### Phase 3 settings

| Setting | Default | What it does |
|---|---|---|
| `HudDepthMetres` | `4.0` | Distance the 2D layer sits at. `0` disables the fix and it double-visions |
| `HudSizeDegrees` | `55` | Angular width of the panel, seen from the game camera. Height follows the screen aspect |
| `HudLockToHead` | `0` | `0` world-locked panel; `1` flat per-eye shift, welded to the head |
| `HudFlipY` | `1` | Cancels the engine ortho's own Y flip. Leave it on — see above |
| `VideoDepthMetres` | `6.0` | Distance for clip-space-direct passes, applied as a viewport shift. `0` disables |
| `FlatHud` | `1` | Keeps the 2D layer on the flat path rather than reprojecting it as world geometry |

The generated `TombRaiderVR.ini` sets all of these explicitly, with the
reasoning inline; the defaults above apply if a key is absent.

---

### Phase 4: FMV fixes

Phase 3 got the pre-rendered cutscenes to fuse. It did it by shifting the
viewport, which is a *fake* transform — and the ways it stays fake are visible
the moment you look around during a cutscene.

Phase 4 stops faking it. The video is captured once and replayed as real
geometry, so it behaves like an object in the room rather than a rectangle
being nudged around the screen.

#### Why the video needs its own path at all

Five of the engine's shaders write `gl_Position = vec4(aCoord, 1.0)` — straight
to clip space, no matrix involved. FMV cutscenes run through that path. There is
no `uProjMatrix`, no `uViewMatrix`, nothing to substitute: **every technique
Phase 2 and Phase 3 rely on is unavailable here.**

They are detected structurally rather than by shader id — `uid[0] < 0` means the
program has no `uProjMatrix` uniform at all. That condition is never true during
gameplay, so the whole video path costs nothing outside cutscenes.

#### Three attempts at moving something you cannot transform

Each of these fixed the previous one's most visible artefact and left a subtler
one behind.

| Attempt | What it does | What it gets wrong |
|---|---|---|
| **Constant NDC shift** | One per-eye offset from `HudNdcShiftX` | Fuses correctly, but the panel is welded to your face and swings with every head movement |
| **Project the centre** | Transform a point straight ahead at `VideoDepthMetres` by the eye transform, project it, put the viewport there | Translation only. The panel keeps a **constant angular size** wherever it sits — at the edge of a ~94° field of view it should shrink and foreshorten, and instead it stretches |
| **Project the four corners** | Fit the viewport to the corners' bounding box | Recovers the size term, so position *and* perspective size are right. What remains is **keystone**: an off-axis quad should go trapezoidal, and a bounding box is always a rectangle |

The corner fit is what `VideoLockToHead=0` does when the offscreen path is
unavailable, and it is genuinely close. Its residual error grows with panel
width, which is why a narrower panel also looks flatter — `VideoSizeDegrees`
of 50–70 is a good cinema size, and much above 90 the keystone starts to show at
the edges. Corners behind the eye are detected (`clip.w <= 0`) and fall back to
the constant shift rather than producing a garbage viewport.

#### The fix: capture offscreen, replay as geometry

`VideoOffscreen=1` (the default) removes the keystone completely, by not
approximating a transform at all:

1. **Capture.** The pass is rendered **once** into an offscreen framebuffer at
   the size the engine expected, with no per-eye trickery — a flag makes the
   whole per-eye machinery stand aside for the duration.
2. **Replay.** A genuine quad is drawn per eye, scaled to the panel, placed at
   `VideoDepthMetres` in the game camera's frame, and put through the real
   per-eye transform and projection:

```
MVP = P_eye · E · L
```

with the same terms as the HUD panel in Phase 3 — `L` scaling the unit quad to
the panel and pushing it out to `Z`, `E` the per-eye head transform, `P_eye` the
real asymmetric projection. Y is negated for the same reason as the HUD: the
per-eye projection is built for Y-down input.

The quad is then ordinary geometry. It keystones, foreshortens and rolls exactly
like the world does, because it *is* world geometry — there is no residual to
argue about. It also rasterises the video **once instead of twice**, which very
nearly pays for the extra pass.

#### What that required

**A minimal renderer of our own.** `VideoPanel` carries its own `#version 150`
vertex/fragment pair (unit quad, `uMVP`, `uTex`, `uFlip`), an RGBA8 colour
texture with a `DEPTH_COMPONENT24` renderbuffer, a VAO and a VBO. The
framebuffer's completeness *is* checked — unlike the engine's own, which
discards the status.

**27 more GL entry points**, for shaders, programs, VAOs, buffers, attributes
and `glActiveTexture`. They are deliberately kept out of the loader's success
flag, on the same principle as `glGetUniformfv` in Phase 2: a driver that will
not hand them over loses the offscreen panel, not stereo. `gl::LoadedShaderApi()`
reports the outcome and the loader line now says so:

```
gl: loader ready (shader api ready)
```

If the panel cannot be built, it says so and the corner-fit path takes over:

```
video: offscreen panel unavailable, falling back to the viewport fit
       (residual keystone off-axis)
```

**Not corrupting the engine's state cache.** This is the part that would break
everything if it were missed. `Replay` saves and restores the VAO, array buffer,
program, active texture unit, 2D texture binding, and the depth/blend/cull/
scissor enables. The panel is opaque and owns its pixels, so depth testing,
blending and culling are all switched off — which also means quad winding cannot
matter.

Restoring GL state is not enough on its own, though, because the engine keeps
its *own* shadow copy of what it last bound and skips redundant calls. We went
behind its back, so the parts we disturbed are explicitly invalidated in
`vid_state_prev`: `shader = 0xCA` — the same out-of-range sentinel `init_ogl`
itself uses — plus null `vb`/`ib` and `tex[0] = 0xFFFFFFFF`. The engine then
rebinds on its next draw instead of trusting a cache that is no longer true.

#### Phase 4 settings

| Setting | Default | What it does |
|---|---|---|
| `VideoOffscreen` | `1` | Capture and replay as real geometry. `0` uses the viewport fit, with residual keystone |
| `VideoDepthMetres` | `6.0` | Distance the video panel sits at. `0` disables the video path entirely |
| `VideoSizeDegrees` | `60` | Angular width of the panel. Also caps the keystone error on the fallback path |
| `VideoLockToHead` | `0` | `0` anchors the panel to the game camera; `1` welds it to your head |
| `VideoFlipV` | `0` | Flip the captured video on replay. Only needed if a cutscene comes out upside down |

As with Phases 2 and 3, the generated `TombRaiderVR.ini` sets these explicitly.

---

### Phase 5: VR controller support

The Touch controllers are presented to the game as an ordinary Xbox pad. No
virtual-pad driver, no ViGEm, no code patching, and no inline hook — the whole
mechanism is one overwritten function pointer.

#### Why there is nothing to hook, and why that is fine

The game resolves XInput at runtime rather than importing it:

```c
hMod = LoadLibraryA("xinput1_3.dll");
if (hMod || (hMod = LoadLibraryA("xinput9_1_0.dll"), hMod)) {
    _XInputGetState = GetProcAddress(hMod, "XInputGetState");
    _XInputSetState = GetProcAddress(hMod, "XInputSetState");
}
```

So there is no import table entry to patch — but there *is* a function-pointer
global, exactly the shape the Ghidra trace found `glUniformMatrix4fv` in.
Overwriting `_XInputGetState` (RVA `0x00692858`) makes the game call us
directly.

The payoff is larger than it looks, because of what the engine does with the
result. `inputUpdate()` polls pads 0–3 every frame and, the moment a poll
returns `ERROR_SUCCESS` with any button or stick active, sets
`app.input_type = INPUT_TYPE_XB`. **Simply answering the poll switches the game
to the Xbox control scheme and its on-screen prompts** — no separate work to
make the button hints say the right thing.

Three details keep it well-behaved:

- **Only pad 0 is claimed.** Indices 1–3 pass straight through to the real
  XInput, or report "not connected" if there is none.
- **A physical pad is merged, not replaced.** If one is plugged in, its buttons
  are OR'd with ours and the larger magnitude wins on each stick axis and
  trigger — so a real pad keeps working alongside the controllers.
- **The pointer is re-asserted every frame** from `ogl_present`. It is a couple
  of instructions, and it means the override survives the game re-resolving
  XInput and self-heals if the mod loaded before `WinMain` got there. On unload
  the original pointer is put back.

#### Reading the controllers

`VRSystem::ReadControllers` uses OpenVR's **legacy** input API —
`GetTrackedDeviceIndexForControllerRole` to find each hand, then
`GetControllerState`. That is a deliberate choice: the mod ships no action
manifest, so SteamVR runs it in legacy mode and fills these structures in. The
modern Input API would require a manifest plus per-controller binding files,
which is a lot of machinery for "act like an Xbox pad".

Axes come from the legacy Touch layout — `rAxis[0]` the stick, `rAxis[1].x` the
trigger, `rAxis[2].x` the grip — and buttons through `ButtonMaskFromId`, with
`k_EButton_A` as the lower face button, `ApplicationMenu` as the upper, and
`SteamVR_Touchpad` as the stick click.

One runtime quirk is handled explicitly: some runtimes report the trigger and
grip **only as buttons**, with the axis flat. A pressed trigger or grip mask
therefore promotes its axis to 1.0 when the analogue value reads low.

#### The mapping

| Action | Control | XInput |
|---|---|---|
| Move | Left stick | `LX` / `LY` |
| Look | Right stick | `RX` / `RY` — yaw only, see [Phase 10](#phase-10-decoupled-pitch) |
| Jump | Right lower face button | `A` |
| Roll | Right upper face button | `B` |
| Action | Left upper face button or both grips during gameplay | `Y` |
| Shoot | Right trigger | `RT` |
| Equip weapon | Left trigger | `LT` |
| Duck | Left grip | `LB` |
| Walk | **Right grip** | `X` |
| Sneak | Right grip + left upper face button | `RB` (the chord consumes `X` and `Y`) |
| Sprint | Left stick click | `L3` |
| System menu | Left lower face button | `BACK` (or `START`) |
| Photo mode | Both stick clicks | `L3` + `R3` |
| D-pad | Right stick click + left stick | `DPAD_*` — see [Phase 8](#phase-8-d-pad-input-support) |

Two of those deliberately differ from the flat-screen defaults, because they
suit hands better than thumbs:

- **Walk is the right grip**, not a face button, so it can be held while the
  left thumb keeps moving. The game binds Walk to XInput `X`, so the grip emits
  only `X`. TR6 binds Sneak to `RIGHT_SHOULDER`, so holding Y with the right
  grip consumes the ordinary Walk and Action signals and emits Sneak instead.
  Both grips take priority in gameplay: they hold Action without also sending
  Duck, Walk or Sneak. This works in TR4, TR5 and TR6, and after a physical pad
  is merged. In menus and FMVs the grips retain their individual bindings.
  With `HybridModernTankControls=1` (Off by default), in TR4/5 **third person
  only**, right grip + LS down requests Lara's native
  backward hop relative to her facing. First-person movement and vent crawling
  keep their existing controls; Jump and interaction inputs take priority.
  Photo Mode keeps its [native L3+R3 chord](https://www.tombraider.com/news/video-games/photo-mode-returns-when-tomb-raider-iv-vi-remastered-launches-on-february).
- **System is the left hand's lower face button.** Touch has no Start or Back of
  its own, and putting either on a chord made it awkward to reach mid-play.
  `GamepadMenuUsesBack=0` sends `START` (pause/inventory) instead —
  `inputUpdate()` decodes `BACK` to internal key `0x62` and `START` to `0x63`,
  and which one a given screen treats as "System" lives in the game DLLs, so it
  stays switchable rather than hard-coded.

Dual-grip Action is added after the Y+LT first-person and Y+RT graphics chords,
so gripping while using a trigger cannot switch either mode. The mapping passes
mocked TR4/5/6 input tests but still needs an in-game block-push/pull check in
each game. The 2026-09-25 Release/x64 DLL containing it is installed; the prior
DLL is preserved as `TombRaiderVR.dll.pre-dual-grip-action-20260925-161204`.
The installed INI was not overwritten.

#### Diagnostics

Touch's legacy button ids differ between runtimes, so a button landing in the
wrong place is a plausible failure. `GamepadLogButtons=1` dumps the raw mask
whenever it changes, which says what a button actually set rather than costing a
play session to find out:

```
pad: L raw=0x0000000200000002 stick=(+0.00,+0.00) trig=0.00 grip=0.00
```

The install itself logs once, along with the whole mapping, so the log records
what the controls were on that run:

```
pad: Touch controllers presented as an Xbox pad (_XInputGetState ...)
pad: move=Lstick look=Rstick jump=A(R lower) roll=B(R upper) action=Y(L upper)/LB+RB(both grips)
     system=BACK(L lower) walk=LS+RB(R grip) sneak=RB+Y duck=LB(L grip)
     equip=LT shoot=RT sprint=L3 photo=L3+R3
```

#### Phase 5 settings

| Setting | Default | What it does |
|---|---|---|
| `GamepadEnabled` | `1` | Present the controllers as pad 0. `0` leaves XInput alone entirely |
| `GamepadMenuUsesBack` | `1` | Left lower face button sends `BACK` (System). `0` sends `START` (pause) |
| `GamepadLogButtons` | `0` | Log raw legacy button masks on change |

All three are set explicitly in the generated `TombRaiderVR.ini`.

---

### Phase 6: TR6 support

> **Superseded by [Phase 16](#phase-16-tr6-native-stereo-support) for normal
> play.** Phase 6 is retained as the history and implementation of the AER
> fallback used when native TR6 stereo is disabled or its build check fails.

Everything up to here was built against TR4 and TR5, which draw the world
straight to the backbuffer. **TR6 (Angel of Darkness) does not**, so it needs a
different stereo boundary. Which game is running is read from `gGame` (`0` =
TR4, `1` = TR5, `2` = TR6).

#### Why per-draw duplication cannot work in TR6

TR6 renders the scene into the engine's own **2560×1440 offscreen textures** and
composites at the end. The measurement is stark:

| Game | World draws offscreen |
|---|---|
| TR4 / TR5 | ~9% |
| TR6 | **572,970 of 579,945** — 98.8% |

Phase 2 duplicates each draw into the two halves of one double-wide target. In
TR6 there is almost nothing on the backbuffer to duplicate, and the pieces that
*are* there cannot be split:

- the final composite samples those offscreen textures **whole, with 0–1 UVs**,
  so widening them breaks the sampling
- duplicating individual draws into halves of a target the composite later reads
  entire would corrupt it

#### Alternate-eye rendering

Each frame is rendered entirely as one eye and blitted into that eye's half.
The other half keeps its preceding image. Both eyes are stereo-correct, but each
updates at half the rendered frame rate. `AlternateEyeGame6=0` disables AER.

##### The scratch target, and the flicker it prevents

The obvious implementation — render into one half of the double-wide target and
leave the other alone — fails immediately, and the reason is worth recording.
`FBO_default` *is* the double-wide target, so **any full-target `glClear` the
engine issues wipes both halves**. That reads as a hard flicker at half the frame
rate, with no head movement needed at all.

AER therefore points `FBO_default` at a **single-eye scratch framebuffer** sized
to the engine's own render resolution and copies the result into the selected
eye at present. The blit rescales, which is correct — the per-eye projection
already carries the HMD's aspect.

If the scratch cannot be created, that is logged plainly rather than silently
degrading:

```
stereo: mono scratch unavailable -- TR6 native stereo and
        alternate-eye fallback are disabled
```

##### AER only where it earns its cost

AER is worth half the frame rate only when there is an offscreen 3D scene to
reach. TR6's main menu and its FMVs are 2D — they draw straight to the
backbuffer, where ordinary per-draw duplication works at **full** rate and looks
better doing it.

The two are separated by counting offscreen world draws per frame, which needs
no new symbols: gameplay runs ~800, menus and video are near zero.
`AlternateEyeMinOffscreen` (default `50`) is the threshold.

The decision is **latched once per frame**, from the previous frame's count.
That matters: `AlternateEyeActive()` is consulted from the draw path, the
injection gate and present, so a mid-frame flip would leave one frame split
across two different targets. The cost of latching is one frame of lag at a
transition.

```
tr6: alternate-eye ON -- offscreen 3D scene (812 offscreen world draws last frame)
tr6: alternate-eye off -- 2D, full rate (0 offscreen world draws last frame)
```

#### The FMV collision, and a sixth hook

Phase 4 detects video by a structural test: a pass with no `uProjMatrix`
(`uid[0] < 0`) writes clip space directly, so it must be an FMV quad.

**In TR6 that test is ambiguous.** TR6's scene composite — the draw that puts the
whole rendered world on screen — also goes through a clip-space-direct shader.
It has exactly the same signature as an FMV quad, so Phase 4's capture-and-replay
grabbed it and turned the entire game into a small floating panel.

The fix is a **sixth inline hook**, on `fmvShow` (RVA `0x00011350`), which the
engine installs as `app.fmvShow` and calls once per frame for as long as a
cutscene is on screen. That is an exact "a video is on screen right now" signal
where the shader test was only an approximation. A frame counter with a
two-frame tolerance turns it into `FmvActive()`.

TR6 therefore uses the offscreen panel **only while a video is genuinely
playing**; its gameplay and menus are left alone. TR4 and TR5 keep the original
behaviour, which was already working.

One subtlety that caused a real bug: the capture path and the viewport-shift
fallback must agree about whether the panel is handling a pass. The first cut
skipped the capture in TR6 but left the fallback suppressed by "the panel
exists", so TR6's bypass passes got **neither** — head-locked and unfused. Both
now consult the same `VideoOffscreenActive()`.

#### Frame-rate reporting

Because AER halves the per-eye rate, the health report says what each eye is
actually getting:

```
perf: 89.7 fps rendered -- alternate-eye, so each EYE updates at half that
```

#### Phase 6 settings

| Setting | Default | What it does |
|---|---|---|
| `AlternateEyeGame6` | `1` | Enable AER; Phase 16 uses it as the fallback when native stereo is disabled or unavailable |
| `AlternateEyeMinOffscreen` | `50` | Offscreen world draws per frame before AER engages. Raise it if a menu drops to half rate; lower it if gameplay does not engage; `0` forces AER on for every TR6 frame |
| `VideoSkipGame6` | `1` | In TR6, use the offscreen video panel only while `fmvShow` says a video is playing |

All three are TR6-only: `gGame != 2` takes the TR4/TR5 path regardless.

---

### Phase 7: culling fix

> **Superseded by Phase 7B.** Everything below is what was built without
> symbols and how it was reasoned about; the hop expansion, its exclude list
> and its head test have since been replaced by a real portal traversal. The
> measurements here still hold and are the reason several obvious approaches
> are not tried again — read it for those, not for the settings, which are
> gone.

Turn your head far enough away from where the game camera is pointing and there
is nothing drawn — no walls, no floor, just void behind Lara. Phase 7 fixes it.

The engine submits only the rooms in a list built by **portal traversal** from
the game camera. That set is correct for a flat screen and for the camera's
facing, and VR breaks both assumptions at once: the headset sees wider, and it
can look somewhere the camera is not.

#### The culling is not in the exe

This was recorded as a dead end for good reason. `tomb456.exe` contains no
culling code at all, and the obvious lever does nothing:

> Hooking `ogl_setPersp` and scaling `tanY` by 2 widened the projection from
> **64.4° to 103.1° and produced zero extra geometry.** On TR6, 20× was the same.

The traversal lives in `tomb4.dll` and `tomb5.dll` — and those ship **without
PDBs**, 1791 unnamed functions in TR4 alone. Searching that statically for a
portal test is a long shot.

#### Finding the code by asking the game

The way in is a nice trick, and it is what made the rest possible. The DLL has
to call across into the engine to draw anything — and the mod is already sitting
on those calls. **The return address inside the `vid_setPass` and `ogl_drawVB`
detours is a code address inside the DLL.**

`LogCallsites=1` records `_ReturnAddress()` at both hooks, deduplicated and
capped, and resolves each to `module+RVA` (via `EnumProcessModules`, since the
DLLs are ASLR'd and the raw pointer is useless on its own):

```
callsite: vid_setPass    <- tomb4.dll+0xC53A1
callsite: ogl_drawVB     <- tomb4.dll+0xC6018
```

One gameplay frame hands over the exact RVAs of the functions that submit
geometry, and the call graph leads back from there to whatever decided what to
submit. A blind search becomes a starting point.

What that turned up, for both DLLs: the traversal, the draw list (`int16` room
indices) and its count, the room array (stride `0x130`), and within a room its
portal list at `+0x08`, world position at `+0x28`, render clip rect at
`+0x4C`–`+0x52`, and `flipped_room` at `+0x68`.

#### The mechanism: expand along portal connectivity

The engine already does the necessary thing for a special case — after traversal
it appends any room flagged `0x40000`, bypassing portals entirely. Phase 7 does
the same, for rooms reached by walking **portal connectivity** outward from the
visible set, `PortalHops` deep (default 3).

Connectivity rather than orientation is the whole point. The engine's traversal
runs in the **game camera's** space, because VR is injected at the shader
uniform and the engine's own view matrix never rotates with your head. A portal
beside or behind the camera fails the near-plane test *inside* the clipper,
before its rectangle is ever consulted. Connectivity has no orientation bias at
all: a room through the door behind you is one hop away whichever way the camera
happens to face.

Two hops is conservative; three covers deeper sightlines for about ten more
rooms and no measurable frame cost.

**The hook goes on the consumer, not the producer.** Appending at the traversal
function leaves a second traversal pass to run over the enlarged list, and that
pass overran it. At the room renderer the list is final.

**Full-screen clip rects are required, not lazy.** The engine's portal-clipped
rects are screen boxes computed for the game camera's view; we render from the
HMD's, so under head rotation they scissor the wrong region entirely. Appended
rooms also still carry the inverted "empty" bounds the previous frame reset them
to. `DrawAllRoomsClipRect=0` exists only as a diagnostic, to separate "the list
changed" from "the rects changed".

#### Four things that were tried and measured wrong

Each of these looks reasonable and is not. They are recorded so nobody spends a
session re-deriving them.

| Approach | Verdict |
|---|---|
| **Append rooms by distance** from the camera | Works, but proximity is the wrong criterion — it happily adds a stacked room that shares world space with the one you are standing in and that no portal reaches, drawing foreign geometry over your own. Kept as `DrawAllRooms` for A/B only |
| **Widen the portal rectangle** | **Measured inert.** Swept to 200% of screen each way it changed neither geometry nor frame rate; 20× on TR6 was the same. The near-plane test rejects the portal before the rectangle is consulted, so no rectangle can rescue it. Removed |
| **Reject hop rooms whose world AABB overlaps a drawn room** | **Measured wrong.** A TR room box is a rectangle around an irregular interior, and neighbours share a border of wall sectors, so ordinary adjacency shows a 2048×2048 overlap. It rejected six legitimate pairs at once. Removed |
| **Match flip pairs by world position** | Replaced by the engine's own `flipped_room` field, which is unambiguous: the live room names its storage copy, and the copy holds `-1`. Skipping storage copies is now unconditional rather than a guess |

#### The head test, and why it is off by default

Hop expansion adds any portal-connected room and draws it **without** a portal
clip, so a room that is connected but not actually visible through that doorway
still gets drawn — and where it shares world space with somewhere you can see,
you get foreign geometry laid over your own. That is the room-215 class of bug.

`PortalHeadTest=1` transforms the connecting portal's four corners
world → eye → clip, using the view matrix actually injected last frame and the
VR projection, and rejects the room if the quad lands wholly outside the
frustum. Going all the way to clip space means the projection supplies
handedness and field of view, so there is nothing to restate by hand. It is
deliberately conservative — a portal straddling the near plane counts as
visible, and `PortalHeadMargin` (0.35 NDC) expands the frustum — because losing
geometry is the worse failure.

The engine performs exactly this test already. It just performs it from the game
camera; doing it from the head is the piece that was missing.

It ships **off**, and the reason is instructive. The first version transformed
portals using the view matrix's translation column — which is not the `-R·p` a
textbook view matrix carries, because the engine packs something
camera-position-shaped there instead. The error scaled with world coordinates,
so the test behaved on a 116-room level and rejected essentially every portal on
a 242-room one. It now uses rotation only, with the camera position taken from
the engine's own globals, but it is unproven, so it is opt-in.

The measurement discipline changed with it: the pass/reject ratio is reported
**every 2000 decisions, not once**. A single early sample is exactly what hid
the bug — the one-shot fired in a small level where the test behaved, and never
re-measured on the large one where it did not.

```
rooms[TR4]: traversal found 18 of 116 rooms (hops 3, headtest off)
rooms[TR4]: 3 hop(s) added 27 -> drawing 45 of 116
rooms[TR4]: head test -- 1840 passed, 160 rejected (8% rejected) of the last 2000 portals
```

`DrawAllRoomsExclude` is the blunt companion: a per-level list of room indices
hop expansion must never add. It is honestly labelled — what makes room 215
special has never been identified, and three general mechanisms failed to
characterise it — but it is one line and it demonstrably works while the general
ones are still being proven.

#### Two things that would have been silent corruption

- **The draw list holds 200 entries, not 206.** Deriving the bound as
  `(drawCount − drawList) / 2` gives 206 and is wrong: scanning both DLLs for
  RIP-relative references landing between the two addresses shows unrelated
  globals in the gap. TR5 levels have 242 rooms, so this is not academic — the
  wrong bound wrote over live engine state every frame.
- **Nothing writes `room+0x4B`.** That byte looks like a render flag and is not:
  it feeds a pass that relocates two-room objects with `ItemNewRoom`, moving
  items out of the room you are standing in so they stop blocking you. Writing
  it is what originally let Lara walk through a wall.

The hook itself is installed lazily — the game DLLs load after the mod does —
and verifies a per-game prologue (`48 8B C4 41 54` for TR4, `48 89 5C 24 10` for
TR5) before patching. A mismatch is logged once and leaves stock culling in
place rather than retrying every frame. TR4 and TR5 only; TR6 has no entry in
the table.

**The same per-build table carries more than culling.** Each row also holds
`laraWaterStatus`, the address of Lara's own water state in that DLL, which
[Phase 10](#phase-10-decoupled-pitch) uses to restore stick pitch while
swimming. Two consequences follow from it living here:

- A build whose timestamp is not in the table loses the swimming exception along
  with the culling fix, and says so in the log rather than reading a wrong
  address.
- Both `tomb4.dll` and `tomb5.dll` stay mapped for the whole session, so any
  lookup in this table must select on `CurrentGame()` rather than on whichever
  module happens to resolve first — see
  [Both game DLLs stay loaded](#both-game-dlls-stay-loaded).

The `ROOM_INFO` water bit at `0x6C` documented above was also found during that
work, not this one.

#### Phase 7 settings

**All of these are retired.** See Phase 7B for what replaced them; an ini
that still sets one gets a log line on startup saying so.

| Retired setting | Replaced by |
|---|---|
| `PortalHops` | nothing — depth is decided by the geometry |
| `PortalHeadTest`, `PortalHeadMargin` | the traversal itself, always on; `CullFovMarginDegrees` for the margin |
| `DrawAllRoomsExclude` | nothing — a real traversal cannot reach the rooms it existed to exclude |
| `DrawAllRoomsClipRect` | `CullWidenBounds`, same job |
| `DrawAllRooms` | nothing |
| `RoomDumpKey` | `CullDumpKey` |

| Kept | Default | What it does |
|---|---|---|
| `LogCallsites` | `0` | Log each distinct DLL-side call into `vid_setPass` / `ogl_drawVB` as `module+RVA`. Verbose; a research tool, not a play setting |

---

### Phase 7B: the culling fix, done properly

Phase 7 stopped the void. It did not decide what to draw — it decided how far to
spread. This replaces it with the thing the engine itself does, run from the head
instead of from the game camera.

**What changed underneath: the game DLLs turned out to ship private PDBs.**
Everything Phase 7 recovered by tracing call sites and reading a decompiler is in
`tomb4.pdb` and `tomb5.pdb` by name. `FUN_18002ea30` is `GetRoomBounds`.
`DAT_18063dc60` is `draw_rooms`. The function hooked as "DrawRoomList" is
`PrintRoomsList`. Re-deriving the whole table from the symbols and diffing it
against the old one is now `tools\verify_addresses.py`, and the first run of it
matched on all 155 checks — including the two that were hardest to trust:

* `camX/camY/camZ` were three separate globals in the old table. They are
  `w2v_matrix[3]`, `[7]` and `[11]`: one matrix, and the same one the game's own
  culling uses.
* `laraWaterStatus`, found by snapshotting the writable data section on dry land
  and diffing it while swimming, is `lara` + 12 — exactly where TR1-3's PDBs put
  `lara_info::water_status`.

#### The mechanism: narrow the frustum at every doorway

`src\PortalCull.cpp` hooks `PrintRoomsList` — the same consumer-side hook point
Phase 7 chose, and for the same reason — and walks portals out from the camera's
room a second time. The apex is the tracked head. The frustum is the headset's,
widened to a symmetric superset that contains both eyes.

At each doorway the portal quad is transformed into eye space, clipped against
the planes arriving from the previous room, and a new plane is built from the
head through each surviving edge. A room enters the list only if it can really be
seen through that chain of openings. The engine's own back-face test is kept
unchanged, with the head substituted for the camera — which is free, because the
world-to-eye transform is orthogonal, so `dot(A*n, A*(p-c) + t)` equals
`dot(n, p - headPos)` and the comparison survives being done in eye space.

| | Phase 7 | Phase 7B |
|---|---|---|
| criterion | hop count `N` | whether the head can see through the doorways |
| depth | `PortalHops`, tuned per level | decided by the geometry; the budgets only bound the worst case |
| rooms you cannot see | drawn, then excluded by index (`DrawAllRoomsExclude=215,12`) | not reached |
| flip storage rooms | reached, then filtered by `flipped_room` | unreachable by construction |
| addresses | `FUN_18002ea30`, `DAT_18063dc60` | `PrintRoomsList`, `draw_rooms`, by name |

The flip-room line deserves its own sentence, because it cost a debugging
session. A flip map's inactive half is a real entry in the room array at the same
world position as its live twin, so any mechanism that adds rooms the traversal
never reached will happily add both and draw one over the other. No live room's
portals name a storage room, so a real traversal cannot reach one — the same
reason the engine's own never draws one. There is no exclusion list here because
there is nothing to exclude.

#### The lever Phase 7 missed: items

Fixing the room list is not enough, because the same camera-shaped assumption is
baked in one level further down. `S_GetObjectBounds` answers 1 / −1 / 0 for an
item's bounding box, and zero is reached two ways — every corner behind
`phd_znear`, or the projected rectangle missing the screen rect. Both are the
**game camera's** opinion. An enemy behind the camera fails the first; one beside
it fails the second.

So the rooms Phase 7 forced in were drawn with their furniture, enemies and
pickups missing. `CullObjects` hooks that test and second-guesses the zero answer
— only ever upward, to −1 ("visible, clip it"), never the other way.

No menu gate is needed, and that was checked rather than assumed: scanning both
DLLs for direct calls gives only world-drawing paths (`CalcItemMatrices`,
`CalculateLaraMatrices`, `CalcLaraMatricesHDAnim`, `DrawStaticObjects`,
`DrawRooms` and per-object helpers). The inventory ring draws through
`DrawAllInvItems` / `DrawThisInvItemSpecifically`, which do not call it.

#### `bound_active`, and a rule that turned out to be unnecessary

Phase 7 deliberately never wrote `room+0x4B`, on the grounds that it fed an
item-relocation pass and that writing it was what once let Lara walk through a
wall. The PDBs settle it: that byte is `ROOM_INFO::bound_active`, and scanning
both DLLs for every one-byte access at `+0x4B` finds it touched by exactly four
functions — `GetVisibleRooms`, `GetRoomBounds`, `SetRoomBounds` and
`PrintRoomsList` — plus level load and savegame. `ItemNewRoom` is not among them.

What the old code was most likely hitting is that the engine keeps an **enqueue
count** in the upper bits, and only bit 0 means "already in `draw_rooms`".
Assigning the byte clobbers that count for a room still sitting in `bound_list`.
Phase 7B ORs bit 0 in and never assigns, which lets it use the engine's own dedup
instead of a linear scan of the draw list per portal.

One wrinkle needed handling: after the traversal, `GetVisibleRooms` appends every
room flagged `0x40000` straight into `draw_rooms` **without** touching
`bound_active`. Trusting the bit alone would append those twice, so the list is
marked once up front before the traversal starts.

#### One space, one sign

The whole thing turns on a single relationship. The game's culling works in **phd
view space** — `v = R*(p − camPos)`, X right, Y down, **+Z forward**
(`SetRoomBounds` tests `z < 1` for "behind the camera"). The mod's matrices work
in the space `mView_packed` defines, which is the same transform with its **third
rotation row negated**, i.e. −Z forward.

That is not inferred. `vid_setViewMatrix` (`tomb456.exe` RVA `0x0000B960`) builds
it from the same `int[12]`: it scales the nine rotation terms by 1/16384, negates
exactly `m[8]`, `m[9]` and `m[10]`, and writes `m[3]`, `m[7]` and `m[11]` through
**raw**.

That last detail explains a Phase 7 bug. The translation column is not the `−R*p`
a textbook view matrix carries — when the input is `w2v_matrix` it is the
camera's world position, unscaled. Using it as though it were `−R*p` produces an
error that scales with world coordinates, which is exactly why the first head
test behaved on a 116-room level and rejected essentially every portal on a
242-room one. Nothing in Phase 7B uses the packed matrix at all; the camera
position comes from `w2v_matrix` directly.

#### What to watch

The health report prints it every 1800 frames:

```
cull: 31.2 rooms/frame from the engine + 8.4 added by the head frustum, 12.1 items rescued/frame
```

`added = 0` forever means either the head never left the game camera's cone or
the traversal is not running; the `cull: head-frustum portal traversal live` line
tells the two apart. `CullDumpKey` (F8) prints the whole list with the added
rooms starred, which turns "that wall is missing" into a room number.

#### Phase 7B settings

| Setting | Default | What it does |
|---|---|---|
| `PortalCulling` | `1` | The whole feature. `0` is stock engine behaviour |
| `CullFovMarginDegrees` | `8` | Angle added to each half of the culling frustum — covers canted displays and the few ms between the pose that culls and the pose that renders |
| `CullMaxDepth` | `16` | Doorways deep. A worst-case bound, not a visibility criterion |
| `CullMaxPortals` | `4096` | Portals per frame. Same |
| `CullFarUnits` | `0` | Optional distance limit in world units, off by default. A frame-rate lever, not a fix |
| `CullWidenBounds` | `1` | Widen every listed room's clip rect to the whole target (the old `DrawAllRoomsClipRect`) |
| `CullObjects` | `1` | Extend the fix to items, so the added rooms are not empty |
| `CullDumpKey` | `0x77` | F8. Dump the draw list, added rooms starred |

### Phase 8: D-pad input support

Touch controllers have no D-pad, and the game wants one — menus, the inventory
ring, and anything else that navigates by discrete directions rather than by
analogue movement. Phase 8 adds one as a **shift layer**: hold **R3** (click the
right stick) and the left stick emits D-pad directions instead of movement.

#### Why R3 is the modifier

L3 is the obvious candidate and the wrong one. **L3 is Sprint, and sprint in this
game is held *while* running forward** — so "hold L3, push the left stick
forward" is already a gesture in live play. Putting D-pad up on the same
combination would mean choosing between them.

R3 was the only genuinely spare input on the pad: it emitted `RIGHT_THUMB` and
nothing else.

#### Nothing is taken away

The shift is designed so that no existing behaviour is lost:

- **A plain R3 click still emits `RIGHT_THUMB`.** The D-pad only appears once the
  left stick is actually deflected past the deadzone, so R3 held with the stick
  centred behaves exactly as it did before, and whatever the game binds it to
  survives.
- **The left stick's movement axes are zeroed while shifted.** Otherwise you
  would walk and press a direction at the same time, which defeats the point of
  a shift layer.

#### Only the dominant axis fires

The larger of `|x|` and `|y|` wins, so the stick cannot emit up and left at
once. A real D-pad allows diagonals; this deliberately does not, because the
feature is mostly for menus and inventory — where a diagonal reads as two
separate navigation events and moves the selection twice for one flick of the
thumb.

`DpadShiftDeadzone` (default `0.5`) is how far the stick must travel before a
shifted press registers. Raise it if directions trigger too easily, lower it if
they feel stiff.

The mapping line in the log records the shift when it is on:

```
pad: move=Lstick look=Rstick jump=A(R lower) ... sprint=L3 photo=L3+R3 dpad=R3+Lstick
```

#### Phase 8 settings

| Setting | Default | What it does |
|---|---|---|
| `DpadShift` | `1` | Hold R3 to turn the left stick into a D-pad |
| `DpadShiftDeadzone` | `0.5` | Stick travel required before a shifted direction registers, 0–1 |

---

### Phase 9: inventory fix

Every inventory item drawn on top of every other one, in a single stack. The
cause is a good illustration of how Phase 2's central move — overwrite the
projection with the eye frustum — can throw away information that was not
obviously there.

#### The engine lays the inventory out through the projection

`vid_setPerspOffset` (RVA `0x0000B8D0`) writes `e02` and `e12` — `m[8]` and
`m[9]`, the two shear terms — **and nothing else**. A shear of `s` offsets NDC by
`−s` at every depth, so it is how the engine places a draw on screen without
touching its geometry.

The inventory is laid out entirely with it. One captured frame, nine item draws:

| | Model matrix | View matrix | Joints | `e02` |
|---|---|---|---|---|
| item 1 | identity | identity | 1 | `2.0250` |
| item 2 | identity | identity | 1 | `1.3500` |
| item 3 | identity | identity | 1 | `0.6750` |
| item 4 | identity | identity | 1 | `0.0000` |
| item 5 | identity | identity | 1 | `−0.6750` |
| item 6 | identity | identity | 1 | `−1.3500` |

Identical in every respect except one number, evenly spaced `0.675` apart.
**That even spacing is the horizontal bar**, and the values past ±1 are the
items scrolled off the sides of the screen.

Overwriting `mProj[1]` with the per-eye frustum discarded all of it. Every item
then got the same shear, so every item landed in the same place — the stack.

#### The fix: the shear is a skew of the engine's camera space

The insight that makes this clean is that the shear is not really a property of
the projection at all. A projection carrying `(sx, sy)` is *exactly* the same
projection without it, applied to space pre-skewed by

```
(x, y, z) → (x + (sx/m00)·z,  y + (sy/m11)·z,  z)
```

Multiply it out and the two agree term for term. So reproducing the engine's
placement means post-multiplying whatever projection we ended up with by that
skew — which touches column 2 alone, and is therefore four multiply-adds rather
than a matrix product.

Adding the engine's shear to the eye's own keeps both: the frustum asymmetry the
headset optics need **and** the engine's placement.

#### Two things the first attempt got wrong

The obvious version — add the shear straight onto the eye frustum — fails twice
over, and both failures are worth knowing.

**Wrong side of the per-eye transform.** Every mode ends up evaluating `P · E · v`,
and the engine's shear must multiply the **engine's** `v.z`. Sitting in `P`, it
multiplied `(E·v).z` instead, so the offset swung with head orientation and the
row sheared as you looked around. `EyeOffsetMode=3` makes that worst, because
there the entire head transform lives in the projection. Applied after `E`, the
skew reaches `v` itself.

**Same NDC is not the same angle.** A shear of `s` offsets by `s·tan(fov)`, and
the engine's frustum is not the headset's. Measured here:

| | Engine | Eye |
|---|---|---|
| `tanX` | 1.119 | 1.108 |
| `tanY` | **0.629** | **1.197** |

So the row landed correctly — the two are 1% apart horizontally — while the
vertical placement was thrown nearly twice as far as intended, out into the lens
distortion. That was the fishbowl. Dividing by the engine's own `m00`/`m11`
converts angle to angle, and the ratio falls out on its own.

Because `ogl_setPersp` and `ogl_setPerspAngles` both explicitly zero `e02`/`e12`,
this is exactly zero during gameplay and costs nothing there. Only the engine's
screen-placed elements ever carry a shear.

`ProjOffsetScale` trims the whole offset. `1.0` reproduces the engine's layout
exactly, so the inventory row spans the same **angle** it does flat — which on a
96° game frustum is a wide row to sweep your eyes across. Lower it to pull the
elements toward the centre; `0` collapses them back into one stack, which is
what the bug looked like.

#### The diagnostic that found it

The frame tracer from Phase 1 answers "which target is the scene drawn into".
A mislaid layer needs the other question: *of the three matrices that can place
an element — projection, view, model — which one carries the difference between
one element and the next?*

`DumpDraws` plus `DumpKey` (F9) answers it directly. Set a few hundred, get the
screen in question up in the headset, press the key, and each draw logs its
projection, view translation, model translation, joint count and render target —
**before** any substitution, so what appears is what the engine set:

```
dump 4   f=9312 sh=62  world-slot/persp  P[x=0.8938 y=1.5898 z=-1.0000 w=-1.0000
         shear=0.0000,0.0000 ofs=0.0000,0.0000]  V=(0.0,0.0,0.0)
         M=(0.0,0.0,0.0)  joints=1 rt=0
```

The code is blunt about why it exists: guessing is how the ortho-3D theory below
got written and shipped inert.

The health report gained two counters to match — `projoffset=` counts draws
carrying a shear, and `ortho3D=` counts the path below. Both are zero during
ordinary gameplay, so a non-zero value is itself the signal.

#### The ortho-3D path, which was the wrong theory

`vid_setOrtho3D` (RVA `0x0000B880`) copies `mProj[0]` — the **ortho** matrix —
into `mProj[1]` and points `vid_state.proj` at it. Pointer identity, which is all
`IsWorldPass()` has, therefore reports "world space" for a pass that is
orthographic, and handing it a per-eye perspective frustum would divide an ortho
layout by a depth it was never built for.

`IsOrthoProjection` classifies by matrix **content** instead: `ogl_setPerspAngles`
writes `e32 = −1, e33 = 0` while `ogl_setOrtho` writes `e32 = 0, e33 = 1`, which
in the engine's column-major layout are `m[11]` and `m[15]`.

**This was written for the stacked inventory and was wrong about it.** The
inventory is a perspective pass placed by `vid_setPerspOffset`, not an ortho one.
Measured across a TR4 and a TR5 session, the ortho-3D path **never fired once**.

It is kept anyway, for a defensible reason: an ortho matrix must not be replaced
by a perspective frustum whatever draws it, and the `ortho3D=` counter reports
honestly if it ever does. If it fires, the layer keeps the engine's own
projection and gets stereo a different way — a flat per-eye NDC shift by default,
because an ortho projection has no perspective divide, so moving `m[12]` is pure
convergence and every relative x, y **and z** survives it. That last point is why
this defaults the opposite way to the HUD: these are 3D meshes with real depth,
and the HUD's panel discards the z input, which would leave every item
z-fighting itself. `Ortho3DLockToHead=0` builds the world-locked panel instead,
like the HUD's `Q = P_persp · E · L · P_o` but with `L`'s z column filled in so
ortho depth lands in a slab rather than collapsing onto one plane.

#### Phase 9 settings

| Setting | Default | What it does |
|---|---|---|
| `PreserveProjOffset` | `1` | Re-apply the engine's `vid_setPerspOffset` shear as a camera-space skew. **This is the inventory fix** |
| `ProjOffsetScale` | `1.0` | Trim on the whole offset. Lower pulls elements toward the centre; `0` reproduces the stack |
| `Ortho3D` | `1` | Classify ortho-in-the-world-slot passes by content and keep the engine's projection. Never observed to fire |
| `Ortho3DDepthMetres` | `2.0` | Where that layer converges. `0` leaves it exactly as drawn |
| `Ortho3DLockToHead` | `1` | `1` flat per-eye convergence shift; `0` world-locked depth slab |
| `Ortho3DSizeDegrees` | `55` | Panel width when world-locked |
| `Ortho3DSlabMetres` | `0.5` | Depth-slab thickness when world-locked. Too thin and meshes z-fight |
| `DumpDraws` | `0` | Draws to capture on the dump hotkey. One line per draw, eye 0 only |
| `DumpKey` | `0x78` | Virtual-key code that arms the dump (F9) |

---

### Phase 10: decoupled pitch

The right stick turns only. Its vertical axis is dropped, so the game camera
never pitches from the stick.

**In VR the headset already owns pitch** — you look up by looking up. Stick
pitch is then a second source for the same axis, fighting the first, and it is
the uncomfortable one: a vertical rotation the inner ear did not ask for is the
strongest simulator-sickness trigger there is, worse than yaw. Yaw is left alone
deliberately, because turning on the spot with the stick is how you play seated.

#### It does take something away

This is not free, and the setting says so. The engine **aims** and reads its look
camera from the pitch being suppressed, so a shot lined up by tilting the stick
has to be lined up by tilting your head instead.

It ships on anyway, for two reasons: comfort is the right default in a headset,
and the chord below hands the stick back on demand, so nothing is actually out of
reach. `DecoupledPitch=0` restores the stock two-axis stick.

#### Applied after the merge, not at the source

The suppression happens in the XInput detour **after** the physical-pad merge,
and that placement is load-bearing. Zeroing the axis back where the Touch state
is built would only cover the controllers — the merge takes whichever source is
larger, so a physical pad plugged in alongside would put stick pitch straight
back and the setting would appear simply not to work.

#### The chord hands pitch back, and only ever that

Hold **RT + RB** and stick pitch returns for as long as both are held. It is a
release, never a trigger: with `DecoupledPitch=0` the stick already pitches and
the chord does nothing at all.

That one-directionality was arrived at the hard way, and both wrong versions are
instructive:

- **OR** made the chord dead weight for exactly the people who want it — anyone
  running `DecoupledPitch=1`, which is the default.
- **XOR** made the chord take pitch *away* when the setting was off, so the same
  gesture meant opposite things depending on a value you cannot see while
  playing.

A momentary control has to do one thing. The trigger threshold is `30`, which is
XInput's own `XINPUT_GAMEPAD_TRIGGER_THRESHOLD` rather than a number invented
here, and Shoot and Walk both keep working while the chord is held — nothing is
taken away to pay for it.

#### Know what RB is on Touch

Touch has no physical shoulder buttons. As [Phase 5](#phase-5-vr-controller-support)
describes, the **right grip** synthesises `XB_X` for Walk. A physical Xbox
`RB` also satisfies this pitch-release chord; Touch does not need to emit
`XB_RIGHT_SHOULDER` for ordinary Walk. Photo Mode uses L3+R3.

So this chord is, physically, **right grip + right trigger** — which in play
reads as *walk and shoot*. That is a combination people genuinely use, on a
ledge especially, and it **will** engage the chord. `DecoupledPitchChord=0` if
you would rather walk-and-shoot leave pitch alone.

The binding line in the log states which way the pad is configured:

```
pad: move=Lstick look=Rstick(yaw only; hold RT+RB for pitch) jump=A(R lower) ...
```

#### Swimming is the exception, and it is not a comfort call

Underwater, TR steers the swim with the **look** axis. Suppressing pitch does not
merely make aiming awkward — it removes the ability to dive or surface at all,
and the head cannot substitute, because **the head turns the view while the stick
turns Lara**. So the suppression is lifted automatically whenever Lara is in
water (`DecoupledPitchWaterOff`, on by default). TR4/TR5 read Lara's classic
`water_status`; TR6 reaches the same input policy through its own player
position and water-volume query, described below.

Finding out *when she is in water* in the TR4/TR5 engine took four attempts, and
the three failures are each instructive.

##### Attempt 1: the camera room's water flag — structurally wrong

Every room carries an underwater bit, and the culling already walks the room
array every frame (see [Phase 7](#phase-7-culling-fix)), so this looked free. Two
things had to be established.

**The flag is not where the classic layout puts it.** `flipped_room` is confirmed
at `0x68`, and classic TR4/TR5 put `unsigned short flags` immediately after it at
`0x6A` with bit 0 = `ROOM_UNDERWATER`. Here `0x6A` reads `0x0000` in every room.
Dumping `0x60..0x6F` on every room change found the real one two bytes further
along:

```
rooms  2, 15, 30 -> 0x40      rooms 13, 7 -> 0x20
room   6         -> 0x28      room  0     -> 0x60
room  32         -> 0x41      <- the water room, the only one with bit 0 set
```

So it is a byte at **`0x6C`**, bit 0 — later confirmed independently in the
disassembly, where `TEST byte ptr [room + 0x6C], 0x1` appears throughout both
game DLLs.

**But the question was wrong.** It worked underwater and failed at the surface,
and the log said exactly why:

```
camera room 30  flags@0x6C=0x40  water=no     <- during a surface swim
     water room 32  flags@0x6C=0x41           <- Lara, directly below
```

The camera trails behind and **above** Lara. Submerged, it is inside the water
room and the flag answers correctly; at the surface it sits in the **air** room
while she swims, and reports dry. No offset fix helps — the camera is simply not
where Lara is.

##### Attempt 2: patching the surface case geometrically — still wrong

Asking "is the camera standing over a water room, close above it?" — XZ footprint
containment plus a height limit, to exclude poolside walks and bridges. It did
not work either, and it was chasing a symptom: the camera's position is not
Lara's state, however carefully it is interrogated.

##### Attempt 3: `water_status` by disassembly — confidently wrong

The right signal is Lara's own `water_status` (`ABOVE_WATER 0, UNDERWATER 1,
SURFACE 2, FLYCHEAT 3, WADE 4`). Hunting it statically produced a plausible
trail: from the rooms-array global, the functions testing `room+0x6C` bit 0, then
writes of small immediates to a global, landing on a struct at `0x1804EE81x`
whose readers appeared to compare against 0, 1, 2 and 4.

**It read `0` forever.** The comparison scan looked a few instructions ahead and
was matching unrelated compares, and the field is written from *registers*, not
immediates — so the search could not have found it. A byte-window dump of that
region showed pointers and zeros: not the Lara struct at all.

##### What worked: a memory diff

Stop reasoning about it and measure it. Snapshot the whole writable data section
on dry land, diff while swimming for bytes that went `0 -> 1..4`, then read the
survivors back **in three states**:

| address | surface | underwater | land | |
|---|---|---|---|---|
| **`0x4EE74C`** | **2** | **1** | **0** | matches the enum exactly |
| `0x4EE720` | 4 | 4 | 0 | cannot tell surface from submerged |
| `0x623AE4` | 2 | 1 | 2 | never returns to 0 |
| `0x4B79B0` | 2 | 2 | 2 | constant |
| `0x1B6CA7` | 2 | 0 | 0 | wrong underwater |

One address out of 96 followed `SURFACE 2 → UNDERWATER 1 → ABOVE_WATER 0`.

**The third state is what made it conclusive.** With only surface and underwater
readings, `0x623AE4` looks just as good; it is the return to `0` on dry land that
eliminates it. Two data points would have shipped the wrong address for the third
time.

It also sits at `0x4EE74C` — *below* the fixed window dumped in attempt 3, which
is why that pass found nothing.

##### Porting to TR4

TR4's was derived rather than re-diffed, using TR5 as a template. In TR5 the
field has a distinctive signature: written **ten times, as a word**, by the one
function that also tests `room+0x6C` bit 0. Exactly one TR4 function matches —
ten word writes to `0x1804F2E4C` — and that global independently checks out with
**97 xrefs** (TR5's has 106) whose readers compare against 0, 1 and 4.

This is the same porting method the
[per-build address table](#phase-7-culling-fix) already uses across DLL builds,
and unlike attempt 3 it had a confirmed counterpart to match against — the
`laraWaterStatus` column lives in that same table.

##### Both game DLLs stay loaded

A bug worth recording, because it only appears once a second game has an address.
`tomb4.dll` and `tomb5.dll` are **both** mapped for the whole session — the room
hook installs in both. Resolving "the first module that has an address" would
therefore read **TR4's** global while TR5 is being played, reporting a water
state belonging to nobody. The lookup selects on `CurrentGame()` and caches per
game.

##### What is verified, and what is not

| | Status |
|---|---|
| TR5, build `0x696B499C` | **Measured** by diff, confirmed in play |
| TR4, build `0x696B4999` | **Derived** by signature match from TR5 |
| Both 2025-09-10 (HD pack) builds | **Unverified** — the documented `−0xC0` / `+0xF40` shifts |

All of these are reads, so a wrong address misbehaves rather than corrupts, and
the pad log prints the value it finds:

```
lara: water_status at tomb5.dll+0x4EE74C (build 0x696B499C)
pad: water_status=2 (SURFACE) -- stick pitch RESTORED for swimming
pad: water_status=0 (above water) -- stick pitch decoupled
```

`WADE` counts as water too, since wading also steers with the look axis.

#### TR6 uses its own player position and water volumes

Angel of Darkness does not share TR4/TR5's engine or
`lara_info::water_status`, so the original reader returned "unknown" in TR6 and
the swimming exception never activated. The input policy was already correct;
TR6 needed a trustworthy native answer to "is Lara in water?"

The shipped `tomb6.dll` has no matching private PDB, but its embedded AMX native
registration table preserves useful names. It maps `IsPointInWater` to the
wrapper at `+0x32350`; that wrapper calls the native predicate at
`+0x14E180`. Disassembly shows the predicate reading `gmapGMXCur`, walking the
level's water-volume lists, and testing the supplied XYZ point against each
volume's inclusive bounds. It returns one for a hit and zero for dry space.

The same table maps `mapGetPlayerPosition` to `+0x14E880`. That function loads
the live player pointer from `tomb6.dll+0xCB42D8` and copies the position at
player offset `+0x40`. The TR6 reader joins those two independently named paths:

```text
tomb6.dll+0xCB42D8  -> live player
player+0x40         -> Lara XYZ
IsPointInWater(XYZ) -> dry / in water
```

This follows Lara instead of the third-person camera. That distinction remains
load-bearing at the surface: the camera can sit in air above a pool while Lara
is swimming, which is exactly why the first TR4/TR5 camera-room attempt failed.

`LaraWaterStatus()` selects this path when `CurrentGame()==2`, copies Lara's XYZ
to a local vector, and normalises the predicate to `0` for dry or `1` for in
water. The existing Gamepad policy then suppresses stick pitch on land, restores
it for the complete time Lara occupies a water volume, and suppresses it again
after she exits. No hook or game memory is patched for this feature.

All RVAs are gated to `tomb6.dll` timestamp `0x696B49A4`. The reader checks both
`gmapGMXCur` and the live player pointer before calling game code, so title
screens and level transitions return "unknown" safely. An absent module or an
unknown build also stands down instead of guessing.

A supported run reports the binding and dynamic transitions:

```text
tr6 water: bound Lara position and IsPointInWater (build 0x696B49A4, player +0xCB42D8, query +0x14E180)
pad: water_status=1 (IN WATER) -- stick pitch RESTORED for swimming
pad: water_status=0 (above water) -- stick pitch decoupled
```

No new INI option was added; this follows the existing
`DecoupledPitchWaterOff=1` default. Release compilation completed with zero
warnings and errors, all 219 address/layout checks passed, and the native
self-test passed with zero failures. In-headset testing confirmed that TR6
swimming now restores vertical stick control.

#### Zoom is the same exception, for the same reason

Binoculars, and any weapon combined with a laser sight, hand the camera to a
dedicated zoom camera (`BinocularCamera_TR4`/`BinocularCamera_TR5`) that reads
the right stick's Y axis directly for vertical aim. With `DecoupledPitch=1`
suppressing that axis, holding the zoom got a scope that panned sideways and
never up or down — mechanically identical to the swimming bug, and missed for
the same reason: the head is not a substitute for the stick where the *stick*
is what the game reads.

Confirmed by decompiling `ProcessLooking`, the function that decides — every
frame — whether the right stick means "look around" or "hand off to the zoom
camera". It makes that call from exactly two fields:

```c
if (BinocularRange != 0)  { /* mid-transition, either direction */ }
if (BinocularOn < 0)      { /* leaving */ }
```

`BinocularRange` is a ramp counter, nonzero for the whole entering/leaving
transition; `BinocularOn` goes negative on the way out and (per `CalculateNewCamera`,
which sets it) settles to a steady nonzero value once fully zoomed in. So
`BinocularOn != 0 || BinocularRange != 0` is not an approximation of "currently
zoomed" — it is the game's own boundary, read rather than guessed, exposed as
`IsOpticsZoomed()` next to `LaraWaterStatus()` in `GameDll.cpp`.

`DecoupledPitchZoomOff` (on by default) hands stick pitch back for exactly the
same lifetime this reports true:

```
pad: optics zoom ENTERED -- stick pitch RESTORED for the zoom camera
pad: optics zoom left -- stick pitch decoupled
```

Two more symptoms were reported alongside the frozen pitch — the wrong vignette
(binocular instead of sniper scope) when zoomed with a laser-sighted rifle, and
the laser dot sitting off from where the shot actually goes — and both are
**confirmed fixed by the same change**, not a separate one. Neither was
investigated on its own; both are exactly what a frozen vertical aim looks like
one layer further downstream, the zoom camera's own state no longer tracking
where the head is actually looking the moment its stick input got zeroed, with
the overlay and the laser dot both drawn from that same stuck aim vector. One
root cause, three symptoms, confirmed in play after `DecoupledPitchZoomOff`
landed.

#### Phase 10 settings

| Setting | Default | What it does |
|---|---|---|
| `DecoupledPitch` | `1` | Drop the right stick's vertical axis so only the headset pitches the view. `0` restores the stock two-axis stick |
| `DecoupledPitchChord` | `1` | Hold RT + RB to get stick pitch back while held. Never takes pitch away; does nothing when `DecoupledPitch=0` |
| `DecoupledPitchWaterOff` | `1` | Restore stick pitch automatically while Lara is in water. TR4/TR5 read her own `water_status` (`WADE` counts); TR6 asks its native water-volume query about her position |
| `DecoupledPitchZoomOff` | `1` | Restore stick pitch automatically while zoomed through binoculars or a laser-sighted weapon, read from the same `BinocularOn`/`BinocularRange` fields the game itself checks |

---

### Phase 11: ceiling clamp

In a low tunnel or a crawlspace the game camera already sits close to the
ceiling. Add positional tracking on top and leaning or sitting up pushes the eye
straight through it — you end up looking at the back faces of the level from
inside the rock.

Phase 11 caps how high the tracked head may rise.

> **Superseded in part by Phase 15.** Everything below about *what* the clamp does
> and why it only ever subtracts still holds, but the quantity it clamps moved.
> Capping tracking-space **height** is only the same thing as capping the eye's
> world height while the game camera has no pitch; it now clamps the world offset
> that is actually used, on the way out. The settings are unchanged.

#### It clamps; it does not move you

The obvious fix is to drop the camera toward torso height when headroom is
short. That is rejected deliberately.

A clamp is **subtractive**: it can only ever remove motion you would have had,
and it never introduces any. Lowering the camera is **additive** — the world
slides under you without your asking, which is unrequested vertical motion, the
same class of thing that makes stick pitch uncomfortable. In a headset that
matters more than the tidier-looking result.

So the head rises until it nearly touches, and then stops. Everything below the
cap behaves exactly as before: ducking, leaning and every rotation pass through
untouched, and the whole feature is a no-op until you actually run out of room.

#### Where the clamp is applied, and why it must be there

In `VRSystem::BeginFrame`, on the **raw pose, before it is inverted**:

```c
vr::HmdMatrix34_t pose = hmd.mDeviceToAbsoluteTracking;
...                                     // cap pose.m[1][3] here
m_headFromTracking = InvertRigid(FromHmd(pose));
```

That is the only point at which the head is still a plain **position**. After
`InvertRigid` it is a view transform whose translation column is `−Rᵀp`, so
clamping the Y there would move the eye **sideways** as well as down — the
rotation is mixed into every component.

The arithmetic is then direct. With a seated origin, pose Y is height above the
seated zero, and the eye sits exactly at the game camera when that is `0`, so the
camera rises by `poseY × WorldUnitsPerMetre`. Cap that at the room's headroom
less `CeilingMarginUnits` and the eye cannot pass the ceiling:

```
maxRise = (headroom − CeilingMarginUnits) / unitsPerMetre
```

Clamped to zero when it goes negative — that is the case where the camera is
already at or above the ceiling, and the right answer is "do not rise at all"
rather than a negative cap that would push you down.

#### Where headroom comes from

The culling already reads the camera position and every room's bounding box each
frame, so headroom costs nothing extra. `list[0]` is the room the game camera is
in, and **TR's Y is down-positive**, which makes a room's `YMin` its *ceiling*:

(Phase 7B moved this into `GameDll.cpp` and made it read the camera's own room
on demand, so it no longer goes stale when the culling is switched off.)

```
headroom = camY − room.YMin
```

`CameraHeadroom()` publishes it, returning false before the first rendered frame
and in menus. Callers must read that as **unknown**, never as "no headroom" —
otherwise the clamp would pin the head to the floor on every menu screen.

#### The bounding-box limitation, and why it is acceptable

Headroom is the room's **bounding box**, so it reports the highest ceiling
anywhere in that room. Two cases:

- **Uniformly low rooms** — tunnels, crawlspaces, ducts. The box is exact, and
  this is precisely where a head clips through in the first place.
- **A low alcove off a tall hall** — the box reports the hall, so the clamp
  simply does not engage.

That is **wrong in the safe direction**: it can fail to clamp, but it can never
clamp somewhere roomy. A false clamp in an open room would feel like an
invisible ceiling and be far worse than the artifact it prevents.

Getting it exact would mean calling the engine's own `GetCeiling` for the sector
under the camera, which costs a new per-build global in the
[address table](#phase-7-culling-fix) for four builds — worth doing only if the
box version turns out to miss real cases.

#### Shared plumbing

Headroom rides on the same `GameDll` per-frame room read that
[Phase 10](#phase-10-decoupled-pitch)'s water detection uses, and resolves
through the same per-build address table as
[Phase 7](#phase-7-culling-fix). One consequence worth stating: on a game build
whose timestamp is not in that table, the culling fix, the swimming exception
*and* the ceiling clamp all go quiet together. They fail safe and say so in the
log rather than reading a wrong address.

It logs once, the first time it bites:

```
vr: ceiling clamp active -- headroom 892 units, head capped at 0.24 m above the seated zero
```

One-shot rather than per-frame, so a long crawl does not fill the log — which
does mean it reports *that* it engaged, not how often.

#### The comfort cost, stated honestly

Holding the view still while your body keeps rising is itself a mismatch: your
inner ear says you moved and the image says you did not, and that reads as **the
ceiling receding from you** rather than as your head stopping. It is a real
effect and it is the reason an alternative exists — fading to black on
penetration instead, which moves nothing and simply stops you seeing through the
geometry.

That alternative is not in this build. The clamp is what is here, and the
trade-off is: no clipping through ceilings, at the price of a mild sense of the
world backing away when you sit up in a vent.

#### Phase 11 settings

| Setting | Default | What it does |
|---|---|---|
| `CeilingClearance` | `1` | Cap the tracked head's height so the eye stays below the room's ceiling. `0` restores the uncapped head |
| `CeilingMarginUnits` | `128` | How close the eye may get to the ceiling, in world units — about 0.30 m at the default scale. Raise if you still clip through; lower if the cap arrives too early |

---

#### Builds, and what happens to an unknown one

The address table now carries **only builds with a PDB**. The old table had a
second pair of rows derived by applying a uniform per-DLL shift to the newer
build's addresses, marked UNVERIFIED — a reasonable thing to do when the
alternative was nothing, and not reasonable now that the alternative is running
`pdbdump` against that build's own PDB.

An unrecognised build is named in the log along with the ones that are known, and
the culling, the ceiling clamp, the swimming exception and the sky fix all stand
down for it. That is the honest failure: every address would otherwise be a
guess, and one of them is a hook target.

#### TR6

TR6 uses separate room structures and culling hooks, with per-eye scene replay
(see [Phase 6](#phase-6-tr6-support)). Its dedicated sky-mesh scope now applies
the infinity-depth fix within that replay; see Phase 12 below.

---

### Phase 12: sky fix

**Symptom.** Outdoors, the sky is a painted sphere a few metres away. Distant
cliffs sit *behind* it, and leaning or IPD makes the dome slide. On a monitor
the same mesh is fine.

**Cause.** `DrawSkyHD` in `tomb4.dll` / `tomb5.dll` already does the
classic monitor-correct thing: it pushes a copy of the current matrix onto the
matrix stack and **zeros its translation** before drawing `hd_sky` through it.
Confirmed in the disassembly — the pushed copy's three translation floats are
overwritten with `0` right after the copy is made. The dome is centred on the
game camera, so there is no parallax from walking. That is optical infinity for
one viewpoint.

The stereo path then composes the per-eye transform — IPD plus any 6DOF head
offset — on top (`EyeOffsetMode=3`: `P' = P * E`, or one of the other modes'
equivalent). The dome's vertices still sit at a finite mesh radius, so that
translation gives them stereo disparity equal to a few metres, and the engine's
own depth range is still in effect, so the dome's fragments can win a depth
test against farther world geometry.

`tools\xrefs.py` against both DLLs reports a single caller:

```
DrawSkyHD            <- PrintRoomsList (x1)
```

That hook covers Remastered sky geometry. Classic graphics instead use
`SkyDrawPhase`, which emits cloud layers and horizon geometry through the native
command buffer. The Classic hook flushes earlier world commands before entering
the sky scope and finishes sky commands inside it, so normal objects keep their
stereo depth. The supported TR4/5 builds have verified function addresses and
prologues in `src/SkyBindings.h`.

TR6 uses a separate hook on `DrawRoom_SYS_D3D_ROOM`, restricted to the exact
`SYS_DRAW_BUFFER::pSkyRoom` mesh. It works in both graphics modes and inside the
per-eye scene replay. Ordinary room meshes retain their native depth.

**Fix.** `src\Sky.cpp` hooks `DrawSkyHD` and sets a flag for the life of that
call. Every `validate_draw` that runs underneath it computes the per-eye
transform once and, when the flag is set, zeros its translation before using it
— which reaches whichever `EyeOffsetMode` is active, since all four route that
same transform into the view matrix, the model matrix or the projection.
Looking around still turns the sky; leaning and IPD do not. Every duplicated
`ogl_draw` / `ogl_drawVB` underneath it sets `glDepthRange(1, 1)` for that draw
and restores the engine's range afterwards, so the fragments land on the far
plane and cannot win a depth test against the world. `SkyAtInfinity=0` is the
stock behaviour exactly: the hook is not installed.

The stolen window is the same 5-byte PIC `mov [rsp+8], rbx` as
`S_GetObjectBounds`, and it is the same bytes in both DLLs:

| DLL | `DrawSkyHD` RVA | size |
|---|---|---|
| `tomb4.dll` | `0x000C4CA0` | 1207 |
| `tomb5.dll` | `0x000B97F0` | 1195 |

##### Where the code is

| file | what it holds |
|---|---|
| `src\Sky.cpp` | Remastered, Classic queued-sky and TR6 sky-mesh scopes |
| `src\SkyBindings.h` | verified Classic/TR6 addresses and complete hook prologues |
| `src\Hooks.cpp` | the rotation-only eye transform at inject time; far-plane depth around the duplicated draw |
| `src\GameDll.cpp` | the two-row address table those RVAs live in |
| `tools\verify_addresses.py` | re-derives both RVAs and the prologue from the PDBs |

##### What to watch

```
sky: hooked tomb4.dll (Tomb Raider IV) -- sky draws use rotation-only eye transform (optical infinity) and far-plane depth
sky: first sky draw (shader N) -- rotation-only eye transform, far-plane depth
```

The health report's `sky=` count is per injected eye. Outdoors it should be
non-zero. Classic graphics also log `Classic horizon/cloud layers`, while TR6
logs `Classic/Remastered sky mesh`. A zero count indoors is normal; outdoors,
check for hook failures and the active graphics mode before diagnosing it.

The GPU verify sample skips sky draws on purpose — both eyes share a
translation-free transform there, so sampling one would report zero separation
and look like an injection failure.

##### Phase 12 settings

All in `[VR]`, documented in `TombRaiderVR.ini`.

| Setting | Default | What it does |
|---|---|---|
| `SkyAtInfinity` | `1` | The whole feature. `0` is stock finite-dome stereo, for A/B |

---

### Phase 13: laser sight fix

**Symptom.** Hold R3 to raise a scope with the laser sight combined, put the red
dot on something and shoot: the bullet lands about a **foot above** the dot.
Horizontally it is dead on. On a monitor the two agree exactly, which is the
whole point of the laser sight.

#### The dot is not in the world

That was the assumption worth killing first, because it makes the bug look
impossible: if the dot and the impact were both world geometry rendered through
one view, no rendering error could separate them.

`DrawBinoculars` (`tomb5.dll` RVA `0x000C5540`) takes a `LaserSight` branch at
`+0x66`, and what it does there is build a **screen-space quad**:

```
rbx = target_mesh_ptr
sx  = (phd_scr_right  - phd_scr_left + 1) / (mesh[0x30] - mesh[0x48])
sy  = (phd_scr_bottom - phd_scr_top  + 1) / (mesh[0x02] - mesh[0x32])
for each vertex:
    raw_vbuf[i].x = v.x * sx + 160.0      ; the old 320x240 half-extents
    raw_vbuf[i].y = v.y * sy + 120.0
    raw_vbuf[i].z = 0                     ; <- no depth at all
```

`160.0` and `120.0` are literal floats in `.rdata` (`0x0019C200`, `0x0019C1D8`),
and `z` is written as zero. `tools\xrefs.py` places the whole thing in the 2D
pass:

```
DrawBinoculars       <- S_OutputPolyList (x1)
DrawNormalLaserSight <- DrawBinoculars (x1)
```

So the dot is a **screen-centre crosshair drawn in the overlay pass**, scaled to
fill the screen rect. It has no world position and never did.

Both DLLs carry the same code at different addresses — the sizes are identical to
the byte, which is the cross-check that says they are one source:

| | `tomb4.dll` | `tomb5.dll` | size |
|---|---|---|---|
| `DrawBinoculars` | `0x000D2270` | `0x000C5540` | 1412 |
| `DrawNormalLaserSight` | `0x000D1E40` | `0x000C5110` | 869 |
| `GetTargetOnLOS` | `0x00015860` | `0x000132F0` | 2385 / 3792 |

Nothing here is hooked or patched. The addresses are the evidence trail for the
diagnosis, not an interface the fix depends on — which is why this phase needs no
row in the address table and works on both games without knowing which is live.

#### The bullet is

`BinocularCamera_TR5` (`0x000D7C20`) raycasts twice, and both calls take the same
two arguments:

```
0x000D84E1  lea  rdx, [camera+0x10]      ; camera.target
0x000D84EE  lea  rcx, [camera]           ; camera.pos
0x000D84F5  call GetTargetOnLOS          ; r8d = 1  -> this one fires
...
0x000D8502  lea  rdx, [camera+0x10]
0x000D850C  lea  rcx, [camera]
0x000D8513  call GetTargetOnLOS          ; r8d = 0  -> this one only looks
```

`GetTargetOnLOS` (`0x000132F0`) copies the target into a **local** at `rbp-0x31`
before handing it to `LOS`, so `camera.target` itself is never clipped — the hit
point exists only on that stack frame, where `TriggerRicochetSpark` and
`DoBloodSplat` consume it. The impact is real world geometry at the end of a ray
out of `camera.pos`, and nothing global remembers where it landed.

#### Why VR pulls them apart

Both things are on **one line through `camera.pos`** — that is why they agree on a
monitor, where your eye is on that line by construction. `phd_LookAt` builds the
view from `camera.pos` toward `camera.target`, so the crosshair's screen centre
*is* the ray.

The mod draws the 2D layer on the world-locked panel at `HudDepthMetres` (4 m),
so the crosshair ends up 4 m along that line while the impact is at the wall.
**Two points on a line project to the same pixel only from an eye that is on the
line**, and a tracked head is displaced from the game camera. The error at the
target is

```
error = h * (D / Z - 1)
```

for a head offset `h`, target distance `D` and panel depth `Z`. At `h = 0.3 m`,
`D = 10 m`, `Z = 4 m` that is **0.45 m** — the reported foot and a half. It reads
as purely vertical because seated your lateral offset is nearly zero while your
height offset is not; the same session's log had the head 1.21 m above the seated
zero (`vr: ceiling clamp active`).

The mechanism is falsifiable from the ini alone, without a rebuild: raising
`HudDepthMetres` shrinks the error and lowering it doubles it, because `Z` is
right there in the formula.

#### Fix: put the head centre back on the line

Not the depth. Matching depths would mean knowing where the shot landed — a sixth
game-DLL hook on `LOS`, filtered to the call whose `start` is `&camera` — and it
would drag the **whole 2D layer's depth** along with the raycast, so sweeping the
scope from a crate at 2 m to a corridor at 50 m would haul the overlay through
the entire vergence range every frame. Worse artefact than the bug.

Instead, `OpticsHeadAtCamera` holds the head **centre** at the game camera for
the life of the optic. Every point on the aim line then projects to one pixel at
**every distance**, and the mod never has to learn the hit point at all.

**The IPD stays, and that is the part that matters.** The crosshair sits at
`(0, 0, -Z)` in the camera's frame — on the aim axis for *any* `Z` — so with the
head centre on `camera.pos` the **midpoint between the eyes is on the aim line
even though neither pupil is**. The two eyes' errors are equal and opposite:
they cancel in the fused direction, leaving the dot floating slightly in front of
the wall rather than resting on it. A vergence artefact, not an aiming error, and
the shot goes where the dot points. So the world keeps every bit of its stereo
depth — this is not a mono switch, and it does not need to be.

It reuses the drop that already existed. `VRSystem::HeadView` and
`VRSystem::EyeView` both zero the head pose's three translation floats when
`PositionalTracking=0`; the flag is OR-ed into that same condition, and
`m_eyeFromHead` is deliberately left alone:

```cpp
Affine head = m_headFromTracking;
if (!c.positionalTracking || m_headAtCamera) {
    head.r[0][3] = head.r[1][3] = head.r[2][3] = 0.0f;
}
```

Which is why the fix could be **tested before it was written**: run the whole
session at `PositionalTracking=0`, raise the scope, and the dot lines up. The
shipped version is that behaviour narrowed to the zoom.

**Latched once per frame**, in `Detour_ogl_present` beside the other game-DLL
reads, gated on the `IsOpticsZoomed()` Phase 10 already added. Not polled per
draw, and that is not an optimisation: the world draws, the 2D panel, the video
panel and the culling frustum all read the eye transform within one frame and all
have to agree about where the head is. A value read out of game memory mid-frame
could flip between them and leave the panel in a different space from the
geometry behind it. The cost of latching at the frame boundary is that it trails
the game's own control phase by one frame — 1/60 s, on the way into a zoom ramp
that is tens of frames long.

Culling follows it deliberately. With the head back at the camera the engine's
own visible set is the correct one again, so the Phase 7B head frustum simply
stops adding rooms for as long as the optic is up.

#### What it costs

Raising an optic **moves your viewpoint** to the game camera. That is unrequested
motion, which this mod otherwise refuses to do — see Phase 11, where the ceiling
clamp only ever *subtracts* motion for exactly this reason. Three things make it
acceptable rather than hypocritical: it is bounded by how far your head is from
the camera, it happens on a deliberate button press, and it is **inherent** —
putting your eye on the aim line means moving it there. Any fix that does not
move your eye has to match the crosshair's depth to the target instead, with the
vergence problem above.

`OpticsHeadAtCamera=0` restores the stock behaviour, misalignment included.

##### Where the code is

| file | what it holds |
|---|---|
| `src\VRSystem.h` | `SetHeadAtCamera` / `headAtCamera`, and why the IPD survives it |
| `src\VRSystem.cpp` | the two places the head translation is dropped (`HeadView`, `EyeView`) |
| `src\Hooks.cpp` | the once-per-frame latch in `Detour_ogl_present` |
| `src\GameDll.cpp` | `BinocularOn` / `BinocularRange`, which `IsOpticsZoomed()` reads |

##### What to watch

```
optics: head centre HELD AT THE GAME CAMERA -- laser sight and bullet agree at every distance (eyes keep their offsets either way, so world depth is unchanged)
optics: head centre released to the tracked pose -- laser sight and bullet diverge by head offset
```

One line each way per zoom, never per frame. If neither line ever appears while
the scope is up, the latch is not firing and any alignment on screen is
`PositionalTracking=0` still being set globally.

##### Phase 13 settings

All in `[VR]`, documented in `TombRaiderVR.ini`.

| Setting | Default | What it does |
|---|---|---|
| `OpticsHeadAtCamera` | `1` | The whole feature. `0` is the stock displaced head, for A/B |
| `HudDepthMetres` | `4.0` | Phase 3's panel depth. Not part of the fix, but it is the `Z` in the error formula — the knob that proves the diagnosis |

---

### Phase 14: hide vignettes

**Symptom.** Raise the binoculars or a scope and the overlay reads as a picture of
an overlay: a rectangle hanging in space a few metres away, with your real
peripheral vision wide open all around it. The laser sight also has a transparent
red pane sitting behind its dot.

**Cause.** Every one of them is flat, full-screen artwork. `DrawBinoculars`
scales the mesh to `phd_scr_left..right` / `top..bottom` and writes it into
`raw_vbuf` with `z = 0`, so each is a 2D quad — which Phase 3 then lands on the
world-locked panel at `HudDepthMetres` along with the rest of the 2D layer.

That is not a placement bug with a better answer available. A vignette imitates
**the edge of your vision**, and the headset already has one of those: its own
field stop. Any rectangle drawn inside it is a second, smaller, wrong one. There
is nowhere to put it that helps, so the only useful fix is to not draw it.

#### What is in there

`DrawBinoculars` emits six separate things, and `tools\xrefs.py` confirms the
five functions are called from nowhere else in either DLL:

| piece | what it is | stubbed |
|---|---|---|
| `DrawNormalBinocs` | the binocular vignette | `HideBinocularOverlay` |
| `DrawVCIHeadset` | TR5's VCI visor overlay | `HideBinocularOverlay` |
| `DrawLabyrinthFishEye` | the Labyrinth fisheye | `HideBinocularOverlay` |
| `DrawNormalLaserSight` | the scope frame, and its reticle lines | `HideScopeOverlay` |
| `DoInfraRedQuad` | one untextured quad over the screen rect, vertex colour `0xFF5050FF` | `HideOpticsTint` |
| **the aiming dot** | a `DefaultSprites` sprite at the centre of the screen rect | **kept** |

**The dot is not part of any of them**, and that is the whole reason this is five
targeted stubs rather than one suppression of `DrawBinoculars`. It is drawn inline
at `DrawBinoculars+0x3A5`, after `DrawGameInfo`, gated on `LaserSightActive` and
coloured through `LaserSightCol` — so it survives all five, still turns green on a
target, and still pulses. Phase 13 spent its whole length getting that dot to
agree with the bullet; throwing it away here would have been absurd.

`DoInfraRedQuad` deserves its own note, because its name is a trap. It was left
alone on the first pass on the assumption that it only fired in infra-red mode.
The call site says otherwise:

```
0x000C58BA  cmp  LaserSight, 0
0x000C58C1  jne  0x000C58CE       -> call DoInfraRedQuad
```

It fires **whenever the laser sight is up**, and it is drawn before the dot. That
is the red pane. Stubbing it takes the VCI headset's infra-red tint with it, since
the engine draws both through that one function — the setting says so, and the
quad is a colour wash rather than a brightness boost, so nothing in a dark level
becomes harder to see.

#### Fix: one byte, not a hook

All five are `void`, all five are called only from `DrawBinoculars`, and no caller
reads a return value. So each is switched off by writing **`0xC3` — `ret` — at its
entry**. No trampoline, no stolen instruction window, no detour to get right, and
undoing it is one byte back. The rest of that first instruction is left as dead
bytes that nothing branches into.

It holds itself to `InlineHook`'s standard anyway: the prologue is compared before
the write, so a wrong address **declines to patch and logs it** rather than
corrupting an instruction stream. Five bytes for four of them, seven for
`DoInfraRedQuad` — `sub rsp,0x28` is only four bytes, and a five-byte window would
end mid-instruction, which would mean the bytes had been read from somewhere other
than the function the PDB names.

```
  DrawNormalBinocs        48 89 5C 24 08         mov [rsp+8],    rbx
  DrawVCIHeadset          48 89 5C 24 10         mov [rsp+0x10], rbx
  DrawLabyrinthFishEye    48 89 5C 24 10         mov [rsp+0x10], rbx
  DrawNormalLaserSight    48 89 5C 24 10         mov [rsp+0x10], rbx
  DoInfraRedQuad          48 83 EC 28 45 33 C0   sub rsp,0x28 / xor r8d,r8d
```

Byte-identical between the two DLLs, which is the cross-check that says they are
one source:

| | `tomb4.dll` | `tomb5.dll` | size |
|---|---|---|---|
| `DrawNormalBinocs` | `0x000D1B00` | `0x000C4DD0` | 831 |
| `DrawVCIHeadset` | `0x000D17B0` | `0x000C4A80` | 845 |
| `DrawLabyrinthFishEye` | `0x000D1440` | `0x000C4710` | 878 |
| `DrawNormalLaserSight` | `0x000D1E40` | `0x000C5110` | 869 |
| `DoInfraRedQuad` | `0x000D21B0` | `0x000C5480` | 189 |

Patching is **per stub**, so one moved address costs its own overlay and not the
other four, and the bytes come back out on rebind — the player can switch between
TR4 and TR5 from the title screen, and a byte written into the old module has to
be restored before anything is written into the new one. `tools\verify_addresses.py`
re-derives all ten RVAs and both prologue windows from the PDBs: 219 checks, up
from 209.

##### Where the code is

| file | what it holds |
|---|---|
| `src\Overlay.cpp` | the stub table, the verified one-byte patch, and its removal |
| `src\Overlay.h` | which draw is which, and why the dot is not among them |
| `src\GameDll.cpp` | the five RVAs per DLL |
| `src\Hooks.cpp` | `OverlayUpdate()` per frame, `OverlayShutdown()` on unload |
| `tools\verify_addresses.py` | re-derives all of it from the PDBs |

##### What to watch

```
overlay: 5 optic overlay draw(s) stubbed in tomb5.dll (Tomb Raider V) -- binocular=1 scope=1 tint=1. The laser dot is a separate sprite and is untouched.
```

Once, when a supported build is bound. A `prologue mismatch` line instead names
the one overlay that was left alone rather than patched blind, and the other four
still go.

##### Phase 14 settings

All in `[VR]`, documented in `TombRaiderVR.ini`.

| Setting | Default | What it does |
|---|---|---|
| `HideBinocularOverlay` | `1` | The binocular vignette, the VCI visor, the Labyrinth fisheye |
| `HideScopeOverlay` | `1` | The scope frame. `0` brings its crosshair lines back while the binocular circles stay gone |
| `HideOpticsTint` | `1` | The red pane behind the dot. `0` brings it back, and the VCI infra-red tint with it |

All three `0` is stock behaviour and patches nothing at all.

---

### Phase 15: the stick stops displacing you

**Symptom.** Sit perfectly still and swing the look stick: your viewpoint travels
sideways, into walls the game's own camera collision thinks are clear. Pitch the
camera and a forward lean turns into rise and fall, through ceilings. Turning
`PositionalTracking=0` fixes it and costs you all of 6DOF.

**What was wanted**, and it is worth quoting because three attempts missed it:
*when `PositionalTracking=1`, the camera should behave like `PositionalTracking=1`
for HMD movement and like `PositionalTracking=0` for analog stick movement.*

#### Cause

Composing `finalView = EyeView * gameView` puts the eye at

```
p_eye = camPos − R_g^T · R_e^T · t_e
```

`R_g` is the **game camera's** rotation. The head's offset is therefore carried in
a frame the game rotates, so rotating the camera **sweeps the eye on an arc of
radius |offset|** with the player motionless. 0.4 m of lean is 338 world units of
sideways travel over a 180° turn. `PositionalTracking=0` only appears to fix it by
making `t_e` zero — there is no arc when there is no radius.

#### Fix: integrate the offset in world space

Keep the offset in world units and move it only by what the headset did:

```
offsetWorld += R_camera^T · (thisFrame − lastFrame)
p_eye        = camPos + offsetWorld
```

Rotate the camera and `thisFrame == lastFrame`, so the offset does not change, so
the eye does not move — `PositionalTracking=0`'s behaviour for anything the camera
does. Move your head and the delta is applied in the frame you are facing **at
that moment**, so full 6DOF is intact and leaning forward still goes into the
screen — `PositionalTracking=1`'s behaviour for the headset. Camera *translation*
still carries you along, because the offset is measured from `camPos`.

**Integrating the delta is the whole trick**, and it is what separates this from
the two designs that came before it. Freezing a reference frame gives the same
no-sweep property, but it leaves "forward" pointing wherever it pointed when the
anchor was set — and TR's camera is not yours. It is a third-person orbit camera
the engine re-aims constantly: following Lara through a turn, swinging in a
corridor, cutscenes, flybys. A frozen frame decays into "leaning does something
arbitrary" within a minute of play. Re-deriving the frame on every delta has
nothing to decay.

#### Where it is done, and why there

In `VRSystem::WorldLockOffset`, on the **pose**, before it is inverted. That is
the only place the head is still a plain POSITION; after `InvertRigid` it is a
view transform whose translation column is `-R^T·p`, and editing that moves the
eye along two axes at once.

The conversion is cheaper than it looks, because **the pose's own rotation cancels
out**. Following the real code path for a pose `(R_p, P)`:

```
headFromTracking = (R_p^T, −R_p^T P)
ToEngineSpace conjugates by F = diag(1,−1,1) and scales the translation,
  so H = (F R_p^T F,  −s F R_p^T P)
the head's position in H's own space is  −R_h^T t_h  =  s F P
```

The rotation drops out, as it must — where the head *is* does not depend on where
it is *looking*. So the head's offset in engine view space is just its tracked
position, scaled, with the Y flip applied, plus one sign on Z to go from the mod's
−Z-forward eye space to phd view's +Z-forward. That identity and the forward/back
round trip were checked numerically against a transcription of
`FromHmd → InvertRigid → ToEngineSpace` over 500 random poses: errors of 9e-13 and
5.8e-15, i.e. float noise. The second number is the one that matters, because it
means the conversion is a bit-exact no-op when nothing needs changing, and it runs
every frame.

#### What it measures out at

| test | result |
|---|---|
| stick yaws 180°, head still | eye travels **0.0 units** (camera-framed: 338) |
| lean 0.4 m forward, camera fixed | eye moves **169.2 units** = 0.4 × 423, 100% along camera forward |
| camera walks (700, 0, −300), head still | eye moves by exactly (700, 0, −300) |

#### The cost, which is real

The offset is accumulated state, so it can drift from your physical centre. Lean
0.5 m out, stick-turn 90°, lean back to centre and the eye sits **0.71 m** from
the camera: the two legs cancelled in different world directions. That is inherent
to delta integration, not a tuning problem.

Two things bound it. `RecentreKey` (Numpad 5) re-anchors on demand, starting from
what the camera-framed behaviour would have given right then, so it never jumps
the view by more than the drift it removes. And a **camera jump over two sectors
re-anchors automatically** — level loads, cutscene cuts, flybys and teleports,
where a carried-over offset would be meaningless. Two sectors is far enough that
no walk or camera swing reaches it in one frame.

If a long session drifts far enough to matter, the next step is a cap on the
offset's magnitude, clamped on output so walking back recovers it. Deliberately
not built yet.

#### The ceiling clamp, brought along

Phase 11 capped `pose.m[1][3]` — tracking-space **height** — which is only the
same quantity as the eye's world height while `R_g` has no pitch. It now clamps
the offset that is actually used, and does it **on the way out**, leaving the
integrated state alone, so walking into a taller room gives your real height
straight back. `CeilingClearance` and `CeilingMarginUnits` keep their names and
their meaning.

For TR4/5 first-to-third-person recentering, and the distinction between this
ceiling clamp and the current cold-start camera correction, see
[Third-person camera clamping and startup status](#third-person-camera-clamping-and-startup-status).

#### TR6 follow-up: restoring the camera below ceilings and inside walls

TR6 later exposed two gaps in that work. The visible symptom was intermittent
but severe: the headset camera could sit above a room's ceiling or behind its
walls, with Lara no longer visible, even though the third-person chase camera
itself was in a valid position.

The first cause was not collision at all. Stereo obtains poses through
`IVRCompositor::WaitGetPoses`, and that call uses the compositor's tracking
space. `SeatedOrigin=1` had only been passed explicitly to the mono
`GetDeviceToAbsoluteTrackingPose` path. In the failing TR6 session the
compositor returned standing-space height, and the log showed about `+500`
world units — roughly 1.18 m at the configured scale — being added above the
chase camera before any physical head movement. TR6 stereo now selects the
configured seated or standing compositor space before `WaitGetPoses`. This is
gated to TR6 so the established TR4/TR5 pose path is unchanged.

The second cause was a mixed reference frame in the first TR6 ceiling attempt.
The world-offset conversion used TR6's rendered camera matrix while the GMX
room lookup used the separate legacy `gcamCamera` position. During TR6's
offscreen scene chain those values need not describe the same point, so the
clamp could choose the wrong overlapping room box; the diagnostic symptom was
the impossible-looking `headroom 0 units` result.

The clean path uses one camera for the complete calculation:

- `CameraViewFrame` reads TR6's column-major, `-Z`-forward rendered camera
  matrix, recovers its world position with `-R^T * t`, and converts the rotation
  to Phase 15's `+Z`-forward contract.
- `CameraHeadroom` tests that exact recovered position against the active GMX
  room boxes in all three dimensions. If boxes overlap, it takes the largest
  valid headroom, avoiding a false ceiling at a shared boundary.
- `WorldLockOffset` then clamps the actual world-Y eye displacement against
  that room ceiling. Camera pitch can no longer rotate a forward or sideways
  tracking offset into unbounded vertical displacement.

This restores the stable TR6 camera placement while preserving full headset
6DOF and stick-independent world locking. The pickup/candy-bar culling hooks and
the swimming pitch exception were not changed. The release build completed
with zero warnings or errors, all 219 address checks agreed with the PDBs, and
the self-test completed with zero failures. The deployed DLL for this fix had
SHA-256
`D84D6BF9A9E7C535FB0151395D6165E4D533AD4F1FC637404C56B624B99B62D1`.

##### Where the code is

| file | what it holds |
|---|---|
| `src\VRSystem.cpp` | `WorldLockOffset` — the integration, the re-anchors, the ceiling clamp on output, and TR6's configured compositor tracking space |
| `src\VRSystem.h` | the offset state and `RecentreOffset()` |
| `src\GameDll.cpp` | `CameraViewFrame` — TR4/TR5's `w2v_matrix` or TR6's rendered matrix; TR6 GMX room headroom uses the same recovered position |
| `src\Hooks.cpp` | `RecentreKey` in the tuning-key poll |

##### What to watch

```
vr: head offset re-anchored to the game camera
vr: ceiling clamp active -- headroom 892 units, eye held 764 units above the camera
tr6 camera: stereo tracking space set to seated as configured
tr6 camera: world frame bound at tomb6.dll+0x29DCC0; world-space head offset and ceiling clamp active
```

These are not per-frame diagnostics: re-anchoring logs once per press or camera
jump, the clamp logs the first time it bites, and the two TR6 camera lines each
appear once when that game establishes its configured frame.

##### Phase 15 settings

All in `[VR]`, documented in `TombRaiderVR.ini`.

| Setting | Default | What it does |
|---|---|---|
| `HeadOffsetFrame` | `world` | Where the head's displacement lives. `camera` is the old behaviour, for A/B in the same session |
| `RecentreKey` | `0x65` | Numpad 5. Re-anchor the offset to the game camera. `0` disables |
| `PositionalTracking` | `1` | Unchanged, and no longer the lever for this: at `1` the stick already behaves as though it were `0` |

---

### Phase 16: TR6 Native Stereo Support

Phase 6 made Angel of Darkness stereo-correct with AER, but its two eyes came
from different game frames. Phase 16 renders **both eyes from the same game
frame** by replaying TR6's complete render-only scene boundary. This is the
native stereo path now used by default, and it has been confirmed working in
the headset on the supported `tomb6.dll` build.

#### Why TR4/TR5's native path still cannot be reused

TR4 and TR5 render most world draws directly into the target represented by
`FBO_default`. Their native path can change the viewport and issue each draw
twice, once into each half of the double-wide VR texture.

TR6 renders 98.8% of its measured world draws into engine-owned offscreen
textures instead. Its final composite samples those textures over their full
0–1 UV range. Splitting those individual draws between two halves either leaves
the final target with almost nothing to duplicate or corrupts the intermediate
textures that the composite expects to be whole. Native TR6 stereo therefore
has to sit **above the complete offscreen pipeline**, not inside each final draw
call.

#### The PDB supplied the missing boundary

The new `tomb6.pdb` exposes names and exact RVAs for the scene pipeline:

| Symbol | RVA | PDB size | Role |
|---|---:|---:|---|
| `App_Render_Scene_PlanarReflection` | `0x001B0AC0` | 2,208 bytes | Builds and renders the planar-reflection pass |
| `App_Render_Scene_PostProcess_SpecialCameras` | `0x001B1360` | 724 bytes | Processes special-camera targets |
| `App_Render_Scene_Main` | `0x001B1640` | 1,624 bytes | Renders the main scene from prepared draw data |
| `App_Render_Scene` | `0x001B1CA0` | 2,192 bytes | Owns the complete scene, reflection, postprocess and final-composite sequence |

The decorated name `?App_Render_Scene@@YAXXZ` proves the hook signature is
`void App_Render_Scene()`. Disassembly shows one game-loop call at RVA
`0x000BD59A`, immediately followed by `sysEndScene` at `0x000BD59F`.
`App_Render_Scene` itself constructs its local draw state, calculates visible
render data, updates room/character/effect render data, renders planar
reflections, calls `App_Render_Scene_Main`, runs the special-camera postprocess,
flushes commands and performs the final scene extras. It is therefore a
self-contained render boundary rather than a function that only consumes a
one-shot queue prepared by simulation.

That placement is the crucial fact: invoking this function twice repeats
rendering, while input, physics, animation control, audio, the outer game loop,
`sysEndScene` and `ogl_present` still execute once.

#### One game frame, two complete scene passes

The detour performs this sequence:

```text
TR6 game loop advances once
  App_Render_Scene detour
    left eye
      select eye 0 matrices
      clear and bind the single-eye scratch FBO
      run the original App_Render_Scene in full
      blit the finished composite to the left half of the VR target
    right eye
      select eye 1 matrices
      clear and reuse the same scratch FBO
      run the original App_Render_Scene in full
      blit the finished composite to the right half of the VR target
    restore the double-wide stereo FBO
  sysEndScene runs once
  ogl_present submits both halves together
```

Both eye images consequently use the same simulation state and current tracked
pose. They differ only through the eye selected by `g_currentEye`, which drives
the existing asymmetric HMD projection, IPD offset and 6DOF head transform.

#### Reusing TR6's intermediate targets safely

The implementation does not clone or widen TR6's private render targets. Each
eye runs sequentially through the engine's original target layout. When the
left pass finishes, its final composite is copied into the double-wide VR
texture before the right pass begins; the right pass can then overwrite every
intermediate without touching the saved left image.

The final composite for each pass is redirected through `FBO_default` into the
single-eye scratch framebuffer already developed for AER. The scratch uses the
engine's render dimensions, while `BlitMonoToHalf` scales the result to the
runtime-recommended per-eye dimensions. The per-eye projection already carries
the headset aspect, so that rescale is intentional.

After the second blit, the detour restores `FBO_default` and the bound framebuffer
to the double-wide stereo target. Anything TR6 draws between the scene return
and `ogl_present`—including ordinary UI—continues through the established
per-draw stereo/HUD path. The scissor-test enable state is also restored because
the blits temporarily disable it.

#### How the existing draw hooks change inside the replay

Two small gates make the full-scene replay compose correctly with the original
TR4/TR5 stereo machinery:

- `g_inNativeTr6Scene` makes `DuplicatePerEye` call each low-level draw only
  once. The whole scene function is already running per eye; duplicating each
  draw again would render four scene passes and overwrite the results.
- `validate_draw` accepts offscreen world passes while that flag is set. TR6's
  world matrices therefore receive the selected eye transform throughout the
  intermediate pipeline instead of only when the engine targets its logical
  backbuffer.

Outside `App_Render_Scene`, the flag is false and the existing TR4/TR5, menu,
HUD and FMV behavior is unchanged.

#### Exact-build hook and automatic AER fallback

The new hook is installed dynamically after `tomb6.dll` is resident and
`gGame == 2`. The supported DLL has PE timestamp `0x696B49A4`; the supplied DLL
and the installed Steam DLL were also confirmed byte-identical. At
`App_Render_Scene` the installer requires this position-independent seven-byte
prologue:

```text
48 8B C4             mov rax, rsp
48 89 58 08          mov [rax+8], rbx
```

Both the timestamp and bytes are checked before anything is patched. A future
game build with a different timestamp, a moved function or a changed prologue
is left untouched. If `AlternateEyeGame6=1`, the established AER path then
engages automatically rather than risking an unknown address.

Native mode does not use `AlternateEyeMinOffscreen`. The real
`App_Render_Scene` call is its scope, so menus and FMVs need no heuristic.
The offscreen-draw threshold remains only for AER, where the entire coming game
frame must be assigned to one eye before any of it renders.

#### Configuration, logs and performance

| Setting | Default | What it does |
|---|---|---|
| `NativeStereoGame6` | `1` | Run the complete TR6 render scene once per eye |
| `AlternateEyeGame6` | `1` | Fall back to AER if native stereo is disabled or its hook cannot be installed safely |
| `AlternateEyeMinOffscreen` | `50` | AER-only gameplay/menu threshold; ignored by native stereo |

An older installed INI does not need editing: a missing `NativeStereoGame6`
key inherits the compiled default of `1`. Set it explicitly to `0` for an A/B
test or to force the AER fallback.

Successful activation produces these one-shot log lines:

```text
hook[TR6 App_Render_Scene]: ... (stole 7, tramp ...)
tr6: native scene hook installed (tomb6.dll+0x1B1CA0)
tr6: native stereo active -- App_Render_Scene and its complete offscreen/postprocess chain now render once per eye
```

The periodic performance report distinguishes the cost from AER:

```text
perf: 72.4 fps rendered -- TR6 native stereo, two scene passes per frame
```

Native stereo roughly doubles TR6's scene-rendering work, but unlike AER it
does not deliberately halve the update frequency of each eye. If the system
maintains 90 game frames per second, both eyes receive 90 newly rendered images
from the same 90 simulation frames.

#### Validation and code locations

The release build completed with zero compiler warnings and errors. The
installed `tomb6.dll` matched the symbolized input, its timestamp and hook bytes
were read directly from the installed file, and the existing address verifier
still passed all 219 checks. Final in-headset testing confirmed that TR6 native
stereo works correctly.

| File | What changed |
|---|---|
| `src\Hooks.cpp` | TR6 build detection, dynamic scene hook, two-eye replay, offscreen injection gate, draw-duplication guard and AER fallback selection |
| `src\Config.h` / `src\Config.cpp` | `NativeStereoGame6`, enabled by default |
| `TombRaiderVR.ini` | User-facing native/AER controls and exact behavior |
| `src\DefaultIni.h` | Regenerated embedded configuration for fresh installs |

This phase changes TR6's stereo renderer only. Its culling work is documented
separately in Phase 17; its ceiling, sky, optics and world-locked camera-offset
gaps remain separate work because TR6 still has no corresponding row in
`GameDll.cpp`.

---

### Phase 17: TR6 Culling

> **Superseded in part by [Phase 20](#phase-20-tr6-pickup-and-scene-object-retention).**
> The all-room output descriptors, far-plane extension and exact render-only
> bounds policy remain. The private second map pass, replacement room seeds,
> expanded room AABBs and tracked camera on the main `Calculate` call were
> removed because they disturbed TR6's object preparation and hid small
> stock-visible pickups.

TR6 native stereo exposed a second camera problem. Turning the headset away
from Angel of Darkness's third-person camera revealed blue holes where walls,
floors and other room geometry had vanished. Lara facing the missing geometry
did not help. Rotating the **right stick until the game camera was directly
behind Lara** made geometry in front of her return.

That distinction identified the owner of the visibility decision: this was not
Lara-facing logic and not a stereo-eye error. TR6 was still culling against the
third-person camera while the headset was rendering a different direction.
TR4 and TR5 do not use this code; their culling fix remains Phase 7/7B.

#### Why the TR4/TR5 fix cannot be reused

TR4 and TR5 expose their room traversal through `PrintRoomsList` and use the
layouts in `GameDll.cpp` and `PortalCull.cpp`. TR6 is a different engine. Its
room selection, portal rectangles, render-run flags and final room drawing all
live in `tomb6.dll`, with different structures and call boundaries.

The supplied TR6 symbols made the relevant path identifiable:

| Symbol | RVA | PDB size | Role |
|---|---:|---:|---|
| `ClippedOBB_CPP` | `0x001A4380` | 645 bytes | Shared oriented-bounds test used by room runs, meshes, shadows and gameplay |
| `SYS_DRAW_CRP::Calculate` | `0x001A6DB0` | 4,303 bytes | Builds portal rectangles and the render CRP |
| `mapCalcVisibleRooms` | `0x001A8290` | 1,246 bytes | Builds the map-side linked list of visible rooms |
| `mapDrawRoomList` | `0x0014E370` | 1,009 bytes | Prepares room data after simulation |
| `ClipRoom_SYS_D3D_ROOM` | `0x001AF7F0` | 362 bytes | Sets visibility bits for the 0x40-byte render runs in one room |
| `App_Render_Scene_Main` | `0x001B1640` | 1,624 bytes | Consumes the completed CRP and draws rooms |
| `SYS_DRAW_CRP::CalculateCharacters` | `0x001A5E50` | 843 bytes | Builds the character draw pool and performs its own OBB reject |
| `SYS_DRAW_CRP::CalculateObjectsAnimated_DynamicLight` | `0x001A61A0` | 903 bytes | Builds dynamic-lit animated-object entries |
| `SYS_DRAW_CRP::CalculateObjectsAnimated_StaticLight` | `0x001A6530` | 862 bytes | Builds static-lit animated-object entries, including furniture props |
| `SYS_DRAW_CRP::CalculateWater` | `0x001A6A60` | 840 bytes | Builds water entries through three additional OBB call sites |

The associated layouts matter as much as the function names:

- `SYS_DRAW_CAMERA_VIEW` is 400 bytes: projection at `+0`, camera at `+64`,
  combined camera-projection at `+128`, viewport at `+192`, and its embedded
  `SYS_DRAW_CRP` at `+224`.
- Every `SYS_DRAW_ITEM_POOL` has a 24-byte header containing capacity, item
  count, needed count and data pointer.
- A `SYS_DRAW_CRP::ROOM_PORTALS_DESC` is eight bytes: room index, first portal
  rectangle and portal count.
- Both the CRP room pool and level room table have a verified maximum of 192.
- The current GMX holds its room-pointer table at `+0x1A0` and count at
  `+0x7A0`. `ROOM_HEADER_TAG::bIsFlipRoom` at `+0x218` identifies inactive
  alternate room copies that must not be submitted.
- Each room header stores its world AABB minimum at `+0xA0` and maximum at
  `+0xB0`. `Calculate` accepts an input seed only if the camera lies inside
  that AABB, even when the room pointer is already present in the input pool.

#### What was tried, and what each result proved

The first attempt changed only `SYS_DRAW_CRP::Calculate`. For the two verified
render call sites it copied the 400-byte camera view, widened its projection to
contain both headset eyes plus `CullFovMarginDegrees`, pre-multiplied the game
camera by the tracked head transform, rebuilt the combined matrix, and passed
the copy to the original function. The render camera itself stayed untouched,
avoiding a second application of the head transform in the shaders.

The hook activated and logged a roughly 124 by 126 degree culling frustum, but
the blue holes remained. This proved that adjusting the final CRP calculation
alone did not reach the visibility decision responsible for most missing room
geometry.

The second attempt moved upstream. `mapCalcVisibleRooms` first ran normally,
then ran privately with the head camera. Its linked room list and all 192
`MAP_ROOMCLIP` records were saved, while the stock list and records were
restored before simulation continued. `mapDrawRoomList` temporarily exposed the
union only during render preparation and restored the globals afterward. AI,
triggers and gameplay therefore never observed the experimental head-visible
set.

The diagnostic result was decisive:

```text
tr6 cull: render preparation received 1 stock rooms + 0 head-only rooms (1 in the head list); simulation globals restored
```

The missing geometry was still present even though both traversals selected
the same single room. Whole-room selection was not the only culling tier.

Disassembly of `App_Render_Scene_Main` then exposed the next tier. It calls
`ClipRoom_SYS_D3D_ROOM`, which loops over 0x40-byte room runs and calls
`ClippedOBB_CPP` before setting each run's pass bit. A separate direct OBB test
rejects static meshes. Both still used the third-person camera. Returning "not
clipped" at only the verified room-run return address `0x001AF8AD` and static-
mesh return address `0x001B1814` helped somewhat, confirming this layer was
real, but many blue holes remained because absent rooms never reached it.

#### The final headset-validated correctness-first path

The working path removes the game-camera dependency from room submission,
room-associated object-list construction and the final per-object tests during
the main TR6 render calculation:

```text
map/simulation visibility remains stock
  main SYS_DRAW_CRP::Calculate call
    replace its input seeds with every active, non-flip GMX room
    temporarily expand each seed AABB just enough to contain the tracked camera
    run the original Calculate with the wide tracked-head camera
    restore every room AABB before returning to the engine
    replace the calculated room descriptors with one per active room
    assign every descriptor the full-screen portal rectangle [-1,-1,+1,+1]
  App_Render_Scene_Main
    submit every active room
    keep room runs and static meshes at the two render-only OBB sites
    keep characters, animated objects and water at their render-list OBB sites
    let normal GPU depth clipping finish visibility
```

Seeding alone was insufficient. Before traversing portals, `Calculate` tests
whether the camera point lies inside each seed room's AABB; in the observed
level this reduced 46 active seeds to five calculated rooms. The final room
descriptor replacement made all 46 room shells draw, but the character,
animated-object, static-object and water pools had already been built from
those five rooms. This is why walls improved while cabinets and drawers could
still lose geometry when the right-stick camera rotated.

During only the main render `Calculate` call, Phase 17 now saves the six AABB
floats for every active seed and extends each axis only far enough to contain
the tracked camera plus a 1024-unit guard band. The original function can then
populate every room-associated object pool through its normal code. All saved
bounds are restored immediately after that call, before the game resumes any
other work. Replacing the resulting descriptors afterward still prevents
portal traversal from removing a room merely because the right-stick camera
cannot see its portal. The full-screen rectangle is the identity clip region
expected by `mapLoadClipMatrix`; it is not an arbitrary large coordinate.

Inactive flip-room copies remain excluded, so the active and alternate forms
of a room are not drawn together. Capacity and pointers are checked before the
pools are touched. If the verified 192-room capacity is unavailable, the
override declines instead of writing past the engine allocation.

The OBB detour is deliberately not global. `ClippedOBB_CPP` is also used by
gameplay and shadows. The room-run and static-mesh return addresses always
return visible while TR6 VR culling is active. The verified character,
animated-dynamic, animated-static and three water return addresses do so only
while the render-only CRP calculation is on the stack. Every other caller,
including normal simulation work, executes the original function.

#### Distant geometry and the far plane

The remaining distant blue edge was a separate clipping tier. TR6's stock
perspective ends at 65,536 world units. Native stereo exposes wider, longer
sightlines, so the physical GPU far plane could cut distant geometry even
after every CPU room and object reject had been neutralized.

When TR6 native stereo and `PortalCulling` are active, Phase 17 automatically
uses a 262,144-unit far plane for both the conservative CPU culling projection
and the per-eye GPU projection. The near plane is unchanged. A user-provided
positive `FarClip` value remains authoritative, so the automatic extension
does not override explicit tuning. This code is inside the TR6-only scene and
culling gates and cannot change TR4 or TR5 projections.

#### Scope, safety and TR4/TR5 isolation

The original Phase 17 implementation was TR6-only. Installation required all
of the following:

- `CurrentGame() == 2`;
- `PortalCulling=1` and an active tracked VR view;
- `tomb6.dll` PE timestamp `0x696B49A4`;
- the exact verified prologue bytes at `SYS_DRAW_CRP::Calculate`,
  `mapCalcVisibleRooms`, `mapDrawRoomList` and `ClippedOBB_CPP`.

That revision installed four culling hooks atomically. Phase 20 replaces the
group with the three render-only hooks documented there and stops patching both
map functions. The TR6 scene-replay hook retains its own independent guard and
AER fallback.

No Phase 17 address exists in `tomb4.dll` or `tomb5.dll`, and none of these
detours can run while `CurrentGame()` is TR4 or TR5. Their established
`PortalCull.cpp` implementation is unchanged.

#### Logs, validation and cost

The original Phase 17 run reported the layers independently:

```text
tr6 cull: upstream visibility hooks installed (Calculate +0x1A6DB0, mapCalc +0x1A8290, drawRooms +0x14E370, room OBB +0x1A4380)
tr6 cull: SYS_DRAW_CRP::Calculate now follows the tracked head for the private room pass and render passes (... degrees, including margin)
tr6 cull: render-only static-mesh and room-run OBB rejection disabled; accepted rooms now retain all geometry for head look
tr6 cull: render-list character, animated-object and water OBB rejection disabled; props no longer follow the right-stick camera
tr6 cull: correctness-first room submission active -- ... map seeds, ... portal-visible rooms expanded to ... active rooms
tr6 cull: native-stereo far plane extended to 262144 world units
```

This is intentionally correctness-first. Submitting every active room costs
more CPU and GPU time than portal culling, and Phase 16 already renders TR6's
complete scene twice per frame. Hardware that was close to its frame-time limit
may need lower game render settings. Depth testing, near/far clipping and all
non-targeted object/shadow tests remain enabled. The far plane is extended, not
disabled, and an explicit `FarClip` setting can still replace it.

The release build completed with zero warnings and errors, the existing symbol
and address suite passed all 219 checks, and the deployed DLL matched the build
artifact at SHA-256
`3584C1B9B4A6AD994354183B7C079B608562BC5B2F876E768DB81689AF88B89B`.
Final in-headset testing confirmed that the complete path works correctly. The
early seed-AABB expansion fixes cabinets, drawers and other room-associated
geometry that previously disappeared when the right-stick camera rotated. The
render-only object OBB bypass prevents those populated entries from being
rejected again, and the 262,144-unit CPU/GPU far plane removes the remaining
distant blue holes. Room walls retain the improvement from the all-active-room
submission path.

All Phase 17 implementation is in `src\Hooks.cpp`. `PortalCulling` and
`CullFovMarginDegrees` retain their existing configuration entries; no new INI
setting was required.

---

### Phase 18: TR6 Projected-Shadow Fix

After native stereo and the Phase 17 culling path were working, Lara's shadow
still appeared twice in the headset. Its proportions were wrong, and it moved
with the view camera instead of remaining fixed to Lara and the world. Final
in-headset testing confirms that Phase 18 fixes all three symptoms while
keeping Lara's shadow enabled.

#### Cause

TR6 uses a dedicated projected-character shadow pipeline rather than drawing
Lara's shadow as ordinary scene geometry:

```text
App_DrawChar_CalcProjectedShadows
  calculate light cameras and projection records for visible characters

App_DrawChar_DrawProjectedShadows
  switch to each character's light camera
  render character depth into the projected-shadow atlas

App_Render_Scene_Main
  project the completed atlas shadows onto room geometry
```

Phase 16 intentionally allowed stereo matrix injection on every offscreen world
draw inside `App_Render_Scene`, because TR6 renders its scene through several
intermediate targets. That broad rule also reached
`App_DrawChar_DrawProjectedShadows`. Those draws are not player-camera scene
draws: they render Lara from a **light camera** to construct the shadow map.
Applying the left- and right-eye headset transforms there produced two
differently positioned and distorted depth maps. The later room projection
then exposed that error as double vision, incorrect proportions and a shadow
that appeared to move with the camera.

The supplied PDB identifies the relevant functions and data directly:

| Symbol | RVA | PDB size | Role |
|---|---:|---:|---|
| `App_DrawChar_CalcProjectedShadows` | `0x001BCE30` | 3,393 bytes | Builds up to 32 `DRAW_CHAR_SHADOW_DATA` records and their light matrices |
| `App_DrawChar_DrawProjectedShadows` | `0x001B8270` | 1,266 bytes | Renders character depth from those light cameras into the shadow atlas |
| `App_DrawRoom_DrawProjectedDepthShadow` | `0x001B06E0` | 989 bytes | Projects the completed character shadows onto rooms |
| `draw_char_shadow_data` | `0x003A3980` | 10,752 bytes | Array of 32 336-byte projected-shadow records |

`DRAW_CHAR_SHADOW_DATA` contains a validity flag, score, shadow camera,
projection, combined camera-projection, depth projection, position/falloff
vectors, near/far values, FOV and shadow-tile ID. This confirmed that the
character-depth renderer owns a separate camera and must not inherit a headset
eye transform.

#### Fix

Phase 18 installs an exact hook at
`App_DrawChar_DrawProjectedShadows` (`tomb6.dll+0x001B8270`). During that
function only, a render-thread scope flag tells `validate_draw` not to replace
the engine's projection or view matrix:

```text
left-eye App_Render_Scene
  projected-shadow depth pass -> original light camera, no eye injection
  main scene/shadow projection -> left-eye headset camera

right-eye App_Render_Scene
  projected-shadow depth pass -> same original light camera, no eye injection
  main scene/shadow projection -> right-eye headset camera
```

The light-camera shadow atlas is therefore stable and geometrically identical
for both scene passes. The scope ends as soon as character-depth rendering
returns, so `App_DrawRoom_DrawProjectedDepthShadow` and the rest of the main
scene continue receiving the correct per-eye view. Lara's shadow remains
enabled; no character or environmental shadow is deliberately removed.

The hook uses a seven-byte, instruction-aligned, position-independent prologue:

```text
4C 8B DC             mov r11,rsp
49 89 53 10          mov [r11+0x10],rdx
```

It is still guarded by the supported `tomb6.dll` timestamp `0x696B49A4` and
the runtime byte comparison used by the other TR6 hooks.

#### Safety, isolation and fallback

The projected-shadow hook and `App_Render_Scene` hook are members of the atomic
TR6 native-stereo hook set. Phase 19 expands that set to include the effects
builder and its three visibility safeguards; `NativeTr6HookReady()` returns
true only when all six are installed. If any entry point fails its build or
byte checks, the complete set is removed and TR6 uses the existing AER
fallback. This prevents native stereo from running with either the known
distorted-shadow path or a partially installed effects fix.

The suppression flag is active only while all of these conditions are true:

- the current game is TR6;
- native TR6 stereo is active;
- execution is inside the duplicated `App_Render_Scene` boundary; and
- execution is inside `App_DrawChar_DrawProjectedShadows`.

TR4/TR5, ordinary TR6 scene geometry, room shadows, shadow projection and all
gameplay state are unchanged.

A successful run includes:

```text
hook[TR6 App_DrawChar_DrawProjectedShadows]: ... (stole 7, tramp ...)
tr6: native scene/shadow/effects hooks installed (scene +0x1B1CA0, projected shadows +0x1B8270, ...)
tr6 shadow: projected-character light-camera depth pass isolated from headset view injection
```

The release build completed with zero warnings and errors, and all 219 existing
symbol/address/layout checks passed. The deployed DLL matched the build
artifact at SHA-256
`84C84BE5850F9F3FEDA951130E790291C8E5D96725BE975C8C63763CAF909987`.
Headset validation confirmed that Lara's shadow now has correct stereo fusion,
proportions and world-locked motion.

All Phase 18 implementation is in `src\Hooks.cpp`; no new configuration entry
was required.

---

### Phase 19: TR6 Effects Visibility

After room, prop and far-plane culling were fixed, some TR6 effects still
followed the third-person camera rather than the view rendered in the headset.
Rotating the camera with the right stick made dust particles and the pools or
glows of light beneath street lamps disappear and reappear, even though the
effect remained visible from the tracked VR view.

This was not another Phase 17 room-geometry failure. TR6 has a separate
visibility pipeline for room-attached FX nodes. Walls and props could remain
submitted while an effect in the same room was independently marked
off-camera before its particle or lighting code ran.

#### Traced cause

The supplied `tomb6.pdb` identifies the relevant path:

```text
mapDrawRoomList
  mathIsBoundsClippedAlt(FX-node bounds)
  convert the result's sign into bit 0x100 on tagMAP_FXNODE
  fxProcessBox(node)
    most dust/particle/light cases return immediately if bit 0x100 is set
    type-specific emitter-distance and local-light tests run only afterward
```

The critical instructions in `mapDrawRoomList` are:

```text
tomb6.dll+0x0014E540  call mathIsBoundsClippedAlt
tomb6.dll+0x0014E545  mov  edx,[rsi+0x8c]
                      ...
                      cmovns edx,ecx     ; clear bit 0x100 when visible
                      ...
tomb6.dll+0x0014E56B  call fxProcessBox
```

`mathIsBoundsClippedAlt` returns `-1` for a rejected node and `0` otherwise.
`mapDrawRoomList` turns that into the `0x100` flag. The many effect cases in
the 55,064-byte `fxProcessBox` function test that flag before doing any useful
work. This primary gate explains why changing billboard orientation, emitter
distance or the later lamp-light check alone produced no visible improvement:
those paths were never reached for a node that already carried `0x100`.

Two secondary camera dependencies can still cause popping after the primary
flag is cleared:

- `fxCamDist` measures effect distance from `gcamCamera.Position`. The chase
  camera position orbits Lara when the right stick rotates, so a stationary
  emitter can cross a distance threshold without Lara or the emitter moving.
- The local-light case calls `mathIsBoundsClipped` immediately before
  `fxInsertFXLight`, adding another third-person-camera frustum reject to such
  effects as street-lamp illumination.

The final render-data builder also has two camera sources. Most light-beam and
particle builders receive `SYS_DRAW_CAMERA_VIEW`, while
`fxParticleAddSquareCamFacing` reads `gcamCamera.Position` and `LookAt`
directly. Those sources must agree with the tracked view so surviving
billboards do not become edge-on or camera-bound.

| Symbol | RVA | PDB size | Phase 19 role |
|---|---:|---:|---|
| `fxCamDist` | `0x00107890` | 104 bytes | Distance gate used nine times by `fxProcessBox` |
| `fxProcessBox` | `0x00109020` | 55,064 bytes | Dispatches room-attached particle and lighting effects |
| `fxParticleAddSquareCamFacing` | `0x001961A0` | 611 bytes | Builds camera-facing particle quads from `gcamCamera` |
| `fxFillGeoBufParticleSystem` | `0x00196600` | 583 bytes | Builds both above-water and underwater particle buffers |
| `mathIsBoundsClipped` | `0x0019F8E0` | 163 bytes | Secondary bounds gate before `fxInsertFXLight` |
| `mathIsBoundsClippedAlt` | `0x0019FA30` | 138 bytes | Primary FX-node reject used by `mapDrawRoomList` |
| `App_DrawEffects_UpdateRenderData` | `0x001A28D0` | 2,122 bytes | Builds debris, particles, snow, gas and light-beam render data |
| `gcamCamera` | `0x002FD540` | 160 bytes | Legacy camera position and look-at data used by FX code |

#### Fix

Phase 19 applies four coordinated safeguards:

1. At only the `mapDrawRoomList` return address `0x0014E545`, the
   `mathIsBoundsClippedAlt` detour returns `0`. The primary `0x100` off-camera
   flag therefore stays clear for room-attached effects prepared for TR6
   native stereo.
2. Calls to `fxCamDist` originating inside the verified `fxProcessBox` address
   range measure from `gcamCamera.LookAt`, the stable gameplay focal point,
   instead of the orbiting chase-camera position. This keeps particle-emitter
   range stable while Lara and the effect remain stationary.
3. At only the `fxProcessBox` return address `0x00115FDB`, the secondary
   `mathIsBoundsClipped` result before `fxInsertFXLight` is forced visible.
   Other bounds tests, including actor and gameplay tests, remain original.
4. During `App_DrawEffects_UpdateRenderData`, a private copy of
   `SYS_DRAW_CAMERA_VIEW` receives the tracked head-centre view. The matching
   tracked position/look-at direction is temporarily published through
   `gcamCamera` for the legacy billboard builder, then all eight original
   position/look-at floats are restored immediately after the builder returns.

The order is important: the primary FX-node flag must be cleared before the
secondary distance, local-light and render-data corrections can have any
effect. Head centre rather than an individual eye is used to generate common
billboard geometry; the ordinary native scene replay supplies the distinct
left- and right-eye projections afterward.

#### Hook safety and TR4/TR5 isolation

All Phase 19 behavior requires `NativeTr6Active()`. Installation additionally
requires the supported `tomb6.dll` timestamp `0x696B49A4` and exact prologue
bytes at every target. The three small visibility functions have RIP-relative
instructions in their stolen prologues, so their trampoline displacement
fields are explicitly relocated:

```text
fxCamDist
  48 83 EC 28                         sub rsp,0x28
  F3 0F 10 0D A4 5C 1F 00            movss xmm1,[rip+gcamCamera]
  relocated disp32 offset: +8

mathIsBoundsClipped
  48 83 EC 48                         sub rsp,0x48
  48 8B 05 55 E7 0E 00               mov rax,[rip+__security_cookie]
  relocated disp32 offset: +7

mathIsBoundsClippedAlt
  48 83 EC 48                         sub rsp,0x48
  48 8B 05 05 E6 0E 00               mov rax,[rip+__security_cookie]
  relocated disp32 offset: +7
```

`NativeTr6HookReady()` now requires six hooks as one atomic TR6 native-stereo
set: `App_Render_Scene`, projected-shadow drawing, effects render-data update,
`fxCamDist`, `mathIsBoundsClipped` and `mathIsBoundsClippedAlt`. If any hook
fails its timestamp, byte, allocation or relocation check, all six are removed
and TR6 uses the existing AER fallback. A partial effects fix cannot remain
active.

The primary and secondary bounds overrides are filtered by exact return
address, and the distance override is filtered to callers inside
`fxProcessBox`. No global clipping function is disabled. None of these hooks
can run for TR4 or TR5, and their rendering, particles and existing Phase 7
culling path are unchanged. No new configuration entry is required.

#### Logs and validation

A successful Phase 19 run includes:

```text
hook[TR6 fxCamDist]: ...
hook[TR6 mathIsBoundsClipped (FX light)]: ...
hook[TR6 mathIsBoundsClippedAlt (FX nodes)]: ...
tr6: native scene/shadow/effects hooks installed (scene +0x1B1CA0, projected shadows +0x1B8270, effects +0x1A28D0, FX range +0x107890, FX bounds +0x19F8E0, FX-node bounds +0x19FA30)
tr6 effects: primary mapDrawRoomList FX-node off-camera flag disabled for native stereo
tr6 effects: fxProcessBox emitter range now uses the stable camera target instead of the orbiting chase-camera position
tr6 effects: fxProcessBox local-light frustum reject disabled for native stereo
tr6 effects: particle billboards and light-beam render data now face the tracked head camera; game camera restored
```

The final release build completed with zero warnings and errors. Deployment
was verified by hashing the build artifact and installed DLL; both matched at
SHA-256
`5037064EA06E5351D453A09F29B461287030863D652007DCD472671719935E0B`.
Final in-headset validation confirmed that dust particles and street-lamp
lighting no longer disappear and reappear when the right-stick camera rotates.

All Phase 19 implementation is in `src\Hooks.cpp`.

---

### Phase 20: TR6 Pickup and Scene-Object Retention

Phase 17 stopped the third-person camera from opening blue holes in TR6 rooms,
but small independently rendered objects could still disappear. The chocolate
bar at the beginning of Parisian Backstreets was the repeatable test case;
Croft Manor barrels and similar compact props used the same path. Their room and
its larger geometry could remain visible while the individual object vanished.

The stock-visibility A/B was decisive. The candy bar existed and rendered with
TR6's normal visibility path, then disappeared when the broad Phase 17 room
override ran. Native stereo replay, textures and gameplay pickup state were
therefore not the cause. The object was being lost during CPU render
preparation or one of the final renderer's bounds tests.

#### What the original room override disturbed

TR6 makes several independent decisions before a small object reaches a draw:

```text
mapCalcVisibleRooms
  prepares map and per-room object state
SYS_DRAW_CRP::Calculate
  builds fixed object pools
App_Render_Scene_Main
  final-object AABB test
    final-object OBB test
      draw the object or submesh
```

The old private second `mapCalcVisibleRooms` pass restored `gmapRoomList` and
the 192 `gmapRoomClip` records, but that function is not only a list builder.
Its nested calculation also changes object state outside those restored
globals. The main override then replaced and reordered room seeds, enlarged
every seed AABB to contain the tracked camera, and calculated object pools from
that fabricated spatial state. That could change which overlapping room owned
a pickup and hide an object that stock preparation retained.

There was also an ownership error in the first camera substitution.
`SYS_DRAW_CAMERA_VIEW` is a 400-byte object containing its `SYS_DRAW_CRP` at
`+0xE0`. Passing the original CRP as argument one while passing a stack copy of
its owner as the camera-view argument split one logical object across two
addresses. Input matrices came from the copy while output pool headers belonged
to the original.

Phase 20 removes that entire map-side experiment. `mapCalcVisibleRooms` and
`mapDrawRoomList` are no longer hooked. The main render `Calculate` call keeps
the stock camera, stock room pointers, stock seed order and stock room bounds.
Only after the engine has built its object pools does the mod replace the final
room descriptors with full-screen descriptors for the active seed count. Room
shells remain available for head look without lying to the object builder about
where the camera is.

The reflection `Calculate` path still needs a tracked camera. It now patches
only the three matrices in the real `SYS_DRAW_CAMERA_VIEW` owner and restores
them immediately after the call, preserving the CRP/owner pointer identity.

#### The paired final-render tests

An object surviving pool construction is clipped twice more. The final renderer
calls the cheaper AABB helper at `tomb6.dll+0x001A4610` first and reaches
`ClippedOBB_CPP` only if that succeeds. An OBB-only bypass cannot help a candy
bar rejected by the earlier AABB test.

Five final-render paths use this AABB-then-OBB sequence:

| Path | AABB return RVA | OBB return RVA |
|---:|---:|---:|
| 1 | `0x001B0066` | `0x001B0081` |
| 2 | `0x001B0155` | `0x001B016B` |
| 3 | `0x001B0858` | `0x001B0877` |
| 4 | `0x001B09B8` | `0x001B0A03` |
| 5 | `0x001B1BFC` | `0x001B1C1D` |

At only those ten return addresses, and only while TR6 VR culling is active,
the two detours return "not clipped." Nearby calls belonging to other scene
views, gameplay, effects and shadows continue through the original shared
functions. Compile-time assertions keep both allowlists exact.

This creates a clean responsibility boundary: **stock logic decides which
objects exist; the VR hooks decide which prepared objects may be drawn.** The
main CRP builders retain their existing exact render-only OBB exceptions for
characters, animated objects and water, and the final paired exceptions keep
small pickups and props from being rejected a second time.

#### Hook safety and validation

The production culling group now contains only three hooks:

- `SYS_DRAW_CRP::Calculate` at `0x001A6DB0`;
- `ClippedOBB_CPP` at `0x001A4380`;
- the final-object AABB helper at `0x001A4610`.

All three require the supported `tomb6.dll` timestamp and exact prologue bytes.
They install atomically; if any target fails validation, all three are removed
and stock visibility remains active. The removed map functions are not patched
at all, and TR4/TR5 cannot enter the TR6 detours.

A successful run reports the narrowed policy independently:

```text
tr6 cull: render-only visibility hooks installed (Calculate +0x1A6DB0, OBB +0x1A4380, object AABB +0x1A4610)
tr6 cull: stock map camera, room seeds and object preparation preserved; final room visibility expands after Calculate
tr6 cull: final scene-object AABB rejection disabled; small ground pickups now reach the oriented-bounds and draw stages
tr6 cull: final scene-object OBB rejection disabled; ground pickups and props remain visible to the tracked view
```

The clean implementation builds with zero warnings and errors, all 219 PDB and
address checks pass, and the native self-test reports zero failures. It requires
an in-headset pass at the opening Parisian Backstreets candy bar before the
clean reimplementation is considered revalidated. No new INI setting is
required; Phase 20 follows the existing TR6 `PortalCulling` gate.

All Phase 20 implementation is in `src\Hooks.cpp`.

---

### Phase 21: TR4/5 Physics Update

Angel of Darkness gives Lara secondary motion on her chest. Tomb Raider IV and V
have nothing equivalent: their Lara is a rigid 15-joint skeleton, so her upper
body moves as one piece no matter how she jumps or lands. Phase 21 brings TR6's
behaviour to TR4 and TR5 on the HD models. The chest bounces when she leaves the
ground and when she lands, and it stays still while she walks and turns. Only
the front of the chest moves; the back, backpack, shoulders and arms stay where
the animation puts them.

It could not be ported as code. It was reimplemented, and most of this phase is
about finding out, from the binaries, what TR4/TR5 actually give a physics
system to work with.

#### What TR6 has, and why it cannot be copied

`6\DATA\CHAR\LARA_HD.CHR` stores its bone names inline. Lara's skeleton ends:

```text
... SPINE_1 SPINE_2 THORAX NECK HEAD
PONY1_DYNAMIC ... PONY10_DYNAMIC
SHLDER_L BICEP_L ... LITTLE3_R
JUG_L_DYNAMIC  JUG_R_DYNAMIC
```

The `_DYNAMIC` suffix hands a bone to TR6's generic spring solver:
`CharSkeleton::setup_springs_system` at `tomb6.dll+0x15E430`, then
`SpringSystem::update` (`+0x16E7E0`), `::collide` (`+0x171C10`), `::deflect`,
`::interpolate` and `::teleport`. So the chest is not a bespoke system: it is
two extra skeleton bones run through the same solver as the ponytail.

That solver works on `CharSkeleton` bone arrays fed by AOD asset data (per-outfit
spring setups and deflector groups), and TR4/TR5 have none of it. Their Lara is
still the classic hierarchy, with no bone to drive:

```text
0 HIPS  1 THIGH_R  2 CALF_R  3 FOOT_R  4 THIGH_L  5 CALF_L  6 FOOT_L
7 TORSO  8 UARM_R  9 LARM_R  10 HAND_R  11 UARM_L  12 LARM_L  13 HAND_L  14 HEAD
```

That order is confirmed from the engine rather than taken from community
knowledge. `SkinUseMatrix` (`tomb5.dll+0x00127528`) is 14 byte-pairs, and the
only four populated are `(1,2)`, `(4,5)`, `(8,9)` and `(11,12)`: the two knees
and two elbows, the places the skin blends between rigid meshes. The HD outfit
meshes (`4\ITEM\OUTFIT_*.TRM`) carry no bone names. The braid is no
counterexample either: `HairControl`, `HairAdvance` and `CalcHairMatrices` are a
separate CPU spring chain that draws its own meshes.

#### Measuring what TR4/TR5 give us

The work started as a measurement harness. It changed nothing on screen and
answered three questions before any rendering was touched.

**Which draws are Lara.** `DrawLaraHD` is hooked for its scope, not its argument
(`tomb4.dll+0x000C40F0`, `tomb5.dll+0x000B8C50` on the stock DLLs, with the
retail rows carrying their own; 8 position-independent prologue bytes each,
different in the two DLLs). Inside it the renderer skins through
`uJoints[72*3]` (`mBoneMats` is 3456 bytes, 72 x 4x3). One scope issues several
skinned draws: the body uploads 15 joints, and attachments upload 33-slot
palettes, 13 slots of which hold one repeated filler matrix. The body is picked
by structure, as the palette whose joint origins are genuinely separate (more
than 12 units apart), on a world pass. The latch then stays locked to that
draw's shader. Without the lock it flipped between shaders 12 and 20 from frame
to frame, and differencing across a flip fabricated accelerations of up to 1.9
million units/s² against a gravity of 5400.

**What the matrices are.** They are skinning matrices, bone x inverse-bind, not
bone-to-world transforms. In the body palette, forearm to hand measured 2.0 units
apart and hips to torso 0.5, which is impossible for bone origins and exactly what
skinning matrices give when a child shares its parent's orientation. The shader
later confirmed it directly: one `aCoord` is multiplied by all three of a
vertex's joints.

**Whether the drive signal is clean.** `dup=0%` in every session: not one
rendered frame repeated the previous torso matrix. The remaster interpolates poses
per render frame (`CalcLaraMatricesHDAnim`, `HDAnims`), so there is no 30 Hz
stair-step for a spring to buzz on.

#### The solver, and how it got there

The final solver drives a damped spring from Lara's own engine state. Every
earlier version was measured and replaced for a specific reason:

| Version | What it did | What the log showed | Replaced by |
|---|---|---|---|
| World-space position spring | a point mass chasing an anchor carried by TORSO | `disp_peak` pinned at the 18-unit clamp in every report; it lags by c·V/k, 160 units at running speed | acceleration drive |
| Acceleration drive, parent frame | `x'' = -k·x - c·x' - a_parent + g` | settled at 2.82 units against a predicted gravity/stiffness of 2.84, but turning threw the torso sideways | vertical constraint |
| Constrained to world vertical | acceleration, velocity and position projected onto world Y each step | turning fixed; walking still bounced, and short landings were lost in filtering (below) | engine-state drive |
| **Engine-state drive** | Lara's `gravity_status` and `fallspeed` | every jump paired with a landing (`jumps=14 lands=14`) | final |

The acceleration drive differentiated the torso matrix twice, then smoothed,
capped and deadzoned the result. Those filters compound on short events, and a
landing is one. Simulated through the real pipeline, a 16000 units/s² landing
spike reached the spring at **0** if it fell within one frame and at 5250 if it
spread across three. So whether a jump registered depended on frame timing.

The engine already knows when Lara is airborne, so the final drive reads it from
her `ITEM_INFO` through `lara_item` (`tomb4.dll+0x004F3000`,
`tomb5.dll+0x004EE900`), identical in both DLLs:

| Field | Offset | Source |
|---|---:|---|
| `fallspeed` (int16, per game tick) | `+36` | `typedump.py` |
| `gravity_status` (bit 3 of a uint32 bitfield) | `+6176` | dbghelp `TI_GET_BITPOSITION`, since three flags share that word |
| `pos.y_rot` (int16) | `+110` | `PHD_3DPOS` layout |

In the torso's frame the chest feels gravity minus the torso's own acceleration.
Standing, that is full gravity, so it sags. In freefall the torso falls with the
chest, so the physical answer is weightless: the chest rises about 15 units on
the way up. That reads as the chest moving as she jumps, which is not wanted, so
`DynamicBonesAirGravity` defaults to `1` and keeps full gravity in the air. The
chest then holds still for the whole jump and answers the landing only; `0`
restores the physical behaviour. Landing adds a
kick of `fallspeed x 30 x DynamicBonesLandImpulse`. The kick uses the **deepest**
fallspeed of the jump, because the engine zeroes `fallspeed` on the landing tick,
and reading it there would give every landing a kick of nothing. Walking never
sets `gravity_status`, so it cannot bounce.

The spring was retuned for visibility after the logs showed every jump
registering but nothing visible. At stiffness 1900 and damping 22 it was a 6.9 Hz
flutter that died in 0.11 s, during Lara's own landing crouch. Dropping to 4 Hz
made it readable, and the clamp rose from 18 to 40 with it. Damping then set how
many bounces a landing gives: at 0.12 of critical each bounce kept 46% of the
one before, which is three or four visible swings. The default is 0.19, one
large bounce and one clearly smaller. Simulated landing peaks after a running
jump, relative to rest:

| Stiffness / damping | Bounces | Each of the last |
|---|---|---:|
| 1900 / 22 (6.9 Hz, gone in 0.11 s) | 6.9 | -- |
| 630 / 6 (4 Hz, zeta 0.12) | 19.1, 8.8, 4.1 | 46% |
| **630 / 9.5 (4 Hz, zeta 0.19)** | **16.1, 4.6, 1.3** | **28%** |

#### Moving only the chest

Displacing joint 7 made the solver visible, and in-headset testing confirmed the
timing, gravity direction, lag direction and height. It also moved the back,
backpack and shoulder seams, and no setting could stop that: a joint transform
moves every vertex attached to it by the same amount and cannot tell front from
back. Separating them needs per-vertex weights, which live in the vertex shader.

**Getting into the shader.** The engine builds each of its 202 programs with one
call from `init_ogl` to:

```text
void shader_init(Shader* shader, int fvf, const char* vs, const char* fs)   // tomb456.exe+0x00011820
```

The hook substitutes the `vs` argument and passes everything else through, so no
engine state is swapped or has to be restored. Every patched source is first
test-compiled in a throwaway shader object; if it fails, the engine gets the
original and that pass simply does not deform.

**Which shader.** Decoding all 202 `shader_init` calls to their sources shows two
skinning families. Lara's HD body (shaders 12, 20 and 21) uses the three-joint
index+weight family, shaders 9 to 23, built from 5 sources:

```glsl
vec4 coord = vec4(aCoord, 1.0);   // one bind-pose position, model space
vec4 j = aLight;                  // j.xyz = joint indices
vec4 w = aColor;                  // w.xyz = joint weights
p = sum over k of uJoints[j[k]] * coord * w[k]
```

The patch is inserted after the last joint's contribution to `p`, before `vFog`,
`vPos`, `vWorldPos` and `gl_Position` read it. It moves the vertex by the solved
offset, multiplied by its total weight on TORSO and by a chest-region weight
computed from `coord`. A shoulder vertex shared with an upper arm therefore moves
only partway. `validate_draw` binds `shaders[vid_state.shader].id` at `+0x49`, and
`ogl_draw` binds the mesh's VAO before calling `validate_draw`. The uniforms are
uploaded after `validate_draw` returns, before `glDrawElements`, when both the
program and the vertex layout are live. NPCs share these programs, so the offset
is cleared on any draw that is not Lara's body.

**Where the chest is.** It is measured, not assumed. The first body draw reads
its own vertex buffer back through the bound VAO and collects every vertex that
mostly follows TORSO: 4185 of 27349 on the measured outfit. Front and back are
told apart by comparing the torso's local +Z with Lara's facing from `y_rot`.
The height band is fitted to the bust itself: the mesh is sliced by height, each
slice records how far forward it reaches, and the bust is the bump in that
profile. On the measured mesh the profile read, neck to waist:

```text
16  22  36  49 | 68  75  75  75  68 | 55  55  55
                  ------ bust ------   belly
```

The band keeps every slice within `DynamicBonesChestBand` of the peak, then
reaches a little past the bump at both ends. On the measured mesh that is 0.37
to 0.86 of torso height: the collarbone above is excluded outright, and the
belly below only catches the tail of the fade. A depth ramp excludes the back
and backpack -- the weight starts 51 units behind the front surface and is full
25 units further forward -- and a lateral fade stops short of the armpits. The
offset is measured from rest, so the chest keeps its authored shape while she
stands still.

#### Final tuning

Three things were wrong once the effect was working in-headset, and each came
out of the solver rather than by turning knobs until it looked right.

**A landing rang too many times.** Damping sets how much of each bounce carries
into the next: at 0.12 of critical that ratio is 46%, which is three or four
visible swings. The default is now 0.19, where the second bounce is 28% of the
first and the third is 1.3 units -- one large bounce and one clearly smaller.

**The chest moved on the way up.** In freefall the torso falls with the chest,
so the physical answer is weightless and the chest rises about 15 units as she
jumps. `DynamicBonesAirGravity` now defaults to `1`, holding full gravity in the
air: simulated motion for the whole ascent is 0.0, and the chest answers the
landing only. `0` restores the physical behaviour.

**Too little of the breast moved.** The depth start went from 0.5 to 0.6 of
torso depth, so the sides and underside move rather than only the front surface;
the lateral limit from 0.28 to 0.34 of torso width; and the height band gained
`DynamicBonesChestBand` plus a small margin past the bump. Measured against a
mesh rebuilt from the logged torso profile, that is 1.37x the vertices at full
weight and 1.43x the total moving mass.

Amplitude is then one multiplier, `DynamicBonesChestStrength`, tuned by eye to
`2.5`. The solver's own numbers are unaffected by it -- these are its output,
before the multiplier -- so the first bounce reaches:

| Jump | Solver | On screen at 2.5x |
|---|---:|---:|
| Small hop | 6.5 | 16 |
| Standing jump | 11.3 | 28 |
| Running jump | 16.1 | 40 |
| Long fall | 22.6 | 57 |

`DynamicBonesMaxDisplace` clamps the solver **before** that multiplier, so
raising the multiplier never moves where the clamp bites; only falls past about
fallspeed 220 reach it.

#### What was tried, and what each result proved

- **`shader_init` hooked as `void(void)`.** The detour's own calls clobbered the
  argument registers before it called the original, which wrote through a junk
  `Shader*` and crashed to desktop at startup. The signature is now read from
  the function body, and the hook no longer swaps the engine's `glShaderSource`
  pointer.
- **The two-matrix skinning family patched.** 63 programs were patched and none
  of them was Lara's body, so nothing moved. The old whole-torso view had also
  stood down, because "shader path active" only asked whether anything was
  patched. It now stands down only after a body draw has actually gone through a
  patched program with a fitted region. A body drawn with an unpatched program is
  logged.
- **A fixed height band, 0.18 to 0.52 of the torso.** It moved the right area,
  but weakly. The measured front profile showed the bust peak several rows below
  the band, on its fade-out edge. The band is now fitted to the profile, and
  those fractions are only the fallback for an outfit with no distinct bump.
- **A GPU compile test that reported success while testing nothing.** Its C
  string extractor ended each literal at the first `;`, which sits inside the
  patch text, so it compiled the unmodified shaders. It was fixed and extended
  into a transform-feedback test that checks where vertices actually end up.

#### Configuration

The feature ships **on**. `DynamicBones=0` switches the whole thing off, and
`DynamicBonesApply=0` keeps the solver running and measuring while drawing
nothing.

| Setting | Template | Meaning |
|---|---:|---|
| `DynamicBones` | `1` | master switch for the solver and measurement |
| `DynamicBonesApply` | `1` | the only setting that changes what is drawn |
| `DynamicBonesShader` | `1` | `1` chest only, per vertex; `0` whole TORSO joint |
| `DynamicBonesChestStrength` | `2.5` | chest path amplitude multiplier |
| `DynamicBonesDebugScale` | `1` | overall multiplier on **both** paths; stacks with `ChestStrength` |
| `DynamicBonesDriveMode` | `1` | `1` engine state; `0` differentiated acceleration (kept for comparison) |
| `DynamicBonesStiffness` / `Damping` | `630` / `9.5` | 4 Hz, damping ratio 0.19: one large bounce, then a smaller one |
| `DynamicBonesAirGravity` | `1` | `1` still while airborne, landing only; `0` weightless, the physical answer |
| `DynamicBonesLandImpulse` | `0.2` | landing kick per unit of fallspeed |
| `DynamicBonesMaxDisplace` | `40` | clamp, world units |
| `DynamicBonesForwardSign` | `0` | `0` auto from facing; `1`/`-1` forces front |
| `DynamicBonesChestWidth` / `ChestDepth` | `0.34` / `0.6` | lateral limit and depth start, fractions of the measured torso |
| `DynamicBonesChestBand` | `0.65` | how much of the bust the fitted height band keeps |
| `DynamicBonesRegionDebug` | `0` | pushes the selected region out by this many units, to see it standing still |

The full set, with the reasoning behind each value, is documented in
`TombRaiderVR.ini`.

#### Logs

A working run on the measured outfit:

```text
boneskin: 15 skin program(s) matched, 15 patched, 0 fell back to the original
boneskin: measured buffer 4 -- 27349 vertices, 4185 mainly on joint 7 (coord 0x1406 x3, joints 0x1401 x4 norm 0, weights 0x1401 x4 norm 1, stride 24)
boneskin: front of the torso is local +Z (30 samples, mean alignment 1.00 with Lara's facing)
boneskin: live -- Lara's body (shader 21) now deforms per vertex, and the whole-torso view has stood down
dynbones: locked to shader 20 (15 joints) -- the latch stays here so the drive stays continuous
dynbones: engine drive -- jumps=7 lands=7  last landing fallspeed=100 (grounded now)
```

The fit also logs a side-view shape map of the torso, the front profile the band
came from, and how many vertices the region selects at full weight, so a wrong
fit shows in the log.

#### Safety, scope and validation

- **TR4/TR5 only.** TR6 already has the real system and none of these hooks can
  run for it.
- **A build whose `shader_init` address is known** for the chest path. That was
  the stock build only, because the address came from its PDB;
  [Phase 22](#phase-22-retail-and-definitive-edition-builds) adds it to the
  retail and HD Definitive Patch rows. A row that lacks it leaves it at 0 and
  logs that the path is unavailable.
- **Degrades rather than breaks.** A patch that fails to compile ships the
  original shader. A shader path that never engages leaves the whole-torso view
  running. `DynamicBonesShader=0` forces that view.
- **Verified statically:** `tools\verify_addresses.py` checks every address and
  prologue this phase adds -- `DrawLaraHD` and `lara_item` in each DLL row,
  `shader_init` in the exe -- along with the rest of the table, 486 checks in
  all. The patched shaders compile and link on an
  RTX 3070 (NVIDIA 560.94) with both new uniforms active. In a transform-feedback
  test, chest vertices move by exactly the offset, seam vertices by their TORSO
  share, and back, arm and out-of-region vertices not at all.
- **Validated in-headset:** jump detection and landing pairing, gravity and lag
  direction, the per-vertex path bouncing the right area, the profile-fitted
  band, and the final tuning below -- reported as "pretty much perfect" in play.
  The back, backpack and shoulders staying still is established by the
  transform-feedback test above rather than by an explicit in-headset check.
  **Validated in-headset:** the last amplitude step,
  `DynamicBonesChestStrength` 2.0 to 2.5, which is a pure scalar on motion that
  was already correct.

Implementation is in `src\DynamicBones.*` (solver, `DrawLaraHD` hook, body-draw
selection, engine-state drive) and `src\BoneSkin.*` (`shader_init` hook, shader
patch, vertex readback, region fit, per-draw uniforms). Supporting changes are in
`src\GameDll.*` (`lara_item`, `DrawLaraHD`), `src\Engine.h` (`shader_init`),
`src\GL.*` (uniform and readback entry points), `src\Hooks.cpp` (wiring, plus the
scope guard that restores the joint palette and uploads the uniforms on every
return path out of `validate_draw`), `src\Config.*`, `TombRaiderVR.ini` and
`tools\verify_addresses.py`.

---

### Phase 22: Retail and Definitive Edition Builds

Everything from Phase 1 to Phase 21 was reverse engineered against one set of
binaries: the v1.0.2a build dated 2026-01-17, which ships private PDBs. That is
what `tools\pdbdump.py` reads, what `tools\verify_addresses.py` checks against,
and what every address in `src\Engine.h` and `src\GameDll.cpp` came out of.

It is not what most people have installed. The retail Steam release is the
2025-09-10 build, and the HD Definitive Patch ships its own `tomb456.exe` dated
2025-07-01 on top of the retail DLLs. On either of those, the mod used to start,
hook the exe, and then stand down almost everywhere else:

```text
gamedll: tomb4.dll build 0x68C12FDA is unsupported; the culling fix is inactive for it.
tr6: build-specific scene/culling hooks unavailable -- tomb6.dll timestamp 0x68C12FE6 is not supported
```

The exe-side hooks survived because `Engine.h` already carried extra rows for
the community HD pack, and one of those rows turns out to *be* the retail exe.
Everything that lives in a game DLL — the culling fix, the sky fix, the
binocular and laser-sight stubs, the water query, and all of TR6 — was gated on
a single `tomb4.dll` / `tomb5.dll` / `tomb6.dll` timestamp and silently switched
itself off. Phase 22 makes every one of those address sets per build.

#### The four binaries, and which build is which

| File | 2026-01-17 (PDBs) | 2025-09-10 (retail) | HD Definitive Patch |
|---|---|---|---|
| `tomb456.exe` | `0x696B49A7` | `0x68C12FEB` | `0x68639C21` (2025-07-01) |
| `tomb4.dll` | `0x696B4999` | `0x68C12FDA` | same as retail |
| `tomb5.dll` | `0x696B499C` | `0x68C12FE9` | same as retail |
| `tomb6.dll` | `0x696B49A4` | `0x68C12FE6` | same as retail |

The HD Definitive Patch replaces only the executable: its three DLLs are
byte-identical to the retail ones, so they need no rows of their own. Its exe
and the retail exe are the same code built twice — `.text`, `.data`, `.pdata`
and `.reloc` are byte-identical, and the differences are the PE debug
timestamps, the PDB age, and four bytes in an `.rdata` table the renderer's
texture init reads. That is why the two exe rows share one address list
(`TR_HD_ADDRS`) and differ only in the timestamp that selects them.

#### Porting addresses without a PDB

The retail binaries have no symbols and no PDB, and their addresses do not
differ from the 2026-01-17 build by a constant — the two are the same source
compiled at different times, so functions moved by varying amounts and a few
changed shape. `tools\port_addresses.py` recovers the map structurally instead
of by hand:

1. Every function is taken from `.pdata` — the x64 unwind table, so the bounds
   are exact rather than guessed — and disassembled.
2. Each instruction is normalised with RIP-relative displacements and
   branch/call targets wildcarded, because those are the only bytes that move
   when surrounding code moves. Struct offsets, immediates and stack layout are
   kept, so a match also asserts that **the field offsets agree**.
3. Functions whose normalised stream is unique in both builds are paired
   outright. Pairs then propagate: the Nth call target of a paired function
   pairs with the Nth of its partner, and every RIP-relative operand casts a
   vote for a data-address pairing. Repeat until nothing new is learnt.
4. What is left is paired by nearest neighbour between two already-paired
   anchors, accepted only above a similarity threshold.

A code address maps by instruction index when its function pair is exact and by
aligned instruction (`difflib`) otherwise. A data address maps by vote, and the
tool prints the vote count and any dissent, so a thin result is visible rather
than merely plausible:

```text
python tools\port_addresses.py PDB\tomb4.dll retail\tomb4.dll 0x004F3000 0x000C40F0
# ref PDB\tomb4.dll stamp 0x696B4999  funcs 3081
# tgt retail\tomb4.dll stamp 0x68C12FDA  funcs 3087
# paired 2644 (1964 exact)
```

| Pairing | Functions, reference / target | Paired | Exact |
|---|---|---:|---:|
| `tomb4.dll` | 3081 / 3087 | 2644 | 1964 |
| `tomb5.dll` | 3148 / 3171 | 2712 | 1987 |
| `tomb6.dll` | 5399 / 5449 | 4377 | 2885 |
| `tomb456.exe` | 1359 / 1408 | 1154 | 887 |

93 addresses were carried across this way — 27 for `tomb4.dll`, 27 for
`tomb5.dll` and 39 for `tomb6.dll` — plus `shader_init` on the exe rows. Every
one was then re-checked individually; the tool locates a candidate, it does not
get the last word.

#### What actually differs, DLL by DLL

**`tomb4.dll` and `tomb5.dll` are easy.** Every data address was agreed
unanimously by all of its references in matched code — 4 to 600 votes each, no
dissent — and the neighbour relationships survive intact: `phd_winxmax` and
`phd_winymax` still 4 apart, `lara_item` still `0x1C0` above `lara`,
`BinocularRange` still 8 above `BinocularOn`, the `outside_*` rect in the same
order. The struct layouts the hooks depend on — the 304-byte `ROOM_INFO`,
`lara+12`, `camera+4` and `+12`, `ITEM_INFO+6176` — appear unchanged in hundreds
of matched instructions and were never once remapped.

Three prologues did move, and all three for the same trivial reason: the retail
compiler chose a different home slot for `rbx`.

| Function | 2026-01-17 | Retail |
|---|---|---|
| `DrawSkyHD` | `48 89 5C 24 08` | `48 89 5C 24 18` |
| `DrawVCIHeadset` | `48 89 5C 24 10` | `48 89 5C 24 08` |
| `DrawLabyrinthFishEye` | `48 89 5C 24 10` | `48 89 5C 24 08` |

All are still five complete, position-independent bytes, so the expected bytes
simply travel with the row instead of being a shared constant: `GameDllLayout`
grew `drawSkyHDPrologue`, `drawVCIHeadsetPrologue` and
`drawLabyrinthFishEyePrologue`, exactly as `PrintRoomsList`'s already did. Those
same three functions had also changed shape too much to pair by body, so each is
placed by its unique call site instead — `PrintRoomsList`'s first call, and
`DrawBinoculars`' two calls that bracket `DrawNormalBinocs`, whose surrounding
call sequences agree one-for-one between the builds.

**`tomb6.dll` moved the most,** which is also where the mod has the most to
lose. Its row is a new `Tr6Layout` struct holding all 39 addresses, the
call-site allowlists, and the three prologues that embed a RIP-relative
displacement and so cannot be shared. Four findings are worth recording:

- **The globals are unanimous.** `gcamCamera` (41 references), the player
  pointer (281), `gmapGMXCur` (364) and the camera matrix (28) each agreed with
  no dissent. `fxCamDist`'s RIP-relative read resolves to the new `gcamCamera`,
  and both bounds helpers' cookie reads to the new `__security_cookie`.
- **`IsPointInWater` has no unwind entry,** so it is not a `.pdata` function and
  cannot be paired by body. It is identified the way it was originally: it is
  the sole callee of the AMX wrapper registered under the name
  `IsPointInWater`, and its body reads the new `gmapGMXCur` with the same
  `+0x7A0` / `+0x1A0` room offsets.
- **Return addresses were paired call site by call site** on the same callee, by
  address order and surrounding-code similarity. The two animated-object sites
  were then confirmed in the decompiler by their distinctive field offsets —
  `+0x3C4` / `+0x3D0` dynamic, `+0x3DC` static.
- **The final scene-object renderer was restructured.** Retail inlines the
  mesh-part loop into the character path (a new function at `+0x1B06A0`), so it
  has **six** paired AABB/OBB sites where the 2026-01-17 build has five:

  | Path | 2026-01-17 AABB / OBB | Retail AABB / OBB |
  |---|---|---|
  | mesh parts, joints < 4 | `1B0066` / `1B0081` | `1B0595` / `1B05AB` |
  | mesh parts, joints >= 4 | `1B0155` / `1B016B` | `1B0605` / `1B061B` |
  | characters | `1B0858` / `1B0877` | `1B0808` / `1B082D` |
  | mesh parts, inlined | *(reached by call)* | `1B08BD` / `1B08D9` |
  | static objects | `1B09B8` / `1B0A03` | `1B1062` / `1B10B1` |
  | main scene | `1B1BFC` / `1B1C1D` | `1B2289` / `1B22AA` |

  The inlined copy is the same test the other build reaches through its call, so
  it is allowlisted rather than treated as a new site.
  [Phase 20](#phase-20-tr6-pickup-and-scene-object-retention)'s rule is
  unchanged: the allowlists stay exact — `Tr6Layout::kMaxSceneObjectSites` is 8
  and unused slots are 0 — rather than disabling either shared bounds helper
  globally, and `static_assert`s still check that the nearby non-render call
  sites (`1B2732` and `13F5A6` on one build, `1B2DBD` and `13FAA7` on the other)
  stay out of both lists. Every TR6 struct offset the hooks use — `+0x40`,
  `+0xA0`, `+0xB0`, `+0xE0`, `+0x1A0`, `+0x218`, `+0x7A0`, the 400-byte camera
  view — is unchanged in every matched instruction that uses it.

#### One address the exe was missing

`shader_init` (`tomb456.exe+0x00011B50` on both 2025 builds) is what
[Phase 21](#phase-21-tr45-physics-update)'s per-vertex chest path patches. It was
deliberately placed last in `Layout` so that a row initialising positionally and
stopping short of it came out `0`, which `BoneSkin` reads as "not available on
this build" — the mechanism that let the HD rows exist before the address was
known for them. It is now known, the rows carry it, and both 2025 exes embed the
same 315 GLSL sources as the 2026-01-17 build, so the shader patch applies to
all three unchanged.

With the chest path available everywhere, it is on by default: the template now
ships `DynamicBones=1` and `DynamicBonesApply=1`, with `DynamicBonesShader=1`
choosing the per-vertex path and the whole-torso view kept as the automatic
fallback. `DynamicBonesApply` is ignored while the shader path is live, because
doing both would move the chest twice.

#### Selecting a build at runtime

Nothing is probed or pattern-matched at load. Each family looks up its row by PE
timestamp and either binds it or stands down, exactly as before — there are
simply more rows:

- `Engine.cpp` picks a `Layout` for `tomb456.exe` from `kBuildStock`,
  `kBuildHD1` and `kBuildHD2`.
- `GameDll.cpp` picks a `GameDllLayout` for the current game from four rows, two
  per DLL.
- `Tr6LayoutFor()` picks a `Tr6Layout` for `tomb6.dll` from two.

Every hook still verifies its exact prologue bytes before patching anything, so
a row that is somehow wrong fails as a logged `prologue mismatch` and a rollback
rather than a corrupted instruction stream. An unrecognised build now logs what
it does know, instead of one expected timestamp:

```text
tr6: build-specific scene/culling hooks unavailable -- tomb6.dll timestamp 0x12345678 is not
     supported; native stereo uses AER and culling stays stock. Known builds:
tr6:   0x696B49A4  tomb6.dll v1.0.2a debug (2026-01-17)
tr6:   0x68C12FE6  tomb6.dll retail (2025-09-10)
```

and a supported one names itself once, so a log says which binaries were bound:

```text
tr6: bound to tomb6.dll retail (2025-09-10) (build 0x68C12FE6)
```

The TR6 detours read their row through one `g_tr6` pointer, set together with
`g_tr6ModuleBase` before any TR6 hook is installed, so a detour that can rely on
the base can rely on the row. Both are cleared in `RemoveHooks`.

#### Verifying a build that has no PDB

`tools\verify_addresses.py` could previously do one thing: re-derive the whole
address map from the PDBs and diff it. For the ported rows there is no PDB and
no name to compare against, so it checks the property that actually matters for
safety — that **each address carries the bytes the source says it does**, and
that the code around it has the shape the hook assumes:

- Every hook and stub target on a PDB-less build is checked against the exact
  prologue array the source will `memcmp` at install time, and the window is
  required to end on an instruction boundary.
- Every TR6 return address is checked to be preceded by a direct `E8` call **to
  the specific function its detour hooks** — which is what makes a
  return-address allowlist meaningful at all — and the AABB and OBB site counts
  are checked to match.
- `fxCamDist`'s RIP-relative read is resolved and checked to land on that row's
  `gcamCamera`; `IsPointInWater`'s first instruction is checked to read that
  row's `gmapGMXCur`; the FX light return is checked to fall inside
  `fxProcessBox`'s range.

The binaries are found by PE timestamp in `retail\` and `HD_Definitive_Patch\`.
Neither directory is part of the repository, so a missing one is reported and
skipped rather than failed:

```text
=== builds without a PDB (retail, HD_Definitive_Patch) ===
  skipped tomb6.dll 0x696B49A4 -- no binary of that build found
```

With every binary in place there is nothing to skip, and the run ends:

```text
OK -- all 486 checks agree with the PDBs / binaries.
```

#### Scope and validation

- **Verified statically:** with the four retail binaries and the HD Definitive
  Patch exe present, `tools\verify_addresses.py` passes all 486 checks, every
  ported address and prologue included.
- **Three exe builds, two builds of each DLL.** A build outside those tables is
  not patched; it logs the builds it knows and falls back exactly as an
  unsupported build always has — AER for TR6 native stereo, stock culling, stock
  sky, no overlay stubs.
- **The HD Definitive Patch needs no DLL rows,** because its DLLs are the retail
  ones. If a future release of it changes them, they need their own rows, which
  is what `port_addresses.py` is for.
- **Validated in-headset:** both ported builds — the retail Steam release and
  the HD Definitive Patch — passed testing, so the ported rows are confirmed in
  play and not only against the binaries.

Implementation is in `src\GameDll.h` and `src\GameDll.cpp` (the two retail
`GameDllLayout` rows, the `Tr6Layout` table, `Tr6LayoutFor`,
`Tr6LogKnownBuilds`), `src\Hooks.cpp` (every TR6 constant replaced by a row
lookup through `g_tr6`), `src\Engine.h` (`shader_init` in the HD/retail rows),
`src\Sky.cpp` and `src\Overlay.cpp` (per-row prologues), `src\Config.h`,
`TombRaiderVR.ini` and `src\DefaultIni.h` (chest physics on by default), and
`tools\port_addresses.py` with the PDB-less section of
`tools\verify_addresses.py`.

---

### Phase 23: TR4/5 First Person

Status as of 2026-09-27: implemented and deployed for supported TR4/5 builds,
including all-weapon Touch motion controls and restored cutscene suspension.
The reported disappearing-room culling case and the earlier dual-gun setup
were confirmed working by the user. Confirmed in the headset.
The reference is the first-person implementation in `TombRaider123VR`; this is
not a claim of identical in-headset smoothness. New ground-motion and head-tracking
stabilization targets forward/side/back wobble and world swim; the user reports
movement now feels great, while head-motion and broader level coverage still need
validation. Confirmed in the headset. Visible vertical tilt in the **head-aim
fallback** remains open; it is separate from motion-gun aiming.
TR6 uses a different engine and has **no first-person port**; its existing
stereo and third-person paths are unchanged by this feature.

#### Current fixes at a glance

| Area | Current behavior / fix |
| --- | --- |
| View/graphics chords | Y+LT owns the FP toggle in gameplay and menus; Y+RT owns graphics switching |
| Eye position and physical rotation | Stable ground anchor plus raw relative HMD tracking avoids animation sway and duplicated physical-yaw motion; native animated anchor outside eligible ground states |
| Ground stabilization | Default-on eye stabilization and pre-collision horizontal speed/direction correction target forward, sidestep and backpedal wobble; live validation pending |
| Body visibility | Crouch/prone/crawl body hiding in FP, with tracked hands/guns retained; scoped HD head masks address the missing-body startup case |
| Ledge hanging / pull-ups | Hanging hides torso/legs/head but keeps native arms/hands; the standing-eye reference survives vaults/pull-ups instead of recapturing transient animation offsets |
| Ground controls | Forward, native sidestep and backpedal replace camera-relative sideways/backward running; TR5 no longer uses TR4's vehicle sentinel |
| Camera/gun separation | Hand aiming no longer drives the camera through Lara's head/torso aim; wrist rotation uses the recovered grip pivot rather than orbiting the hands |
| Gun targeting | Tracked muzzle origins, native hit processing and bounded hitscan aim assistance; all-weapon extension preserves shotgun pellets and launcher physics |
| Gun presentation and fit | Hands and guns only when motion-ready; wrist skinning correction prevents hidden forearm weights from warping the hand; position/angle calibration retains the grip pivot |
| HK VR scope (TR5) | Working 3x world magnification inside the original scope; eye-aligned activation, mesh-attached lens and depth-only close-eye protection; surrounding VR view stays unzoomed |
| Trigger handling | Pistol/Uzi fire on press and sustain independently while held; RT for single weapons; native held RT grab/Action preserved when guns are not ready; immediate LT draw and Y holster |
| Cutscenes | Native presentation during cutsequences, transitions, flybys and TR4 tutorial scenes; restore the player's FP preference afterward and cancel queued shots |
| Culling versus wall clearance | Portal traversal starts in the effective FP eye's room; a separate swept eye-clearance path limits wall clipping |
| Third-person centering | Cold startup now captures a gameplay positional neutral automatically; FP handoff still clears translation immediately |

These summarize implemented fixes, not headset validation of every weapon,
level or movement state. Details, known gaps and the test scope follow.

#### Enabling and using it

The shipped template has `FirstPerson=1` under `[VR]`. Each launch starts in
third person; press **Y + LT** to select first person, or press it again to
return to third person. **Y + RT** switches classic/remastered graphics while
the feature is enabled in TR4/5. The first-person chord is edge-triggered and
has the same ownership in gameplay and menus, so it does not toggle graphics
in a menu. Its action/trigger inputs are consumed to avoid leaking into gameplay.

**LB+RB (both grips)** holds Action/Y for pushing/pulling blocks and other
interactions without simultaneously sending Duck/Walk/Sneak. This shared
gameplay mapping applies to TR4, TR5 and TR6, not only first person; menus and
FMVs retain the separate grip bindings.

The camera is anchored only during eligible gameplay. Inventory, title screens,
FMVs, cutsequences and fixed/cinematic cameras retain their own presentation.
First person also suspends for scripted flyby cameras, cutsequence entry/exit
transitions, and TR4's separate Von Croy tutorial scenes. During these scenes
the native camera and Lara's body/head/hair rendering are restored, and pending
motion-gun shots/equip gestures are cleared. First person returns automatically
when gameplay resumes if it was enabled beforehand; a third-person player
stays in third person. Existing hand calibration and all-weapon support are
unchanged. Both games have automated suspension/resume regression coverage; confirmed in the headset.
Returning from a menu preserves the previous viewing heading when Lara is the
same item and has not been relocated. A new item or large relocation establishes
a fresh anchor instead of reusing stale positional state.

For an older installed INI, back it up and merge the first-person settings from
the repository template into its existing `[VR]` section. Do not replace unrelated
tuning just to obtain the new keys. If the INI was deleted, the updated DLL
generates a fresh one at launch. `FirstPerson=0` disables the port and restores
the legacy controller-chord behavior.

#### Camera, movement and aiming

- **Animated eye anchor:** the camera uses the game's interpolated head joint
  (`GetJointAbsPositionLerp`, joint 14), with local eye offset `(0, -32, 144)`
  in game units to establish its reference. With stabilization enabled, eligible
  grounded states hold that offset relative to the interpolated root and
  artificial-yaw frame instead of following each animated head-bone oscillation.
  Other states retain the native animated anchor. It does not reuse third-person height. Headset
  translation is relative to a captured neutral, not absolute standing height.
- **Directional ground movement:** forward, sidestep and continuous backward
  walking use native animation/action states. Backward uses `Back | Walk`, not
  the native back-hop or modern-controls run toward the camera. Native input
  heading, Lara's facing and movement angle are aligned before animation;
  residual native turn rate is cleared. Side/back horizontal animation movement
  uses the TR1–3 three-times scale once per eligible grounded animation tick;
  the actual gait must match stick intent. Ordinary forward/side/back changes use the
  immediate native standing dispatcher; protected outgoing/stopping animations finish
  in place before a direction change moves Lara. Native stored speed is preserved
  during active movement. Gravity, jump/interaction transitions and
  large animation relocations bypass correction. Forward movement and jump
  motion are not multiplied.
- **Immediate LS-release stop (TR4/5 first person):** returning LS to its existing
  deadzone cancels leftover horizontal movement from ordinary grounded stopping
  animations on the next simulation tick. The animation continues in place;
  movement resumes immediately when the stick is re-engaged. This works with
  movement stabilization enabled or disabled. It does not freeze Lara's whole
  position: real room-scale steps, vertical animation and subsequent native
  collision corrections remain intact. Current and requested animation states
  are checked before and after animation so jumps, falls, rolls, climbing,
  interactions and large animation relocations remain native. Third person,
  water, cutscenes, death, TR4 vehicles, shifted controls and other active
  directional input do not receive this brake. This build does not restore the
  reverted surface-swimming changes. In-headset stopping is confirmed.
- **Automatic third person while swimming (TR4/5):** native `UNDERWATER` (`1`)
  and `SURFACE` (`2`) water states suspend first person, restoring the native
  third-person camera, Lara visibility, and swimming controls. Wading (`4`) is
  unchanged. On leaving swimming, first person resumes automatically if it was
  enabled, aligned with Lara's current facing rather than the pre-swim heading.
  Selecting third person while swimming keeps third person afterward. Cutscenes
  still take precedence. Pending first-person turns, shots and equip gestures
  are cleared on suspension. No new INI setting is required; this does not
  restore the reverted swimming body-follow/room-scale changes.
- **Head/body alignment:** ordinary ground movement follows physical headset
  yaw plus artificial stick yaw. Body following is time-scaled using a 60 Hz
  reference. Native interactions, climbing, swimming, death and TR4 vehicles
  retain their own movement rules. Jump preparation and forward-jump steering
  have explicit handling rather than treating airborne movement as walking.
- **Physical-turn centering:** stabilization keeps Lara's physical body rotation
  from orbiting the scene origin. The rendered eye uses actual relative HMD
  translation, with no added neck arc; neck compensation still drives body
  room-scale movement. Artificial turns pivot the accumulated tracking offset.
  Real leaning/ducking remains immediate, including normal positional parallax.
  Eyes, tracked guns and wall-clearance queries use the same view offset.
- **Room-scale movement:** physical horizontal steps can move Lara through
  native wall, floor/ledge and room-transition checks. This moves her body
  directly rather than synthesizing stick input. Confirmed in the headset. D-pad shifting and
  unsupported movement states do not perform this body drag. With stabilization
  enabled, those states preserve actual HMD displacement instead of repeatedly
  consuming neck-corrected tracking and shifting the neutral. The legacy opt-out
  retains its prior non-ground displacement compensation.
- **Head-aim fallback:** when motion-gun tracking is not in use, the native
  `AimWeapon` hook writes headset yaw/pitch into
  both arm controls before animation/firing, including the revolver's differing
  aim/fire arm paths. The arm lock prevents long guns from adding torso rotation
  twice. Horizontal head aiming works in headset, but the visible guns remain
  level when looking up or down: vertical visual aiming is a known defect. The
  mocked test proves the arm fields are written, not that the rendered gun pose
  or projectile path follows vertical gaze.
- **Visibility:** head, face attachments and braid are hidden while anchored
  when enabled. Rolls temporarily hide the whole body even if head hiding is
  disabled. Crouching, crawling/prone, and their turn states also hide the body
  and braid, independently of the head-hiding option; motion-ready hands and
  guns remain visible. Standing restores the body. Menus, cutscenes and third
  person restore native visibility. This is visibility-only, not a restoration
  of the reverted crouch/prone room-scale movement changes.
  The earlier underwater-only first-person body-hiding behavior is superseded
  by automatic third person for both surface and underwater swimming. Both now
  restore native classic/HD body, head and braid visibility. Wading, dry land,
  fly-cheat and unknown water status do not trigger swimming suspension.
  Ledge hanging, shimmying and hang turns instead retain both upper arms,
  forearms and hands while hiding the torso, legs, head and braid. This mask
  works independently of the head-hiding setting and restores on leaving the
  hanging state; the existing motion-ready gun passes remain unchanged.
  HD body passes normally ignore the item's persistent mesh mask. First person
  now removes the head from that pass's effective mask temporarily, instead of
  forcing a zero/stale startup item mask onto the whole body. Native masked
  weapon passes keep their restrictions, and the original item mask is restored
  after each draw. Empty geometry slots no longer count as matching head meshes.
  This targets the reported body-absent-until-TP-toggle case; live confirmation
  is still needed. Movement, aiming, tracking and calibration are unchanged.
- **Recenter:** End captures a new first-person positional neutral and clears
  room-scale counters without changing world viewing heading. The existing
  `RecentreKey` (Numpad 5 by default) uses the same first-person reset.

#### Regression fixes after the initial port

The stabilized camera used to discard its standing-eye reference whenever Lara
left a grounded state. Returning from a crate mount or ledge pull-up could then
capture a still-high or sideways climb skeleton relative to the newly moved root,
making that temporary offset persist while standing. The standing reference now
survives non-ground animation and is reused on return. During the climb itself,
the native interpolated head still supplies the requested eye position; this does not put
a standing-height camera above a climbing root. FP exit, scripted-camera
suspension, item changes and large relocations still reset the reference.
Stabilized non-ground tracking no longer repeatedly changes the physical neutral.
Alternate hangs/turns and gymnast pull-ups also use the retracted interaction
anchor. These corrections have synthetic transition coverage; confirmed in the headset.

The experimental climb-only eye-height clearance change was rolled back after
headset testing showed no improvement. The reported clipping occurs while
running into crates, not while pulling up. The earlier standing-eye cache,
interaction anchor retraction and centering fixes remain intact.

Running into crates exposed a different error: the camera classified the native
wall-impact reaction `AS_SPLAT` (state 12) as airborne, changing its collision
limits from +/-384 to +/-4096 and skipping raised-floor rejection. The recent
live log contains state-12 impacts; both PDB builds' `lara_col_run` enter state
12 on wall impact and `lara_col_splat` uses the ground-style +/-384 limits.
The camera now keeps those ground limits during the impact animation. This is
a camera-only classification change; body-turn eligibility, native movement,
head tracking and aiming remain unchanged. Airborne clearance was addressed
separately afterward, as described below.

A new run -> impact -> stop regression fails under the previous classification
and passes with the correction. It covers both games, multiple headings/render
fractions, physical forward lean and a raised crate floor reported without an
X/Z collision shift, checking unchanged root positions, eye height and tracking
neutral. The replacement DLL is deployed; confirmed in the headset. Synthetic checks do not establish that
every instance of crate clipping has this cause.

The follow-up walk-into-crate -> jump report exposed the actual airborne gap:
allowing floor drops had also skipped raised-floor rejection at camera height.
Jump/fall camera sweeps now compare the native centre/front/side floor and
ceiling samples against the rendered eye height, including vertical physical
lean, with a 64-unit clearance margin. Floors below the eye remain open;
crate tops at eye height block the view, and the camera can pass above them
once it clears the top. Missing-height samples and static hits also block.
Airborne queries omit walking-only slope/pit flags; ground and wall-impact
limits are unchanged. Translation-disabled and optic modes are respected.
The correction adjusts camera X/Z only, not the jump, Lara's root, eye height,
body facing or tracking neutral. The rejected climb-only guard remains absent.

The expanded walk/impact/jump/fall regression failed before this correction
and passes afterward. Real-height cases cover clearing the top, front-radius
contact, physical lean, tracking/optic gates and both games. These are synthetic
tests; confirmed in the headset.

The FP motion-gun handler previously replaced RT with a queued-shot signal even
when Lara's guns were holstered or her hands were busy. With no shot queued,
that erased native RT grab/Action input, including ledge catches. RT now retains
its original analog value and held duration whenever gun status is not ready
(`4`). Ready guns retain independent firing and resume held RT after tracking recovery;
the October 4 LT press-to-equip binding remains active. Held grab input cannot turn into
a shot simply because the guns become ready. This changes input ownership only,
not movement stabilization, aiming or camera behavior. Live ledge testing remains
necessary despite passing the synthetic input checks.

The TR5 movement regression came from treating its `lara.Vehicle` struct slot
like TR4's. TR4 uses `-1` for no vehicle; TR5 leaves the unused slot zero and
its native above-water routine does not read it. The shared guard consequently
blocked TR5 ground locomotion, body turning and room-scale movement. The vehicle
check is now TR4-only, and the tests use each game's actual initialization value.

The first-to-third-person off-center camera came from carrying the absolute
headset position and stale third-person translation into the chase camera.
Third-person displacement no longer accumulates in the background while first
person is active. On exit, a fresh third-person positional neutral is captured
and translation is cleared for that same frame; subsequent physical leaning is
relative to the new neutral. Viewing rotation and stereo eye separation are
preserved. Tests cover explicit toggles, automatic camera/menu exits and tracking
reacquisition. This camera-handoff fix is deployed; final comfort validation
across both games remains an in-headset task.

TR4/5 room culling previously began its headset portal traversal in the room
seeded by the game's third-person camera. First person can put the eye across a
doorway or in a vertically stacked room while that seed stays behind. The
first-person traversal now asks the native floor/room lookup which room contains
the effective eye, including headset translation, and starts there. If that
lookup fails, it falls back to the engine's camera room. Third person still uses
the engine's seed; object culling and TR6 are unchanged. The fix builds and
passes the portal, first-person and address checks. The previously reported
whole-wall/room disappearance is confirmed fixed in headset; other room layouts
and both games are confirmed too. A
`cull: first-person eye in room ...` log line records both room numbers when
they change.

The separate TR1–3 **wall-clipping fix** now protects the camera itself. While
Lara walks, jumps or falls, it sweeps from her interpolated collision origin
toward the final rendered eye, including horizontal physical head translation.
Native `GetCollisionInfo` checks at most 16 game units per step with a 64-unit
radius; a blocked step leaves the eye at the last clear point. Airborne checks
allow the floor to drop away without mistaking it for a wall. Hanging, ledge
pull-up, climbing and push/pull instead retract the forward eye offset to 16
units by default, without extending a custom anchor farther into an obstacle.
These changes affect only the active first-person scene camera, not Lara's
movement or the third-person chase camera. The new clearance passes mocked
TR4/5 tests and builds, but **has not yet been verified in a headset**. This is
distinct from the room-culling fix above: that fix keeps rooms drawn; this one
keeps the viewpoint out of nearby walls.

The 2026-09-25 Release/x64 DLL was installed for headset testing. The previous
installed DLL is preserved beside it as
`TombRaiderVR.dll.pre-fp-wall-clearance-20260925-160125`. The installed INI was
not overwritten; older INIs can omit `FirstPersonInteractionAnchorZ` and use
its built-in default of 16.

#### Third-person camera clamping and startup status

Three separate behaviors should not be confused:

- **World-space head-offset integration:** with positional tracking and
  `HeadOffsetFrame=world`, turning the native camera with the stick does not
  rotate the accumulated physical head displacement into a new position.
  Actual physical movement still adds displacement. Camera jumps over 2048
  game units re-anchor the offset; unavailable camera data waits for a valid
  frame instead of integrating against an invalid camera.
- **Ceiling clearance:** `CeilingClearance=1` caps the actual world-Y eye
  displacement using native camera-room headroom and `CeilingMarginUnits`
  (default 128). Applying the limit after world-space conversion keeps it
  meaningful when the camera is pitched. Only the output is clamped, so
  entering a taller room restores the accumulated height. Invalid room
  indices or implausible headroom are rejected. This is a ceiling limit,
  **not a full wall-collision sweep for third-person headset translation**;
  the native chase camera still owns its own wall handling.
- **FP-to-third-person handoff:** first person does not keep accumulating
  chase-camera displacement in the background. Leaving it captures a fresh
  third-person positional neutral and clears stale translation immediately,
  including after temporary camera/menu/cutscene interruptions. Tracking loss
  defers neutral capture until a valid pose returns. Head rotation and stereo
  separation remain intact.

**Cold-start correction (2026-09-27):** the missing positional neutral was
reproduced in a regression test. Cold startup added absolute tracking-space
coordinates to the collision-tested chase camera; the native wall checks do not
know about that extra VR displacement. Toggling FP fixed the symptom because
its handoff captures a neutral and clears accumulated translation.

TR4/5 now establishes that neutral automatically at the first valid gameplay
camera and HMD pose. Until then, loading/title/menu presentation keeps translation
at the native camera while preserving rotation and stereo IPD, avoiding an early
desk-height capture. Subsequent real leaning remains tracked. Numpad 5 also
captures a fresh TR4/5 neutral even without a prior FP handoff. TR6 and active
first-person tracking are unchanged. The new startup regression failed before
the fix and passes afterward, including stick yaw/pitch sweeps; confirmed in the headset. This corrects the
startup offset, not arbitrary wall penetration from physical leaning.

The first-person swept wall-clearance fix above is independent: it runs only
for the active FP eye, not the third-person chase camera. TR6 has its own
[camera/ceiling implementation](#tr6-follow-up-restoring-the-camera-below-ceilings-and-inside-walls).

#### First-person settings

All settings below belong in `[VR]`. These are repository/generated-template
defaults, not a promise that an older installed INI has been updated.

| Setting | Default | Purpose |
|---|---|---|
| `FirstPerson` | `1` | Enable the TR4/5 feature and new chords; startup remains third person |
| `FirstPersonJoint` | `14` | Animated head joint used for the eye anchor |
| `FirstPersonAnchorX` | `0` | Eye offset in joint-local game units |
| `FirstPersonAnchorY` | `-32` | Local vertical offset; negative is up |
| `FirstPersonAnchorZ` | `144` | Local forward eye offset |
| `FirstPersonInteractionAnchorZ` | `16` | Retract forward eye offset during constrained interactions; cannot extend a custom normal anchor |
| `FirstPersonHeadTranslation` | `1` | Physical leaning/ducking relative to neutral; tracked rotation remains active |
| `FirstPersonWallCollision` | `0` | Allow physical leaning through walls; `1` also clamps tracked leaning. Base-camera clearance and Lara's movement collision always remain active. |
| `FirstPersonMovementStabilization` | `1` | Stable grounded eye anchor, pre-collision horizontal root-motion stabilization and raw relative HMD view; `0` restores the legacy paths |
| `FirstPersonRoomscaleNeckMetres` | `0.15` | Body room-scale neck compensation, clamped to 0–0.4 m; also used for the rendered eye with stabilization disabled |
| `FirstPersonRoomscaleMove` | `1` | Let collision-checked physical steps move Lara |
| `FirstPersonRoomscaleDeadzoneMetres` | `0.02` | Lean allowance before the body follows |
| `FirstPersonRecenterKey` | `0x23` | End; recapture positional neutral while preserving viewing heading |
| `FirstPersonDriftLog` | `1` | Enable room-scale/heading and forward-motion diagnostics in `TombRaiderVR.log` |
| `FirstPersonHideHead` | `1` | Hide head/face/braid; roll body hiding applies independently |
| `FirstPersonMoveWithHead` | `1` | Convert modern-controls movement using the HMD viewing direction |
| `FirstPersonBodyFollowsHead` | `1` | Enable body following during supported ground states |
| `FirstPersonBodyDeadzoneDegrees` | `0` | Body-follow angular deadzone |
| `FirstPersonBodyTurnDegreesPerFrame` | `4` | Body-follow turn limit at a 60 Hz reference, scaled by elapsed time |
| `FirstPersonHeadAim` | `1` | Headset-aim fallback when motion tracking is inactive; its visible vertical tilt remains defective, separate from motion-gun aiming |
| `FirstPersonMotionGuns` | `1` | Quest Touch tracking for TR4/TR5 guns in remastered/HD graphics; enabled in the known-good profile |
| `FirstPersonMotionGunGripForwardMetres` | `0.2032` | Mesh grip calibration; positive moves the gun back along its barrel axis, with the calibrated grip anchored to the controller |
| `FirstPersonMotionGunRaiseMetres` | `-0.06985` | Raise the mesh in controller-local up while preserving the calibrated grip anchor; metres |
| `FirstPersonMotionGunRightMetres` | `0` | Controller-local lateral mesh offset; positive right |
| `FirstPersonMotionGunPitchDegrees` | `-30` | Barrel angle correction; positive up |
| `FirstPersonMotionGunYawDegrees` | `0` | Barrel angle correction; positive right |
| `FirstPersonMotionGunRollDegrees` | `0` | Grip roll correction; positive clockwise |
| `FirstPersonMotionGunHotkeys` | `1` | Enable focused-game Ctrl+function-key live calibration |
| `FirstPersonTurnDegreesPerSecond` | `120` | Maximum continuous right-stick yaw rate |
| `FirstPersonTurnDeadzone` | `0.25` | Right-stick turning deadzone |

#### Experimental Touch motion guns (TR4/TR5)

`FirstPersonMotionGuns=1` enables experimental first-person motion guns
in remastered/HD graphics with Lara's weapon ready. This now includes:

- TR4: pistols, Uzis, revolver, shotgun, grenade launcher and crossbow.
- TR5: pistols, Uzis, revolver/Desert Eagle, shotgun, HK and grappling gun.

The follow-up native-binary audit confirmed these weapon IDs and the mod's
matching trigger routes:

| Weapon | Native gun ID | Motion-control firing |
| --- | --- | --- |
| Revolver / Desert Eagle | 2 | Right controller and RT; corrected in the latest firing fix |
| Shotgun (TR4/TR5) | 4 | Right controller and RT; one request for the six-pellet volley |
| Grappling gun (TR5) | 6 | Right controller and RT, in laser-sight mode with a valid attachment target |

ID 6 is the crossbow slot in TR4; TR5 reuses that slot and the native
`FireCrossbow` routine for its grappling gun. The audit checked ammo selection
and native firing paths across the PDB and retail builds of both games, including
TR5's grapple-target checks and projectile type. No further ID correction or
DLL change was needed. The 15,666-check first-person regression suite also
passed again, and the installed DLL matched the tested build. This verifies
IDs and routing, not full in-headset weapon behavior.

Pistols/Uzis use both controllers independently. Single weapons use the right
controller and RT; the left controller can move the visible support hand but
does not steer the barrel (no two-hand aiming constraint). Full-body VRIK can connect
the visible arm chains without changing weapon aim. Only the right
controller must be tracked for single-weapon aiming.
It moves each hand/gun draw with its own controller, hides both upper arms
and forearms as well as Lara's body and hair, and replaces each native hitscan shot's origin and
direction at the firing-view call so the ray begins at that hand's muzzle.
The wrist is recovered from the renderer's skinning palette and inverse bind
pose before placing each arm. The palette translation alone is not the wrist:
using it as a pivot caused the hand and attached gun to orbit with wrist
rotation. Both native and HD mapped-bone paths now apply the correction to
the entire masked palette, including helper bones and blended vertices.

**Tracked-hand wrist repair (2026-10-01):** the native renderer zeroes masked
forearm matrices, but its shader still blends wrist vertices against those
zeroes. This shrinks/stretches the wrist toward the render origin. The tracked
hand shader now uses the existing corrected wrist matrix rigidly and trims the
forearm side at the 50% hand-weight seam, rather than collapsing it into the
hand. Both hands are handled independently, including long-gun support hands.
Fully wrist-weighted gun/scope vertices, grip calibration, muzzle positions,
aiming and the camera transforms are unchanged. The repair is enabled only
after a tracked-hand palette correction succeeds; other draws use the original
skinning, with the per-program switch cleared before reuse. It does not require
chest physics to be enabled. Shader pairs are compile/link-tested before use;
unsupported shaders retain native rendering. No game assets or INI settings
are modified. Confirmed in the headset.

`tools/motion_hand_gl_tests.cpp` passed **2,941 checks** on the real OpenGL
driver, including 480 compatible shader pairs from the installed engine's five
weighted-skin vertex variants. Pixel tests reproduce the original wrist
deformation, verify rigid left/right wrists through rotation, retain full-weight
gun vertices, hide the forearm side and reproduce native pixels when disabled.
Build/run from an x64 Visual Studio developer prompt:

```bat
cl /nologo /std:c++17 /O2 /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ithird_party\openvr\headers /Isrc tools\motion_hand_gl_tests.cpp src\GL.cpp /Febuild\motion_hand_gl_tests.exe /Fobuild\ /link /OPT:REF user32.lib gdi32.lib opengl32.lib
build\motion_hand_gl_tests.exe "C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered\tomb456.exe"
```

The barrel's local +Y axis follows controller forward; the separate native HD
muzzle offset supplies shot position without tilting the barrel toward the
wrist-to-tip vector. Lara's native muzzle-flash generation uses the same
tracked wrist frame. The pistol wall-impact LOS is redirected from the
tracked muzzle along the spread-adjusted controller ray.
Confirmed enemy-sphere hits retain the native short LOS segment instead of
extending it to wall-impact range; extending that segment could bypass the
native `HitTarget` path. Motion guns also apply up to 12 degrees of per-hand
aim assistance to a living enemy selected independently for that controller,
within 8192 game units and only when native LOS from that muzzle is clear.
Direct hit spheres take priority; Lara's native target lock is not required.
This includes vertical aim. The HK scope retains unassisted barrel aiming. It does not select enemies behind the controller or replace
hand aiming with head aiming. The assisted shot still starts at the tracked
muzzle; native spread and damage rules remain intact. The first 100 tracked shots per hand log the
controller-selected target, assist status and target HP before/after.
If motion guns fall back to head aiming, the log now reports the blocking
readiness condition (graphics, weapon/state, controller tracking, scene camera,
or configuration), per-hand pose-build failures and fallback counts. These
diagnostics do not change aiming or calibration; a "hooks ready" message alone
does not mean the runtime motion-gun conditions were met.
Pistol and rifle arm aim is prevented from rotating the camera's head/torso
anchor. Native spread, ammunition and hit processing remain in place.
Shotguns consume one trigger request for the complete six-pellet volley and
retain pellet spread; the native shared rifle aim state is mapped to the
right controller. Grenades/bolts use the tracked muzzle while retaining native
ammo variants, gravity, speed, fuse and collision behavior. Newly initialized
projectiles use the resolved muzzle room. Laser-sight rays also originate at
the tracked muzzle without writing into the scene camera vectors.
TR5's grappling gun still requires its native laser-sight mode and a valid
attachment target; native target validation and attachment angles are retained.
This is not unrestricted grappling onto arbitrary walls.

Classic graphics, third person, flares/torches and TR6 retain their existing
behavior; `FirstPersonHeadAim` remains the fallback. A queued motion shot is
blocked if the required controller pose is lost, not converted to a head shot.
The additional hooks are verified separately: if they cannot be installed,
working pistol/Uzi support remains available. Logs report this explicitly.
The all-weapon extension preserves existing INI calibration and does not
reapply reverted camera or hand-position changes. Cutscene suspension was
subsequently restored separately at the user's request, as described above.
Binary checks cover the PDB and retail builds of both games. Automated tests
cover wrist pivots, all six shotgun pellets, right-hand rifle aim, scoped state
restoration, projectile origins/rooms and optic shot gating. Confirmed in the headset.

The earlier 0.30 m/0.173 m backward and 0.127 m upward compensations have been
removed. `FirstPersonMotionGunGripBackMetres` and
`FirstPersonMotionGunGripUpMetres` in existing INIs are ignored. No controller
direction is latched when drawing the guns; those compensations could drift
during physical turns and did not correct the underlying pivot.
After Quest testing confirmed the corrected pivot and aiming were almost
perfect but the hands remained about a foot forward, a separate local grip
calibration was added: `FirstPersonMotionGunGripForwardMetres=0.3048`.
This is an empirical 12-inch fit adjustment, not a measured mesh landmark.
The recovered wrist frame is translated so this local grip point maps onto
the tracked controller, and rotation takes place about that calibrated grip.
There is no headset-yaw offset, draw-time latch, or change to the bind-pose
recovery. The same adjusted frame drives the mesh, muzzle flash and shot
origin; barrel direction is unchanged. Confirmed in the headset. Adjust the value and restart; 0 restores the preceding build's
placement without reverting its pivot or aiming fixes (with raise also zero).
An earlier requested fit was **1 inch up and 5 inches forward** relative to
that 12-inch-back test: `0.1778` grip-forward (7 inches back) and
`0.0254` raise (1 inch up). Those were historical template defaults, superseded by the known-good
Steam profile below. These are controller-local mesh calibration
values, not a headset-facing offset. For manual tuning, decrease grip-forward
to move the guns forward and increase raise to move them up; one inch is
`0.0254` metres. INI edits take effect on restart, or use the live keys below.
Angle calibration rotates around the adjusted grip anchor and updates both
the rendered barrel and shot direction; muzzle flash and shot origin remain
on the same calibrated frame. With angles zero the previous fit is preserved.
The saved Quest 3/Touch fit updated on 2026-10-02 is:

```ini
FirstPersonMotionGuns=1
FirstPersonMotionGunGripForwardMetres=0.2032
FirstPersonMotionGunRaiseMetres=-0.06985
FirstPersonMotionGunRightMetres=0
FirstPersonMotionGunPitchDegrees=-30
FirstPersonMotionGunYawDegrees=0
FirstPersonMotionGunRollDegrees=0
FirstPersonMotionGunHotkeys=1
```

That is an 8-inch local grip-back calibration, 2.75 inches below zero and
30 degrees downward pitch, with no lateral/yaw/roll adjustment. The height is
**3.75 inches below the original `0.0254 m` setting**: `0.0254 - 3.75 * 0.0254
= -0.06985 m`, matching the final TR1–3 profile. These are empirical
mesh-fit values, not a desired physical hand-to-controller separation.
The earlier -20-degree fit is historical. The values above are now both the
personal fit and the shipped defaults, synchronized with `TombRaiderVR.ini.good`.
The grip pivot remains fixed; use Ctrl+Shift+F3/F4 to fine-tune pitch and
Ctrl+F7 to save. No extra one-inch-forward adjustment was reapplied.

##### Working HK VR scope (TR5, added 2026-09-29)

The TR5 HK now has a working physical VR scope with **3x world magnification**
at the reference eye distance. Magnification has been confirmed in-game; it
zooms the world inside the lens rather than enlarging the gun or scope model.
The latest alignment fix retains the original mesh attachment and handles
close-eye clipping without shifting the lens away from the scope.

With the HK armed in first-person HD motion-gun mode, raise its scope to either
eye. Do **not** press R3: the physical lens activates by eye alignment, separately
from the existing full-screen native zoom. RT still fires. The circular lens
shows a separately rendered narrow-angle view and reticle; the surrounding
headset view is unchanged. Only an aligned eye gets the lens image. Eye relief
extends from 1 mm to 35 cm, with a 2.5 cm lateral alignment tolerance.
The previous 4 cm minimum caused close-eye dropout. The first close-eye fix
moved the rendered lens away from the eye, causing off-axis misalignment with
the scope mesh. That displacement is now removed: lens screen position, size
and perspective remain exactly those of its physical mesh attachment. Only
clip depth is adjusted when the lens meets the native near plane; normal-distance
world occlusion is unchanged. Crossing the eyepiece, or tilting any lens-quad
corner to within 0.5 mm of/behind the eye, disables it instead of displaying a
floating overlay. Gun placement, firing, the scope
capture camera and the normal headset/world projections are unchanged.
The user confirmed that world magnification works in the binding-lifecycle
build, but bringing the lens too close hid it. At their request the new
projection targets **3x**, reduced from 4x, at the 12 cm reference eye relief
(apparent angular magnification varies with eye distance). This changes the
world view inside the lens, not the scope model or lens size. The earlier 8x
attempt was reverted before that confirmation.
The follow-up attachment fix uses the measured rear aperture of the shipped
HK hand mesh, transformed through the same wrist inverse bind and calibrated
wrist frame as the gun. Its size follows the mesh, not a guessed 3 cm circle.
The circle sits just eye-side of the rear lip; normal-distance depth testing
is retained. An aligned lens shows the center dot, crosshair and magnified world.
That first attachment build also failed the user's retest: its log contained
no scope activation/composite entries. A subsequent lifecycle regression
reproduced the failure: native DrawLaraHD overwrites the shared object geometry
with body, hand and finally face descriptors. Looking up wrist joint 10 outside
the HK draw can therefore find face-only data and reject the lens entirely.
The correction copies the immutable wrist inverse bind inside the production
right-HK GetJoints hook. It does not cache a controller/world pose: the lens
still uses the current pose every frame. The binding is cleared when motion
guns cease being ready, the selected weapon changes or hooks are removed, and
cannot be reused for another Lara item. The failing face-replacement regression
now passes, including immediate controller movement and stale-item rejection.
The user confirmed in-game magnification and the reduced 3x zoom, then reported
the close-eye lens misalignment. The depth-only alignment correction needs a
headset retest.

The 512x512 scope target replays eligible world **draws**, not simulation or
the native camera update. It shares the main view's submitted/cull-visible
geometry; it is not an independent full scene/portal traversal. The scope view
uses the calibrated muzzle and barrel axis. Scoped aim disables the mod's
enemy-directed shot assistance, retaining native spread/ammo/firing behavior.
Hands, HUD, offscreen/shadow passes and other weapons are excluded. Holstering,
tracking loss, swimming, cutscenes, menus, third person and native optics disable
the lens. TR4/TR6 and classic graphics retain their existing behavior.

Defaults apply to existing INIs without rewriting them. Optional `[VR]` settings:

```ini
FirstPersonHKScope=1
FirstPersonHKScopeMeshFit=1
FirstPersonHKScopeForwardMetres=0.18
FirstPersonHKScopeUpMetres=0.24
```

MeshFit defaults on even in existing INIs. The last two values are now used only
with `FirstPersonHKScopeMeshFit=0`, restoring the old manual wrist-relative
fit and 3 cm radius. Neither path moves hands or guns. Restart after
editing. Set `FirstPersonHKScope=0` to disable it. The lens requires normal
per-draw stereo, `EyeOffsetMode=3`, `PerEyeView=1`, `PerEyeProjection=1` and
motion guns. Unsupported diagnostic rendering modes leave it off.

**Remaining headset validation:** close-eye mesh alignment, small-reticle readability,
doorway/near-wall culling and performance. The extra draw pass runs only with an
eye in the alignment box, but can still cost frame time. The working scope is
not a claim of finished optical realism or exhaustive level coverage. The runtime logs
`HK scope: eye-box=...` includes eye relief and lateral miss distance while
eligible. `HK scope: composite draws=...` confirms a lens draw was submitted and
reports its clip depth; it is not proof that pixels survived depth testing.

The OpenGL 3.2 hidden-window test compiles the actual shaders and checks lens
pixels, image orientation, reticle visibility, unaffected surrounding/other-eye
pixels, target/viewport/scissor/depth/blend/cull/texture-unit restoration, mode
reentry and cleanup. The alignment-correction build passed **76 checks** on NVIDIA's
OpenGL driver, including actual rendered geometry at 1x/3x/6x: widths were
40/122/246 pixels with identical lens-placement matrices. Close-eye pixels
remain visible at 3.9 cm, 2 cm and 1.1 mm at both 423 and 1000 units/metre;
the unaligned eye remains unaffected. Zero/negative relief now disables the
lens. A separate off-axis regression reproduces the prior drift and verifies
the exact physical mesh X/Y/W projection is retained with asymmetric eye FOV.
This isolates the
scope renderer and does **not** execute the native game draw hook or prove
in-headset visibility/magnification. The earlier 29-check test only checked
projection values and colored texture compositing, missing that integration gap.
The attachment build additionally checks tube/glass behind the lens and nearer
world geometry occluding it. `tools/verify_hk_scope_mesh.py <game-directory>`
reads the BARE/GLOVES/XRAY assets and verifies the measured rear aperture and
its full joint-10 weighting. Wrist tests cover nonidentity inverse binds,
yaw/pitch/roll, aperture-dependent magnification and the user's 423 units/metre.
Run from
an x64 Visual Studio developer prompt:

```bat
cl /nologo /std:c++17 /O2 /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ithird_party\openvr\headers /Isrc tools\hk_scope_gl_tests.cpp src\GL.cpp src\StereoRenderer.cpp /Febuild\hk_scope_gl_tests.exe /Fobuild\ /link /OPT:REF user32.lib gdi32.lib opengl32.lib
build\hk_scope_gl_tests.exe
```

##### Independent motion-gun triggers

First-person HD mode also supports physical weapon holsters on Lara's visible
mesh. At either hip, squeeze that hand's **Grip**, then pull at least 8 cm out
of the grab zone (at least 35 cm from its centre). **Each hand controls its own
pistol or Uzi**. To put a gun away, bring it to its matching hip while holding
Grip and release Grip there. Releasing away from the holster keeps it equipped.
The revolver/Desert Eagle uses the right hip; long weapons use the upper back
mount with Right Grip. Put away held guns before changing weapon types.

Grab zones allow 30 cm (about 12 inches) of distance from each holster grip,
for both drawing and returning guns. The matching controller gently rumbles
while inside a usable zone; moving away, losing tracking or opening a menu
stops that feedback. A stronger burst confirms a completed draw or return.
Grab zones follow the rendered body, including body fitting and IK. Only a
claimed holster consumes its Grip binding; other grips retain Walk/Duck and
two-grip Action. A holstered gun cannot fire. After a transfer, release the
trigger before firing again. LT still draws normally and Y puts away the pair.
Tracking loss or stale body poses cancel unfinished grabs. Native inventory,
ammo, firing cadence and equip state remain authoritative. These interactions
have automated regression coverage; confirmed in the headset.

In first-person remastered/HD motion-gun mode:

- Press LT while unarmed: begin drawing immediately, with no hold or toggle.
- Press Y with guns drawing or ready: holster; a brief press during drawing waits for it to finish.
- Press LT with ready guns: fire the left pistol/Uzi immediately; no shot for single weapons.
- Press RT: fire the right pistol/Uzi or selected single weapon.
- Hold either trigger: sustain its gun at the native fire rate. Hold both to fire both dual guns.
- Release: stop repeating; a quick tap queues exactly one shot if native animation is not ready yet.

The draw squeeze is consumed until LT releases, so drawing cannot also fire the
left gun. Holding or pressing LT again never holsters. Y retains Action while
unarmed; a Y press used to holster stays consumed until released. View/graphics
chords take priority, and dual-grip Action remains separate from Y holstering.

The equip adapter supports both native draw settings without changing them:
hold-to-draw receives sustained equip input while guns are armed; toggle-to-draw
receives a request until native drawing/holstering acknowledges it. Requests
survive brief taps and supported weapon changes. Both classic/modern control
schemes use their own setting. These draw/holster bindings also work with motion
guns disabled or classic graphics; separate hand firing requires motion guns.

Each native firing operation consumes one request (one full volley for the
shotgun). Held triggers renew that request while native animation owns cadence,
ammo and effects. Both hands can have one shot queued at once. Weapon handoffs
clear queued presses and repeats from the old weapon.

The subsequent grapple animation correction (2026-09-29) addresses the observed
failure: the log showed weapon 6 stuck in native holstering status 3 while
LT input and requests for other guns continued to arrive. In `RICH3.PDP`
(Red Alert), grapple animation 476/state 2 loops with no state-change exits.
The FP aim hook forced `arm.lock=1`, causing native `AnimateShotgun` to enter
that raised state without firing. The TR5 grapple now preserves native aim
lock in both controller and head-aim paths; other guns retain their existing
lock behavior. Controller pose/pitch, muzzle/optic shots and calibration remain
unchanged. `tools/verify_grapple_animation.py <game-directory>` reads the actual
installed animation tables: forced lock reproduces the trap, while native
unlocked aiming permits holster completion. This is an offline reproduction; confirmed in the headset. Restart and test from before the stuck
grapple state; the fix prevents entry, not repairs to already-stuck saves.
Requests wait for the native firing cycle and are canceled
on loss of readiness, switching weapons or leaving the mode. Native ammo, spread, damage and firing
effects remain in use, with unrequested hands blocked before native firing.
The Uzi/Desert Eagle trigger-routing correction (2026-09-26) fixes two reports:
LT not firing the left Uzi, and RT not firing the Desert Eagle. The previous
code had their native IDs reversed: Uzis are ID 3; the revolver/Desert Eagle is
ID 2. Pistols and Uzis now route each native firing call to its own controller.
The revolver/Desert Eagle skips the native right-arm firing call and fires via
the shared left-arm call, which is now correctly mapped to RT and the right
controller. Its laser-sight path also uses the corrected ID.

The earlier explanation of a shared **Uzi** flash counter was incorrect: that
special right-hand flash belongs to the revolver/Desert Eagle. Uzis already
write the matching hand's native counter; left-only/right-only requests now
retain their matching shots and flashes. This correction does not change hand
calibration, wrist pivots, muzzle offsets, camera behavior or third-person firing.

Y+LT (view), Y+RT (graphics), menus, third person, flares/torches and TR6
keep their existing controls. Held RT resumes when tracking/readiness returns.
Held triggers resume when readiness returns; the LT squeeze used to draw stays consumed until release. During requested controller fire, `AnimatePistols` temporarily clears
the native target and restores it on return, avoiding the selected-target but
lost-arm-lock stall reported during bat attacks. Trigger timing,
per-hand requests and hand-only masks have automated coverage; confirmed in the headset.

##### Live gun calibration keys

Focus the game window, enter first person and draw a supported gun in remastered
graphics with its controller tracked. These keys adjust the shared fit for **all weapons**:

| Keys | Position | With Shift also held |
| --- | --- | --- |
| Ctrl+F1 / Ctrl+F2 | Left / right | Yaw left / right |
| Ctrl+F3 / Ctrl+F4 | Down / up | Pitch down / up |
| Ctrl+F5 / Ctrl+F6 | Backward / forward | Roll left / right |
| Ctrl+F7 | Save current fit to INI | Restore last loaded/saved fit |

Tap once per step: **1/4 inch** for position, **1 degree** for angle. Key repeat
is suppressed. Changes are live but temporary until saved; restoring does not
overwrite the INI. Save preserves unrelated settings and makes
`TombRaiderVR.ini.motion-gun-calibration.bak` (previous backup is replaced).
Save/restore requests a system sound; errors and current values are written to
`TombRaiderVR.log`. Position is limited to +/-0.5 m, pitch/yaw to +/-90 degrees,
and roll to +/-180 degrees.

The mod consumes calibration function-key messages before native game actions,
and reserves Ctrl while calibration is available so Ctrl cannot also fire the
guns. Set `FirstPersonMotionGunHotkeys=0` and restart to restore native Ctrl
while using motion guns. Plain function keys, Alt chords, menus, third person
and background applications are not calibration targets. Key dispatch,
combined angle/position pivots, muzzle matching and INI save/reload/backup are
covered by automated tests; confirmed in the headset.
Regression tests now include nonzero bind offsets, both palette layouts,
scaled/non-orthogonal animation frames, left/right hands, full wrist rotations,
heading rotations, helper-bone blends, and matching rendered muzzle/shot positions.
The test fixture explicitly detects the previous pivot formula's failure.
It also checks the calibrated grip through full rotations, 1:1 controller
translation, zero-calibration compatibility, and shared muzzle placement.
Binary checks cover shot and flash hooks/call sites for all four supported DLLs.
Additional regression checks cover the 20-degree grip pivot, horizontal and
vertical aim-assist directions, cone/range rejection, and preservation of the
short enemy-hit segment versus the full-length miss ray. Target-point and LOS
helper addresses are checked in all four DLLs. The earlier dual-gun setup was
reported working in headset, including the corrected pivot/aiming and trigger
behavior. Confirmed in the headset.
Shotgun/grenade firing-time joint queries rebase their smoke origin/direction;
persistent smoke and shell effects are not comprehensively controller-rebased.
If the mode is unusable, set `FirstPersonMotionGuns=0` and restart.
`TombRaiderVR.log` reports tracked arm draws and left/right shots in
five-second windows for diagnosis. LOS logs show the requested ray and return
value, not a measured wall impact (native collision uses a local endpoint).
In the original motion-gun implementation, the visible hand/gun meshes move rigidly about the calibrated
grips. Both upper arms and forearms remain hidden while motion-ready.

#### Remaining motion issues and diagnostics

**Ground-motion stabilization is implemented; the user reports movement feels great.**
Broader level/state coverage and head-motion world stability still need validation.
Historical forward traces showed large lateral animated-head excursions while
the root moved almost straight. `FirstPersonMovementStabilization=1` (also the
fallback for older INIs) holds a grounded eye reference across standing/walking,
sidestepping and backpedaling, using the interpolated root instead of animated
head sway. Horizontal animation displacement is directed along the existing
native gait intent and its speed filtered once per simulation step, before
native collision resolution. Vertical movement, wall/floor collision, room
transitions and native action selection remain authoritative. Zero displacement
stops immediately; gait changes/reversals reset the speed filter. Jump preparation,
airborne movement and interactions retain native behavior. This does not restore
the reverted crouch/prone room-scale extension.

The same option addresses head-turn/lean world swim: physical body-follow yaw no
longer rotates the grounded camera offset, and rendered tracking no longer
subtracts a synthetic neck arc. Accepted room-scale displacement is still
accounted for at the current interpolation fraction. HMD poses are not smoothed;
normal VR parallax is preserved. Third-person tracking and hand calibration are
unchanged. To compare with the previous behavior, add
`FirstPersonMovementStabilization=0` under `[VR]` and restart.

Enabling diagnostics alone does not change controls or camera behavior. With
`FirstPersonDriftLog=1`, `fp-forward:` lines summarize roughly one-second windows
of eligible forward movement, measuring animated head offset (`animSide`),
per-sample lateral body/eye movement (`rootSideStep`, `eyeSideStep`), pending
tracked displacement (`trackedSide`), heading error (`bodyYawError`) and render
interpolation fraction (`frac`). Existing `locomotion:` lines report body-drag
and heading data. `animSide` remains the raw animated head measurement;
`eyeSideStep` now uses the stabilized, wall-clamped scene pose plus the actual
rendered tracking offset, so it can distinguish animation from visible sway.

For a capture, restart with logging enabled, enter first person, hold forward
in an open area for 10–15 seconds with the headset reasonably still and no
right-stick input, then quit. Preserve `TombRaiderVR.log` before another launch
overwrites it. Return `FirstPersonDriftLog` to `0` after collecting diagnostics;
the shipped template leaves it off.

**Render-rate stick turning (confirmed in the headset).** Previously,
artificial yaw advanced only at controller polls. Input now latches the requested
turn velocity; each first-person scene-camera update integrates it using elapsed
render time. Turn speed and deadzone settings are unchanged. There is no added
easing filter or release momentum: centering the stick stops artificial yaw.
Camera/body following, culling, stereo eyes and tracked guns use the same heading,
and the physical tracking offset is pivoted once per applied turn. Cutscenes,
mode changes, recentering and relocations clear pending timing; stale input stops
after 100 ms and a render interval contributes at most 50 ms of rotation.

Automated tests sweep 15–240 Hz input against 30–144 Hz rendering, including
jittered polls, release/reversal, stalls and duplicate timestamps. Existing
body-follow, head-aim/motion-gun and partial-room-scale-pivot checks still pass;
camera-path tests check intervening render frames, stereo centering and cutscene
handoff. This addresses a code-level cadence issue, not a measured guarantee that
all headset judder is removed. Recent local logs show roughly 57–58 rendered FPS;
headset refresh mismatch/reprojection and frame pacing can still make artificial
turning look less smooth than physical head rotation. With
`FirstPersonDriftLog=1`, new `fp-turn:` lines report input polls, view updates,
turning updates and maximum angular step per roughly one-second window. Compare
those counters during a steady stick turn when evaluating the new build.

#### First-person Action icon placement

TR4/TR5's native Action indicators are world-positioned markers projected onto
the flat HUD, not part of Lara's mesh. The native drawer rejects markers behind
its near plane; floor/pickup and switch markers can also project outside the
HUD when the camera moves from chase distance to head height. This is a
code-confirmed clipping path consistent with the missing-icon report; the
reported scene has not yet been reproduced in headset.

The first-person-only `DrawActionIndicators` hook now keeps nearby, already
eligible markers within a readable HUD rectangle and in front of the native
near plane. It only adjusts markers within one native block (1024 units) of
the camera, allowing at most 256 units behind the eye for close interactions.
Already-readable, distant and farther-behind markers retain native placement.
This is a HUD placement fallback, not an exact world-space target marker or a
new interaction detector. It uses the existing HUD tracking/depth settings.

The original drawer still owns the Action Indicators option, artwork and menu
gates. Native interaction eligibility and line-of-sight checks are unchanged;
the hook cannot create a prompt the game did not enqueue. All marker positions
are restored immediately after drawing. Third person, cutscene suspension,
Lara/body/camera transforms, movement and gun aiming are unchanged. Unsupported
hook prologues retain native prompts without disabling working first person.

No new INI setting is required. The log records `nearby Action icon HUD
placement hook ready` at installation and `nearby Action icon placement
corrected on HUD` on the first correction. Confirmed in the headset. If a prompt remains absent, preserve the log after that session: this
placement fix does not bypass native prompt-generation or visibility gates.

#### Implementation and validation

The port lives in `src/FirstPerson.cpp`, `src/FirstPerson.h`,
`src/FirstPersonClearance.h`, `src/FirstPersonStabilization.h` and
`src/LocomotionMath.h`, with integration in `Gamepad`, `VRSystem`, `Hooks`,
`Config` and the per-build `GameDll` address tables. Camera replacement is
limited to the scene-camera call site. Required camera/aim/locomotion hooks
verify their prologues; installation failure rolls them back and leaves the
mode third person. Unsupported game builds are not guessed at.

`tools/first_person_tests.cpp` exercises the actual first-person, VR tracking
and controller implementations with mocked engine memory/native calls. Coverage
includes chords, directional gaits and jump handling, head aiming, physical
rotation and neck compensation, room-scale collision/interpolation accounting,
per-game movement guards, recentering, visibility restoration, camera handoff
and diagnostic sampling. Wall-clearance coverage includes walking, jump/fall
floor drops, blocked airborne eyes, interaction retraction and the third-person
guard. From an **x64 Visual Studio developer command prompt**
at the repository root (with the `build` directory present):

```bat
cl /nologo /std:c++17 /O2 /Gy /EHsc /DWIN32_LEAN_AND_MEAN /DNOMINMAX /Ithird_party\openvr\headers /Isrc tools\first_person_tests.cpp /Febuild\first_person_tests.exe /Fobuild\first_person_tests.obj /link /OPT:REF user32.lib
build\first_person_tests.exe
```

The latest tracked-wrist repair run (2026-10-01) passed **325,317 checks**. The rejected
climb-only implementation and its tests were removed. These are synthetic
checks, including parameter sweeps, not 325,317 in-game scenarios or
proof of headset smoothness. They include all-weapon firing scopes, six-pellet
volleys, projectile initialization/room handling, laser/grapple request gating,
combined hand masks, and cutscene transitions/flybys/tutorial suspension and
automatic resumption. Cutscene tests verify native camera/visibility restoration,
canceled gun requests and that third-person players stay in third person.
New handgun tests exercise the production caller dispatcher for all four
supported builds, covering independent Uzi/pistol taps, the revolver/Desert
Eagle's shared firing branch, matching Uzi flashes, consumed requests, tracking
loss, third-person passthrough and revolver laser-sight request gating.
Stabilization coverage includes both games, all four ground directions,
alternating animation speeds, exaggerated head-bone sway, wall stops, vertical
motion, jump transitions, interpolation fractions and the legacy opt-out.
Physical yaw/pitch and lean sweeps check world-space eye and stationary-controller
positions, with room-scale body movement both enabled and disabled. Crouch stays
on its native movement path; third-person tracking remains unchanged.
Hard-stop coverage keeps native animation displacement nonzero after stick
release, exercising forward/side/back movement, both games/control schemes and
stabilization on/off. It checks 60 stopped ticks, immediate restart, deadzone,
physical room-scale movement, post-animation collision corrections, native
animation/goal/gravity transitions, large relocations, input/session guards and
tick-local brake reset. The earlier release test only checked smoothing-history
reset after native movement had already been set to zero; it did not catch
native stopping-animation coasting.
Swimming tests cover both games' surface/underwater transitions across swim
animation states, untouched native camera/stick/trigger input, restored classic/HD
body and hair, canceled FP turn/fire/equip state, facing-aligned land/wading
resumption, cutscene precedence and keeping the user's third-person preference.
Visibility tests also retain low-level tracked-hand pass coverage, cutscene and
third-person restoration, plus crouch/crawl/turn states, head hiding on/off,
standing and cutscene restoration, tracked hands while crouched, and rolls.
Startup tests use zero, partial and full mesh masks across HD render passes;
they verify draw-local head hiding, preservation of masked passes and persistent
item data, unchanged third-person rendering, and empty versus loaded head meshes.
Ledge coverage checks complete arm masks with head hiding on/off, shimmy/turn
states, pull-up and cutscene visibility restoration. Camera sequences cover both
games and multiple headings/interpolation fractions, retaining the standing
reference while the root climbs onto a crate and the skeleton still contains
an exaggerated high/sideways pull-up pose. Native interaction height, physical
neutral, constrained body transforms and FP-exit resets are checked separately.
Trigger tests cover both games/all six weapons, non-ready gun states, jump/hang/
climb states, initial RT press, analog holds/releases, ready/busy transitions,
independent taps and LT equip in both native draw styles. Grapple coverage adds
non-firing equip/holster/re-equip cycles in both games/control schemes/draw
styles, current-ID-zero fallback, all six supported weapon handoffs during a
draw request, and clearing old shots/taps without losing held trigger edges.
The general self-tests reproduce and guard against stale armed/holstered intent.
Aim-hook tests now check native grapple lock preservation in both aim modes,
retained controller pitch and unchanged forced aim lock for the other weapons.
The separate installed-level animation test reproduces the non-firing lockout
that the earlier trigger-only fixtures missed.
HK scope tests cover barrel-ray alignment across wrist rotations/distances,
eye relief, weapon/game isolation, controller pose loss, native-zoom/classic
exclusion, state-preserving pose queries and suppressing aim assistance only
when physically aligned with the lens. Configuration tests cover the off switch
and lens fit settings. The actual GL test is separate from these synthetic checks.
Startup-centering tests
now require a zero initial eye-center offset in both TR4/5, with world-locked and
camera-relative settings. They cover missing cameras, title screens, invalid
tracking, delayed neutral capture, camera yaw/pitch/translation, stereo IPD,
real leaning, manual recentering and teleports. This does not establish Lara's
exact on-screen framing in a live game or replace a headset check.
Action icon tests cover both games and 24 headings, floor/switch/near-plane
placement, readable/distant/behind-player passthrough, native-data restoration,
full 20-marker capacity, invalid counts/projections, non-rigid camera effects,
tracking loss and third-person passthrough. `python tools/verify_action_icons.py`
verifies the hook prologue, native projection/array references and option gates
in all four supported PDB/retail DLLs.
The Release x64 build also succeeded.

Native address/prologue/layout checks
were extended in `tools/verify_addresses.py`; the latest recorded run against
the available PDB/retail binaries passed **806 checks**. To include an installed
game directory in binary discovery:

```bat
python tools\verify_addresses.py "C:\Program Files (x86)\Steam\steamapps\common\Tomb Raider IV-VI Remastered"
```

`python tools/verify_motion_guns.py` also passed for all four supported
TR4/TR5 DLL builds, checking the production hook table, native firing/flash
calls, six shotgun pellets, launchers and optic callers. It now independently
checks native ammo dispatch to prove the Uzi/revolver IDs, the revolver's skipped
right-arm call, and the shared-call flash branches. The complete
`tests/build_selftest.cmd` suite passed with zero failures, including
calibration/pivot, trigger, stabilization defaults/opt-out and INI save/restore
tests, including the LT 499/500 ms boundary. The preceding tracked-wrist repair DLL
(including Action icons, startup-neutral, ledge/pull-up, RT-grab, visibility, stabilization and prior all-weapon,
Uzi/Desert Eagle and cutscene fixes) has SHA-256
`C2077B57E27FF12D1F8E310F0E30CBD950D1715206DC977A6D566D823FDAE077`.
The previous working 3x scope/alignment DLL, personal INI and runtime log are
backed up under `build/before-hand-wrist-repair-20261001-041514/`.
The personal INI was preserved byte-for-byte. The wrist-repair build passed
2,941 hand-skinning OpenGL checks, 76 HK scope OpenGL checks, 325,317 first-person
checks, configuration self-tests and all four motion-gun address tables.
Confirmed in the headset.
The previous close-eye build with the reported off-center lens, personal INI
and runtime log are backed up under
`build/before-hk-lens-alignment-20260929-162342/`; the INI remains unchanged.
The user-confirmed working 4x DLL, unchanged personal INI and runtime log are
backed up under `build/before-hk-close-eye-20260929-161221/`.
The failed mesh-attachment DLL, unchanged INI and runtime log are backed up
under `build/before-hk-bind-lifecycle-20260929-160009/`.
The previous DLL and personal INI were backed up under
`build/before-hk-mesh-lens-20260929-100937/`; deployment preserved the INI.
The preceding scope-alignment build passed 76 OpenGL checks and 325,304 first-person checks, including
the new off-axis mesh projection regression; configuration self-tests also passed.
The lower counts reflect removal of obsolete expectations that the lens stays
visible after passing through it. All four supported motion-gun address tables
and all three HK mesh variants passed on the preceding build and are unchanged.
Confirmed in the headset; the user confirmed
actual magnification and the reduced 3x zoom on preceding builds.
The original scope DLL had been restored from
`build/before-hk-scope-8x-20260929-094201/` after the user
reported that the 8x attempt enlarged the scope without noticeable world zoom.
Personal INI settings were left unchanged. The rejected 8x build passed the
previous 29 scope checks and 324,289 first-person checks, demonstrating that
those tests did not cover the reported in-game optical failure.
The prior installed grapple-animation DLL and INI were backed up under
`build/before-hk-scope-20260929-013134/`.
The earlier DLL, INI and failing runtime log remain backed up under
`build/before-grapple-lock-20260929-003402/` (the unsuccessful equip-state fix).
The swimming-camera build remains backed up under
`build/before-grapple-equip-20260929-001819/`.
The earlier render-rate turning build is backed up under
`build/before-swim-third-person-20260929-000013/`.
This release retains swimming's third-person fallback, render-rate turning,
the hard stop and October 4 LT press-to-equip/Y-holster bindings, and excludes
the reverted swimming body-follow changes. The older surface-roomscale build remains backed up under
`build/before-hard-stop-20260928-193548/`.
The previous crate-impact build remains under
`build/before-underwater-jump-20260928-003824/`.
The pre-climb Action-icon build is still available under
`build/before-climb-clearance-20260927-232221/`.
The previous all-weapon DLL remains as `TombRaiderVR.dll.x` in the game folder.
Deployment verified the active DLL's hash and left the INI/calibration
unchanged; saves were not edited.

Live validation still needs both TR4 and TR5: forward/side/back movement,
physical and stick turns, leaning/room-scale collision, guns, jumps/rolls,
interactions, menus, graphics switching and first/third-person transitions.
The reported whole-room culling failure is fixed in headset, but other doorway
and stacked-room layouts need checks in both games. Vertical gun pose and shot
trajectory also need direct headset/gameplay validation. Confirmed in the headset.
Do not label the port fully equivalent to TR1–3 based on compilation or these
tests alone.

---

### Known limits

These are honest gaps, not oversights.

Confirmed in the headset.
  Confirmed in the headset; it does not
  raise game FPS or eliminate headset reprojection. Horizontal
  head aiming works, but its fallback visible guns do not tilt vertically with
  gaze; this is distinct from controller-driven motion guns. The
  reported disappearing-room culling case is fixed, though broader headset
  validation remains. TR6 first person is not implemented. See
  [Phase 23](#phase-23-tr45-first-person).
- **TR4/5 third-person startup correction needs live confirmation.** Automatic
  positional centering now passes the reproduced startup regression. The native
  chase camera still owns wall handling; physical headset leaning has no full
  third-person wall sweep. See
  [camera clamping and startup status](#third-person-camera-clamping-and-startup-status).
- **`Config.h`'s fallbacks are not the generated ini's values.** `EyeOffsetMode`
  falls back to the superseded `2` and `Mode` to `mono`; the generated
  `TombRaiderVR.ini` overrides both. Running with no ini and no way to write one
  gets the bring-up behaviour, not the playable one.
- **The frame graph is not fully traced.** The engine renders a post-processing
  chain into its own layered array textures before compositing. The stereo hooks
  only split work that targets the backbuffer, detected by reading the `ogl_rt`
  latch (`color_id == 0 && depth_id == 0`). Post passes that assume a
  full-target viewport may need per-pass handling. Phase 1 sidesteps this
  entirely by injecting on every world-space pass.
- **The 2D layer is one flat panel, not true world geometry.** Phase 3 places it
  on a quad fixed in the game camera's frame, which is stable and readable, but
  every 2D element lands on the same plane — the z ordering within the layer is
  discarded rather than depth-sorted.
- **Only one custom FBO exists in the engine** (`FBO_custom`), and
  `ogl_setRenderTarget` re-attaches colour and depth plus a full
  `glCheckFramebufferStatus` on every target change. We allocate our own FBO
  rather than fight it for attachments.
- **`glCheckFramebufferStatus`'s return value is discarded by the engine.** An
  incomplete FBO from a bad layer index fails silently, so a black screen is a
  plausible symptom of an unrelated mistake.
- **Depth has no stencil anywhere** (`GL_DEPTH_ATTACHMENT` only), so the eye
  target matches that.
- **Room 215 is expected to be fixed, and has not been confirmed.**
  [Phase 7B](#phase-7b-the-culling-fix-done-properly) narrows the frustum at
  every doorway, so a room that is connected but not visible through that
  doorway is no longer reached — which is precisely the mechanism
  [Phase 7](#phase-7-culling-fix) diagnosed behind the room-215 bug, and the
  reason `DrawAllRoomsExclude` is gone rather than carried forward. It is a
  prediction from the diagnosis, not a measurement. If 215 comes back, press
  `CullDumpKey` while it is on screen: the dump names the doorway it was reached
  through, and that would mean the room really is visible along some sightline
  and the cause lies elsewhere.
- **TR6 culling is correctness-first.** Phase 17 submits every active room to
  prevent the third-person camera from opening blue holes in the headset view.
  This costs more than portal culling, and current in-headset validation says it
  works substantially better rather than claiming every scene is perfect.
- **The controllers are a gamepad, not hands.** Phase 5 maps them to XInput;
  there is no motion aiming, no hand presence in-world, and no haptics.
- **TR6 native stereo roughly doubles the scene work.** It replays the whole
  render/postprocess chain for both eyes each game frame. This is confirmed
  working in-headset; the remaining limitation is performance on hardware that
  cannot sustain the requested VR frame rate. AER remains available as a
  half-rate fallback with `NativeStereoGame6=0`.

### Safety

`Bind()` sanity-checks the host module before anything is written — PE64, and a
`SizeOfImage` large enough to contain the 232 MB `.data` section our globals live
in — and the hooks verify the exact prologue bytes at every target before
patching. On a game update the bytes stop matching, every hook is rolled back,
and the DLL logs `prologue mismatch` instead of corrupting an instruction
stream. The shared engine hooks are installed all-or-nothing.

The TR6 scene and culling hooks are installed later, after `tomb6.dll` is
resident. The six-hook native scene/shadow/effects set has its own
build/prologue guard and selects AER if any member cannot be installed. Phase
20's three render-only culling hooks install atomically as a separate group: a
failure removes that complete group and leaves stock TR6 visibility active.

Stolen prologue bytes must be position-independent once copied to the
trampoline, and where they are not, the displacement is relocated rather than
assumed away. `InlineHook::Install` takes the byte offsets of any RIP-relative
`disp32` fields in the stolen bytes and shifts each by `target - trampoline`,
refusing the hook if a fixup would fall outside the stolen range or overflow
`int32`. This is not optional where it applies: a raw copy leaves the
displacement relative to the trampoline, which can sit up to 2 GB away, so an
instruction like `83 0D <disp32> 01` (`OR dword ptr [rip+disp32], 1`) would
corrupt an arbitrary address rather than merely misbehave. Phase 19 uses this
for `fxCamDist`, `mathIsBoundsClipped` and `mathIsBoundsClippedAlt`; their
verified displacement fields are relocated at offsets `+8`, `+7` and `+7`
respectively.

### Layout

```
src/              the mod: hooks, engine map, OpenVR glue, matrix maths
src/GameDll.*     binding and address table for tomb4.dll / tomb5.dll
src/FirstPerson.* TR4/5 first-person camera, locomotion, aiming and visibility
src/LocomotionMath.h first-person directional movement and neck-pivot maths
src/PortalCull.*  head-driven room culling, hooked into the game DLL
src/PortalGeom.h  the frustum maths behind it, tested by tests/
src/Sky.*         Classic/Remastered sky scopes: sky draws at optical infinity
src/DynamicBones.* TR4/5 chest physics: DrawLaraHD hook, spring solver
src/BoneSkin.*   shader_init hook: per-vertex chest deformation
src/Callsite.*    return-address census, from before the DLLs had symbols
src/DefaultIni.h  the compiled-in ini template, written out when none exists
src/proxy/        the winmm shim that gets us loaded
PDB/              tomb456.exe + tomb4/tomb5.dll and their PDBs
tools/            PDB extraction, disassembly, address verification, vrprobe
tools/first_person_tests.cpp mocked-engine first-person regression harness
tests/            selftest (hooks + maths + frustum), proxytest (loader)
docs/             engine-map.html — the full renderer map
TombRaiderVR.ini  the ini template; src/DefaultIni.h is generated from it
trace.txt         the Ghidra session that produced src/Engine.h
```


##### First-person draw/holster bindings (2026-10-04)

LT now immediately requests draw while unarmed and never requests holster. Y
requests holster while drawing/ready, with native Action preserved when unarmed.
The old half-second gesture is removed. Automated coverage includes both games,
all six gun IDs, both control schemes/draw styles, brief taps before native
acknowledgment, weapon handoffs, held/repeated LT, Y during drawing, and motion-gun
and graphics fallbacks. Confirmed in the headset.


##### Trigger press and held fire (2026-10-04)

Both triggers now request a shot on press and repeat independently while held.
The previous RT path renewed a request during recoil and kept it after release,
causing an unwanted second shot after a tap. Unconsumed initial presses now
survive release, while held repeats are canceled on release. Native weapon
animation, fire rate and ammunition remain in control. LT draw and Y holster
retain their bindings; the draw squeeze cannot also fire the left gun.

Regression coverage reproduces the old duplicate, checks taps at several poll
rates before/after native animation can fire, and verifies independent sustained
fire plus production pistol/Uzi/revolver caller routing. Confirmed in the headset.

##### Rigid controller arm reach (2026-10-13)

Tracked arms now keep their upper-arm and forearm lengths when a controller
reaches beyond Lara's proportions. The visual shoulder moves by the excess
reach so the hand remains on the controller, with a small elbow bend instead
of stretched meshes. Reachable poses keep the shoulder anchored. This applies
to armed and unarmed controller arms, with full-body IK enabled or disabled.
Extreme reach can expose the shoulder seam because Lara has rigid joint meshes.

Native climbing grips, legs, torso following, camera behavior and weapon aiming
retain their existing paths. Regression coverage checks rigid mesh transforms,
connected joints, continuous reach transitions, controller wrist alignment,
mirrored/scaled arms and both TR4/5 production palette layouts. Confirmed in the headset.

##### Controller roll at the elbow (2026-10-13)

Controller roll now carries through the elbow into the upper arm using the
authored joint axes and elbow bend. Previously only the forearm followed that
roll, which could wind the elbow seam against the upper arm during inward hand
rotation. The correction rotates each mesh around its limb axis, preserving
joint positions, rigid reach and exact hand/gun tracking. Forearm-only weapon
attachments retain the same forearm pose as the complete body.

Regression coverage checks elbow material alignment for mirrored inward and
outward rolls, full turns, body headings and independent upper-arm animation.
The old forearm-only behavior fails the new elbow regression. Confirmed in the headset.

##### Stationary-controller arm wobble (2026-10-13)

Undefined forearm twist now uses a fixed rest-joint reference. At a reversed wrist
orientation the previous solver could inherit native idle/recoil rotation even
with the controller held fixed; that rotation also propagated into the upper
arm. This fallback applies only when twist is undefined. Ordinary poses retain
the original calculation from the posed mesh axes: applying the rest reference
globally introduced an extra swing/twist projection and an opposite-arm wobble.
Controller tracking remains immediate, with rigid reach and the elbow seam
correction retained.

A regression holds tracking fixed while rotating the native elbow plane through
a full turn, covering both arms, body headings, scales and ordinary/reversed
wrists. It fails with the animated reference and passes with the fixed reference.
An additional regression checks both arms with different body/attachment rest
translations and posed mesh axes; the previous global rest-reference patch fails
that check, while the fallback restricted to undefined twist passes both checks.
Confirmed in the headset.

##### Pistol forearm pose shared with the body (2026-10-14)

The pistol forearm draw now reuses the main body's solved arm joints for the
same tracking sample, interpolation fraction and render pass. Previously the
weapon attachment solved its arms again from its independently animated mesh;
partial weapon palettes could also fall back from full-body IK to arm-only IK.
Those poses could disagree at the elbow despite steady controller tracking.

Solved joint frames are rebound into each attachment's own mesh bindings,
including duplicate helpers and omitted body wrists. The pose is discarded at
the next body draw or scene-camera update. Gun/hand transforms, firing, native
physics and shadows keep their existing paths. Other weapons and unarmed arms
retain their existing solves. Drift logging reports whether pistol forearms use
`body-IK` or `attachment-fallback` for headset diagnosis.

The regression animates pistol attachment joints with fixed controllers and
checks that both forearms match the body, including partial palettes and scaled
full-body IK in TR4/5. It fails with the independent attachment solve. Existing
reach, elbow roll, camera, ledge and visibility regressions remain included.
Confirmed in the headset.

##### Right pistol wrist coordinate reference (2026-10-14)

The right pistol's controller target now uses the body's head-derived camera
reference instead of subtracting the animated gameplay wrist from the HD wrist.
Those two animation/interpolation paths can disagree even with steady tracking.
The right gun/hand draw also uses the same current solved wrist as its forearm,
with the existing item, game, render-pass, interpolation and tracking guards.
Arm-only main body draws use the same reference when the head joint is present;
partial attachment fallback retains its existing behavior. The left arm, arm
roll solver, other weapons, camera and gameplay firing paths are unchanged.

Regressions hold controllers and body palettes fixed while varying only the
right gameplay wrist query, then vary the right attachment wrist separately.
Both checks fail with their respective original transforms. Tests cover TR4/5,
native/HD palettes and full-body IK on/off, and verify the left arm stays fixed.
These are synthetic interpolation reproductions; headset confirmation remains
necessary for the reported wobble.

##### Both pistol arms independent of weapon animation (2026-10-14)

The wrist-reference change above did not resolve headset wobble. Pistol arm
IK still inherited shoulder/elbow positions, segment lengths and mesh axes
from the animated native skeleton. Native matrix interpolation can also add
scale and shear; correcting wrist position alone leaves these inputs active.

Both pistol arm chains now start from the model bind pose, placed at the solved
torso with the calibrated body scale. Controller targets and the existing rigid
reach and elbow-roll solver determine the final arms. Both pistol hand draws
use those same solved wrists and the shared body camera reference. Other
weapons, unarmed arms, native grips, camera and gameplay firing are unchanged.
Arm-only body solves use the bind reference when the torso is available;
partial attachment fallback still uses its previous path. The periodic pistol
log reports `reference=model-bind` or `reference=animated` to distinguish them.

The bilateral regression varies native shoulder positions, elbow/wrist positions
and interpolated matrix rotations with fixed torso/controllers, across TR4/5,
native/HD palettes, omitted wrists and full-body IK on/off. It fails with native
arm references and passes with the model references. Separate checks verify
fixed model bone lengths, undistorted calibrated mesh scale, full wrist roll
and exact controller reach. Confirmed in the headset.

##### Pistol roll continuity during shoulder glances (2026-10-15)

The model-bind build remained active in the reported run, with valid controller
tracking. A separate mathematical reproduction found that a fixed controller
near a shoulder could amplify a 0.057-degree torso change into about 20 degrees
of arm roll. The wrist swing/twist decomposition becomes ill-conditioned near
an antiparallel swing; handling only an exactly undefined twist misses this.

Pistol body solves now transport the previous forearm material orientation
through actual controller rotation and bone-direction changes in that region.
They return toward the normal twist solution as it becomes well-conditioned,
with reconciliation bounded by input motion so exiting the region cannot
release a stored twist abruptly or creep while inputs are still. Wrist position,
wrist orientation and joint lengths remain exact. Unarmed and other weapon
solves do not enable this history. Recenter, item changes, tracking loss and
holstering reset it; repeated draws use the same prior tracking-sample state.

The mirrored glance/reversal regression fails without continuity and passes
with it, along with exact wrist and repeated-render checks. In the reproduced
sweep the maximum step falls from 19.76 to 2.78 degrees. Periodic pistol logs
include the minimum twist confidence per hand (`roll-min`) and recovery state;
confidence below 0.35 identifies the region where protection can engage.
The fix is confirmed in the headset.

##### Shoulder-glance diagnostics (2026-10-19)

The subsequent headset run remained outside the protected twist region:
logged per-hand confidence minima were 0.87 or higher, with no roll recovery.
The twist correction therefore did not address the reported wobble. Armed
sections also showed repeated 78–110 ms frame intervals; these alone do not
establish whether reprojection or the arm pose causes the visible problem.

With `FirstPersonDriftLog` enabled, `arm-glance` records half-second maxima
of actual rendered upper-arm/forearm motion, torso motion and raw controller/
HMD changes, for both armed and unarmed main body draws. Positions are relative
to the wrist, or the elbow if the body mesh omits its wrist; the pivot and
render pass are identified. Same-pose redraw displacement is tracked separately.
`vr-glance` reads the last 32 SteamVR timing records twice per second, reporting
GPU/app/submit time, dropped or mispresented frames and motion-smoothing flags.
Timing windows may overlap and are not cumulative counts. These diagnostics
change neither the solver nor SteamVR settings. The next useful capture is a
stationary-controller shoulder glance with pistols drawn, repeated unarmed.

##### Idle armed shoulder-glance turn requests (2026-10-20)

The next capture recorded 45.6 mm shoulder and 59.0 mm torso frame steps while
controller steps stayed below 1.4 mm in the same half-second window. Native
animation changed from STOP (2) into TURN_R/TURN_L (6/7) and FASTTURN (20)
with zero movement input. The unarmed shoulder-glance comparison remained in
STOP. Compositor timing was similar in both sections, with no dropped or
motion-smoothed frames in the sampled windows; same-pose arm redraws matched.

Binary inspection identifies the source: `ModernControlsGunRotation` (TR4
RVA `0xE0420`, TR5 `0xE38B0`) reads `analogInput.camTurn` even when both stick
axes are zero and adds Left/Right input. `lara_as_stop` consumes those bits.
VRIK's intended head/body slack therefore became a native turn animation
request; turn states also bypass the standing torso filter.

`IdleTrackedGunHeadingScope` supplies current Lara body yaw only during
stationary, tracked, armed VRIK ground simulation, then restores camTurn.
It leaves movement axes, action/fire input, controller aiming, body yaw and
the rendered camera intact. Explicit movement/turn input, jumps, landing,
interactions, unarmed play and non-VRIK paths retain their existing behavior.
The arm solver and pose filters are unchanged.

Regression coverage exercises both games, both glance directions, idle and
turn states, input restoration, deliberate body turns and scope exclusions.
The new simulation-boundary regression fails when this scope is removed.
Existing camera, mount/landing visibility, planted legs, arm reach/roll and
weapon attachment tests remain in the full suite. Confirmed in the headset.

##### Stationary full-body jitter (2026-10-20)

The follow-up capture stays in STOP through armed shoulder glances, confirming
that unwanted native turn requests have stopped. With reported HMD/controller
steps at zero, the rendered torso still shows roughly 0.2-degree steps and
small shoulder/elbow movement.

Full-body IK now reads the actual render-camera origin using `CameraViewFrame`.
Previously it inferred that origin by subtracting a floating-point HD head
joint from `GetJointAbsPositionLerp`'s integer gameplay head query. Rounding
and animation interpolation differences could therefore move the entire body
and its hand targets despite fixed tracking. Configured eye offsets now use
the recovered HD joint directly, and all full-body tracked hands share the
same camera frame. Native physics and shadow palettes remain unchanged.

The torso angular filter now follows only rotation exceeding its deadzone,
matching its existing positional filter. Previously, crossing the one-degree
boundary applied a fraction of the entire angle, causing repeated small
rotation pulses. Recovery still uses a zero deadzone.

Regression fixtures keep tracking fixed while independently varying HD head
interpolation and integer head/wrist queries, for both games and both palette
layouts, armed and unarmed. They check absolute body and limb placement,
including real camera rebasing, rather than only wrist-relative positions.
A separate refresh-rate sweep tests rotation at the deadzone boundary.
Removing either correction fails its respective regression. Existing
roomscale movement, crouch, mount, landing, weapon and arm tests remain in the
suite. Confirmed in the headset.


#### Physical flare throwing (TR4/5)

In first person with Remastered graphics and tracked flare hands, light/equip a
flare normally, then **swing the left controller to throw it**. No button
press or release is needed. Left grip keeps its normal crouch binding. Direction
and speed come from your hand motion; normal flare burn time, lighting and native
collision behavior remain intact. Enabled automatically; no new INI setting.
The companion TR1–3 mod implements this gesture for TR2/3; TR1 has no flares.

The gesture accepts natural underhand, overhand and sideways arm swings after
the hand settles; moving the hand farther away from the HMD is not required.
Small movements, a backwards windup behind the head, and moving the hand and HMD
together while crouching or walking do not trigger a throw. Tracking loss,
recentring, menu/equip/Action chords and view/level changes cancel the gesture.
Third person and Classic graphics retain their normal flare controls.

#### Physical code-entry keypads (TR5)

In first person with Remastered graphics and tracked unarmed hands, touch the
individual keys on the VCI keypad with Lara's fingertips. Either controller
works. Enter the code, then touch the bottom-right Enter key; the bottom-left
key clears the entry, and the bottom-middle key is zero. Withdraw your finger
slightly between presses. No Action icon, Y press, grip, or inventory screen is
needed. Each touched button glows green for 350 ms (a short hold followed by a
smooth fade), including Clear and Enter, alongside the native keypad sounds.
The glow preserves the printed number/symbol and is visible in dark rooms. It
is scoped to that world keypad in first person; the panel frame, other objects
and the original Action-button keypad menu keep their native lighting.

The native digit restrictions and result sequence remain intact. Incorrect
codes clear for another attempt; correct codes use the keypad's own level
trigger. The optional native keypad bonus also remains available. Menu/view
changes, tracking loss, recentering, moving away, or changing items cancel the
physical entry. Y still opens the original keypad screen. Third person and
Classic graphics retain their normal controls. Enabled automatically with the
existing tracked-hand settings; no additional INI setting.

Validation uses `tools/build_keypad_tests.cmd`: offline PE/mesh/pose checks,
13,056 focused interaction checks and 1,576 real-driver OpenGL checks using
the shipped keypad shader. These cover all buttons, fading, texture contrast,
untouched pixels and clearing light uniforms when another object draws. It
never executes the full first-person self-test or loads a native game DLL into
the test process. Confirmed in the headset.

#### Lara mirror reflections (TR5)

The six bathroom mirrors in RICH2 (Escape with the Iris, rooms 134 and 135) can show
Lara's full mesh in first or third person with Remastered graphics. The reflection
includes her head, animated facial features and hair. Both views reflect her
native third-person animation without VR IK, fitted-body offsets, or tracked-hand
overrides. The ordinary first-person body and hands keep their tracking. It renders
independently for each eye, clips to the audited glass rectangles, and respects
objects in front of the mirror. The normal first-person visibility policy remains
in effect outside the glass. This is a Lara-only reflection layered over the
existing mirror material; it does not reflect the rest of the room.

The capture retains the native opaque, transparent and additive passes, including
hairline detail. Transparent edges blend over the original glass. Rim lighting and
catsuit environment highlights use the reflected eye position, while the original
texture, room lighting and animation remain intact.

Enabled by default, including with an existing INI. Add
`FirstPersonMirrorReflections=0` under `[VR]` to disable it. The reflection overlay requires
the ordinary stereo settings (duplicate draws, per-eye view/projection and
EyeOffsetMode 3). Other TR5 rooms, TR5 Classic graphics and TR6 retain
their existing rendering; TR4 native mirror compatibility is described below.
The extra body material passes and stereo capture target add
rendering/memory cost while this scene is eligible.

`tools/build_mirror_tests.cmd` audits the installed glass geometry, runs focused
pose/visibility fixtures, and checks actual reflected geometry, per-eye clipping,
depth occlusion, hair transparency, both color schemes and GL-state restoration in a hidden OpenGL
window. It does not run the full self-test or load any native game DLL. Confirmed in the headset.
The material fixture also runs the shipped catsuit shader to reproduce excessive
brightness and verify retained texture contrast with the reflected observer.

The second restroom was identified from a read-only live snapshot of retail TR5:
native room 135, origin `(29696, 0, 74752)`, glass index range `(4026003, 48)`.
Its three panes lie at world X=30720. The renderer selects each room's audited
plane and glass bounds, recreates its surface when changing rooms, and rejects
mixed material passes from different rooms. The two restroom assets contain 28
glass triangles in total. Release validation passed 13,683 focused mirror checks,
146 real-driver OpenGL checks, 3,226 crouch-transition checks and 10,304 keypad
checks. The full self-test was not run.

#### TR1–6 reflection audit (2026-11-01)

This audit distinguishes a missing Lara image on decorative glass from the
games' existing reflection systems. It does not certify every surface visually.
The installed asset inventory was parsed without loading or executing a game
DLL: 144 TRG files with 16,421 HD room records across TR1–5, plus a label scan of
57 TR6 GMX files (including cutscenes and test maps). An HD room record is not
necessarily a distinct playable room; alternate rooms and auxiliary records are
included. Texture appearance alone cannot be inferred from these tables.

| Game | Evidence and result |
| --- | --- |
| TR1 | 24 TRG files / 1,686 room records. No additional decorative mirror requiring this patch was confirmed. Native PDB symbol inspection found no named Lara mirror renderer. This is not proof that every decorative texture is nonreflective. |
| TR2 | 28 TRG files / 2,925 room records. Same result: no confirmed additional wall-mirror case. Manor and other decorative surfaces remain subject to visual inspection. |
| TR3 | 38 TRG files / 3,910 room records. No confirmed additional wall-mirror case or named native Lara mirror renderer. |
| TR4 | 39 TRG files / 5,177 room records. All 41 compiled level sequences were decoded and their command bytes matched against the installed DLL. Exactly two sequences enable native Lara mirrors: Sacred Lake, level 9 / room 11 / Z=28672; Coastal Ruins, level 15 / room 69 / Z=29696. These already use `Draw_Mirror_Lara`, not the TR5 glass overlay. |
| TR5 | 15 TRG files / 2,723 room records. All 15 compiled level sequences were decoded and matched against the installed DLL; none enable the native mirror command. The two RICH2 restrooms are the six confirmed decorative panes supported by this patch. No other room was positively identified as requiring it. |
| TR6 | A different engine provides `App_Render_Scene_PlanarReflection`. Its shipped `6/AREA/ROOM_PLANES.TXT` configures 224 unique level/room pairs across 20 level IDs (212 with positive reflection gain; 12 with zero gain). These are horizontal reflection planes, not 224 wall mirrors. Native code renders rooms and characters; the mod already adjusts reflection-view culling for headset movement. No additional missing wall-mirror case was confirmed. |

TR4's separate first-person mirror fix is now implemented. Static call tracing confirms
`Draw_Mirror_Lara` calls `DrawLara(..., 1)`, which reaches the ordinary HD hooks.
Previously that path inherited first-person visibility and pose changes. A
version-checked hook now scopes the game's own mirror routine in Sacred Lake and
Coastal Ruins. It restores the native mesh mask during that draw, preserves head
and hair, bypasses controller IK/hand substitutions/holster overrides, and excludes
the first-person body offset in Classic graphics. Underwater first-person body
hiding does not hide the reflection. Mirrored palettes cannot drive or receive
the live-body spring deformation. All temporary visibility/control state is
restored immediately. The native plane, room geometry, puzzle behavior and
position/matrix reflection remain owned by the game. No extra TR5 capture is used.

The dynamic-bone draw hook also now forwards TR4's native mirror flag, which
selects reflected joint pass 2; the old one-argument hook dropped that register.
TR5 keeps its separate one-argument draw entry. Both supported TR4 prologues and
both games' draw signatures were checked against the installed/reference DLLs
without loading their code. The compatibility scope is first-person only and
honors `FirstPersonMirrorReflections`; ordinary third-person mirror rendering and
native shadows retain their original path. This build does not alter TR1–3/TR6.
Focused fixture checks cover both TR4 rooms, all three material passes, Classic
and Remastered graphics, native facial weights, hidden underwater bodies,
argument forwarding and restoration of normal state. Confirmed in the headset.

Combined release validation passed 19,758 focused mirror checks, 146 real-driver
OpenGL checks, 3,226 crouch-transition checks, 10,304 keypad checks and 551 Classic
body checks. The native shadow audit passed for all four supported DLLs. No full
self-test or execution of native game DLLs was used for this validation.

TR6's 226 configuration lines include two repeated rooms; native loading uses the
last entry, yielding 224 unique rooms. The planar-renderer call chain and the
mod's existing `IsTr6RenderCalculateCall` / `Detour_Tr6Calculate` handling were
reviewed. The `MIRROR` labels found in GMX files describe mirrored character
animations, not identifiable mirror surfaces. Neither those labels nor the
TRG material scan can rule out unlabelled decorative mirrors. A universal
automatic mirror rule would also affect windows, water, shiny surfaces or puzzle
objects, so support remains restricted to positively identified glass.

Reproducible evidence is in `tools/mirror_asset_audit.py`,
`tools/audit_mirror_gameflow.py`, `tools/audit_mirror_collections.py`,
`tools/audit_mirror_tr6.py` and the generated JSON under `build/mirror/`.
`tools/verify_native_mirror.py` verifies the TR4 hook boundary/RIP operand and
the different TR4/5 HD draw signatures; `native-hook-audit.json` records them.
`asset-audit.json` records both restroom geometries; `native-gameflow-audit.json`
records every TR4/5 sequence; `collection-asset-audit.json` records every asset;
`tr6-native-planes.json` lists all configured TR6 room planes. Read-only live
room metadata is retained in `current-room.json`.


#### Native first-person fall landings (2026-11-14)

During a hard-fall impact and its recovery animation, Lara's native animation
controls her torso, legs, arms, hands and weapons. Full-body VRIK, arm-only IK
and tracked weapon placement pause for the entire clip. The body keeps its
calibrated uniform visual scale and menu placement; joint angles and limb
positions come from the animation, without extra knee or wrist constraints.
Ordinary jumps and their existing quick landing behavior are unchanged.

When the native clip ends, VRIK clears its transient body, torso, arm and weapon
pose caches and starts from the current tracking data. This is a pose restart,
not a height recalibration: standing height, body size, headset tracking and
physical movement inference remain intact. During the clip, the visible hands
and guns follow the canned animation instead of the controllers.

The landing camera retains the improved animated dip and rise. It uses the
calibrated neck reserve and at least 25 cm above the measured upper torso,
matching standing torso fitting. Missing or stale outfit measurements retain
the neck/reserve fallback. Camera clearance does not move or bend the native
landing skeleton, and does not feed last frame's rendered pose into the camera.

Regression checks cover extracted TR1-5 impacts and standing recovery, native
joint positions and rotations, calibrated size, IK suspension, rendering hooks,
armed/unarmed states, physical headset lowering and measured torso clearance.
The native animation palette used for chest physics remains untouched. With
drift logging enabled, `landing-native` records the animation, visual scale and
above-collar camera clearance. In-headset confirmation remains necessary.

#### Downward head-led inspection hold (2026-11-14)

When looking down toward Lara's holsters, a head turn that leads the controller
frame by more than 20 degrees now holds the inferred body facing when the
tracked head/hand arc also indicates a planted torso inspection. Later hand
movement cannot retroactively turn that same inspection into a whole-body turn.
The hold releases when the gaze rises, returns near the body's facing, or the
movement stick is used. Coordinated head/controller turns can still start while
looking down, and the hold does not disable roomscale translation.

This is a conservative compromise with head-and-hand tracking: a real body turn
started after such an inspection may require raising or centering the gaze
first. The classifier has no direct foot tracking. A captured post-ladder glance
reproduces the previous false turn; regressions also cover coordinated turns at
60/90/120 Hz, different arm extensions, and walking in all four directions.
Height calibration, the native landing-animation handoff, and camera clearance
are unchanged. In-headset confirmation remains necessary.

#### Sustained lowered inspection (2026-11-14)

A steep downward inspection now also holds body facing when the tracked head is
more than 18 cm below calibrated standing height. This covers glances where the
head and hands turn together, which could previously start rotating the mesh
after a few seconds. The hold neither expires nor releases just because a glance
crosses the center of the body. It uses raw physical height, not the animated
landing camera or posture compensation.

Looking up, rising to within 10 cm of standing height, or using the movement
stick releases this additional hold. A matching straight displacement of the
head and both controllers also releases it and allows two seconds of physical
turn continuation. Roomscale translation retains its existing algorithm.
A genuine turn begun while deeply lowered and inspecting can require looking
up or straightening first; this conservative facing hold cannot directly track
the feet. Standing calibration, landing animation and camera code are unchanged.

Regression coverage includes the complete 1,163-sample stationary-glance capture,
30 seconds of repeated synthetic glances, the earlier recorded walking/turning
sequence, and shared physical steps in all four directions. Drift replay logs
now include the physical height input. Headset confirmation remains necessary.

#### Consistent planted-inspection transitions (2026-11-14)

The inspection hold now applies to horizontal body placement as well as facing.
A deeply lowered inspection can stop an already active inferred turn; an earlier
turn no longer exempts later glances from the hold. Looking up while the head is
still physically lowered does not release it. Returning upright (within 5 cm of
standing height, gaze above roughly 20 degrees down), explicit stick travel, or
corroborated physical walking releases the deep inspection hold.

Walking release uses sustained shared head/controller displacement over 0.2 to
0.6 seconds. Very clean straight movement can qualify after 3 cm; movement with
arm sway requires 6 cm and agreement within 20 percent. Both paths reject changes
in heading. A single short 6 mm coincidence no longer opens the two-second
walking/turn continuation window. The window itself cannot authorize movement.

Turn continuation checks head agreement for deliberate bilateral hand gestures.
Tracking noise can finish an already accepted blend, but deliberate arm motion
without head movement cannot keep renewing an old turn. When horizontal
controller spacing is below 12 cm, turn entry also needs agreement from the hand
midpoint moving around the head; the short hand-to-hand line alone is unreliable.
Translation then needs the stronger shared-step evidence too. A turn begun
while deeply bent over inspecting can require straightening first. These are
conservative compromises of head/hand inference, not direct foot tracking.

The user-labelled 8,093-pose stationary recording is checked with physical input
isolated from recorded stick motion and artificial yaw. The prior build falsely
authorizes 1,880 turn samples and 1,434 movement samples in that replay; the
correction authorizes neither and retains the anchor throughout each tracking
segment. Separate regressions cover recorded actual walking/turning, hand-only
gestures after a turn, four-direction steps after a swivel, and upright turning
after inspection. Landing, calibration, camera and animation solvers are unchanged.
In-headset confirmation remains necessary.

##### Attached shoulders and limited controller reach (2026-11-14)

Tracked arms keep their shoulder sockets attached while following full controller
reach. **VR Options > Arm Length** adjusts the arm fit from 80% to 120%, in 1%
steps; Select restores 100%. It applies immediately and is independent of body
height. This is a manual fit, not an automatic measurement of your real arms.
Start at 100%; increase it slightly if ordinary extended poses feel too short.

Hands follow the controllers exactly through ordinary reach and a small extra
allowance. Near full extension, the upper arm and forearm lengthen gradually,
without changing limb thickness, hand size, weapon size or controller orientation.
There is no outward reach cap or soft resistance: the arms extend as far as
required to reach the controllers. Very close shoulder-to-hand poses retain an
inner singularity guard. Arm Length sets the resting proportions, not a maximum
controller distance. Long reaches can visibly stretch the arms; this is deliberate.

Lara has no independent collarbones. The solver distributes the extra extension
through her arm segments while leaving the shoulder sockets on the torso; it
does not move her chest to chase the controllers. Guns, muzzle origins and flare
lights use the same reach envelope. The original arm reference is retained so
repeated draws cannot compound the extension. Hand poses remain unchanged.

Native holster animations, climbing contacts and the native landing-animation
handoff retain their existing behavior. This change does not adjust roomscale
movement inference, standing height or camera placement.

#### Physical turning out of a downward inspection (2026-11-15)

The planted-inspection hold no longer permanently blocks roomscale turns while
looking down. A sustained broad turn, corroborated by headset and both-controller
positions, can release it. The body keeps its stance orientation reference during
the hold, so recovery includes the already observed turn instead of starting
from the middle. Once admitted, turning uses the existing continuous body blend;
stopping or moving only the head/hands ends that permission.

Deep downward inspection remains deliberately conservative: release requires
roughly 80 degrees of consistent turning around a compact pivot, or a wider
110-degree sweep with modest foot-to-foot movement. Smaller ambiguous motions
remain held; ordinary upright turn entry is unchanged. This is an inference from
head/hand tracking, not direct foot tracking. Connected arms, calibrated height,
native landing animations and existing INI values are preserved.

#### Slow and completed roomscale turnaround recovery (2026-11-15)

The short inspection-turn window can miss a slow physical turnaround when head
height or pitch changes. A separate safeguard now recognizes a sustained pose:
both headset and calibrated controller-frame facing more than 120 degrees from
the frozen body, agreeing within 25 degrees for 0.75 seconds. It can recover an
already completed turn; fresh motion every frame is not required.

Recovery uses the existing bounded body rotation and moves the visual body
smoothly toward the accepted tracked position. A new head-only glance or hand-only
gesture cannot drag that target. Matching new head/controller rotation advances
it if the physical turn continues. Once motion settles and the body catches up,
normal planted-glance protection resumes. Tracking loss, explicit stick walking
and disabled hand-assisted body yaw cancel this recovery. Camera position,
standing height, connected arms and native landing animation handling are unchanged.

Automated validation includes the reported recording with corrected body facing
fed back into the detector, slow half-turns at several rates, stopped-turn recovery,
and the earlier 8,093-pose stationary-glance recording. Headset confirmation remains
necessary; three tracked devices still cannot directly observe feet.


#### Soft connected-arm reach (2026-11-15)

The arm solver now uses a manual arm-length fit plus bounded axial extension
and a smooth outer reach limit. There is no hard stop at the original arm length.
The shoulder socket stays attached; no independent collarbone motion is claimed.
The new Arm Length setting affects tracked first-person arms in TR1-5, including
weapon reach, without changing body height, the camera, roomscale inference,
native grip contacts or native landing-animation ownership. Native holstering
still uses its authored proportions, with the existing transition back to IK.
The TR4-6 package exposes this option in TR6's menu but it affects TR4/5 only.

Validation includes both collection render/hook suites, independent geometry
sweeps at 80/100/120% fit, repeated stereo draws, weapon cache invalidation,
menu save/reload and landing-camera regression checks. Confirmed in the headset; extreme reaches intentionally retain a soft limit.


#### Full arm reach and slow roomscale motion (2026-11-15)

Tracked arms now have no outward reach limit. The wrist and weapon remain on
the controller at long reaches; the shoulder stays attached and only the limb
length stretches. Hand size, gun size and wrist orientation remain unchanged.
The manual Arm Length setting still adjusts the resting fit independently of height.

Slow roomscale motion has a separate short-history agreement check for head and
both controller positions. This supplies movement intent to the existing body
anchor rather than creating a second position solver. It rejects head-led motion,
checks the intervening trajectory, and avoids using near-vertical inspection
samples to authorize a turn after looking up. Once a turn is accepted, the old
six-degree rendering lock is reduced to half a degree. Deep downward inspections
retain the more conservative existing turn-recovery path.

Accepted physical steps gradually retire retained horizontal lean toward the
calibrated neck position. Head pitch/yaw are removed from this centering target,
and visual catch-up is bounded per frame. This cosmetic correction is separate
from the physical displacement consumed by collision and ledge/fall movement.
Stationary glances never authorize that recentering. Three tracked devices still infer feet rather than measure
them; simultaneous head/arm articulation can remain ambiguous.


#### Rotation pivot and turn continuity (2026-11-16)

Analog turning preserves the established visual body pivot, including after
physical walking and a head-only lean. The tracking-space offset is transformed
with the artificial turn instead of being erased. TR4?6 also reads physical
body yaw in the body follower's own artificial-yaw frame, avoiding a stale-frame
error while the stick turns between tracking poses.

Roomscale turn detection retains its absolute facing reference while rejecting
ambiguous early samples. Once a turn is confirmed, fresh turn evidence remains
valid when looking down; it does not need to requalify through the inspection
escape path. Head-only glances and hand-only gestures still cannot sustain it.
The existing small-motion thresholds and walking classifier are unchanged.

Regression coverage includes a full analog revolution after walking and glancing,
stereo repeat calls, stopping the stick, changing gaze pitch during an accepted
turn, the captured planted-glance corpus, and the latest recorded turn sequences.
The recent replay improves substantially overall, but one turn sequence retains
slightly more head/body separation and some entry lag remains. Confirmed in the headset.


#### Attached ladder arms (2026-11-16)

Ladder camera clearance now moves both shoulders with the chest by the same
amount. The older native-reach limit could leave the shoulders behind the moved
torso, making the arms appear detached. The arm solve now allows axial extension
when needed to keep the shoulders connected and the animated hands fixed to the
rungs. It retains native grip orientation and hand size, arm thickness, pelvis
and leg animation, and native shadows. Extreme clearance can visibly lengthen
the arms. Controller reach settings do not change the ladder grip positions.

Regression tests cover the ladder animation states, turns and clearance distances,
classic and HD joint palettes, and separate arm attachments. TR1's reused state
numbers remain excluded; the ladder correction applies to supported ladder games.


#### Jump and wall-clearance audit (2026-11-16)

TR1?3 now uses the bounded, refined eye sweep already used by TR4?6. Passing the
512-unit sweep limit keeps the eye at that limit instead of snapping it back to
Lara's collision root. Contact is refined to integer precision instead of jumping
between 16-unit sweep samples. The game-specific floor/ceiling sample counts remain
four for TR1/2 and six for TR3.

TR4?6 ladder states now receive the rendered-eye wall check too. During ladder
climbing, both collections apply camera retraction to the chest/arm clearance,
keeping native feet and rung grips anchored. Ordinary jump trajectories, gravity,
tracking calibration and standing height are not modified by these render fixes.

Tests reproduce the previous ladder wall bypass and long-offset camera snap,
and cover standing, jump/fall transitions, crate tops, both tracked-lean policies,
interpolated poses, ladder limb connections and native landing-camera behavior.
This is automated coverage, not an in-headset guarantee for every level's geometry.

#### Climbing arm reach (2026-11-26)

TR4/5 ladder clearance now limits the shared chest/shoulder translation to the
reach of both native arms. This replaces the axial extension described above:
the shoulders stay attached, the wrists retain their native rung position and
orientation, and each arm segment keeps its native length. Fully extended arms
keep their original pose. Camera collision retraction remains fully active;
the chest may consequently sit closer to the eye than the requested setback.

Ledge hangs, shimmies, mounts and monkey bars no longer translate the whole
skeleton when collision retracts the camera. Full-body IK uses the existing
fixed-contact torso solve; with it disabled, the authored animation is retained.
Free controller hands keep the separate torso-assisted reach behavior.

`tools/build_climbing_reach_tests.cmd` exercises production render palettes for
TR4/5, 15/33 joints, straight/asymmetric bent arms, turns, camera retreats through
512 units, all supported grip states, repeated stereo draws and IK on/off.
The tests verify native contacts, shoulder attachment, limb lengths, third-person
restoration and unchanged camera/gameplay state. Confirmed in the headset.

#### Stick-turn body centering (2026-11-26)

TR4/5 now retains the visual body-to-eye correction in tracking space during
analog rotation. Counter-rotating that correction kept it fixed in the world,
so a retained lean or walking correction moved sideways relative to the camera
and returned to its original alignment once per full revolution. Confirmed in the headset.

`tools/build_turn_pivot_tests.cmd` checks eye-relative alignment throughout three
revolutions in both directions at 60/90/120 Hz, repeated stereo calls and stopping
at a partial turn. It also exercises production tracking and mesh placement in
both TR4 and TR5. The focused tests and general self-tests pass; the full
first-person suite stops at the existing "calibrated HMD height can request
native crouch" assertion, reproduced with the pre-fix code. Confirmed in the headset.

#### Wall approach, stance recovery and jump transitions (2026-11-26)

TR4/5's horizontal rendered-eye sweep now uses a world-scale-aware six-centimetre
margin (bounded to 16–64 game units), instead of always reserving 64 units, about
15 cm at the normal scale. Native movement collision and vertical floor/ceiling
protection remain active. Stick rotation also preserves the calibrated eye
offset in world space, removing the small orbit around Lara's collision root.

Button crouch recovery eases the camera to standing height over 0.32 seconds.
The body uses that same stance height without a second torso-filter delay.
Physical headset movement retains its immediate response.

Full-body IK blends takeoff and return to the live standing pose over 0.18
seconds. Bone directions blend without shortening limbs; native jump travel
remains live, and controller wrists are solved after the body transition.
Hard-landing impacts retain their authored pose, with their return to IK blended.
Grounded transitions retain solved foot contacts. Shadows and gameplay poses
are unchanged.

`tools/build_movement_transition_tests.cmd` covers wall clearance, the production
crouch camera/body, crouch controls, and jump palettes for TR4/5 with 15/33 joints
and IK on/off. `tools/build_turn_pivot_tests.cmd` checks stationary turn pivots.
Both focused suites pass. The broader `upjump_arms_test` also exercises unrelated
run/stop torso stability and currently fails its sub-unit chest-position assertion;
that mismatch reproduces with the new jump blend disabled. Confirmed in the headset.

#### Crate clearance and hanging follow-up (2026-11-26)

The six-centimetre eye margin above caused crate clipping in headset testing;
the horizontal sweep again reserves the original 64 game units. The successful
jump blending and fixed stick-turn pivot are retained.

Torso/neck clearance now updates throughout button crouch recovery even when
the controllers are stationary. Entering a ledge, ladder or monkey-bar grip
smoothly consumes the inherited horizontal body tracking offset over 0.18
seconds, aligning the camera with the native arms. Head-only lean and new head
movement remain live; native hand contacts, collision root, height calibration
and head orientation are preserved.

The movement test script now includes the production grip-alignment test across
TR4/5, grip states, headings and 60/90/120 Hz. Focused crouch, collision, jump,
grip, climbing contact, ledge camera and stick-turn suites pass. Confirmed in the headset.

#### Slightly closer crate approach (2026-11-26)

The horizontal eye radius is now 56 game units, an eight-unit reduction from
the restored 64-unit margin (about 1.9 cm closer at the default world scale).
The swept collision checks and 64-unit vertical protection remain in place.
This deliberately small adjustment replaces the earlier six-centimetre radius
experiment. Focused tests check the retained margin at different approach
angles, animation fractions and tracked offsets; confirmed in the headset.

#### Firing while holding the drawing grip (2026-11-26)

After withdrawing a gun from its physical holster, RT can fire while RG stays
held, and LT can fire a drawn left pistol/Uzi while LG stays held. The grip
remains assigned to the weapon until release, avoiding accidental Walk, Duck
or dual-grip Action. Actual holster transfers still suppress firing; a trigger
held through a transfer must be released before firing again. Handgun, long-gun
and laser guards now distinguish an active transfer from a completed draw.

`tools/build_holster_fire_tests.cmd` covers both hands, TR4/5, hold/toggle equip
styles, all six weapon IDs, native shot dispatch and returning guns to holsters.

#### Room-scale walking legs (2026-11-26)

Full-body IK now adds alternating leg motion while physically walking with
room-scale movement enabled. The existing body follower supplies accepted
physical travel: distance advances the step cycle, speed blends its strength,
and direction guides forward, backward and sideways foot swings. Stopping
blends back to planted standing. Head-only leaning, turning in place and
stick movement do not start this extra gait. Crouching, jumps and climbing
retain their existing pose handling.

These are inferred steps from headset/controller motion, not tracked feet.
The change affects the rendered legs without advancing native walk animation
or adding movement to Lara's collision root or camera. The production tests in
`tools/build_roomscale_legs_tests.cmd` cover TR4/5, 15/33-bone models, armed and
unarmed poses, four travel directions and 60/90/120 Hz, including settled feet,
bone lengths, repeated stereo draws and unchanged gameplay/tracking state.
Room-scale, crouch, jump, hanging, collision and stick-turn tests pass; confirmed in the headset.

#### Upright torso during room-scale steps (2026-11-26)

The first stepping implementation released the entire standing-pose filter,
and headset testing reported a persistent left lean. Room-scale steps now run
as a final leg-only layer after standing stabilization and tracked arm solving.
The layer changes only the six leg joints; it cannot alter the pelvis, torso,
head or arms, and the standing filter remains active while walking. Regression
checks compare the production upper-body palette with steps enabled and disabled
and retain the existing leg, stopping, collision and camera checks.

#### Physical-turn body centering (2026-11-27)

Confirmed room-scale turns now retire the visual body correction left by prior
physical movement, using the same calibrated body-to-eye reference as physical
walking. Previously only walking refreshed that correction; a physical turn
could carry a sideways mesh offset until stick travel cleared it. Correction
speed remains bounded, and head-only glances do not authorize recentering.
The independent physical anchor, collision consumption and turn detection are
unchanged (11,859 poses from the reported session replay identically).

`tools/build_physical_turn_centering_tests.cmd` checks retained visual offsets,
both rotation directions, partial/full turns, pitched gaze and 60/90/120 Hz,
along with recorded planted glances, close-hand motion and slow room-scale
movement. The regression fails with the previous code and passes with this fix.
Confirmed in the headset.

#### Preserve height during physical-turn centering (2026-11-27)

The first physical-turn centering fix fed its cosmetic correction into the
posture anchor, allowing horizontal recentering to change the solved body
height. The previous posture anchor is restored. A separate render offset now
centers only the final mesh in X/Z, after the standing solve, and carries across
analog turns without changing camera height, body sizing or physical crouch.
All 11,898 samples from the height-regression session reproduce the pre-fix
posture inputs exactly. Production checks additionally apply a large horizontal
render correction and verify unchanged pelvis and camera height. The leg-only
walking layer and upright-torso fix remain active.

#### Stable System-button recalibration (2026-11-27)

Tracking-origin resets now preserve the established body size, torso surface
and upright torso reference. Recalibration still clears transient tracking and
movement state, but no longer re-fits Lara from the first pose after a Meta
System-button reset. Head and controller poses are copied into the new tracking
origin before recalibration runs.

The origin is rebased immediately while preserving the existing physical
height displacement and standing neck reference. The previous implementation
captured a lowered head as the new standing height, then waited for an upright
pose to correct it. That raised the view away from Lara when recalibrating
while inspecting the mesh. System resets now transport the working height
reference into the new origin, including any change in runtime floor height,
without waiting for the player to look forward. Head and controllers continue
to share the same vertical reference. Level/model changes retain their normal
body-fit initialization; explicit in-game height calibration remains available.

`tools/build_runtime_recenter_body_tests.cmd` passes 51,144 checks across TR4/5,
15/33-bone models, armed/unarmed poses and 60/90/120 Hz. Repeated resets with
changed yaw/floor origins, downward gaze and left head tilt preserve the fit
and retain the rendered camera height on the reset frame and while continuing
to look down. Returning upright recovers the original pelvis/chest heights
within the standing filter's 3 mm deadzone, without moving the native collision
root or adding torso roll. The immediate-height assertion fails with the
previous build. Crouch, hanging, jump, wall-clearance and stick-turn
regressions also pass. Confirmed in the headset.

#### Neck clearance while finishing a stand-up (2026-11-27)

The reported session contained rising frames where an inherited torso bend
made measured eye/neck overlap worse. Holding the correction with stationary
controllers could also freeze it before the native standing pose finished
changing. This made neck visibility depend on the preceding crouch pose and
the timing of the controller hold.

Torso clearance now retains a held bend only while it is safe. If smoothing
a release or direction change would leave worse overlap, the existing bounded
correction takes effect immediately. Safe releases still ease out; the maximum
bend remains 12 degrees. Camera height, calibration, pelvis and legs are
unchanged. Deep unreachable overlaps retain the best bounded pose rather than
stretching the body.

`tools/build_standing_neck_tests.cmd` reproduces the held stand-up failure on
the previous code and passes 25,236 checks with the fix, including correction
reversals, 60/90/120 Hz, both world scales and repeated stereo draws. Production
crouch tests now include measured torso bounds and validate clearance after
tracked-arm solving. Movement transitions, torso reach and System recenter
tests also pass. Confirmed in the headset.


#### Crate faces and carried tracking displacement (2026-11-27)

With `FirstPersonWallCollision=0`, the camera sweep previously excluded all HMD
translation. The reported TR5 crate encounter retained roughly 35 cm of tracking
displacement: the base camera stopped at the face, then stereo added the retained
displacement beyond it. Its world direction made one face appear protected while
another allowed stick-driven clipping.

The sweep now includes the carried body displacement identified by the existing
controller/body anchor. Independent head-only leaning remains outside the sweep.
The correction survives stopping the stick, retains the 56-unit horizontal reserve,
and leaves camera height, native root collision and calibration unchanged. This
uses each game's geometry queries rather than crate/level-specific exceptions.
`fp-wall` diagnostics report protected displacement, free lean and camera correction.

Crate-face regression coverage includes four faces and diagonals, rotated tracking
frames, raised floors, static meshes and wall shifts, standing/walking/jump states,
native crouch where supported, stereo repeats, and head-only leaning after stopping.
The pre-fix TR4/5 function fails the same regression. Automated checks establish the
covered behavior; confirmed in the headset. Deliberate
physical leaning remains able to cross geometry while its collision option is off.
