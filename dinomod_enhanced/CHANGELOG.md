## v1.0.0
> Note: 1.0 marks full parity with the original ROM patch but is **not** the end of Dinomod development!

### Warlock Mountain
- Fixed issue where the act 1 music would not play if the Galleon Arrival sequences were skipped.
- WL_WallTorch: removed forced transparent draw order from the opaque torch, since this caused it to render above actual transparent objects like WL_AnimPodiumGem.

### Ice Mountain
- The player's SnowBike no longer gets flung at the start of the race.

### SnowHorn Wastes
- Fixed an issue where Tricky's sidekick command tutorial UI could play out incorrectly.
- Fixed issues with skipping Tricky's sidekick command tutorial sequence.
- Added mod option to restore the SnowHorn Wastes music's harp trill.

### SwapStone Hollow
- Sabre no longer attacks when trying to talk to ThornTails.
- The Queen EarthWalker will now keep her sitting animation after being healed.
- Tricky can now follow you through the connection between SwapStone Hollow and Walled City.
- Fixed a bug where Tricky's "that's my mom!" line sometimes failed to play.
- Fixed issue where Tricky could fall into the well area when approaching from SnowHorn Wastes.

### Discovery Falls

#### DF: General
- Fixed a MIDI issue where the level music's triangle/choir-ahhs channel gradually drifted out of sync with the rest of the track each time the music looped.
- Kyte's fastened ropes are now restored to their correct state when reloading/revisiting, fixing a major softlock.
- Fixed a bug where Kyte could potentially pick up the wrong end of the rope during her rope fastening cutscenes.
- The player can no longer grab onto Kyte's ropes before they've been fastened, avoiding an uncommon crash.
- Added timeouts to Kyte's rope Find command spots (only in Discovery Falls for now). The associated cutscene begins after a while if she gets stuck on her way to the target.
- Added clamping to the cliff textures used throughout the level, fixing many noticeable seams between tiles.
- Added sound loops to any of the waterfalls that were formerly silent.
- Added texture scroll animation to any of the waterfalls that formerly had static foam.
- Added LODs throughout the level, fixing pop-in for various distant views: the rapids and Shrine area, looking in/out of the Whirlpool Cave's "window", several cave entrances, the shrine interior and door, BWC's exit route, and a small section of the lower falls visible during the crawl into the level. These all make use of a new custom object: `LODAnimator`s!
- Fixed all floating dockpoints and wooden poles, extending them fully down to the ground.
- Aligned the dockpoints' lantern glows exactly with the dockpoints (only in Discovery Falls for now).
- Fixed ladders' visuals so the rungs exactly match up with the player's hands/feet in the climb animation (only in Discovery Falls for now). Also added collision lines stopping you from walking through the back of many ladders.
- Improved several spots where you could easily clip through walls by hugging a corner when exiting a rock climb.
- Improved a jarring "pop" in the player's rotation when entering the crawl back to SwapStone Circle and the crawls through the mole's tunnels.
- Static cameras now have priority over the player climb actions' camera changes (only in Discovery Falls for now), fixing issues where the camera would exit a static view earlier than intended.
- Added static camera setups to all the main cave entrances, inspired by Rare's example setup along the path to the mole caves. These setups help avoid the camera getting stuck in cramped spaces.
- Aligned the four podium switches exactly with their podiums, and fixed symmetry issues on the models which caused the switches to appear off-centre.

#### DF: Entrance Cascades
- Fixed issue where the water visible beyond the crawl tunnel only started animating after fully entering the level.
- Cleaned up some level model UVs and small gaps in the water near the crawl tunnel.
- Fixed the size of the trigger that starts the level's music: previously it could accidentally be walked around. Also lowered it to ground level so the player doesn't fall slightly when reloading at its save point.
- Handled the camera partially clipping through the wall during one of the waterfalls' rock climbs.
- Fixed a broken/discontinuous water shape texture blend near the first Water Baddie.
- Cleaned up some level model UVs and texture issues in the side area with the secluded waterfalls.

#### DF: Lower Falls
- Fixed the broken cliff face decals opposite the entrance to the lower falls, which previously appeared not to have any fog applied.
- The HighTop cutscene now only begins while on a log, avoiding bugs if you somehow reach the trigger without riding one.
- The waterfalls' sounds now fade out slightly while the HighTop is speaking with Krystal, so the dialogue isn't drowned out.
- Fixed bugs where the player would replay the log mounting animation or suddenly resume paddling/rolling after the HighTop cutscene.
- Fixed minor level model UV issues around the shoreline, the waterfall cave's entrance, and the wide wooden platform near the ropes.
- Added a close view camera action to the small cave under the waterfalls and the tunnel to Moon Mountain Pass, to avoid the camera getting stuck outside.
- Optionally added the unused DFmoondoor into the tunnel to Moon Mountain Pass, with configs for how/when it opens.
- Cleaned up level model UV issues in the tunnel to MMP.
- Improved the log's collision lines in the tunnel to MMP, making it less likely for the log to break out through the archway.
- Fixed the MMP tunnel dockpoint log disappearing as soon as the camera crossed over the threshold of Moon Mountain Pass.
- Prevented the player from falling into BWC from the rope platform above the rock spires, avoiding a common accidental sequence break.
- Added ledge climb collision lines to all the rocks near BWC's exit, allowing you reach a formerly inaccessible crate.

#### DF: Middle Falls
- Added collision lines preventing the log from landing on the ledge below the food bag cave when paddling down the waterfall.
- Fixed some minor UV and modelling issues in the area below the toxic cave's entrance.
- Added ledge climb collision lines to the jetty below the turbine, allowing you to climb onto it from the water.
- The turbine now begins spinning during the cutscene where Kyte activates it, instead of only rotating afterwards.
- Added widescreen fixes to Kyte's turbine cutscene, filling noticeable gaps at the edge of frame in two of the shots.
- Fixed an issue where the turbine lever floated slightly outside of its housing, and had irregular rotation after viewing the turbine activation cutscene.
- The turbine lever's lowered state is now restored when reloading/revisiting after Kyte activates it.
- DFCradle now reverses direction when hitting one of its nearby projectile switches, as Rare seemingly intended. Also added framerate dependency fixes.
- Added ledge grab collision lines to the platforms that can be jumped to from the cradle.
- Fixed a bug where the cradle rope's texture scrolling used occasionally affect the wrong material, for example rapidly scrolling waterfalls in reverse.
- Fixed a bug where the cradle rope's texture scrolling used occasionally desync across different level model blocks.
- Fixed a sudden bend in the cradle rope's modelling, found at the meeting-point of two level model blocks spanned by the rope.
- Fixed an issue where the water at the top of the falls scrolled at a slower speed than the rest of the nearby water, which created a noticeable seam.

#### DF: Upper Falls
- Fixed an issue where the log could clip through the turbine.
- Added/extended collision lines to prevent the log from landing on the jetty below the turbine when paddling down the waterfall.
- Fixed collision issues on the turbine lever's platform, where the player could previously drop through a gap and become stuck.
- Allowed the player onto the small shore leading up to the turbine lever, and improved unstable terrain slopes around this location.
- Fixed some gaps between the land and water around the rocky shore beyond the turbine.
- Extended the top of the uppermost waterfall slightly, fixing a gap visible from the rocky shore.
- Added a small decal where the rocky shoreline meets the bank of grass behind the waterfall, to smooth out the sudden transition between the two.
- Fixed collision issues around the wooden platforms near the waterfall cave entrance: allowing jumps, and avoiding the player getting stuck underneath.
- Fixed some ledge climbs on the rocky shoreline that could clip you through the wall, and added some missing ledge climbs to the rocks.
- Improved Rare's outdated collision lines for the rapids. Fixed previously, but polished a little further in this update.
- Fixed Kyte flying away through the walls in the rapids (again due to data from an older level layout).
- Fixed the camera ending up outside the level model after the "Can we go to CloudRunner Fortress now?" cutscene.
- Fixed the camera clipping through the wall when climbing the short ladder up to the top of the shrine exit climb, near the start of the rapids.

#### DF: Foodbag Cave
- Added ledge grab collision lines to any platform edges that were missing them, aside from the lowest platform since it's near the ground.
- Added an optional inventory overlay to the food bag tutorial cutscene, inspired by Tricky's sidekick commands tutorial and the noticeable margin Rare left at the edge of frame throughout the sequence.

#### DF: Toxic Cave
- Fixed a dev texture being visible on the destructible floor crack.
- Fixed minor UV issues on the cave floor and the walls near the podium.

#### DF: Mole Caves
- Fixed problems where the wall torches could fling the player upwards or backwards when running underneath them.
- Brought the camera closer to the player while climbing through the hatch opening, to prevent it from clipping through the floor.
- Fixed an issue where the camera used to clip through the top of the mole's tunnels while crawling through them.
- DFMole: fixed an issue where the mole used struggle to reach the wall's dig spots (optional, in case you want to retain the mole's silliness).
- DFMole: added optional sounds and effects while burrowing.
- DFMole: fixed a bug where the mole couldn't find the cave's designated unburrow spots, which caused them to unburrow on top of you while exiting a crawl.

#### DF: Stalactite Cave, Demolition Caves, Whirlpool Cave
- Fixed a mid-air save point at the cave entrance behind the waterfall.
- Fixed a level model lighting issue which darkened a piece of the entrance tunnel behind the waterfall.
- Added close view camera actions to the cave entrance tunnel, to avoid the camera getting stuck on walls.
- Cleaned up minor model UV issues throughout the caves.
- Fixed an issue where one of the demolition cave SharpClaws appeared to teleport at the end of the explosive barrel antics cutscene.
- DFBarrel: now dropped by the player when carried into deep water.
- DFBarrel: now floats lower in the water, giving it a more believable sense of bouyancy.
- DFBarrel: no longer influenced by the whirlpool after it's been drained.
- Fixed level model transparency sorting problems in the whirlpool cave.
- Hid a section of the stream that flowed impossibly under the whirlpool water's surface, and configured it to appear after the whirlpool's been drained.
- Added an assist option for the whirlpool puzzle. When enabled, the barrel drifts out to a halt in front of the wall crack.
- Added debris and camera shake effects when demolishing the cracked wall at the distant side of the whirlpool cave.
- Whirlpool podium cutscene fixes: the SharpClaw no longer clips through the ground, and the camera cuts cleanly between shots using stepped keys.
- Added a trigger that loads the shrine area's objects if the player leaves the whirlpool cave through the demolished wall (via noclip), just in case.

#### DF: Shrine Area
- Extended collision lines to prevent the log from landing ashore when paddling down to the Shrine from the waterfall rapids.
- Fixed the Shrine facade's unstable collision, and added the ability to scramble up all its ledges.
- The SharpClaw near the Transporter pad now only appears after opening up the Shrine, so their targeting icon doesn't show up through the door.
- Fixed minor level model UV issues in the Transporter chamber.
- Discovery Falls' music now plays after returning from the shrine.
- Added a rock climb decal to the long exit route up from the shrine area, for consistency with the level's other climbable surfaces.

#### DF: Krazoa Shrine (Test of Combat)
- Fixed a bug where Discovery Falls' music sometimes failed to fade out after warping inside the shrine.
- The test's four SharpClaw creator objects now spawn the SharpClaw in three distinct waves, instead of repeatedly respawning SharpClaw as soon as they're defeated. This fixes an issue where the SharpClaw persisted through and cluttered up the Krazoa Spirit collection cutscene.
- Fixed a guitar strum playing erroneously after completing the test due to an incorrect music ID.

### DarkIce Mines
- Fixed a broken rock climb decal at the spot where you climb up from the river.
- Fixed issue where the camera would clip out of the level when climbing the ladder to the famished SnowHorn's platform.
- Player control is now disabled during the Waterfall Cave iceberg lever cutscene.

### Moon Mountain Pass
- Added fall reset trigger to the pit next to the climb up from Discovery Falls.
- Added a savepoint right after the climb up from Discovery Falls.

### CloudRunner Fortress

#### CRF: Entrance
- The entrance music is now stopped when going back to Moon Mountain Pass.
- Fixed the size of a trigger in the entrance area that could be accidentally walked around.
- Fixed Kyte's flight group toggle in the entrance area so she can fly up the stairwell.
- Fixed issue where one of the stealth regions in the entrance stairwell would not be loaded when Krystal was standing in it.

#### CRF: Dungeon
- Fixed many softlocks, bugs, and jank involving the guardian.
- Added a magic plant to the dungeon to prevent a softlock.
- Fixed a few walls that were ignoring collision with the camera leading to the map unloading in some cases.

#### CRF: Courtyard
- Restored courtyard robot patrols.
- The guardian is now correctly present in the courtyard water draining cutscene.
- The baby CloudRunner in the courtyard now loads in from farther away.
- Fixed issue where the map layer could go out of sync when entering/exiting the tunnel in the courtyard pool with some camera angles.
- Re-entering CloudRunner Fortress after the cutscene with Scales and the Queen no longer results in broken cutscene objects appearing in the courtyard.

#### CRF: Power room
- The power room door now unlocks when Krystal physically places the key rather than instantly opening when the lock is interacted with.
- Fixed cutscene jank with the power room crystal holders.
- The savepoint location set after completing the power room is now correctly located in the power room and not the middle of the dungeon windlift.

#### CRF: Dock
- Fixed many softlocks related to barrels.
- Barrels are now dropped when entering windlifts, freefall, or ledge grabs.
- Barrels can now be safely left inside of a windlift while the player is away.
- Fixed crash that would occur if a carried barrel's originating map was unloaded.
- Barrels can no longer be picked up while the player is floating in a windlift.
- The high-detail version of the Galleon is now always shown (recomp-specific).
- Fixed issue where Krystal would be pushed forward a little every time the throne room switches loaded in after being pulled.
- Hitline adjustments in the treasure windlift to prevent floating barrels from going out of bounds.
- Centered the treasure windlift.
- Treasure room doors: Removed debug code that could result in a softlock if accidentally triggered.

#### CRF: Throne room
- Rock falling SFX under the throne now stops after blowing up the floor.
- Adjusted rock fall particle FX under the throne to better represent the floor's damage state.
- The "slide door" to the throne room no longer awkwardly despawns after walking by it.
- Added a new savepoint that triggers after draining the courtyard water.
- Increased the load distance of the throne room SharpClaw.
- Fixed issue where Kyte would get stuck in the throne room forcefield's curve network if the game was reloaded after rescuing her.
- Fixed issue where some baby CloudRunners wouldn't show up in the throne room after they were rescued.

#### CRF: Treasure rooms
- Treasure tractor-beam robo: The treasure chest UI element now fades in/out and is delayed until the second half of the intro cutscene.
- Fixed uncommon crash that could occur when failing the treasure robot minigame.
- The pit in the treasure room tunnels no longer has an invisible floor across the top of it (you can now fall in).
- The treasure room GuardClaw no longer starts the GuardClaw music.
- Fixed issue where a treasure room trigger could be hit through a wall before the treasure room doors were unlocked.

#### CRF: Galleon
- The GuardClaw music now stops when leaving the Galleon.
- Fixed environment FX jank when leaving the Galleon interior.
- Fixed Kyte flight group transitions inside the Galleon so she isn't stuck in the entrance.

#### CRF: Racetrack
- The duster at the top of the ladder to the racetrack is now accessible.
- Fixed issue where the SpellStone race would be broken if it was reloaded after being started.
- Attempting to leave the racetrack area after starting the race will now count as a loss.
- Fixed issue where the guardian would try to talk to you from very far away in the racetrack area.

#### CRF: Misc
- Baby CloudRunners: Softlock and animation fixes.
- The Z-lock icon above the baby CloudRunners is now grey when you are too far away.
- "Inside lighting" is now toggled correctly in several locations.
- Fixed some minor guardian talk sequence jank.

### Desert Force Point Temple
- The temple's lift now fits exactly into its recess, fixing how it used previously intersect outwards through the floor.

### Walled City

#### WC: General
- Replaced all object group toggle triggers with directionally-specific object group load/unload commands.
- New object groups have been added for the approach route cave, the main gate area, the Sun/Moon Temple passageways, the outskirts, and the Transporter chamber. Trigger objects have also been added to manage loading them.
- SwapStone Hollow's river crossing object group is now loaded when leaving Walled City.

#### WC: Approach
- WCCageDoor: fixed the cage opening cutscene's sounds playing from afar on load.
- Cleaned up minor UV and vertex colour discontinuities along the entrance corridors.
- Fixed a tree that mistakenly had one-sided rendering.
- Vertically extended some border trees that previously didn't span down far enough to fully hide the skybox at their base.
- Fixed buggy collision around the root in the obelisk area, which could previously launch the player backwards.
- Added ledge collision lines to the sides of the ramp before the obelisk.
- Repaired a hole in the ceiling of the cave tunnel leading to Walled City's main gate area.
- Added texture scrolling animation to the cave tunnel's light beams.

#### WC: Main Gate
- Cleaned up minor UV and texture discontinuities around the main gate area.
- Moved the Blue/Red Mushrooms into the area's new object group.
- Added a surprise on the way into the city, partly original and partly adapted from inaccessible collision lines in the old EarthWalker Temple map! Also features a small custom cutscene.

#### WC: Central Temple
- Fixed the Moon Pressure Switch's model and collision.
- Added optional quality-of-life features to the pressure switch challenges: the UI timer refills when standing on a switch, and it's now possible to interrupt the Moon Switch's challenge by activating the Sun Switch (and vice versa).
- Added an option for the beacon pressure switches to ignore the Projectile Spell, if preferred.
- WCSunTempleDoor, WCMoonTempleDoor: now aligned exactly with the temple, fixing gaps. The Moon Door also no longer rises up nonsensically through the walkway above it, and instead opens downwards (Rare modelled the top of the door but not the bottom, so this seems to have been their intention). The doors avoid closing on top of the player now, too.
- Fixed visual issues in the interior tunnels leading to the Sun/Moon Beacons: repaired stretched UVs, aligned and cleaned up the laser corridors, and made it more possible to predict where lasers will fire from.
- WCBeacon: fixed issues in restoring state, and fixed a bug that could occur when lighting the beacon in the last 1.5s of the timer's countdown. Also added an optional flame effect when lit.
- WCSlabDoor: fixed issues in restoring state. Aligned exactly with its surroundings, fixing gaps. Deactivated a ledge grab collision line before the door's been opened, which used previously cause the player to dangle down through the door nonsensically.
- Added collision to sections of the outer tree border that you were previously able to walk through by mistake.
- Cutscenes for the beacons and slab door can now play even if Tricky isn't loaded.
- WCTrexStatue: added occlusion checks to the tooth sparkles so they don't show up through walls.
- Fixed gaps and seams between the boss room ramp and its surroundings.
- Added collision lines allowing the player scramble up from the sides of the boss room ramp.
- Added custom transition cutscenes to/from the boss room, and fixed an issue where the player fell awkwardly in the void for a moment after warping into the boss room.
- Fixed a bug where Klanadack's defeat cutscene would replay when revisiting the boss room. Assigned act exclusions to all boss battle objects, so now you can explore the empty boss room afterwards.
- Minor UV fixes throughout the boss room, in particular fixing stretched textures on the corner blocks' ceilings and floors.
- WCKingEarthWalker: his post-boss cutscene position is now restored when revisiting him after Act 1, and fixed an issue where he could play his imprisoned intro cutscene when first talking with him after he's already been freed.
- XYZAnimator: fixed a bug where the Krazoa Shrine transporter chamber could appear to already be raised when returning to the central area, because its animator object failed to restore the shapes' changes when the level block reloaded.
- The transporter chamber's crate now only loads after the chamber has been raised, preventing its lock-on icon from showing up through the floor while standing on top of the sunken chamber.
- The transporter chamber's crate now renders from slightly further away, so it doesn't fade out while warping.
- The sunken transporter chamber's ledge-climb collision lines are now deactivated after the chamber is raised, fixing an issue where the player used climb over nothing when entering the chamber.
- Fixed a bug where the transporter pad would often fling the player backwards while trying to get onto it.
- Walled City's music now plays after returning from the shrine.

#### WC: Sun/Moon Temple Passageways & Exteriors
- The doors to the Sun/Moon Temple's approach passageways both open automatically now at the start of Act 2, so the player is no longer softlocked if Randorn's Skeetlas cutscene failed to play during the preceding visit to Warlock Mountain. The Act 2 temples can now be done in either order too, just like Act 1's puzzles.
- Aligned the temple passageways' doors exactly with their archways, fixing gaps.
- Added LODs for distant views of the passageways and the block puzzle areas, using a new custom object: `LODAnimator`s!
- The Sun Temple passageway no longer collides awkwardly with a section of Walled City's outskirts in an impossible-looking way, where you used see the interior faces of a tunnel overhead. The two sections' visibilities are now mutually exclusive.
- Added collision lines allowing the player scramble up the sides of the ramps near the Sun/Moon Puzzle Block areas.
- Fixed small mesh gaps around the Sun/Moon puzzle block areas, which the skybox previously used to peek through.
- Fixed a bug where the block-pushing animation could still play when trying to interact with immovable puzzle blocks.
- The Moon/Sun aperture opening sequences can now play even if Tricky isn't loaded.
- Added optional sun-themed patterning to the Sun Temple's lift rails, to match with the Moon Temple (suggested by jeebs2kx!)
- Fixed a bug where you could easily clip through the temple doors by hugging the wall while the lift is lowered.
- Aligned the temple doors and lifts exactly with their surroundings, fixing gaps.
- Added collision lines allowing you step out of the small pit under the temple lifts.
- WCTempleLift: now automatically descends if you fall off the top of a temple, addressing an issue where the lifts could get stuck in their upper position.
- WCTempleLift: now waits for the player to stand still before ascending, to avoid the player unintentionally being carried up when walking across the lifts on the way into the temples.
- WCApertureSymbol: the aperture must now be open before viewing the sun/moon through it. The aperture symbol's cutscene activation threshold has been slightly reduced too, so it's a little more lenient.

#### WC: Sun Temple, Moon Temple
- Temple switches are now locked after their related puzzles are complete, and their rotations were adjusted to match exactly with the level model. Also fixed a bug where switches could be activated through the opposite side of a wall.
- AlphaAnimator: animated shapes can now be fully opaque when at max opacity. This is used to fix an issue where light beams were being rendered through the illusory wall in the Moon Temple.
- WCFloorTile: precisely aligned all the floor tiles in the Moon Temple's laser corridor, fixing how they previously intersected each other and the level model.
- WCFloorTile: fixed state restoration bugs. Previously they could reappear with non-zero rotations and their jump collision lines still enabled.
- Minor level model cleanup for the Moon Temple's hall with the cracked ceiling.
- Added texture scrolling animation to the cracked ceiling hall's light beams, and fixed an issue where the greenery rendered above the beams.
- Added collision lines allowing the player to step out of the hall's small corner pit.
- Small visual fixes for the Sun Temple maze's antechamber ceiling and entrance.
- Fixed an issue where Sabre's pacing sounds could be heard off-screen during the Sun Temple maze intro cutscene.
- Extended the render distance of the Portal Spell doors and the temple door leading to them.
- A success jingle now plays when the Sun Temple maze's timed challenge is completed, and the countdown ends.
- Addressed an issue where you could shoot the Moon/Sun Temples' dial switches through the spinning wheel. This fix makes use of a new custom object: `WCDialProjectileSwitch`, adapted from the basic switches.
- The dial puzzle no longer plays the full "puzzle complete" jingle each time you hit a switch. Instead, a small success chime plays for the initial two switches, and the full "puzzle complete" jingle plays for the last switch.
- WCTempleBridge: fixed a seam across the Magic Bridge's model (only in Walled City for now), and added collision for it that's only tangible after the bridge appears.
- Added ledge grab collision lines to the precipice before the Magic Bridges. The middle section of the collision is removed when the bridge appears.
- Fixed transparency sorting issues which often caused the Sun/Moon Stones to be obscured by rendering behind the dial object, especially during their item collection cutscene.
- Increased the dial hall flames' render distance so they remain visible from the opposite end of the hall.
- Fixed a bug where the Sun Temple door used to flash on-screen for a single frame while leaving the temple.

#### WC: Krazoa Shrine (Test of Skill)
- Fixed a bug where the corridor's SharpClaw creator objects could still create a ring of light on reload, after their SharpClaw had previously been defeated.
- Added framerate dependency fixes for the cups.
- Fixed an issue where the cups could poke up through the floor before the test begins.
- Fixed an issue where the test accidentally became much more difficult after failing, because the cup position data wasn't being reset correctly. 
- Fixed an issue where the cups could occasionally float just out of reach of the player.

#### WC: Outskirts
- Completed a basic clean-up pass of the level model blocks, fixing broken UVs and incorrect depth sorting on transparent textures. The model's more major issues have been fixed too, like any large gaps you could fall through or shapes without collision.
- The section of the outskirts beyond the hollow tree log tunnel no longer collides awkwardly with the Sun Temple passageway in an impossible-looking way. The two sections' visibilities are now mutually exclusive.
- The last block of the outskirts now remains loaded from an extra block away, fixing a bug where it could suddenly unload from under Sabre while exiting back to the main gate area.

### BlackWater Canyon
- Added rustyspottedcat's custom textures for the ShadowHunter!

### Dragon Rock
- Fixed the particle FX and SFX emitters inside of the pressure pad dig spots around The Rock. 

### Baddies
- CannonClaw: Now plays voice lines on various events, has hit particles and animation when defeated or firing, fixed sidekick related crash.
- SnowWorm: Sound timing fixes.
- DBStealerWorm: Sound timing fixes.
- VampireBat: Can now be defeated! They no longer swarm the player in cutscenes, and noncombative options have been added.
- WaterBaddie: Fixed bug where they would drift away and clip through walls if they failed to find their curves on load, fixed issue where they ignored the ground and dipped through the floor in shallow water, and fixed erratic behaviour caused by some state variables accidentally being shared between all WaterBaddies.
- RopeBaddie: Fixed various state machine bugs. Added an option for them to briefly continue pursuing the player after they drop from the ropes, allowing some uncommon attack animations to be seen. Also added a custom Ice Spell interaction, building off the inaccessible freeze effect Rare had programmed for this enemy.

### UI
- Game Select: Fixed bug where task text could overlap when the text wrapped onto three lines, and a bug where the drop-shadow text could have a different line-wrap than the main text.
- Name Entry: Pressing Start will now focus the end button.
- Options: Fixed some recomp specific crashes.
- Fixed the "old menus" and made them accessible for fun (try pressing L-⮟-L-S on the Options menu).
- Added mod option for displaying timer decimal places. Also centred the timer's text within its box.
- Fixed game state corruption that could occur when pressing "Continue" on the Game Over screen.
- Placing apples, fish, and beans from the foodbag will now spawn the correct pickup object.
- Black screen fades now cover cmdmenu UI elements that are placed in letterboxed regions.
- The Moon Mountain Pass key now uses its intended inventory texture.
- The inventory text for the food bags' "Eat Now"/"Eat Later" config now describes the mode that's currently in use, rather than describing the option that will be swapped to after interacting with the icon.

### Log Vehicles
- New roll control option: only roll when double-tapping A while pulling back on the control stick.
- Optional log roll cooldown: wait until the roll is either nearly or fully finished before it's possible to roll again.
- Optionally have the camera follow behind the log while holding Z.
- Optionally add DFlog's unique water ripple effects to BWlog (only in levels with calm waters).
- Logs now fade in when spawned by a dockpoint, instead of suddenly popping on-screen.
- Mount logs in either direction, preserving the general direction you're initially facing when getting on.
- Consistent log dismount directions for all the DFdockpoints (only in Discovery Falls for now).

### Ropes
- Added optional camera-relative rope controls, instead of the usual tank controls.
- Fixed an issue where the player would rapidly switch direction when holding back on the control stick (using the classic tank-style rope controls).
- Fixed a bug where the player appeared to warp upwards when letting go of ropes.
- Added rope node null pointer checks to the player rope states' code, avoiding some crashes.

### Misc
- A secret unlock after the credits!
- Using the Ice Blast spell on a SharpClaw no longer deals damage directly but attacking a frozen SharpClaw is now lethal.
- Sabre seq joint fixes (fixes some jank in Galadon's intro cutscene and Dragon Rock's SpellStone acquisition cutscene).
- Restored Krystal's uphill/downhill walk animation blend.
- Optional improvements for the player's Krazoa Spirit glow effects: more accurate directional checks (fixing an issue where they used draw through the character's head), and the particles now follow the player's pupil animation too.
- Fixed issue where the player's animation could get stuck when starting a talk sequence. Also added an animation transition to idle during talk sequence setup.
- Player control is now disabled during the second half of the Portal Spell cutscene.
- The player now maintains forward momentum during their hop state (an uncommon collision line interaction used for stepping onto Walled City's transporter pad for example), fixing a bug where they could repeatedly hop in place.
- Fixed issue where a random sound would play when the player was knocked down by enemies like the Rainbow Scarabs.
- MP3 playback is now paused while the game is paused.
- Fixed a framerate dependency in how waterfalls' sound volume is faded.
- Fixed a small algebraic error in how sound emitters' distance is calculated.
- DIMCannon: Added sound effects, barrel shake while charging, misc fixes.
- Fall_Ladders: No longer plays a sound when restoring state on load.
- MagicDust: Fixed issue where stationary gems would rapidly play sounds while touched.
- Pollen: Fixed crash that could occur if the pollen cannon despawned before the pollen projectile.
- Fixed uncommon divide by zero crash that could occur in the day/night cycle code during a warp.
- Fixed issue where the day/night cycle could get stuck in a really fast infinite loop.
- Restored night sky star animations.
- Fixed issue where magic would not be increased after the tutorial sequence for collecting magic dust for the first time.
- Fixed crash that would occur if a static camera unloaded while still in use.
- Climbing camera: Added smoothing when moving between differently-angled surfaces.
- When aiming a spell, the camera no longer clips through walls and the player will fade out if the camera is close enough.
- When exiting first-person view, the camera is now much less likely to clip out through walls.
- The camera FOV value is now interpolated when easing to/from static camera views, fixing a jarring visual "pop".
- Fixed rare crash that could happen when a SharpClaw respawned.
- Timesaves and "setup moves" are now bound to savepoints rather than always being saved. This prevents many softlocks that could occur by simply saving the game at the wrong time.
- Fixed issue where saving and quitting on the Game Over screen would result in the player starting with zero health the next time that save was loaded.
- Fixed issue where loading a savepoint or restartpoint could result in game state corruption.
- Fixed minor save file corruption that could occur when the game tried to save certain "track light" actions.
- Fixed rare newlfx model light related crash.
- Fixed stale shadow display list pointer issue, fixing two notable cutscenes (and possibly more):
    - Chief LightFoot's "tooth" getting stretched down to his foot during the SC beacon intro cutscene.
    - An orange MagicPlant fx getting attached to Tricky's face briefly during the SnowHorn Wastes hotspring cutscene.
- Fixed issue where Tricky could get stuck forever if he accidentally navigated outside of his current walk group region.
- Patched many "walk group" regions throughout the game to prevent Tricky from getting stuck in many places.
- Fixed issue where savepoint triggers would not save the savepoint's yaw correctly.
- Added the ability for more kinds of trigger objects to check a gamebit condition before processing their commands.
- Added a way to specify that an actor is an optional participant in a sequence, which can be used to allow a cutscene play without Kyte/Tricky.
- Gametext tweaks/fixes.
- Added a work-in-progress chapter select menu to the debug UI (recomp-specific).
- Removed the 60 Hz mode option (this option is too problematic and needs many more patches to be usable).

### ROM patch ports
- Fixed issue where SharpClaw racers in the CloudRunner race could get stuck in a wall.
- Fixed some issues with auto-assigned newlfx slot selection.
- Fixed memory leak in RobotAnimPatrol.
- Fixed potential buffer overrun when Tricky spawns.
- Fixed crash that could occur when Tricky jumps off ledges.
- Ported "crawler" (Skeetla) related fixes.
- Fixed some cases where the camera could be clipped through a wall.

## v0.9.3
- New mod option to make spell aiming not be fixed in place while firing the Projectile or Grenade spell.
- Fixed SwapStone Hollow river log not appearing after activating the Dragon Rock SpellStone.
- The invisible wall behind the blue SnowHorn now correctly disappears when it's time to enter the NW shrine.
- Fixed issue where the barrel by the rock in Dragon Rock would unload too early and not keep one of the pressure pads down.
- Fixed softlock where the Test of Knowledge pickups would no longer spawn after failing the test.
- Fixed crash that occurred if the player was holding an item when the Test of Knowledge timer ran out.
- The player is now correctly warped out of the Test of Knowledge after completing the test.
- The player now has their magic refilled when entering the Test of Magic and when starting the test.
- Fixed issue where the Test of Sacrifice would instantly fail if the player had previously failed the test and returned to retry it.
- MMP, WC, CC, WG, and NW shrine transporters now work correctly (the player can leave the shrine before starting the test if needed).
- CC, WG, and GP shrine doors are now correctly locked while the test is active.
- GP and WG shrines now set the correct spirit bits.
- NW shrine now actually gives a spirit.
- Fixed `WL_seqpoint` anim callback message loop.

## v0.9.2
- Fixed an issue where the Garunda Te SpellStone guardian cutscene could repeat the first segment a couple times.
- Fixed an issue where NPC head lookat would be reversed after visiting the shop.
- Fixed a rare case where the Projectile Spell would not be unequipped if a Z-target was broken in a specific way.
- Fixed issue where already completed tasks could re-enter the recently completed task list.
- `ScorpionRobot`:
    - Now actually fires a laser when attacking.
    - Correctly enters damage recoil state when attacked.
    - No longer deals damage on touch while standing still or dead.
    - Stops targeting the player if they are dead.
    - VFP entrance robos no longer get flung into a wall by the nearby crates.
    - No longer ignores terrain (e.g. the DFP ramp).
    - Animation jank fixes (spinning (partial fix), turning).
    - Fixed case where you could Z-target a defeated robo.
    - Added some explosion particles on death (similar to big robo).
- `BigScorpionRobot`:
    - Fixed rotation desync.
    - Fixed jank with repeated turning animations.
    - Stops targeting the player if they are dead.

## v0.9.1
- Fixed various issues with holding Z while exiting Z-targeting.
- Aimed spells can no longer be selected while in first person (fixes a camera issue).

## v0.9.0

### New
- The SwapStone Hollow river is now correctly drained at the start of the game (talk to the Thorntail for advice!).
- The Projectile Spell can now be used while Z-targeting.
- Collectable pickup now shows the item in a little pop-up.
- Restored SwapStone Circle beacon/tumbleweed gameplay.
- Restored water "movement" ripple fx (a water effect used by some objects that is disabled in the December 2000 build).
- Walled City T. rexes now make use of their unused attack animations.
- New mod options:
    - Play as Fox option.
    - New accessibility options for button-mashing gameplay.
    - Optional alternative command menu controls (scrolling up, D-pad support).
    - Optional new UI icons for certain items, sourced or adapted from Kiosk leftovers.
    - Magic Gems: option to use a leftover fancier bounce calculation.
    - Option to restore some mushroom animations, states, and models.
    - Other miscellaneous options: check out the 'Configure' page to see the new list!

### ROM patch ports
- The game now boots to the Rolling Demo/main menu (many thanks to nuggs!).
- Restored older item collection jingle.
- Fixed sidekick hunger meters.
- Weapons now ignore intangible terrain like light beams.
- Cape Claw Sand Worm Boss crash fix.
- Dragon Rock pushcart fixes.
- CClightfoot model swap (show normal LightFoot instead of chief).
- DIM2/Galadon music action fixes.
- Skeleton objhit crash fix.
- Fixed rare Walled City fog glitch.
- `DR_NiceSharpy` cutscene start time fix.

### Changes
- Desert Force Point lift now uses its unused sequences to transport the player.
- Subtitles now pause while gameplay is paused.
- Sabre's intro and Tricky's tutorial cutscenes can now be skipped.
- Log roll action is now disabled by default (can be re-enabled in mod options).
- The log now behaves more like how it was intended for Cape Claw and Discovery Falls.
- Mount/dismount animations for the log now use reasonable animations used by other vehicles rather than completely unrelated animations (actual anims for the log don't exist). 
- Dragon Rock EarthWarrior call pad is now disabled before saving the EarthWarrior.
- Immediate animation switching when stowing weapons while walking.

### Bug fixes
- The Projectile Spell no longer has a chance to auto-activate after dismounting a vehicle.
- Ice Blast Spell fixes (debug cubes hidden, stops when out of magic).
- Tricky ball fixes (thrown from hand, floats on water).
- Barrels are now visually held correctly.
- Player head/body expression no longer gets stuck after some cutscenes.
- Developer credits fixes (restored when pausing/unpausing/skipping).
- Button-mashing gameplay is no longer framerate dependent.
- Waterfall spray SFX no longer gets stuck if all sprays unload before the sound fades out.
- Fix snow persisting when reloading save outside of SnowHorn Wastes.
- Getting kicked out of the shop no longer crashes.
- Many miscellaneous UI fixes.
- Fixed Magic Plant crash.
- SwapStone Hollow: initial Tricky sequence crash fix (”that’s my mom!”).
- White Mushroom collection softlock fixed.
- SwapStone Hollow Well fixes (holes in terrain, sequence breaks).
- Fixed SwapStone Hollow plant spore sequence break, allowing early access to the SwapStone.
- Forcefield Spell should no longer be lost in early game after reset.
- DarkIce Mines: tent fixes.
- Fixed Desert Force Point act being reset in some situations. 
- The scarab counter in the shop minigame is now visible.
- Test of Magic `flybaddie`s now work as intended.
- The player is no longer invisible while standing on the ice in the DIM river.
- Fixed DFP wheel flames (regression from previous patch).
- Fixed issue with Sabre's jaw animation during the Galadon intro cutscene.
- Fixed Dragon Rock EarthWarrior becoming unridable if summoned after they despawned.
- ...And more small fixes!

## v0.8.0
- Ported most patches from the January 26th, 2025 build of Dinomod Enhanced, including *all* progression-related patches.
- In addition, adds the following new patches:
    - Added a fade-to-black when leaving the shop.
    - Added an unused cutscene when Sabre leaves the shop (found by jeebs2kx).
    - Several `KT_Rex` improvements (including new optional Enhanced mode that adds dynamic music and slightly new behavior).
    - Several `BWlog` improvements (restored pitch tilt, should no longer crash in any scenario).
    - The speed of moving between menu options when holding down a direction input is now independent of framerate.
    - `IMSnowBike` now behaves accurately at 30 Hz and 60 Hz.
    - Fix `Lunaimar` crash when Kyte is unloaded.
    - Restored Walled City's moon temple aperture gameplay.
    - Fixed spirit particle effect for Sabre's pendant.
    - Sabre no longer voids out sometimes at the end of the Galadon defeat/DIM exit cutscene.
    - Character blinking is now framerate independent.
    - `FXEmit` no longer flashes the default particle on the first frame after loading.
    - The `BWlog` given by the LightFoot village totem puzzle should now work reliably.
    - `GPSH_flybaddie` now fires its intended projectile.
    - Fixed issue where anim object seq slots would not be freed if an object tried to run a sequence that didn't exist, eventually preventing any sequence from playing.
    - Several `WM_Platform` improvements.
    - Ice Blast Spell's debug cubes are hidden, it optionally costs less magic, and fixed an issue where it continued firing invisibly after running out of magic.
    - Optional quality-of-life patches for Garunda Te's FrostWeeds gameplay.
    - The UI's Scarab counter now only appears after Scarabs have first been collected.
    - Prevent a crash when small baskets unload while carried by the player.
    - Krazoa Spirits' unused trail texture animation is now applied.
    - Static `DR_EarthWarrior` spawns in Dragon Rock Top are removed (these were leftover for testing).
    - `KamerianBoss` has a slightly new health bar.
