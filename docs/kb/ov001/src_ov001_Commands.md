# ov001: Towns and dungeons: src/ov001/Commands

[Back to the modules](../README.md)

### `src/ov001/Commands/DqvTownCommand021287d0.cpp`

| Function | Address | What it does |
|---|---|---|
| `__cmd_dqv_021287d0::initialize` | `0x021287d0` | Script command start for a museum display menu: remembers two flag slots to fill in, turns the player toward the display, and asks the field to open the museum menu of kind 0x13. |
| `__cmd_dqv_021287d0::isEnd` | `0x0212880c` | Waits for the museum menu to close. When it does, it stores the two choices the player made (a type and a chapter) into the game's museum flags, clears them, and ends the command. |
| `__cmd_dqv_02128870::initialize` | `0x02128870` | Script command start for another museum menu: turns the player toward the display and asks the field to open the museum menu of kind 0x12. |
| `__cmd_dqv_02128870::isEnd` | `0x0212889c` | Reports that the command is finished once the museum menu has closed. |
| `__cmd_dqv_021288b0::initialize` | `0x021288b0` | Script command start for a museum menu with a title shown: asks the field to open menu kind 0x14 and switches the title on. |
| `__cmd_dqv_021288b0::isEnd` | `0x021288d8` | Waits for that museum menu to close, then switches the title off and ends the command. |
| `setMuseumFlag` | `0x021288f8` | Sets or clears one flag bit in one of three game flag sets, chosen by a table number. Used to record the museum choices. |
| `__cmd_dqv_02128950::initialize` | `0x02128950` | Script command start that asks the field to open the museum menu of kind 0x2a. |
| `__cmd_dqv_02128950::isEnd` | `0x02128960` | Waits for that museum menu to close, then switches the menu title off and ends the command. |
| `cmd_dqv_02128980` | `0x02128980` | Script command that loads the passing-by traveller (Surechigai) data, shows the picture of your own envoy character in the museum, and unloads the data again. |
| `cmd_dqv_021289cc` | `0x021289cc` | Script command that puts your own envoy's name into the text and shows a message line with it. |
| `__cmd_dqv_02128950::execute` | `0x021289ec` | Empty per-frame step of the museum menu command (does nothing). |
| `__cmd_dqv_021288b0::execute` | `0x021289f0` | Empty per-frame step of the titled museum menu command (does nothing). |
| `__cmd_dqv_02128870::execute` | `0x021289f4` | Empty per-frame step of the museum menu command (does nothing). |
| `__cmd_dqv_021287d0::execute` | `0x021289f8` | Empty per-frame step of the museum display command (does nothing). |
| `__cmd_dqv_021287d0::~__cmd_dqv_021287d0` | `0x021289fc` | Empty clean-up of the museum display command object. |
| `__cmd_dqv_02128870::~__cmd_dqv_02128870` | `0x02128a00` | Empty clean-up of the museum menu command object. |
| `__cmd_dqv_021288b0::~__cmd_dqv_021288b0` | `0x02128a04` | Empty clean-up of the titled museum menu command object. |
| `__cmd_dqv_02128950::~__cmd_dqv_02128950` | `0x02128a08` | Empty clean-up of the museum menu command object (kind 0x2a). |
| `__sinit_ov001_0214ee98` | `0x0214ee98` | Start-up code that seems to build the museum menu command objects of this file before the game runs. |

### `src/ov001/Commands/DqvTownCommand02128a0c.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_dqv_02128a0c` | `0x02128a0c` | Script test that answers yes or no about the museum's level: options 0 to 3 mean level 1 to 4, and options 4 to 6 mean top level 5 with a given mark (which of three is marked). |
| `cmd_dqv_02128a8c` | `0x02128a8c` | Script test that counts the filled museum display slots in a chosen group of six areas and compares the count with a number (at least, at most or exactly), returning yes or no. |
| `cmd_dqv_02128b78` | `0x02128b78` | Script query that checks three museum conditions (each needs full counts in three areas) and returns one of them, or whether none of the three holds. |
| `cmd_dqv_02128bd8` | `0x02128bd8` | Script test that looks for a given item in a chosen group of museum areas and returns yes or no depending on whether it is found (or not found), as the script asks. |
| `cmd_dqv_02128ce4` | `0x02128ce4` | Script test on the party's equipment score: at least, below, or within a range of values given by the script. Returns yes or no. |
| `cmd_dqv_02128d2c` | `0x02128d2c` | Script command that runs one global step (part 22 of some game-wide setup) and returns done. |
| `cmd_dqv_02128d3c` | `0x02128d3c` | Script test that returns yes only when all of a fixed list of 27 game flags are set, such as a full set of finished events. Returns no at the first one missing. |
| `cmd_dqv_02128f44` | `0x02128f44` | Script test that counts the debug items carried by the party members and in the bag, then compares the count with a number from the script (at least, below, or in a range). |
| `cmd_dqv_02129018` | `0x02129018` | Script test that checks eight fixed items in one museum area and answers whether any of them is present once, or none, as the script asks. |
| `cmd_dqv_021290c4` | `0x021290c4` | Script command that swaps one particular item (0xf8) for another (0xf9). It looks first in the town specialties, then in each party member's items, the stored members' items and the bag. Returns yes if a swap happened. |
| `cmd_dqv_0212921c` | `0x0212921c` | Script command that calls the museum's after-save-load step and returns done. |
| `__cmd_dqv_0212922c::initialize` | `0x0212922c` | Script command start that asks the field to open the museum menu of kind 0x29 with its title shown. |
| `__cmd_dqv_0212922c::isEnd` | `0x02129248` | Waits for that museum menu to close, then switches the title off and ends the command. |
| `__cmd_dqv_0212922c::execute` | `0x02129268` | Empty per-frame step of this museum menu command (does nothing). |
| `__cmd_dqv_0212922c::~__cmd_dqv_0212922c` | `0x0212926c` | Empty clean-up of this museum menu command object. |
| `__sinit_ov001_0214ef20` | `0x0214ef20` | Start-up code that seems to build the command object of this file before the game runs. |

### `src/ov001/Commands/TownCommandSpeed.cpp`

| Function | Address | What it does |
|---|---|---|
| `__sinit_ov001_0214faa0` | `0x0214faa0` | Start-up code of the town speed command file; seems to build its command object before the game runs. |

### `src/ov001/Commands/TownCommand_0212c630.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_is_trigger2` | `0x0212c630` | Script test: is the player inside a given box and facing roughly toward a given direction? Returns yes or no. |
| `cmd_is_trigger_character` | `0x0212c6d8` | Script test: is the character that owns the script inside a given box and facing the stated way? Returns yes or no. |
| `cmd_is_trigger2_character` | `0x0212c760` | Second version of the test for whether the owning character stands inside a given box and faces the stated way. Same behaviour as the first. |
| `cmd_set_overview_point` | `0x0212c7e8` | Script command that stores a 3D point as the overview (camera look-at) point. |
| `cmd_set_overview_point2` | `0x0212c814` | Script command that stores a 3D point as both the current and the next overview point. |
| `cmd_set_ikada_info` | `0x0212c84c` | Script command that gives the raft (ikada) its map and position from the script's numbers. |
| `__cmd_effect_wait::initialize` | `0x0212c878` | Starts a script effect that plays a rising sprite near a given spot and remembers it so the script can wait for it. |
| `__cmd_effect_wait::isEnd` | `0x0212c8c4` | Reports whether the rising sprite started for this command has finished. |
| `__cmd_effect_move::initialize` | `0x0212c8d4` | Starts a script effect where a sprite moves from one 3D position to another over a set time. |
| `__cmd_effect_move::isEnd` | `0x0212c94c` | Reports whether the moving sprite effect has finished. |
| `__cmd_effect_fade::initialize` | `0x0212c95c` | Starts a script effect where a sprite fades at a given spot. |
| `__cmd_effect_fade::isEnd` | `0x0212c9a8` | Reports whether the fading sprite effect has finished. |
| `__cmd_map_flash::initialize` | `0x0212c9b8` | Starts a screen flash: plays a sound effect and flashes the screen white (with a colour given by the script) for half of the total time. |
| `__cmd_map_flash::execute` | `0x0212ca2c` | Each frame of the flash, counts up and, halfway through, switches the screen fade to its fading-out phase. |
| `__cmd_map_flash::isEnd` | `0x0212ca50` | Ends the flash command once the full time has passed. |
| `__cmd_map_set_back_color::initialize` | `0x0212ca60` | Starts a change of the town's background colour: remembers the current colour set, records the new one as the next, and sets the length of the change. |
| `__cmd_map_set_back_color::execute` | `0x0212ca88` | Each frame, mixes the old and new background colour sets by how far along the change is and sets the background gradient (the sky colours) to the result. |
| `__cmd_map_set_back_color::isEnd` | `0x0212cb5c` | Ends the background colour change once its time has passed. |
| `__cmd_map_restore_back_color::initialize` | `0x0212cb6c` | Starts the return from a temporary background colour to the town's normal one over a time given by the script. |
| `__cmd_map_restore_back_color::execute` | `0x0212cb90` | Each frame, mixes the temporary and normal background colour sets by progress and sets the background gradient to the result. |
| `__cmd_map_restore_back_color::isEnd` | `0x0212cc64` | Ends the background colour restore once its time has passed. |
| `__cmd_map_blend_color::initialize` | `0x0212cc74` | Starts a gradual tint of the whole town: stores the target colour rates (red, green, blue) and the time. |
| `__cmd_map_blend_color::execute` | `0x0212cc8c` | Each frame, blends from the town's default colour rates to the target ones by progress and applies the result to the town's colouring. |
| `__cmd_map_blend_color::isEnd` | `0x0212cd08` | Ends the town tint change once its time has passed. |
| `__cmd_map_blend_init::initialize` | `0x0212cd18` | Starts a gradual return of the town's colouring from the current tint to the default: stores the current rates and the time. |
| `__cmd_map_blend_init::execute` | `0x0212cd38` | Each frame, blends from the stored tint back toward the default colour rates and applies it to the town's 3D scene. |
| `__cmd_map_blend_init::isEnd` | `0x0212cdb4` | Ends the tint return once its time has passed. |
| `__cmd_map_texture_scale::initialize` | `0x0212cdc4` | Starts a gradual change of the town's texture scale (how the surface textures are stretched, perhaps for water or sky motion): works out the step per frame toward the target. |
| `__cmd_map_texture_scale::execute` | `0x0212ce00` | Each frame, moves the town's texture scale one step toward the target. |
| `__cmd_map_texture_scale::isEnd` | `0x0212ce30` | Ends the texture scale change once the set number of frames has passed. |
| `__cmd_world_image_map_open::initialize` | `0x0212ce40` | Starts opening the world map picture: loads the map and begins opening it. |
| `__cmd_world_image_map_open::isEnd` | `0x0212ce58` | Reports whether the world map picture has finished opening. |
| `__cmd_world_image_map_close::initialize` | `0x0212ce70` | Starts closing the world map picture. |
| `__cmd_world_image_map_close::isEnd` | `0x0212ce80` | Waiting step of the world map close script command: once the world map screen has finished closing, cleans it up and lets the script go on. |
| `cmd_world_image_map_mark` | `0x0212cea4` | Script command that puts a marker on the world map screen at the given position (three values from the script). |
| `__cmd_map_camera_position::initialize` | `0x0212cebc` | Starts a script command that moves the town camera to a given spot over a set time, and notes whether the script should skip waiting for it. |
| `__cmd_map_camera_position::isEnd` | `0x0212ceec` | Tells the script when the camera move to a spot is done (right away if the script asked to skip the wait). |
| `__cmd_camera_move_abs::initialize` | `0x0212cf08` | Starts a script command that moves the town camera by an absolute position over a set time, and notes whether the script should skip waiting for it. |
| `__cmd_camera_move_abs::isEnd` | `0x0212cf38` | Tells the script when the absolute camera move is done (right away if the script asked to skip the wait). |
| `__cmd_map_camera_angle::initialize` | `0x0212cf54` | Starts a script command that turns the town camera to a given angle (the script gives it in degrees) over a set time, and notes whether to skip waiting. |
| `__cmd_map_camera_angle::isEnd` | `0x0212cfa4` | Tells the script when the camera turn is done (right away if the script asked to skip the wait). |
| `__cmd_map_camera_gaze::initialize` | `0x0212cfc0` | Starts a script command that resets the camera move so the camera looks back at its usual target, over the time given by the script. |
| `__cmd_map_camera_gaze::isEnd` | `0x0212cfd0` | Tells the script when the camera look-back is done: both the zoom distance change and the camera move must have finished. |
| `__cmd_map_event_camera::initialize` | `0x0212cff4` | Starts a script command that switches the town to a special event camera, locks the camera so it will not follow the player, and starts counting frames for how long the event camera stays. |
| `__cmd_map_event_camera::execute` | `0x0212d020` | Each frame while the event camera is active, adds one to the frame counter. |
| `__cmd_map_event_camera::isEnd` | `0x0212d028` | Tells the script when the event camera has been shown long enough. Then it switches both cameras back to the normal one, unlocks the camera and finishes. |
| `cmd_map_animation` | `0x0212d060` | Script command that starts a map animation (for example a moving part of the town scenery); the script's number is shifted by 500 to get the animation index. |
| `cmd_map_shake` | `0x0212d07c` | Script command that shakes the town camera, with two values from the script (seems to be strength and duration). |
| `cmd_effect_blur` | `0x0212d090` | Script command that turns the blur screen effect off, or on with the amount of blur taken from the script. |
| `__cmd_camera_change_distance::initialize` | `0x0212d0c0` | Starts a script command that zooms the town camera in or out to a new distance over a set time, and notes whether to skip waiting. |
| `__cmd_camera_change_distance::isEnd` | `0x0212d0f0` | Tells the script when the camera zoom change is done (right away if the script asked to skip the wait). |
| `cmn_camera_lock_pov` | `0x0212d108` | Script command that sets whether the camera is locked to the point of view (first person style view) chosen by the script. |
| `cmd_effect_transfer` | `0x0212d11c` | Script command that sets up a sprite effect near a given spot in the town (position and effect number from the script), used for the warp style transfer effect. |
| `cmd_effect_dream` | `0x0212d164` | Script command that starts a 3D effect (named for a dream scene) at a given position in the town. |
| `cmd_map_camera_lock_target_player` | `0x0212d1a8` | Script command that sets whether the camera follows the player. |
| `cmd_camera_clip_distance` | `0x0212d1bc` | Script command that sets how far away the town is drawn (the far clip distance), so distant parts are cut off. |
| `cmd_map_camera_near` | `0x0212d1e8` | Script command that sets the camera's near clip distance, the closest distance at which things are drawn. |
| `__cmd_camera_reset_distance::initialize` | `0x0212d208` | Starts a script command that moves the camera back to its normal zoom distance over the time given by the script. |
| `__cmd_camera_reset_distance::isEnd` | `0x0212d218` | Tells the script when the camera has finished returning to its normal zoom distance. |
| `__cmd_camera_move_pov::initialize` | `0x0212d224` | Starts a script command that moves the camera's point of view to a new position over a set time, and notes whether to skip waiting. |
| `__cmd_camera_move_pov::isEnd` | `0x0212d268` | Tells the script when the point of view move is done (right away if the script asked to skip the wait). |
| `__cmd_camera_move_to_player::initialize` | `0x0212d28c` | Starts a script command that moves the camera back onto the player, over the time given by the script. |
| `__cmd_camera_move_to_player::isEnd` | `0x0212d29c` | Tells the script when the camera has reached the player. At that point the camera is set to follow the player again. |
| `__cmd_ikada_move2_player_get_on::initialize` | `0x0212d2c4` | Starts a script command that moves the player, riding the raft, from the current spot to a target at a given speed. The target can be absolute or relative to the player. |
| `__cmd_ikada_move2_player_get_on::isEnd` | `0x0212d330` | Tells the script when the raft move at a given speed is finished. |
| `__cmd_ikada_move_player_get_on::initialize` | `0x0212d348` | Starts a script command that moves the player, riding the raft, to a target over a given number of frames. The target can be absolute or relative to the player. |
| `__cmd_ikada_move_player_get_on::isEnd` | `0x0212d3a0` | Tells the script when the raft move over a given number of frames is finished. |
| `__cmd_set_camera_angle_abs::initialize` | `0x0212d3b8` | Starts a script command that turns the camera's left and right direction to a given angle over a set time, keeping its other angles, and notes whether to skip waiting. |
| `__cmd_set_camera_angle_abs::isEnd` | `0x0212d410` | Tells the script when the camera turn to the given angle is done (right away if the script asked to skip the wait). |
| `__cmd_door_action::initialize` | `0x0212d43c` | Starts a script command that plays the player's door opening action at a spot given by the script. |
| `__cmd_door_action::isEnd` | `0x0212d458` | Tells the script when the door opening action has finished. |
| `cmd_is_trigger3` | `0x0212d46c` | Script check for a blocked box-shaped area. If the player stands inside it, the player (and the raft, when sailing) is put back to the previous position, or to the last safe spot if even that is inside, and the check says yes. |
| `cmd_is_open_door` | `0x0212d598` | Script check that says whether a given door is open (or, if the script asks for the opposite, whether it is closed). |
| `cmd_show_map_objects` | `0x0212d5b8` | Script command that reveals a group of hidden objects on the map (a run of 13 object types) at full opacity, then refreshes the town's display. |
| `cmd_set_camera_default_angle` | `0x0212d650` | Script command that sets the camera's usual viewing angle from three degree values. |
| `cmd_set_camera_limit` | `0x0212d6b8` | Script command that sets how far the camera may swing sideways: none, a wide range, or a slightly narrower than normal range, depending on the script value. |
| `cmd_set_furniture_flag` | `0x0212d75c` | Script command that sets a flag for a piece of furniture in the town (for example a lid or door state), with the furniture and the value from the script. |
| `__cmd_door_action::execute` | `0x0212d770` | Empty per-frame step; this door action command has nothing to do while it runs. |
| `__cmd_set_camera_angle_abs::execute` | `0x0212d774` | Empty per-frame step; this camera turn command has nothing to do while it runs. |
| `__cmd_ikada_move_player_get_on::execute` | `0x0212d778` | Empty per-frame step; this raft move command has nothing to do while it runs. |
| `__cmd_ikada_move2_player_get_on::execute` | `0x0212d77c` | Empty per-frame step; this raft speed move command has nothing to do while it runs. |
| `__cmd_map_event_camera::terminate` | `0x0212d780` | Empty clean-up step; the event camera command has nothing to undo when it ends. |
| `__cmd_camera_move_to_player::terminate` | `0x0212d784` | Empty clean-up step; the move camera to player command has nothing to undo when it ends. |
| `__cmd_camera_move_to_player::execute` | `0x0212d788` | Empty per-frame step; the move camera to player command has nothing to do while it runs. |
| `__cmd_camera_reset_distance::terminate` | `0x0212d78c` | Empty clean-up step; the reset camera distance command has nothing to undo when it ends. |
| `__cmd_camera_reset_distance::execute` | `0x0212d790` | Empty per-frame step; the reset camera distance command has nothing to do while it runs. |
| `__cmd_camera_move_pov::terminate` | `0x0212d794` | Empty clean-up step; the camera point of view move command has nothing to undo when it ends. |
| `__cmd_camera_move_pov::execute` | `0x0212d798` | Empty per-frame step; the camera point of view move command has nothing to do while it runs. |
| `__cmd_camera_change_distance::terminate` | `0x0212d79c` | Empty clean-up step; the camera distance change command has nothing to undo when it ends. |
| `__cmd_camera_change_distance::execute` | `0x0212d7a0` | Empty per-frame step; the camera distance change command has nothing to do while it runs. |
| `__cmd_map_camera_gaze::terminate` | `0x0212d7a4` | Empty clean-up step; the camera look-back command has nothing to undo when it ends. |
| `__cmd_map_camera_gaze::execute` | `0x0212d7a8` | Empty per-frame step; the camera look-back command has nothing to do while it runs. |
| `__cmd_map_camera_angle::terminate` | `0x0212d7ac` | Empty clean-up step; the camera angle command has nothing to undo when it ends. |
| `__cmd_map_camera_angle::execute` | `0x0212d7b0` | Empty per-frame step; the camera angle command has nothing to do while it runs. |
| `__cmd_camera_move_abs::terminate` | `0x0212d7b4` | Empty clean-up step; the absolute camera move command has nothing to undo when it ends. |
| `__cmd_camera_move_abs::execute` | `0x0212d7b8` | Empty per-frame step; the absolute camera move command has nothing to do while it runs. |
| `__cmd_map_camera_position::terminate` | `0x0212d7bc` | Empty clean-up step; the camera position command has nothing to undo when it ends. |
| `__cmd_map_camera_position::execute` | `0x0212d7c0` | Empty per-frame step; the camera position command has nothing to do while it runs. |
| `__cmd_world_image_map_close::terminate` | `0x0212d7c4` | Empty clean-up step; the world map close command has nothing to undo when it ends. |
| `__cmd_world_image_map_open::terminate` | `0x0212d7c8` | Empty clean-up step; the world map open command has nothing to undo when it ends. |
| `__cmd_map_blend_init::terminate` | `0x0212d7cc` | Empty clean-up step; the map blend start command has nothing to undo when it ends. |
| `__cmd_map_blend_color::terminate` | `0x0212d7d0` | Empty clean-up step; the map colour blend command has nothing to undo when it ends. |
| `__cmd_map_restore_back_color::terminate` | `0x0212d7d4` | Empty clean-up step; the restore background colour command has nothing to undo when it ends. |
| `__cmd_map_set_back_color::terminate` | `0x0212d7d8` | Empty cleanup step for the script command that changes the map's background colour; nothing needs undoing when it ends. |
| `__cmd_map_flash::terminate` | `0x0212d7dc` | Empty cleanup step for the script command that flashes the map; nothing needs undoing when it ends. |
| `__cmd_effect_fade::terminate` | `0x0212d7e0` | Empty cleanup step for the script command that fades an effect sprite; nothing needs undoing when it ends. |
| `__cmd_effect_move::terminate` | `0x0212d7e4` | Empty cleanup step for the script command that moves an effect sprite; nothing needs undoing when it ends. |
| `__cmd_effect_wait::terminate` | `0x0212d7e8` | Empty cleanup step for the script command that waits for an effect sprite; nothing needs undoing when it ends. |
| `__cmd_effect_wait::~__cmd_effect_wait` | `0x0212d7ec` | Empty destructor of the 'wait for effect' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_effect_move::~__cmd_effect_move` | `0x0212d7f0` | Empty destructor of the 'move effect' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_effect_fade::~__cmd_effect_fade` | `0x0212d7f4` | Empty destructor of the 'fade effect' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_flash::~__cmd_map_flash` | `0x0212d7f8` | Empty destructor of the 'map flash' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_set_back_color::~__cmd_map_set_back_color` | `0x0212d7fc` | Empty destructor of the 'set map background colour' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_restore_back_color::~__cmd_map_restore_back_color` | `0x0212d800` | Empty destructor of the 'restore map background colour' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_blend_color::~__cmd_map_blend_color` | `0x0212d804` | Empty destructor of the 'blend map colour' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_blend_init::~__cmd_map_blend_init` | `0x0212d808` | Empty destructor of the 'start map colour blend' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_texture_scale::~__cmd_map_texture_scale` | `0x0212d80c` | Empty destructor of the 'map texture scale' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_world_image_map_open::~__cmd_world_image_map_open` | `0x0212d810` | Empty destructor of the 'open world image map' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_world_image_map_close::~__cmd_world_image_map_close` | `0x0212d814` | Empty destructor of the 'close world image map' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_camera_position::~__cmd_map_camera_position` | `0x0212d818` | Empty destructor of the 'set map camera position' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_camera_move_abs::~__cmd_camera_move_abs` | `0x0212d81c` | Empty destructor of the 'move camera to an absolute spot' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_camera_angle::~__cmd_map_camera_angle` | `0x0212d820` | Empty destructor of the 'set map camera angle' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_camera_gaze::~__cmd_map_camera_gaze` | `0x0212d824` | Empty destructor of the 'set map camera gaze point' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_map_event_camera::~__cmd_map_event_camera` | `0x0212d828` | Empty destructor of the 'event camera' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_camera_change_distance::~__cmd_camera_change_distance` | `0x0212d82c` | Empty destructor of the 'change camera distance' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_camera_reset_distance::~__cmd_camera_reset_distance` | `0x0212d830` | Empty destructor of the 'reset camera distance' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_camera_move_pov::~__cmd_camera_move_pov` | `0x0212d834` | Empty destructor of the 'move camera point of view' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_camera_move_to_player::~__cmd_camera_move_to_player` | `0x0212d838` | Empty destructor of the 'move camera to the player' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_ikada_move2_player_get_on::~__cmd_ikada_move2_player_get_on` | `0x0212d83c` | Empty destructor of the second 'raft moves with the player aboard' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_ikada_move_player_get_on::~__cmd_ikada_move_player_get_on` | `0x0212d840` | Empty destructor of the 'raft moves with the player aboard' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_set_camera_angle_abs::~__cmd_set_camera_angle_abs` | `0x0212d844` | Empty destructor of the 'set camera angle (absolute)' script command; the command lives for the whole game, so there is nothing to free. |
| `__cmd_door_action::~__cmd_door_action` | `0x0212d848` | Empty destructor of the 'door action' script command; the command lives for the whole game, so there is nothing to free. |
| `__sinit_ov001_0214f0c4` | `0x0214f0c4` | Start-up code for this file: builds the 24 long-lived script command objects (effects, map flash and colours, camera moves, raft moves, door action) once, so the town script system can find each of them. Seems to be compiler-generated static setup. |

### `src/ov001/Commands/TownCommand_021314a8.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_is_talked_at_shop` | `0x021314a8` | Script check used by shop keepers: tells whether the player has talked to this placed character, counting only a talk that started at the counter or only one that did not, depending on the parameter. Returns 1 if so. |
| `cmd_character_not_change_direction` | `0x02131504` | Script command: locks or unlocks a placed character's facing, so it keeps looking one way and does not turn toward the player. |
| `cmd_character_swing_round` | `0x02131524` | Script command: sets a placed character's 'swing round' value, which seems to control the character turning its head or body around. |
| `cmd_character_action_stepping` | `0x02131544` | Script command: makes a placed character play the stepping (walking in place) animation and stops any wriggling. |
| `cmd_character_action_still` | `0x02131568` | Script command: makes a placed character stand still in its idle animation and stops any wriggling. |
| `cmd_character_action_wriggle` | `0x0213158c` | Script command: makes a placed character play the walking animation with a wriggle added, so it fidgets in place. |
| `cmd_character_action_sleep` | `0x021315b0` | Script command: puts a placed character to sleep or wakes it, depending on the parameter. |
| `cmd_character_move_roam` | `0x021315cc` | Script command: makes a placed character wander at random inside a rectangular area, at a given speed, with a random start delay so people do not move in step. |
| `cmd_set_character_position` | `0x02131674` | Script command: moves a placed character straight to a given spot on the map. |
| `cmd_set_character_direction` | `0x021316a4` | Script command: turns a placed character to face one of the eight directions (four sides and four diagonals). |
| `cmd_dqv_021316f4` | `0x021316f4` | Script command whose name is not known: clears a placed character's personal event lock, and optionally makes it play the walking animation. |
| `cmd_character_action_near` | `0x02131724` | Script command: sets whether a placed character reacts to being near other characters, depending on the parameter. |
| `cmd_set_character_collision` | `0x02131740` | Script command: turns a placed character's collision on or off, so the player can or cannot bump into it. |
| `cmd_chara_shadow` | `0x0213175c` | Script command: turns a placed character's shadow on or off. |
| `cmd_chara_alpha` | `0x02131778` | Script command: sets how see-through a placed character is, for fading it in or out. |
| `cmd_character_action_display` | `0x02131798` | Script command: shows or hides a placed character. |
| `cmd_character_set_coll_stage` | `0x021317b4` | Script command: chooses which parts of the town scenery a placed character collides with (three on/off parameters make up the flag). |
| `cmd_character_move_passive` | `0x02131800` | Script command: switches a placed character to passive movement, where it stays put and does not walk around by itself. |
| `cmd_character_move_reverse` | `0x0213181c` | Script command: switches a placed character to reverse movement, where it walks back and forth along its route the opposite way. |
| `cmd_character_move_random` | `0x02131838` | Script command: switches a placed character to random movement, where it wanders about on its own. |
| `cmd_character_action_pursue` | `0x02131854` | Script command: makes a placed character chase the player at a given speed. It turns collision off first and does nothing if the character is already chasing. |
| `cmd_character_pose_change` | `0x02131904` | Script command: changes the pose a placed character is holding. |
| `cmd_is_character_direction` | `0x02131920` | Script check: tells whether a placed character is facing the direction given by the script parameter. |
| `cmd_is_character_front` | `0x02131940` | Script check: tells whether the player stands in front of a placed character (parameter 0) or behind it (parameter 1), judged from the way the character faces. |
| `cmd_is_trigger_distance` | `0x021319f8` | Script check: once per armed trigger, tells whether the player is closer to a placed character than a given distance, and if so disarms the trigger and returns 1. |
| `cmd_copy_party_chara` | `0x02131aa0` | Script command: makes a placed character copy the look and place of a party member's follower figure, when that party member's record is available. |
| `cmd_dqv_02131ae4` | `0x02131ae4` | Script command whose name is not known: gives a placed character a map unique ID from the parameter. |
| `cmd_chara_voice` | `0x02131b08` | Script command: picks which voice sound a placed character uses when it talks, from five choices (anything else gets a default). |
| `cmd_character_anim` | `0x02131b58` | Script command: plays a numbered animation on a placed character; parameter 0 means no animation. |
| `cmd_dqv_02131b80` | `0x02131b80` | Script command whose name is not known: plays a numbered motion on a placed character, looping or not depending on the second parameter. |
| `cmd_dqv_02131bb4` | `0x02131bb4` | Script command whose name is not known: changes the size of a placed character by a scale given in the script. |
| `cmd_dqv_02131bf4` | `0x02131bf4` | Script command whose name is not known: switches a placed character's box test (a hit check against a box) off or on. |
| `__cmd_character_move_to::initialize` | `0x02131c18` | Starts the script command that walks a placed character to a spot, taking a set number of frames. The target can be absolute or relative to where the character stands now. |
| `__cmd_character_move_to::execute` | `0x02131c90` | Per-frame step of the 'walk character to a spot' command; empty because the character's own movement code does the work. |
| `__cmd_character_move_to::isEnd` | `0x02131c94` | Tells whether the character has finished the scripted walk, so the script can carry on. |
| `__cmd_character_move2_to::initialize` | `0x02131cb8` | Starts the second kind of 'walk character to a spot' command. It works out how many frames the walk takes from the distance and a speed rate (0 means normal speed), so longer walks last longer. |
| `__cmd_character_move2_to::execute` | `0x02131d68` | Per-frame step of the second 'walk character to a spot' command; empty because the character's own movement code does the work. |
| `__cmd_character_move2_to::isEnd` | `0x02131d6c` | Tells whether the character has finished the second kind of scripted walk, so the script can carry on. |
| `__cmd_character_wait::initialize` | `0x02131d90` | Starts the script command that makes a placed character pause for a number of frames. |
| `__cmd_character_wait::execute` | `0x02131dd0` | Per-frame step of the character wait command: lets the character count down its pause. |
| `__cmd_character_wait::isEnd` | `0x02131de8` | Script command 'character wait': reports finished once the scripted character has run out its current script step. |
| `__cmd_character_action_tremble::initialize` | `0x02131e0c` | Script command 'character trembles': stores how long, which direction, which mode and how fast the shaking is for the scripted character. |
| `__cmd_character_action_tremble::execute` | `0x02131e58` | Each frame of the trembling command, makes the scripted character shake. |
| `__cmd_character_action_tremble::isEnd` | `0x02131e70` | Reports the trembling command as finished when the character's script step has ended. |
| `__cmd_character_action_jump::initialize` | `0x02131e94` | Script command 'character jumps on the spot': starts a 16 frame hop from the character's current position. |
| `__cmd_character_action_jump::isEnd` | `0x02131ef4` | Reports the on the spot jump as finished when the character's script step has ended. |
| `__cmd_character_action_gaze::initialize` | `0x02131f0c` | Script command 'character gazes at the hero': works out which way the player is from the character and starts turning the character to face that way over the given number of frames. |
| `__cmd_character_action_gaze::isEnd` | `0x02131f70` | Reports the gaze turn as finished once the character has finished rotating. |
| `__cmd_fadein_character::initialize` | `0x02131f94` | Script command 'character fades in': picks one of two fade styles from the command and starts fading the character into view over the given frames. |
| `__cmd_fadein_character::isEnd` | `0x02131fc8` | Reports the fade in as finished when the character's fade has ended. |
| `__cmd_fadeout_character::initialize` | `0x02131fe0` | Script command 'character fades out': picks one of two fade styles from the command and starts fading the character away over the given frames. |
| `__cmd_fadeout_character::isEnd` | `0x02132014` | Reports the fade out as finished when the character's fade has ended. |
| `__cmd_character_effect_mark::initialize` | `0x0213202c` | Script command 'show an emotion mark over a character': stores which mark to show for the scripted character. |
| `__cmd_character_effect_mark::execute` | `0x0213206c` | Each frame of the emotion mark command, runs the rising animation of the mark above the character. |
| `__cmd_character_effect_mark::isEnd` | `0x02132084` | Reports the emotion mark command as finished when the character's script step has ended. |
| `__cmd_set_chara_rot::initialize` | `0x021320a8` | Script command 'rotate a character to an angle': turns the character to a given angle over the given frames, with flags for how to turn and how to finish. |
| `__cmd_set_chara_rot::isEnd` | `0x021320f4` | Reports the angle rotation as finished once the character's timed rotation has ended. |
| `__cmd_character_action_turn::initialize` | `0x0213210c` | Script command 'character turns to face a direction': starts a turn to the chosen compass direction over the given frames. |
| `__cmd_character_action_turn::isEnd` | `0x0213213c` | Reports the turn as finished once the character has finished rotating. |
| `__cmd_character_normal_jump::initialize` | `0x02132160` | Script command 'character jumps to a spot': starts a jump to the given map position taking the given number of frames. |
| `__cmd_character_normal_jump::isEnd` | `0x021321b0` | Reports the jump as finished when the character's script step has ended. |
| `__cmd_chara_move_line_to_player::initialize` | `0x021321c8` | Script command 'character walks in a straight line to the hero': picks a spot beside the player along one axis, stopping short by an offset, and sets up a straight walk there. The number of frames comes from the distance and a speed rate. |
| `__cmd_chara_move_line_to_player::isEnd` | `0x0213231c` | Reports the straight walk to the hero as finished when the character's script step has ended. |
| `__cmd_character_move2_player::initialize` | `0x02132340` | Script command 'character walks to the hero': sets up a walk from the character's spot to a point near the player (shifted by a direction and amount), with the number of frames worked out from the distance and a speed rate. Collision is switched off for the walk. |
| `__cmd_character_move2_player::execute` | `0x0213242c` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_move2_player::isEnd` | `0x02132430` | Reports the walk to the hero as finished when the character's script step has ended. |
| `__cmd_character_move_party::initialize` | `0x02132454` | Script command 'character walks to the party's tail': sets up a walk from the character's spot to the place just behind the last party member, over a set number of frames. Collision is switched off for the walk. |
| `__cmd_character_move_party::execute` | `0x021324f4` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_move_party::isEnd` | `0x021324f8` | Reports the walk to the party as finished when the character's script step has ended. |
| `__cmd_character_move2_party::initialize` | `0x0213251c` | Script command 'character walks to the party's tail at a speed': like the timed version, but the number of frames is worked out from the distance and a speed rate. Collision is switched off for the walk. |
| `__cmd_character_move2_party::execute` | `0x02132610` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_move2_party::isEnd` | `0x02132614` | Reports the walk to the party as finished when the character's script step has ended. |
| `__cmd_character_move_player::initialize` | `0x02132638` | Script command 'character walks to the player's spot over a set time': sets up a walk to the player's position (shifted by a direction and amount) taking the given number of frames. Collision is switched off for the walk. |
| `__cmd_character_move_player::execute` | `0x021326ec` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_move_player::isEnd` | `0x021326f0` | Reports the walk to the player as finished when the character's script step has ended. |
| `__cmd_character_rgb_anim2::initialize` | `0x02132714` | Script command 'tint a character': starts changing the character's colour tint toward the given red, green and blue amounts over the given frames, and remembers whether the script should wait for it to finish. |
| `__cmd_character_rgb_anim2::isEnd` | `0x0213275c` | Reports the colour tint as finished: at once if the script was told not to wait, otherwise when the character's colour change has ended. |
| `__cmd_charcter_3d_motion::initialize` | `0x02132784` | Script command 'play a 3D motion on a character': starts the chosen animation of the 3D character model, either once or looped depending on the flag. |
| `__cmd_charcter_3d_motion::isEnd` | `0x021327b4` | Reports whether the character's animation is still running. |
| `__cmd_character_line_move::initialize` | `0x021327d0` | Script command 'character walks along a line': moves the character along one axis, either by an amount or to an absolute spot, over the given number of frames. |
| `__cmd_character_line_move::execute` | `0x02132860` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_line_move::isEnd` | `0x02132864` | Reports the line walk as finished when the character's script step has ended. |
| `__cmd_character_line_move2::initialize` | `0x02132888` | Script command 'character walks along a line at a speed': like the timed line walk, but the number of frames is worked out from the distance and a speed rate. |
| `__cmd_character_line_move2::execute` | `0x02132950` | Does nothing each frame; the walk is carried out by the character itself. |
| `__cmd_character_line_move2::isEnd` | `0x02132954` | Reports the line walk as finished when the character's script step has ended. |
| `__cmd_dqv_02132978::initialize` | `0x02132978` | Script command that starts a special animation on a character, using two numbers from the command. Seems to be the DS model animation play command; its exact use is not confirmed. |
| `__cmd_dqv_02132978::isEnd` | `0x0213299c` | Reports that special animation as finished when the character says it is done; the plain character always says it is done. |
| `cmd_dqv_021329c0` | `0x021329c0` | Script command that moves a character to one of ten places saved with the map's flags, but only when that place is marked as in use. |
| `cmd_dqv_021329f4` | `0x021329f4` | Script command that saves the character's current spot into one of ten slots kept with the map's flags and marks the slot as in use. |
| `cmd_dqv_02132a30` | `0x02132a30` | Script command that makes two characters talk to each other: switches talking on for both of them, each pointing at the other. |
| `cmd_dqv_02132a70` | `0x02132a70` | Script command that switches one extra behaviour flag (bit 0x8000) on or off for a character; its game meaning is not identified. |
| `cmd_dqv_02132a90` | `0x02132a90` | Script command that adds an extra rectangular no walking zone to the town's collision, given by its left, right, top and bottom limits. |
| `__cmd_dqv_02132978::terminate` | `0x02132af8` | Empty end step for the special character animation command; it does nothing. |
| `__cmd_dqv_02132978::execute` | `0x02132afc` | Empty per frame step for the special character animation command; it does nothing. |
| `__cmd_charcter_3d_motion::execute` | `0x02132b00` | Empty per frame step for the 3D motion command; it does nothing. |
| `__cmd_character_rgb_anim2::terminate` | `0x02132b04` | Empty end step for the colour tint command; it does nothing. |
| `__cmd_character_rgb_anim2::execute` | `0x02132b08` | Empty per frame step for the colour tint command; it does nothing. |
| `__cmd_character_move_player::terminate` | `0x02132b0c` | Empty end step for the walk to the player command; it does nothing. |
| `__cmd_character_move2_party::terminate` | `0x02132b10` | Empty end step for the speed based walk to the party command; it does nothing. |
| `__cmd_character_move_party::terminate` | `0x02132b14` | Empty end step for the walk to the party command; it does nothing. |
| `__cmd_character_move2_player::terminate` | `0x02132b18` | Empty end step for the speed based walk to the player command; it does nothing. |
| `__cmd_chara_move_line_to_player::execute` | `0x02132b1c` | Empty per frame step for the straight walk to the hero command; it does nothing. |
| `__cmd_character_normal_jump::terminate` | `0x02132b20` | Empty end step for the jump to a spot command; it does nothing. |
| `__cmd_character_normal_jump::execute` | `0x02132b24` | Empty per frame step for the jump to a spot command; it does nothing. |
| `__cmd_character_action_turn::terminate` | `0x02132b28` | Empty end step for the turn to a direction command; it does nothing. |
| `__cmd_character_action_turn::execute` | `0x02132b2c` | Empty per frame step for the turn to a direction command; it does nothing. |
| `__cmd_set_chara_rot::terminate` | `0x02132b30` | Empty end step for the rotate to an angle command; it does nothing. |
| `__cmd_set_chara_rot::execute` | `0x02132b34` | Empty per frame step for the rotate to an angle command; it does nothing. |
| `__cmd_character_effect_mark::terminate` | `0x02132b38` | Empty end step for the emotion mark command; it does nothing. |
| `__cmd_fadeout_character::terminate` | `0x02132b3c` | Empty end step for the character fade out command; it does nothing. |
| `__cmd_fadeout_character::execute` | `0x02132b40` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_fadein_character::terminate` | `0x02132b44` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_fadein_character::execute` | `0x02132b48` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_character_action_gaze::terminate` | `0x02132b4c` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_action_gaze::execute` | `0x02132b50` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_character_action_jump::terminate` | `0x02132b54` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_action_jump::execute` | `0x02132b58` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_character_action_tremble::terminate` | `0x02132b5c` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_wait::terminate` | `0x02132b60` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_move2_to::terminate` | `0x02132b64` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_move_to::terminate` | `0x02132b68` | Empty clean-up step: this event script command has nothing to undo when it finishes. |
| `__cmd_character_move_to::~__cmd_character_move_to` | `0x02132b6c` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_move2_to::~__cmd_character_move2_to` | `0x02132b70` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_wait::~__cmd_character_wait` | `0x02132b74` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_action_tremble::~__cmd_character_action_tremble` | `0x02132b78` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_action_jump::~__cmd_character_action_jump` | `0x02132b7c` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_action_gaze::~__cmd_character_action_gaze` | `0x02132b80` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_fadein_character::~__cmd_fadein_character` | `0x02132b84` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_fadeout_character::~__cmd_fadeout_character` | `0x02132b88` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_effect_mark::~__cmd_character_effect_mark` | `0x02132b8c` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_set_chara_rot::~__cmd_set_chara_rot` | `0x02132b90` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_action_turn::~__cmd_character_action_turn` | `0x02132b94` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_normal_jump::~__cmd_character_normal_jump` | `0x02132b98` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_chara_move_line_to_player::~__cmd_chara_move_line_to_player` | `0x02132b9c` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_move2_player::~__cmd_character_move2_player` | `0x02132ba0` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_move_party::~__cmd_character_move_party` | `0x02132ba4` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_move2_party::~__cmd_character_move2_party` | `0x02132ba8` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_move_player::~__cmd_character_move_player` | `0x02132bac` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_rgb_anim2::~__cmd_character_rgb_anim2` | `0x02132bb0` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_charcter_3d_motion::~__cmd_charcter_3d_motion` | `0x02132bb4` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_line_move::~__cmd_character_line_move` | `0x02132bb8` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_character_line_move2::~__cmd_character_line_move2` | `0x02132bbc` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__cmd_dqv_02132978::~__cmd_dqv_02132978` | `0x02132bc0` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__sinit_ov001_0214f514` | `0x0214f514` | Static initializer that runs at load time and builds the town event script command objects of this file (the character fade, gaze, jump, tremble, wait and move commands), giving each its method table so the script engine can call them. |

### `src/ov001/Commands/TownCommand_02148e8c.cpp`

| Function | Address | What it does |
|---|---|---|
| `__cmd_riseup_move::initialize` | `0x02148e8c` | Starts the rise-up move command: reads a start position, an end position, an item and a frame count from the script and asks the rise-up manager to animate that item floating between the two points. |
| `__cmd_riseup_move::isEnd` | `0x02148f00` | Tells the script engine whether the rise-up animation started by this command has finished. |
| `__cmd_riseup_move::execute` | `0x02148f10` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_riseup_move::~__cmd_riseup_move` | `0x02148f14` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__sinit_ov001_0214fcfc` | `0x0214fcfc` | Static initializer that builds the rise-up move command object at load time and gives it its method table. |

### `src/ov001/Commands/TownCommand_02148f18.cpp`

| Function | Address | What it does |
|---|---|---|
| `__cmd_set_camera_target_chara_frame::initialize` | `0x02148f18` | Starts the camera command that follows a character: looks up the named character's position and begins moving the town camera to it over the given number of frames. |
| `__cmd_set_camera_target_chara_frame::isEnd` | `0x02148f64` | Tells the script engine whether the camera has arrived at the character; once it has, the camera is set to keep following that character and the command ends. |
| `__cmd_set_camera_target_chara_frame::execute` | `0x02148f94` | Empty per-frame step: this event script command does all its work elsewhere (setup and end check), so there is nothing to do each frame. |
| `__cmd_set_camera_target_chara_frame::~__cmd_set_camera_target_chara_frame` | `0x02148f98` | Empty destructor of this event script command object; it owns nothing that needs freeing. |
| `__sinit_ov001_0214fd24` | `0x0214fd24` | Static initializer that builds the follow-character camera command object at load time and gives it its method table. |

### `src/ov001/Commands/TownCommand_02148f9c.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_map_animation_a` | `0x02148f9c` | Script command that starts an animation on a map object (the object and animation number come from the script) and finishes at once. |
| `cmd_set_map_collision` | `0x02148fb4` | Script command that turns a map object's collision on or off: when set to 1 the object stops blocking movement, otherwise it blocks again and is registered in the collision list. |
| `unkfunc_dqv_02148ff8` | `0x02148ff8` | Script command that sets how a door behaves, from a mode number: modes 1 and 4-8 give a door that will not open and shows a particular message, 2 opens on an event, 3 is locked, anything else needs a key. |
| `cmd_set_floor_map_object` | `0x02149084` | Script command that places an extra floor map object at a position given in the script. |
| `cmd_furniture_move_request` | `0x021490c8` | Script command that asks a piece of furniture to slide to a new spot (an offset from where it is now); the number of frames is worked out from the distance and a speed factor, defaulting to normal speed. |
| `unkfunc_dqv_02149158` | `0x02149158` | Script condition that checks a treasure chest: true when the chest's open or closed state matches what the script expects (the first three states count as open, the last three as closed). |
| `cmd_set_furniture_position` | `0x02149198` | Script command that instantly moves a piece of furniture (a map object) to a position given in the script. |
| `cmd_furniture_fadeout` | `0x021491c4` | Script command that starts a fade-out on a piece of furniture, passing four values from the script to the furniture controller. |
| `cmd_set_map_texture` | `0x021491e4` | Script command that switches the map's texture effect between two types (0 or 1). |
| `cmd_map_texture` | `0x0214920c` | Script command that turns the map's texture effect on or off. |
| `unkfunc_dqv_02149220` | `0x02149220` | Script command that locks or unlocks the town camera, using the value from the script. |
| `__cmd_map_animation_b::initialize` | `0x02149234` | Starts a map animation command: begins the animation on the target map object and remembers the object so the command can wait for it. |
| `__cmd_map_animation_b::isEnd` | `0x02149250` | Tells the script engine whether the map object's animation has finished. |
| `__cmd_furniture_move::initialize` | `0x0214926c` | Starts a furniture move command: sets a piece of furniture sliding by an offset from where it is over a set number of frames, and remembers the move so it can be waited on. |
| `__cmd_furniture_move::isEnd` | `0x021492d0` | Tells the script engine whether the furniture move has finished, and cleans the move up once it has. |
| `__cmd_furniture_move2::initialize` | `0x021492f4` | Starts a furniture move whose length is set by a speed factor rather than a frame count: the frames are worked out from the distance, with normal speed used when no factor is given. |
| `__cmd_furniture_move2::isEnd` | `0x02149394` | Tells the script engine whether the speed-based furniture move has finished, and cleans it up once it has. |
| `__cmd_dqv_021493b8::initialize` | `0x021493b8` | Starts a furniture turn command: converts the three rotation values from degrees to the game's angle units and sets a piece of furniture rotating over the given frames. |
| `__cmd_dqv_021493b8::isEnd` | `0x02149428` | Tells the script engine whether the furniture rotation has finished, and cleans it up once it has. |
| `__cmd_dqv_0214944c::initialize` | `0x0214944c` | Starts a group move command: slides a whole group of furniture by the given offset over the given frames and remembers the move so it can be waited on. |
| `__cmd_dqv_0214944c::isEnd` | `0x02149488` | Tells the script engine whether the group move has finished, and cleans it up once it has. |
| `__cmd_dqv_021494ac::initialize` | `0x021494ac` | Starts a group rotation command: converts the rotation values from degrees to angle units and turns a whole group of furniture over the given frames. |
| `__cmd_dqv_021494ac::isEnd` | `0x02149518` | Tells the script engine whether the group rotation has finished, and cleans it up once it has. |
| `__cmd_furniture_open::initialize` | `0x0214953c` | Starts a furniture open command (for example a chest or cupboard): forces the furniture manager to open the target object and remembers which one. |
| `__cmd_furniture_open::isEnd` | `0x02149564` | Tells the script engine whether the furniture opening has finished; for two particular object kinds it also clears the player's current search target so the player does not search it again. |
| `__cmd_dqv_021495d0::initialize` | `0x021495d0` | Starts a mask close command: saves the frame count and a centre position, then sets up a dark mask with a hole around that point (hole size from the script, starting visible) for a closing-in screen effect. |
| `__cmd_dqv_021495d0::isEnd` | `0x02149618` | Each frame of the darkness mask closing on a point in a cutscene: fades the mask's strength up over the set number of frames, and reports when it has finished. |
| `__cmd_dqv_02149660::initialize` | `0x02149660` | Starts the cutscene command that opens the darkness mask: stores the length and the starting and final sizes of the mask's holes and sets the holes to the starting size. |
| `__cmd_dqv_02149660::isEnd` | `0x02149680` | Each frame of the mask opening: grows the holes from the starting to the final size and fades the mask out, then clears the mask and reports finished at the end. |
| `unkfunc_dqv_021496e0` | `0x021496e0` | Script command that makes an event item usable on the map: puts away any item already shown, then sets up the one named by the script. |
| `unkfunc_dqv_02149704` | `0x02149704` | Script command that passes one value from the script to the same event item handler as the previous command; what it does with it is not identified. |
| `unkfunc_dqv_02149718` | `0x02149718` | Script command that resets the sliding block puzzle in the town. |
| `unkfunc_dqv_0214972c` | `0x0214972c` | Script command that sets the sliding block puzzle up. |
| `unkfunc_dqv_02149740` | `0x02149740` | Script command that turns a map object (such as a person or statue) around to face the player, working out the angle from the two positions on the ground. |
| `unkfunc_dqv_021497a8` | `0x021497a8` | Script test that is true when the sugoroku board game's current state matches the one the script asks about (states 1 to 6 map to the script's 0 to 5). |
| `unkfunc_dqv_02149810` | `0x02149810` | Script command for the mine cart rails: hands six values from the script to the cart track, which seems to set up a switch and the pair of tracks it joins. |
| `unkfunc_dqv_02149840` | `0x02149840` | Script command that passes one value to the cart track code, which seems to set the pairs of tracks for an object thrown. |
| `unkfunc_dqv_0214985c` | `0x0214985c` | Script command that changes a piece of walkable floor or wall by its surface number: it can be erased or put back, or a marked one restored, depending on the script's flags. |
| `unkfunc_dqv_021498b0` | `0x021498b0` | Script test that is true when the map object the player is facing or standing on matches the uid (or range of uids) the script names, and, unless told otherwise, only when it is a different object from last time. |
| `unkfunc_dqv_02149954` | `0x02149954` | Script command that sets which range of map objects the player's talk or search action accepts, and if the player is already searching one in that range it ends any party conversation and reports true. |
| `unkfunc_dqv_021499ac` | `0x021499ac` | Script test that is true when the floor surface the player is touching is the one the script names, optionally only when it has just changed. |
| `DqvTownUnk0216bbfc::initialize` | `0x02149a34` | Starts a command that slides one map object (found by its uid, such as a block in the sliding puzzle) a step in a given direction at a given speed. |
| `DqvTownUnk0216bbfc::execute` | `0x02149a84` | Each frame, moves the sliding map object that is currently on the move, if there is one. |
| `DqvTownUnk0216bbfc::isEnd` | `0x02149a9c` | Reports whether the current sliding map object has stopped, and if so frees the command for the next slide. |
| `DqvTownUnk0216bbfc::add` | `0x02149ab8` | Adds one more map object to the list of slidable objects, from a fixed pool of slots, with its uid, a flag and its cell size. |
| `unkfunc_dqv_02149afc` | `0x02149afc` | Script command that registers a map object as slidable (uid, flag and cell size) for the slide command. |
| `unkfunc_dqv_02149b2c` | `0x02149b2c` | Script command that puts the raft where the party stands: it saves the party's position and facing, and sets an extra link into the town. |
| `unkfunc_dqv_02149b80` | `0x02149b80` | Script command that moves a map object's collision area by an offset, so the invisible walls follow where it was moved. |
| `unkfunc_dqv_02149bb0` | `0x02149bb0` | Script command that makes a placed character on the map follow a map object, at an offset and with a facing, from the script's values. |
| `unkfunc_dqv_02149bec` | `0x02149bec` | Script command for the cart ride: looks up two carts by their numbers and moves the second one on, with a third script value; seems to be the cart following the first. |
| `unkfunc_dqv_02149c30` | `0x02149c30` | Script test that is true when the cart has stopped moving. |
| `unkfunc_dqv_02149c4c` | `0x02149c4c` | Script command that puts a cart at a position on the map and moves its map object there too. |
| `unkfunc_dqv_02149c90` | `0x02149c90` | Sets a flag in the party information to 1; the purpose is not identified. |
| `unkfunc_dqv_02149c9c` | `0x02149c9c` | Script command that stores a value on the cart ride state, which seems to record that a cart has passed. |
| `unkfunc_dqv_02149cb0` | `0x02149cb0` | Script command that passes one value from the script to the player manager; the purpose is not identified. |
| `unkfunc_dqv_02149cc4` | `0x02149cc4` | Script command that puts the ship on a map at a position, facing an angle given in degrees. |
| `DqvTownUnk0216bbfc::terminate` | `0x02149d14` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_02149660::terminate` | `0x02149d18` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_02149660::execute` | `0x02149d1c` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_021495d0::terminate` | `0x02149d20` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_021495d0::execute` | `0x02149d24` | Empty function: this script command has nothing to do here. |
| `__cmd_furniture_open::terminate` | `0x02149d28` | Empty function: this script command has nothing to do here. |
| `__cmd_furniture_open::execute` | `0x02149d2c` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_021494ac::terminate` | `0x02149d30` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_0214944c::terminate` | `0x02149d34` | Empty function: this script command has nothing to do here. |
| `__cmd_dqv_021493b8::terminate` | `0x02149d38` | Empty function: this script command has nothing to do here. |
| `__cmd_furniture_move2::terminate` | `0x02149d3c` | Empty function: this script command has nothing to do here. |
| `__cmd_furniture_move::terminate` | `0x02149d40` | Empty function: this script command has nothing to do here. |
| `__cmd_map_animation_b::terminate` | `0x02149d44` | Empty function: this script command has nothing to do here. |
| `__cmd_map_animation_b::execute` | `0x02149d48` | Empty function: this script command has nothing to do here. |
| `__cmd_map_animation_b::~__cmd_map_animation_b` | `0x02149d4c` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_furniture_move::~__cmd_furniture_move` | `0x02149d50` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_furniture_move2::~__cmd_furniture_move2` | `0x02149d54` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_dqv_021493b8::~__cmd_dqv_021493b8` | `0x02149d58` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_dqv_0214944c::~__cmd_dqv_0214944c` | `0x02149d5c` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_dqv_021494ac::~__cmd_dqv_021494ac` | `0x02149d60` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_furniture_open::~__cmd_furniture_open` | `0x02149d64` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_dqv_021495d0::~__cmd_dqv_021495d0` | `0x02149d68` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__cmd_dqv_02149660::~__cmd_dqv_02149660` | `0x02149d6c` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `DqvTownUnk0216bbfc::~DqvTownUnk0216bbfc` | `0x02149d70` | Empty destructor: nothing to clean up when this script command is destroyed. |
| `__sinit_ov001_0214fd4c` | `0x0214fd4c` | Start-up code for this file: builds the ten script command objects (map animation, furniture moves, furniture open, the darkness mask commands) and the list of slidable map objects before the game runs. |

### `src/ov001/Commands/TownCommand_02149d74.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_set_player_position` | `0x02149d74` | Script command that places the player at a position on the map, moves the party to the front there, and moves the raft too if the player is on it. |
| `cmd_set_player_direction` | `0x02149dcc` | Script command that turns the player to face a direction given as a direction number. |
| `cmd_player_action_stepping` | `0x02149de4` | Script command that makes the player's character walk on the spot and stops any wriggling. |
| `cmd_player_action_still` | `0x02149e04` | Script command that makes the player's character stand still and stops any wriggling. |
| `unkfunc_dqv_02149e24` | `0x02149e24` | Script command that keeps the party's places for the current map, so they can be restored later. |
| `unkfunc_dqv_02149e44` | `0x02149e44` | Script command about the hero's equipment: with 0 it remembers what he wears and throws away the rest of his items into the party's sack; otherwise it gives the remembered equipment back. |
| `cmd_player_action_wriggle` | `0x02149f70` | Script command that makes the player's character wriggle (a one-time animation). |
| `cmd_set_player_sleep` | `0x02149f90` | Script command that puts the player to sleep or wakes him, as the script says. |
| `unkfunc_dqv_02149fa4` | `0x02149fa4` | Script command that makes a placed character on the map join the party: adds the member (or a stored one), optionally in a given walking place, then refreshes the party and hides the character. |
| `unkfunc_dqv_0214a088` | `0x0214a088` | Script command that makes a party member leave the party: the placed character shows where the member stood, with its collision on, and the member is removed from the party. |
| `cmd_player_action_not_change_direction` | `0x0214a170` | Script command that locks or unlocks the player's turning, so he keeps his facing while walking. |
| `cmd_player_set_coll` | `0x0214a184` | Script command that sets the player's collision bits, with two script flags for the two bits. |
| `cmd_set_party_mark` | `0x0214a1b0` | Script command that shows the rise-up mark (an icon over a party member) for the party. |
| `unkfunc_dqv_0214a1c4` | `0x0214a1c4` | Script command that places the wagon and the carriage in the walking party. |
| `cmd_is_player_direction` | `0x0214a1d4` | Script test that is true when the player is facing the direction the script names. |
| `__cmd_player_move_to::initialize` | `0x0214a1ec` | Script command that walks the hero from the current spot to a target position over a set number of frames. The target can be given as an absolute position or as an offset from where the hero stands. |
| `__cmd_player_move_to::isEnd` | `0x0214a264` | Tells the script that the hero's walk-to-position command is finished once the hero has stopped moving. |
| `__cmd_player_move2_to::initialize` | `0x0214a27c` | Script command that walks the hero to a target position at a speed (a rate scaled from the default walking speed) instead of a fixed frame count. The target can be absolute or relative to the hero. |
| `__cmd_player_move2_to::isEnd` | `0x0214a2fc` | Tells the script that the speed-based walk-to-position command is finished once the hero has stopped moving. |
| `__cmd_player_rot::initialize` | `0x0214a314` | Script command that turns the hero to face a given angle over a number of frames. A flag decides whether the script waits for the turn to finish. |
| `__cmd_player_rot::isEnd` | `0x0214a354` | Tells the script the turn command is finished: at once if it was told not to wait, otherwise when the hero has stopped turning. |
| `__cmd_dqv_0214a378::initialize` | `0x0214a378` | Script command that makes the hero show a small icon (an emotion-style mark) rising above his head, using the icon number from the script. |
| `__cmd_dqv_0214a378::isEnd` | `0x0214a388` | Tells the script the icon command is finished when the hero's rising icon has ended. |
| `__cmd_player_move_jump::initialize` | `0x0214a394` | Script command that makes the hero jump to a target position over a set number of frames. |
| `__cmd_player_move_jump::isEnd` | `0x0214a3bc` | Tells the script that the hero's jump command is finished once the hero has stopped moving. |
| `__cmd_player_move2_jump::initialize` | `0x0214a3d4` | Script command that makes the hero jump to a target position at a speed rather than a fixed frame count. It works out how many frames the jump takes from the distance and the speed. |
| `__cmd_player_move2_jump::isEnd` | `0x0214a450` | Tells the script that the speed-based jump command is finished once the hero has stopped moving. |
| `__cmd_player_line_move::initialize` | `0x0214a468` | Script command that moves the hero in a straight line along one axis (for example only sideways), either by an amount or to an absolute value, over a set number of frames. |
| `__cmd_player_line_move::execute` | `0x0214a4b8` | Per-frame step of the straight-line move command; does nothing because the hero's movement is driven elsewhere. |
| `__cmd_player_line_move::isEnd` | `0x0214a4bc` | Tells the script that the straight-line move command is finished once the hero has stopped moving. |
| `__cmd_player_line_move2::initialize` | `0x0214a4d4` | Script command that moves the hero in a straight line along one axis at a given speed rather than a frame count. |
| `__cmd_player_line_move2::execute` | `0x0214a534` | Per-frame step of the speed-based straight-line move command; does nothing. |
| `__cmd_player_line_move2::isEnd` | `0x0214a538` | Tells the script that the speed-based straight-line move command is finished once the hero has stopped moving. |
| `__cmd_player_wait::initialize` | `0x0214a550` | Starts the hero wait command: clears the counter and remembers how many frames to wait. |
| `__cmd_player_wait::execute` | `0x0214a55c` | Per-frame step of the wait command; counts one more frame. |
| `__cmd_player_wait::isEnd` | `0x0214a564` | Tells the script the wait is over once the counted frames reach the requested number. |
| `__cmd_set_party_order::initialize` | `0x0214a574` | Script command that puts a chosen party member at the front of the walking line and lines up the others behind in their old order. If that changes the order it reorders the party, rebuilds the followers and starts them moving into the new places. |
| `__cmd_set_party_order::isEnd` | `0x0214a620` | Tells the script the reorder command is finished: at once if the order did not change, otherwise when the followers have finished moving into place. |
| `__cmd_dqv_0214a644::initialize` | `0x0214a644` | Script command that makes the party followers start moving to follow the hero. |
| `__cmd_dqv_0214a644::isEnd` | `0x0214a654` | Tells the script the follow command is finished once the followers are no longer in their starting move. |
| `__cmd_party_move2_formation::initialize` | `0x0214a66c` | Script command that moves the party into a formation (a chosen facing for the line and for each character) at a speed scaled from the default walking speed. |
| `__cmd_party_move2_formation::execute` | `0x0214a6a4` | Per-frame step of the formation command; does nothing. |
| `__cmd_party_move2_formation::isEnd` | `0x0214a6a8` | Tells the script that the formation command is finished once the party has settled into its formation. |
| `__cmd_dqv_0214a6c8::initialize` | `0x0214a6c8` | Script command for the raft: mode 0 makes the hero get on the raft, mode 1 makes him get off at a given position. It sets the raft's state and flags the forced raft ride. |
| `__cmd_dqv_0214a6c8::execute` | `0x0214a738` | Per-frame step of the raft command; does nothing. |
| `__cmd_dqv_0214a6c8::isEnd` | `0x0214a73c` | Tells the script the raft command is finished once the raft action's state has returned to idle. |
| `unkfunc_dqv_0214a758` | `0x0214a758` | Script function that turns on or off one of the hero's collision flags (bit 4) depending on whether the first script value is 1. Always reports success. |
| `unkfunc_dqv_0214a788` | `0x0214a788` | Script function that moves the hero relative to a map object, using an offset from the script and the object's ID, then reports success. |
| `__cmd_dqv_0214a7b4::initialize` | `0x0214a7b4` | Script command that makes one party member jump on the spot. The member is found from the script's character number and ignored if not in the party. |
| `__cmd_dqv_0214a7b4::execute` | `0x0214a7e0` | Per-frame step of the party member jump command; does nothing. |
| `__cmd_dqv_0214a7b4::isEnd` | `0x0214a7e4` | Tells the script the party member jump command is finished once the party's current move type is no longer the jump type. |
| `__cmd_dqv_0214a7b4::terminate` | `0x0214a800` | Empty clean-up step of the party member jump command; does nothing. |
| `__cmd_dqv_0214a6c8::terminate` | `0x0214a804` | Empty clean-up step of the raft command; does nothing. |
| `__cmd_party_move2_formation::terminate` | `0x0214a808` | Empty clean-up step of the party formation command; does nothing. |
| `__cmd_dqv_0214a644::terminate` | `0x0214a80c` | Empty clean-up step of the follow command; does nothing. |
| `__cmd_dqv_0214a644::execute` | `0x0214a810` | Empty per-frame step of the follow command; does nothing. |
| `__cmd_set_party_order::terminate` | `0x0214a814` | Empty clean-up step of the party order command; does nothing. |
| `__cmd_set_party_order::execute` | `0x0214a818` | Empty per-frame step of the party order command; does nothing. |
| `__cmd_player_move2_jump::terminate` | `0x0214a81c` | Empty clean-up step of the speed-based jump command; does nothing. |
| `__cmd_player_move2_jump::execute` | `0x0214a820` | Empty per-frame step of the speed-based jump command; does nothing. |
| `__cmd_player_move_jump::terminate` | `0x0214a824` | Empty clean-up step of the jump command; does nothing. |
| `__cmd_player_move_jump::execute` | `0x0214a828` | Empty per-frame step of the jump command; does nothing. |
| `__cmd_dqv_0214a378::execute` | `0x0214a82c` | Empty per-frame step of the rising icon command; does nothing. |
| `__cmd_player_rot::terminate` | `0x0214a830` | Empty clean-up step of the hero turn command; does nothing. |
| `__cmd_player_rot::execute` | `0x0214a834` | Empty per-frame step of the hero turn command; does nothing. |
| `__cmd_player_wait::terminate` | `0x0214a838` | Empty clean-up step of the wait command; does nothing. |
| `__cmd_player_move2_to::terminate` | `0x0214a83c` | Empty clean-up step of the speed-based walk-to-position command; does nothing. |
| `__cmd_player_move2_to::execute` | `0x0214a840` | Empty per-frame step of the speed-based walk-to-position command; does nothing. |
| `__cmd_player_move_to::terminate` | `0x0214a844` | Empty clean-up step of the walk-to-position command; does nothing. |
| `__cmd_player_move_to::execute` | `0x0214a848` | Empty per-frame step of the walk-to-position command; does nothing. |
| `__cmd_player_move_to::~__cmd_player_move_to` | `0x0214a84c` | Empty destructor (clean-up when the object is deleted) for the walk-to-position command. |
| `__cmd_player_move2_to::~__cmd_player_move2_to` | `0x0214a850` | Empty destructor for the speed-based walk-to-position command. |
| `__cmd_player_rot::~__cmd_player_rot` | `0x0214a854` | Empty destructor for the hero turn command. |
| `__cmd_dqv_0214a378::~__cmd_dqv_0214a378` | `0x0214a858` | Empty destructor for the rising icon command. |
| `__cmd_player_move_jump::~__cmd_player_move_jump` | `0x0214a85c` | Empty destructor for the jump command. |
| `__cmd_player_move2_jump::~__cmd_player_move2_jump` | `0x0214a860` | Empty destructor for the speed-based jump command. |
| `__cmd_player_line_move::~__cmd_player_line_move` | `0x0214a864` | Empty destructor for the straight-line move command. |
| `__cmd_player_line_move2::~__cmd_player_line_move2` | `0x0214a868` | Empty destructor for the speed-based straight-line move command. |
| `__cmd_player_wait::~__cmd_player_wait` | `0x0214a86c` | Empty destructor for the wait command. |
| `__cmd_set_party_order::~__cmd_set_party_order` | `0x0214a870` | Empty destructor for the party order command. |
| `__cmd_dqv_0214a644::~__cmd_dqv_0214a644` | `0x0214a874` | Empty destructor for the follow command. |
| `__cmd_party_move2_formation::~__cmd_party_move2_formation` | `0x0214a878` | Empty destructor for the party formation command. |
| `__cmd_dqv_0214a6c8::~__cmd_dqv_0214a6c8` | `0x0214a87c` | Empty destructor for the raft command. |
| `__cmd_dqv_0214a7b4::~__cmd_dqv_0214a7b4` | `0x0214a880` | Empty destructor for the party member jump command. |
| `__sinit_ov001_0214fea4` | `0x0214fea4` | Compiler-generated start-up code for this file; it seems to set up the file's static objects before the game uses them. Source body not found, so this is only a reading from the name. |

### `src/ov001/Commands/TownCommand_0214a884.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmd_is_speaked` | `0x0214a884` | Script check used by town events: tells whether the player has just talked to the character this script belongs to. If so it sets that character's voice for the talk sounds, resets the party's chatter state and answers yes. |
| `__cmd_speak_to_player_self_closing::initialize` | `0x0214a8c8` | Starts a talk window where a character speaks one message to the player and the window closes by itself. Turns the character to face the player, picks the voice, opens the message, remembers how many frames to wait, and locks the player's movement meanwhile. |
| `__cmd_speak_to_player_self_closing::execute` | `0x0214a954` | Each frame while the self-closing talk window is up, counts one more frame. |
| `__cmd_speak_to_player_self_closing::isEnd` | `0x0214a95c` | Tells the script whether the self-closing talk window is finished: when the player confirms or cancels it, or the frame limit runs out. Then it closes the window and unlocks the player. |
| `__cmd_speak_to_player::initialize` | `0x0214a994` | Starts the plain talk command (same steps as the self-closing one): faces the character toward the player, sets the voice, opens and fills the message window, and locks the player's movement. |
| `__cmd_speak_to_player::isEnd` | `0x0214aa10` | Tells the script whether the plain talk window is done; it is the same check as the self-closing talk command, so the two share the code. |
| `__cmd_speak_to_player2::initialize` | `0x0214aa14` | Starts a talk command that can show up to 8 messages in a row in the town's window system. Faces the character toward the player, sets the voice and the talk sound for the message count, and queues each message. |
| `__cmd_speak_to_player2::isEnd` | `0x0214aad4` | The multi-message talk command reports itself finished at once; the window system carries on the display. |
| `unkfunc_dqv_0214aad8` | `0x0214aad8` | Script command that sets one flag in a global game data block and reports done; the flag's purpose is not identified. |
| `__cmd_dqv_0214aae4::initialize` | `0x0214aae4` | Starts a variant of the talk command by simply running the plain talk command's start-up. |
| `__cmd_dqv_0214aae4::isEnd` | `0x0214aaf4` | This talk variant is finished when the town window system has no message pending and is no longer open. |
| `__cmd_dqv_0214ab18::initialize` | `0x0214ab18` | Starts a variant of the multi-message talk command by running that command's start-up. |
| `__cmd_dqv_0214ab18::isEnd` | `0x0214ab28` | This multi-message talk variant is finished when the town window system has no message pending and is no longer open. |
| `__cmd_menu_shop::initialize` | `0x0214ab4c` | Script command that opens a shop. Remembers which shop, turns the shopkeeper toward the player (in one chapter), tells the shop menu which kind to open, starts it, and notes the character involved. |
| `__cmd_menu_shop::isEnd` | `0x0214ab9c` | The shop command is finished when the menu system has reached its finished state. |
| `__cmd_menu_event_imuru::initialize` | `0x0214abb0` | Script command that opens an inn style menu for a special event. Remembers the event type and index from the script, turns the character toward the player, and starts the menu in its special inn mode. |
| `__cmd_menu_event_imuru::isEnd` | `0x0214abf0` | When the inn event menu is finished, records the player's answer: depending on the event type, it sets or clears one entry in one of three flag lists, so the game remembers what was chosen. |
| `__cmd_dqv_0214ac74::initialize` | `0x0214ac74` | Script command that starts a special menu tied to a passing in the street (a meeting of two parties, seems to be). Picks one of two modes from the script's value, opens the menu and notes the character involved. |
| `__cmd_dqv_0214ac74::isEnd` | `0x0214aca4` | The street meeting menu command is finished when the menu system has reached its finished state. |
| `__cmd_dqv_0214acb8::initialize` | `0x0214acb8` | Script command that starts another menu from the materiel menu system. Stores a value from the script in a global block, sets a title flag and opens the menu. |
| `__cmd_dqv_0214acb8::isEnd` | `0x0214acdc` | The menu command is finished when the menu system has reached its finished state. |
| `__cmd_dqv_0214acb8::terminate` | `0x0214acf0` | Does nothing; the menu command needs no clean-up when it ends. |
| `__cmd_dqv_0214acb8::execute` | `0x0214acf4` | Does nothing; the menu command needs no per-frame work. |
| `__cmd_dqv_0214ac74::terminate` | `0x0214acf8` | Does nothing; the street meeting menu command needs no clean-up when it ends. |
| `__cmd_dqv_0214ac74::execute` | `0x0214acfc` | Does nothing; the street meeting menu command needs no per-frame work. |
| `__cmd_menu_event_imuru::terminate` | `0x0214ad00` | Does nothing; the inn event menu command needs no clean-up when it ends. |
| `__cmd_menu_event_imuru::execute` | `0x0214ad04` | Does nothing; the inn event menu command needs no per-frame work. |
| `__cmd_menu_shop::terminate` | `0x0214ad08` | Does nothing; the shop command needs no clean-up when it ends. |
| `__cmd_menu_shop::execute` | `0x0214ad0c` | Does nothing; the shop command needs no per-frame work. |
| `__cmd_dqv_0214ab18::execute` | `0x0214ad10` | Does nothing; this talk variant needs no per-frame work. |
| `__cmd_dqv_0214aae4::execute` | `0x0214ad14` | Does nothing; this talk variant needs no per-frame work. |
| `__cmd_speak_to_player2::execute` | `0x0214ad18` | Does nothing; the multi-message talk command needs no per-frame work. |
| `__cmd_speak_to_player::execute` | `0x0214ad1c` | Per-frame step of the plain talk command: counts one more frame (shared with the self-closing talk command). |
| `__cmd_speak_to_player_self_closing::~__cmd_speak_to_player_self_closing` | `0x0214ad20` | Empty destructor of the self-closing talk command object. |
| `__cmd_speak_to_player::~__cmd_speak_to_player` | `0x0214ad24` | Empty destructor of the plain talk command object. |
| `__cmd_speak_to_player2::~__cmd_speak_to_player2` | `0x0214ad28` | Empty destructor of the multi-message talk command object. |
| `__cmd_dqv_0214aae4::~__cmd_dqv_0214aae4` | `0x0214ad2c` | Empty destructor of a talk variant command object. |
| `__cmd_dqv_0214ab18::~__cmd_dqv_0214ab18` | `0x0214ad30` | Empty destructor of a multi-message talk variant command object. |
| `__cmd_menu_shop::~__cmd_menu_shop` | `0x0214ad34` | Empty destructor of the shop command object. |
| `__cmd_menu_event_imuru::~__cmd_menu_event_imuru` | `0x0214ad38` | Empty destructor of the inn event menu command object. |
| `__cmd_dqv_0214ac74::~__cmd_dqv_0214ac74` | `0x0214ad3c` | Empty destructor of the street meeting menu command object. |
| `__cmd_dqv_0214acb8::~__cmd_dqv_0214acb8` | `0x0214ad40` | Empty destructor of the menu command object. |
| `__sinit_ov001_0215006c` | `0x0215006c` | Static start-up code for this file; it seems to build the global command objects (talk, shop, menu commands) once when the overlay is loaded. |
