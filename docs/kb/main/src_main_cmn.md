# main: The main program: src/main/cmn

[Back to the modules](../README.md)

### `src/main/cmn/ActionBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::MoveBase::setup` | `0x0201426c` | Clears a movement helper so it has no move or turn under way: all frame counts, counters, flags and the move type go back to zero. |
| `cmn::MoveBase::execMove` | `0x02014290` | Applies the helper's current kind of movement (straight, vibrate, shake, jump, add, direction or counted move) to a position for this frame. |
| `cmn::MoveBase::execRot` | `0x020142e0` | Applies the helper's current turn to a rotation for this frame. |
| `cmn::MoveBase::moveUpdate` | `0x020142e8` | Advances the current kind of movement by one frame and returns whether it has finished; with no movement it returns 0. |
| `cmn::MoveBase::rotUpdate` | `0x0201433c` | Advances the turn by one frame and returns whether it has finished. |
| `cmn::MoveBase::isEnd` | `0x02014344` | Tells whether both the move and the turn of this helper are finished. |
| `cmn::MoveBase::setActionMove` | `0x02014370` | Starts a straight move of an object from a start position to a target position. |
| `cmn::MoveBase::setActionRot` | `0x020143a4` | Starts a straight turn of an object from a start rotation to a target rotation. |
| `cmn::MoveBase::setMoveSpeed` | `0x020143e0` | Chooses how long a move takes from a speed: divides the distance to the target by the speed to get a frame count, then spreads the move over those frames. |
| `cmn::MoveBase::setMoveFrame` | `0x02014430` | Sets how many frames the move takes and works out the distance covered each frame. |
| `cmn::MoveBase::setRotFrame` | `0x02014468` | Sets how many frames the turn takes and works out how far to rotate each frame on each axis, using setRot to pick the direction. |
| `cmn::MoveBase::setRot` | `0x020144e0` | Picks the direction of a turn for one axis: type 1 forces the turn one way round, type 2 the other, anything else leaves it as the shortest difference. |
| `cmn::MoveBase::simpleMove` | `0x02014524` | Per frame work of the straight move: places the object part of the way from start to target, and snaps it onto the target at the end. |
| `cmn::MoveBase::simpleRot` | `0x020145d4` | Per frame work of the straight turn: blends the rotation from start toward target over the turn's frames, and snaps to the target at the end. |
| `cmn::MoveBase::setSimpleRot` | `0x02014664` | Starts a turn that keeps adding the same rotation every frame for a number of frames, working out the final rotation from that. |
| `cmn::MoveBase::setRotSpeedY` | `0x020146e0` | Starts a turn around the vertical axis at a given speed, working out how many frames it takes from the angle to cover. |
| `status::BaseActionStatus::abs` | `0x02014740` | Returns the absolute value of a small number (drops the minus sign). |
| `cmn::MoveBase::simpleMoveUpdate` | `0x0201474c` | Counts the straight move forward one frame; returns 1 when it has run past its last frame, or 1 at once if no move is active. |
| `cmn::MoveBase::simpleRotUpdata` | `0x0201478c` | Counts the straight turn forward one frame; returns 1 when it has run past its last frame, or 1 at once if no turn is active. |
| `cmn::MoveBase::setVibMotion` | `0x020147d0` | Starts a vibrating wobble of an object (for example a shaking hit), with a size taken from start and target, a ramp up time, a ramp down time and a total length. |
| `cmn::MoveBase::moveVibMotion` | `0x02014854` | Per frame work of the wobble: swings the object back and forth in a pattern that fades in at the start and out at the end, and puts it back where it began when the wobble finishes. |
| `cmn::MoveBase::updateVibMotion` | `0x0201493c` | Counts the wobble forward one frame and returns 1 when it is finished. |
| `cmn::MoveBase::setRandomShake` | `0x02014964` | Starts a random shake of an object in the direction between two points, lasting a number of repeats, built from short back and forth hops. |
| `cmn::MoveBase::shakeExecute` | `0x02014a04` | Per frame work of the shake: adds the current hop to the object's position, and removes the accumulated offset at the very end so it returns to rest. |
| `cmn::MoveBase::updateShake` | `0x02014a70` | Counts the shake forward: when one hop ends it starts the next one of the six step pattern, and returns 1 once all repeats are done. |
| `cmn::MoveBase::getShakeVec` | `0x02014ae0` | Works out one hop of the shake from a six step pattern, combining a push along the shake direction with an up and down push; returns the movement for that step. |
| `cmn::MoveBase::setJumpMove` | `0x02014b68` | Starts a jump of an object from a start to a target position over a number of frames, setting the starting speed so gravity brings it down on the target. |
| `cmn::MoveBase::jumpExecute` | `0x02014bf0` | Per frame work of the jump: moves the object by its speed, lowers the upward speed by gravity, and lands it exactly on the target at the end. |
| `cmn::MoveBase::updateJump` | `0x02014c24` | Counts the jump forward one frame and returns 1 when it is finished. |
| `cmn::MoveBase::setAddMove` | `0x02014c4c` | Starts a move that adds the same small step to an object's position every frame, the step being the distance to the target split over the frames. |
| `cmn::MoveBase::moveAddExecute` | `0x02014c9c` | Per frame work of the add move: adds the fixed step to the position. |
| `cmn::MoveBase::updateMoveAdd` | `0x02014cac` | Counts the add move forward one frame; when the last frame is reached it clears the move and returns 1. |
| `cmn::MoveBase::dirMoveExec` | `0x02014ce0` | Advances a character one step along a straight scripted walk and checks how far it still is from the target on the active axis. When the remaining distance is smaller than one step, it sets the move counter to 0 to mark the walk as finished. |
| `absInt` | `0x02014d68` | Returns the absolute value of a number (drops the minus sign). |
| `cmn::MoveBase::updateDirMove` | `0x02014d70` | Each frame, checks whether the straight scripted walk has finished. If so, it clears the 'moving' flag, resets the move type and returns 1; otherwise it returns 0. |
| `cmn::MoveBase::setDirMove` | `0x02014d94` | Starts a straight walk along one axis for a field character: a distance goal, a direction (four choices, two of them moving backwards) and a speed. It clears the old goal and speed first and marks the move as the straight-walk type. |
| `cmn::MoveBase::setMoveLock` | `0x02014e5c` | Turns the movement lock flag on or off for this mover (1 sets it, anything else clears it). |
| `cmn::MoveBase::countExecute` | `0x02014e80` | Empty placeholder for the per-frame work of a timed move; this version does nothing. |
| `cmn::MoveBase::updateCount` | `0x02014e84` | Each frame, checks whether a timed move has run its full number of frames. If so, it clears the 'moving' flag, resets the move type and returns 1; otherwise it counts one more frame and returns 0. |
| `cmn::MoveBase::getRotStep` | `0x02014eb4` | Works out how much to turn on each of the three axes per frame during a timed rotation, by dividing the total turn by the number of frames. |
| `cmn::MoveBase::setStepMove` | `0x02014ee8` | Turns the 'step move' flag on or off for this mover (1 sets it, anything else clears it). |
| `__sinit_0208b38c` | `0x0208b38c` | Start-up code the compiler generates for this file; it seems to set up the file's global objects (such as the shared party position reference and the gravity constant) before the game runs. |

### `src/main/cmn/CommonCalculate.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::CommonCalculate::getDirByIdx` | `0x02014f0c` | Turns a facing angle into a direction arrow: it starts with a vector of length 1 pointing along the depth axis, then rotates it by the angle. |
| `cmn::CommonCalculate::simpleAreaInCheck` | `0x02014f48` | Tells whether a point lies inside a box (inclusive of its edges), by comparing it with the box's low and high corners on all three axes. |
| `cmn::CommonCalculate::areaCheck` | `0x02014fa8` | Area trigger test for the field: decides whether the player's position counts as inside or outside a box, then optionally also requires the player to be on a given side of the box's centre or facing it. Used by town scripts and event triggers. |
| `cmn::CommonCalculate::directionCheckByScriptParam` | `0x02015138` | Checks whether the character's facing angle falls in one of eight compass sectors chosen by a script value (value 4 means the wrap-around sector at the back). |
| `cmn::CommonCalculate::getFrameByVector` | `0x0201518c` | Works out how many frames it takes to travel from one point to another at a given speed, never fewer than 1. Returns 0 if the speed is 0. |
| `cmn::CommonCalculate::setVecByParam` | `0x020151e0` | Builds a 3D position from three plain numbers taken from a script command. |
| `cmn::CommonCalculate::getIdxByParam` | `0x020151f8` | Converts a script's direction value (0 to 3) into a facing angle for the field: 0 is the starting direction, 1 a quarter turn, 2 a half turn, 3 a quarter the other way. |
| `cmn::CommonCalculate::getAxisMoveTargetByParam` | `0x02015230` | Builds a target position from a start position by changing one axis (x, y or z). Depending on the mode it either adds the amount to that axis or replaces that axis with the amount. |

### `src/main/cmn/CommonCounterInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::CommonCounterInfo::initialize` | `0x020311b4` | Clears the game's small counters: the waiting timer, and the day counters (set to 255, meaning not running) and four free counters. |
| `cmn::CommonCounterInfo::isEndWaitCounter` | `0x020311d8` | Runs a frame of a scripted wait. Pressing a button skips the wait to its end; it returns true on the frame the timer reaches 0, and a timer of -1 means no wait is active. |
| `cmn::CommonCounterInfo::setWaitZero` | `0x02031210` | Starts a scripted wait of the given number of frames and remembers that length. |
| `cmn::CommonCounterInfo::checkBottun` | `0x02031218` | Returns 1 if the player has pressed or is holding any of the face, shoulder or direction buttons, used to let the player skip a wait. |
| `cmn::CommonCounterInfo::setDayCounter` | `0x020312a8` | Sets one of the eight day counters to a number of days, then returns 1. |
| `cmn::CommonCounterInfo::setChangeDay` | `0x020312b0` | Called when the in-game day changes: counts every running day counter down by one, leaving finished ones and unused ones (255) alone. |
| `cmn::CommonCounterInfo::isEndDayCounter` | `0x020312cc` | Returns whether the chosen day counter has reached 0. |

### `src/main/cmn/CommonEffectData.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::CommonEffectResource::CommonEffectResource` | `0x02015d4c` | Constructor for the store that holds loaded common effects (battle and field special effects); it only sets the object up. |
| `cmn::CommonEffectResource::~CommonEffectResource` | `0x02015d84` | Destructor (clean-up) for the store that holds loaded common effects. |
| `cmn::CommonEffectResource::initialize` | `0x02015da8` | Sets the effect store up with room for 5 effects at a time. |
| `cmn::CommonEffectResource::terminate` | `0x02015db4` | Shuts the effect store down. |
| `cmn::CommonEffectResource::getResource` | `0x02015dbc` | Returns the loaded effect data for a given effect id from the store. |
| `cmn::CommonEffectResource::loadResource` | `0x02015dd4` | Loads a common effect into a free slot of the store and returns the slot number. |
| `cmn::CommonEffectResource::releaseResource` | `0x02015df8` | Frees the store slot that holds the given effect id. |
| `cmn::CommonEffectResource::getResourceStock` | `0x02015e14` | Counts how many of the 5 effect slots are free. |
| `cmn::CommonEffectSimple::CommonEffectSimple` | `0x02015e3c` | Constructor for the simplest kind of effect; starts with no effect data attached. |
| `cmn::CommonEffectSimple::~CommonEffectSimple` | `0x02015e58` | Destructor (clean-up) for the simple effect; it does nothing extra. |
| `cmn::CommonEffectSimple::~CommonEffectSimple` | `0x02015e5c` | Another compiler-made destructor variant for the simple effect. |
| `cmn::CommonEffectSimple::~CommonEffectSimple` | `0x02015e68` | Another compiler-made destructor variant for the simple effect; it does nothing extra. |
| `cmn::CommonEffectSimple::isEnable` | `0x02015e6c` | Returns whether the simple effect has effect data attached, meaning it is in use. |
| `cmn::CommonEffectFlat::CommonEffectFlat` | `0x02015e7c` | Constructor for the flat (2D animated) effect, which draws an effect as a flat sprite-like picture. |
| `DSSAObjectWithCamera::~DSSAObjectWithCamera` | `0x02015ea8` | Destructor (clean-up) for the camera-aware animated object used inside the flat effect; body not found, described from its name. |
| `cmn::CommonEffectFlat::~CommonEffectFlat` | `0x02015eb4` | Destructor (clean-up) for the flat effect. |
| `cmn::CommonEffectFlat::~CommonEffectFlat` | `0x02015ec8` | Another destructor variant for the flat effect. |
| `cmn::CommonEffectFlat::setup` | `0x02015ee4` | Attaches effect data to a flat effect: loads its picture and animation, sets it to draw near the camera, and sets up palette (colour) animation if the effect has any. The size starts at normal. |
| `cmn::CommonEffectFlat::cleanup` | `0x02015f44` | Releases a flat effect: stops the colour animation and the picture animation, then detaches the data. Does nothing if the effect is not in use. |
| `cmn::CommonEffectFlat::draw` | `0x02015f68` | Draws one frame of a flat effect, advances its animation and, if it has colour animation, advances that too. |
| `cmn::CommonEffectFlat::setPosition` | `0x02015f94` | Moves a flat effect to a position in the 3D scene. |
| `cmn::CommonEffectFlat::setScale` | `0x02015fa0` | Sets the size of a flat effect to a scale factor on all three axes and remembers it. |
| `cmn::CommonEffectFlat::setDisplayType` | `0x02015fd8` | Chooses how a flat effect is shown relative to the camera (for example near the camera). |
| `cmn::CommonEffectFlat::start` | `0x02015fe0` | Starts a flat effect playing from its first frame, and starts its colour animation if it has one. |
| `cmn::CommonEffectFlat::isEnd` | `0x02016000` | Returns whether the flat effect's animation has finished. |
| `cmn::CommonEffectCubic::CommonEffectCubic` | `0x0201600c` | Constructor for the cubic (3D model) effect, which draws an effect as a 3D model. |
| `cmn::CommonEffectCubic::~CommonEffectCubic` | `0x02016028` | Destructor (clean-up) for the 3D model effect. |
| `cmn::CommonEffectCubic::~CommonEffectCubic` | `0x02016054` | Another destructor variant for the 3D model effect. |
| `cmn::CommonEffectCubic::setup` | `0x02016088` | Attaches effect data to a 3D model effect: loads the model and hooks up to four animations from the data. The size starts at normal. |
| `cmn::CommonEffectCubic::cleanup` | `0x020160d8` | Releases a 3D model effect: frees the model and detaches the data. Does nothing if the effect is not in use. |
| `cmn::CommonEffectCubic::draw` | `0x020160f8` | Draws the 3D model effect for one frame. |
| `cmn::CommonEffectCubic::setPosition` | `0x02016104` | Moves a 3D model effect to a position in the 3D scene. |
| `cmn::CommonEffectCubic::setScale` | `0x02016110` | Sets the size of a 3D model effect to a scale factor and remembers it. |
| `cmn::CommonEffectCubic::start` | `0x02016134` | Starts a 3D model effect playing from its first frame. |
| `cmn::CommonEffectCubic::isEnd` | `0x02016140` | Returns whether the 3D model effect has finished playing. |
| `cmn::CommonEffectCubic::setDisplayType` | `0x02016154` | Tells a 3D (cubic) visual effect which camera mode to draw its model with. |
| `DSSAScreenObject::~DSSAScreenObject` | `0x0201615c` | Clean-up function for the screen-effect animation object; it does nothing of its own beyond the base clean-up. |
| `cmn::CommonEffectScreen::CommonEffectScreen` | `0x02016170` | Creates an empty full-screen style visual effect (the kind drawn as flat sprites that fill an area); it is configured later by setup. |
| `cmn::CommonEffectScreen::~CommonEffectScreen` | `0x020161a4` | Tears down a screen-style visual effect object; nothing special to release. |
| `cmn::CommonEffectScreen::~CommonEffectScreen` | `0x020161b8` | Tears down a screen-style visual effect object and frees its memory. |
| `cmn::CommonEffectScreen::setup` | `0x020161d4` | Prepares a screen-style effect from loaded effect data: hooks up its animation and picture data, and its colour animation if the data has one, and sets its size to normal. |
| `cmn::CommonEffectScreen::cleanup` | `0x0201622c` | Shuts a screen-style effect down: stops the colour animation and the sprite animation and forgets the effect data. Does nothing if no effect is loaded. |
| `cmn::CommonEffectScreen::draw` | `0x02016250` | Draws one frame of a screen-style effect, advances its animation, and steps its colour animation if it has one. |
| `cmn::CommonEffectScreen::setPosition` | `0x0201627c` | Moves a screen-style effect to a position. |
| `cmn::CommonEffectScreen::setScale` | `0x02016288` | Resizes a screen-style effect by a factor and remembers that factor. |
| `cmn::CommonEffectScreen::setDisplayType` | `0x020162c0` | Does nothing; screen-style effects ignore the display type setting. |
| `cmn::CommonEffectScreen::start` | `0x020162c4` | Starts a screen-style effect playing from the beginning, including its colour animation if it has one. |
| `cmn::CommonEffectScreen::isEnd` | `0x020162e4` | Tells whether the screen-style effect has finished playing. |
| `cmn::CommonEffectCubic::getType` | `0x020162f0` | Says this effect is the 3D (cubic) kind, type 1. |
| `cmn::CommonEffectScreen::getType` | `0x020162f8` | Says this effect is the screen kind, type 2. |
| `cmn::CommonEffectFlat::getType` | `0x02016300` | Says this effect is the flat kind, type 0. |
| `cmn::CommonEffectData::CommonEffectData` | `0x02016308` | Creates an empty holder for one loaded effect file. |
| `cmn::CommonEffectData::~CommonEffectData` | `0x0201631c` | Destroys the effect data holder. |
| `cmn::CommonEffectData::setup` | `0x02016328` | Loads effect number N from the game's effect files (a second file for numbers of 10000 and up), remembers its type, and prepares its texture if it is a picture-style effect. |
| `cmn::CommonEffectData::setupTexture` | `0x02016384` | Sends the effect's texture (its picture) to video memory so it can be drawn. |
| `cmn::CommonEffectData::cleanup` | `0x02016394` | Releases a loaded effect: frees its texture memory if it had one and drops the file data. Does nothing if nothing is loaded. |
| `cmn::CommonEffectData::cleanupTexture` | `0x020163b4` | Frees the effect's texture from video memory. |
| `cmn::CommonEffectData::getTextureData` | `0x020163c0` | Returns the picture (texture) part of the loaded effect file. |
| `cmn::CommonEffectData::getAnimationData` | `0x020163d0` | Returns the animation part of the loaded effect file. |
| `cmn::CommonEffectData::getPaletteAnimData` | `0x020163e0` | Returns the colour (palette) animation part of the effect file, or nothing if the effect has none. |
| `cmn::CommonEffectData::isPamEnable` | `0x02016400` | Tells whether the effect file has a colour animation part, which is present when it holds more than three sections. |
| `cmn::CommonEffectData::getModelData` | `0x02016418` | Returns the 3D model part of the loaded effect file. |
| `cmn::CommonEffectData::getAnimData` | `0x02016428` | Returns the Nth animation of a 3D effect file, or nothing if the file has too few parts. |
| `cmn::CommonEffectData::isEnable` | `0x02016450` | Tells whether an effect is currently loaded. |
| `cmn::CommonEffectData::getEffectType` | `0x02016464` | Returns the loaded effect's type number. |
| `cmn::CommonEffectData::isSecondEffect` | `0x02016468` | Checks whether a second effect file exists for this effect number on disc. |

### `src/main/cmn/CommonEffectLocation.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::CommonEffectLocation::CommonEffectLocation` | `0x02018a84` | Creates the object that tints the scene with colour changes over time (used for effects like dusk and spell flashes). |
| `cmn::CommonEffectLocation::~CommonEffectLocation` | `0x02018a98` | Destroys the colour-change object; nothing to release. |
| `cmn::CommonEffectLocation::getSingleton` | `0x02018a9c` | Returns the single shared colour-change object, creating it the first time it is asked for. |
| `cmn::CommonEffectLocation::initialize` | `0x02018ad8` | Resets the colour-change effect to off. |
| `cmn::CommonEffectLocation::terminate` | `0x02018ae0` | Shuts the colour-change effect down; nothing to do. |
| `cmn::CommonEffectLocation::execute` | `0x02018ae4` | Each frame, advances the running colour tint; when one step finishes it moves to the next step, and switches the effect off after the last. |
| `cmn::CommonEffectLocation::start` | `0x02018b0c` | Starts a colour tint sequence by finding the entry with the given ID in the colour table, with an optional extra hold time, and sets up its first step. |
| `cmn::CommonEffectLocation::setPaletteRate` | `0x02018b6c` | Sets up one step of the tint: the starting and target red, green and blue, and how many frames it takes (plus the extra hold on the last step). Returns 0 if there is no next step. |
| `cmn::CommonEffectLocation::calcPaletteRate` | `0x02018c84` | Works out the current blend between the step's start and end colour, and applies it to the scene in the town, battle or opening stage depending on the current part of the game. Returns 0 when the step is done. |

### `src/main/cmn/CommonPartyInfo.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_020152c4` | `0x020152c4` | Turns a movement vector into a facing direction, unless the vector is zero, in which case the direction is left alone. |
| `cmn::CommonPartyInfo::CommonPartyInfo` | `0x0201530c` | Creates the party's overworld record and clears its values (raft, ship, carriage and similar fields) to their start state. |
| `cmn::CommonPartyInfo::getPartyInfo` | `0x020153c4` | Gives back the party's current map position and facing. |
| `cmn::CommonPartyInfo::setDirIdx` | `0x020153dc` | Sets the party's facing direction. |
| `cmn::CommonPartyInfo::setStartPosition` | `0x020153e4` | Puts the party at its saved starting position. |
| `cmn::CommonPartyInfo::setShipInfo` | `0x020153f4` | Records where the ship is: its map, position and facing. |
| `cmn::CommonPartyInfo::getShipMapNo` | `0x02015410` | Returns the map number the ship is on. |
| `cmn::CommonPartyInfo::getShipInfo` | `0x02015418` | Gives back the ship's position and facing. |
| `cmn::CommonPartyInfo::unkfunc_dqv_02015430` | `0x02015430` | Records where the raft is: its map and position (seems to be the raft, from the field name). |
| `cmn::CommonPartyInfo::unkfunc_dqv_02015444` | `0x02015444` | Returns the map number the raft is on (seems to be the raft, from the field name). |
| `cmn::CommonPartyInfo::unkfunc_dqv_0201544c` | `0x0201544c` | Returns the raft's position (seems to be the raft, from the field name). |
| `cmn::CommonPartyInfo::unkfunc_dqv_02015470` | `0x02015470` | Seems to clear the stored raft and ship maps when moving between places, unless a flag asks to keep them for one change; skipped for two particular mode values. |
| `cmn::CommonPartyInfo::callCarriage` | `0x020154a4` | Calls the party carriage (wagon) to the party: marks it as present, tells the stage it enters, and resets the party's lineup in the town or field. |
| `cmn::CommonPartyInfo::unkfunc_dqv_020154f4` | `0x020154f4` | Stores a single value into one of the party record's unnamed fields. |
| `cmn::CommonPartyInfo::unkfunc_dqv_020154fc` | `0x020154fc` | Seems to start or end a party follow-the-leader state: when starting, it saves where the party members stand and stores a value; then it calls one of two helpers. |
| `cmn::CommonPartyInfo::isBalloonEnable` | `0x02015528` | Tells whether a hot air balloon can be used here, based on the current game part, whether the town allows saving and fighting, and the floor's flags. |
| `cmn::CommonPartyInfo::isShipEnable` | `0x02015598` | Tells whether the ship can be used here: always in one game part, and on certain map types only when the floor's flags allow it. |
| `__sinit_0208b3d8` | `0x0208b3d8` | Start-up initializer for a static object in this unit; callers not identified. |

### `src/main/cmn/CommonWalkDamage.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::CommonWalkDamage::setup` | `0x0201561c` | Sets up the poison and swamp walking damage tracker: clears the damage marks for every map tile type and each of the four party slots, and turns the effect, damage and encounter flags on. |
| `cmn::CommonWalkDamage::clear` | `0x02015660` | Clears the walking damage marks for every tile type and party slot, and resets the sound counter. |
| `cmn::CommonWalkDamage::checkWalkStride` | `0x02015698` | Advances the damage floor effect by one step as the party walks: tells the caller whether the lead character is due for damage this step, then passes the lead's damage type down the line so each follower in the walking column takes the same hit a few steps later. |
| `cmn::CommonWalkDamage::getStride` | `0x02015778` | Returns how many steps apart damage ticks are for a walk-damage type: barrier and poison style floors use a configurable spacing, anything else uses 8. |
| `cmn::CommonWalkDamage::checkWalk` | `0x02015794` | The per-step check for walking damage and random battles. When the party moves it works out whether the tile under them is a barrier, poison or similar damaging floor, rolls the random-encounter step (changed by status effects that make battles rarer or more frequent), and hurts each living member in turn while flashing their colour. It also times the damage sound and effect so they play a short moment after the step. |
| `cmn::CommonWalkDamage::checkSurface9` | `0x02015ad0` | Placeholder check for one kind of damaging floor; always answers no. |
| `cmn::CommonWalkDamage::isPlaySe` | `0x02015ad4` | Says whether the walk damage sound may play now (only when the sound timer is idle), and starts the timer if so. |
| `cmn::CommonWalkDamage::setNextSe` | `0x02015aec` | Queues a follow-up walk damage sound of the given kind, but only while the timer for the current sound is running. |
| `cmn::CommonWalkDamage::checkSurface15` | `0x02015b00` | Placeholder check for another kind of damaging floor; always answers no. |
| `cmn::CommonWalkDamage::setMemberEffect` | `0x02015b04` | Empty stub for a per-member damage effect; does nothing. |
| `cmn::CommonWalkDamage::unkfunc_dqv_02015b08` | `0x02015b08` | Resets the damage colour on every party member who is walking outside, so nobody stays tinted. |

### `src/main/cmn/DqvNameRecord.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvNameRecord::DqvNameRecord` | `0x02041bb8` | Empty constructor for a record that holds a save slot's name, hero name and comment text. |
| `DqvNameRecord::~DqvNameRecord` | `0x02041bbc` | Empty destructor for the save slot name record. |
| `DqvNameRecord::clear` | `0x02041bc0` | Empties the save slot record: clears its flags and blanks the name, hero name and comment text. |
| `DqvNameRecord::setName` | `0x02041bfc` | Blanks the record's name text and copies a new name in, up to its 28 byte limit. |
| `DqvNameRecord::setTitle` | `0x02041c18` | Blanks the record's hero name text and copies a new one in, up to its 26 byte limit. |
| `DqvNameRecord::setText` | `0x02041c38` | Blanks the record's comment text and copies a new comment in, up to its 136 byte limit. |

### `src/main/cmn/DqvPartyActionBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::DqvPartyActionBase::unkfunc_dqv_02035c24` | `0x02035c24` | Resets the walking column of party members on the map: wipes the trail history, puts all eight members at the origin with default spacing between them, and sets the step length back to its starting value. |
| `cmn::DqvPartyActionBase::clearHistory` | `0x02035cd0` | Wipes the trail of past positions (180 entries of place, facing and distance) that the followers use to walk in the leader's footsteps. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_02035d18` | `0x02035d18` | Places the whole party at one spot facing one way: fills the trail with that spot (unless members are being left behind) and moves all eight members there, so the column starts bunched up. |
| `cmn::DqvPartyActionBase::setMemberPosition` | `0x02035dd8` | Stores a new map position for one party member. Source body not found automatically, but the header shows it just copies the position into that member's slot. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_02035df0` | `0x02035df0` | Moves the leader to a new position and, if it moved far enough since the last recorded point, adds a new point to the trail of positions (with facing and distance) that the followers walk along. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_02035f24` | `0x02035f24` | Places each follower along the leader's recorded trail so that every member sits the right distance behind the one ahead; members the trail does not reach yet stay at their previous spot. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_0203605c` | `0x0203605c` | Each frame while the party is closing up its column after a stop, pulls followers toward the member ahead step by step; once everyone has caught up it resets the spacing and ends this movement. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_020361d0` | `0x020361d0` | Sets how much room a party member keeps on each of its four sides, then recomputes its distance to the member ahead and the member behind. |
| `cmn::DqvPartyActionBase::updateMemberLength` | `0x02036224` | Works out how far a party member trails the one in front from the space the two keep, with a special case for the seventh slot when a certain party arrangement (a special part of the story) is in effect. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_020362a0` | `0x020362a0` | Returns one of the four stored spacing values of a party member (front, back or one of two sides), or 0 for an unknown side. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_02036308` | `0x02036308` | Each frame during a scripted slide of the whole party to a target spot, shifts the trail and all members by the same step; when the frame count is reached it snaps to the end point and stops. Also keeps the party's shared map position up to date. |
| `cmn::DqvPartyActionBase::unkfunc_dqv_0203637c` | `0x0203637c` | Starts a scripted slide of the whole party to a given spot over a given number of frames, working out the step to move each frame. |
| `cmn::DqvPartyMember::DqvPartyMember` | `0x020363cc` | Constructor for the party member placement record (position, spacing, facing). Source body not found automatically. |
| `__sinit_0208be5c` | `0x0208be5c` | Start-up code the compiler generates to build this file's static objects (seems to be the eight party member placement records). Source body not found automatically. |

### `src/main/cmn/DqvPartyApi.cpp`

| Function | Address | What it does |
|---|---|---|
| `setPartyMode` | `0x0201ca40` | Switches which group of characters the party list refers to, from a mode number: normal, player only, battle, battle with the carriage, display, member shift or everyone. |
| `setPartyAccessMode` | `0x0201ca98` | Sets the party's access mode. |
| `getPartyAccessMode` | `0x0201caa8` | Returns the party's access mode. |
| `getPartyGold` | `0x0201cab8` | Returns the gold the party carries. |
| `setPartyGold` | `0x0201cac4` | Sets the party's gold. |
| `getPartyCasinoCoins` | `0x0201cad4` | Returns how many casino coins the party has. |
| `setPartyCasinoCoins` | `0x0201cae0` | Sets the party's casino coin count. |
| `func_0201caf0` | `0x0201caf0` | Returns a stored party value (the field at offset 0x20 of the party); its meaning is not identified. |
| `func_0201cafc` | `0x0201cafc` | Sets the party value at offset 0x20 through the money object; meaning not identified. |
| `func_0201cb0c` | `0x0201cb0c` | Returns a stored party value (the field at offset 0x28 of the party); its meaning is not identified. |
| `func_0201cb18` | `0x0201cb18` | Sets the party value at offset 0x28 through the money object; meaning not identified. |
| `getPartyMemberCount` | `0x0201cb28` | Returns how many members are in a group: the party, the carriage or those outside the carriage, or the members kept in the two storage lists, depending on which list is being shown. |
| `func_0201cb74` | `0x0201cb74` | Returns a count from the party object; callers and exact meaning not identified. |
| `checkPartyMemberCarriage` | `0x0201cb84` | Says whether a party member is in the carriage (asking for inside) or outside it (asking for outside). |
| `func_0201cbb8` | `0x0201cbb8` | Checks every party member's town spells and answers yes if anyone knows the one with ID 0x84; restores the previous action mode afterwards. |
| `reorderParty` | `0x0201cc10` | Rearranges the party order using four new positions and, unless a certain party layout is in use, rebuilds the party on the map and keeps the access mode. |
| `addPartyMember` | `0x0201cc54` | Adds a character to the party and refreshes the related party setup. |
| `removePartyMember` | `0x0201cc6c` | Removes a character from the party and refreshes the related party setup. |
| `getPartyMemberIndex` | `0x0201cc80` | Returns which character a party slot holds, reading it from the party or from one of the two storage lists depending on which list is shown. |
| `getPartyMemberCharaIndex` | `0x0201ccc0` | Returns the look (character graphic index) of a party slot's member; only the normal party list has this, otherwise 0. |
| `func_0201cce4` | `0x0201cce4` | Returns one stored value of a party member, read from the party or a storage list depending on which is shown; meaning not identified. |
| `getPartyMemberIconIndex` | `0x0201cd24` | Returns the icon number to show for a party member. |
| `func_0201cd30` | `0x0201cd30` | Returns one stored value of a party member (differing for monster type members), read from the party or a storage list depending on which is shown; meaning not identified. |
| `func_0201cd88` | `0x0201cd88` | Returns another stored value of a party member, read from the party or a storage list depending on which is shown; meaning not identified. |
| `getPartySortIndex` | `0x0201cdc8` | Returns where a character stands in the party's sort order. |
| `getPartyMemberItem` | `0x0201cdd8` | Returns the item in a given slot of a party member's bag, from the party or a storage list depending on which is shown. |
| `isPartyMemberType` | `0x0201ce18` | Answers a yes or no question about a party member's kind: asks whether they are a growing type, a monster (type 5), or one of two other special types (3 or 4), with fixed answers for the storage lists. |
| `getPartyMemberItemCount` | `0x0201cee0` | Returns how many items a party member is carrying. |
| `partyMemberHasItem` | `0x0201cf18` | Says whether a party member has a given item in their bag. |
| `partyMemberWearsItem` | `0x0201cf2c` | Says whether a party member is wearing a given item, checking the four main equipment slots and then seven more slots. |
| `isPartyMemberItemEquipped` | `0x0201cf74` | Says whether the item in a given bag slot of a party member is equipped. |
| `canPartyMemberEquip` | `0x0201cfb4` | Asks whether the given party member can equip the given item. |
| `getPartyMemberEquipItem` | `0x0201cfc4` | Returns the item a party member wears in an equipment slot. It reads the live party normally, or the stored member records when the party list is showing the stored members of the monster keeper or the bar. |
| `canPartyMemberEquipIndex` | `0x0201d008` | Asks whether a party member can equip the item sitting at a given position in their item list; positions past the end of the party answer no. |
| `throwPartyMemberItem` | `0x0201d038` | Throws away the item at a given position in a party member's item list. For stored members it just deletes the entry from their stored list. |
| `addPartyMemberItem` | `0x0201d070` | Adds an item to a party member's item list. |
| `getPartyMemberItemFlags` | `0x0201d084` | Builds the little flags the item menu uses for one item: bit 1 if this member can equip it, bit 2 if the party can currently show something special (a check shared with the bag menu). |
| `equipPartyMemberItem` | `0x0201d0a4` | Equips the item at a given position on a party member if they can wear it, it is the expected kind and nobody already wears it. Returns 0 on success, 1 if it cannot be equipped, 2 if already worn; if the member is the hero's slot 7 it also refreshes the party. |
| `sortPartyMemberEquipmentForTest` | `0x0201d11c` | Sorts a member's equipment in their item list, used only by a test path. |
| `isPartyMemberInState` | `0x0201d130` | Answers whether a party member is in a given condition: alive, dead, nearly dead, poisoned, a second poison type, under a spell effect or curse, or carrying a cursed equipped item. It reads the live party or the stored member records, depending on which list is showing. |
| `setPartyMemberState` | `0x0201d284` | Puts a party member into a condition: revives them, kills them, or poisons them, or applies one of two status effects. |
| `curePartyMemberState` | `0x0201d2dc` | Removes a condition from a party member: revives them, cures poison, or lifts one of two status effects. |
| `partyMemberHasItemRoom` | `0x0201d320` | Checks whether a party member has room for another item. Items that are worn or are not order-type items count against the 12 slot limit; returns 0 when full, 1 otherwise. |
| `canPartyMemberTakeOrders` | `0x0201d368` | Decides whether a party member can obey battle orders. They cannot when a certain status is on, and members of one special type must have at least 20 wisdom. |
| `partyMemberHasSpells` | `0x0201d3b0` | Answers whether a party member knows any spells or abilities, usable in battle or in town. It switches the action list to each mode in turn and restores it afterwards. |
| `getPartyMemberActionCount` | `0x0201d3ec` | Counts a party member's spells or abilities. Kind 0 gives the full count; other kinds count only those usable in town or in battle. |
| `getPartyMemberAction` | `0x0201d430` | Returns the spell or ability at a given position in a party member's list. |
| `getPartyMemberActionByKind` | `0x0201d440` | Returns the spell or ability at a position in a filtered list for a member, such as only the town ones or only the battle ones. It rebuilds the filtered list each time. |
| `isActionOfKind` | `0x0201d4c0` | Tells whether a spell or ability belongs to the town group (kind 1) or the battle group (other kinds). |
| `getPartyMemberTactics` | `0x0201d4d4` | Returns a party member's battle tactics setting (the order given to computer-controlled allies). |
| `setPartyMemberTactics` | `0x0201d4e0` | Sets a party member's battle tactics setting. |
| `getPartyMemberStatusInfo` | `0x0201d4f0` | Returns the item, equipment and status record of a party member. When the party list shows stored members, it always gives the first member's record. |
| `getPartyMemberBattleStatus` | `0x0201d51c` | Returns the battle-only status record of a party member (stats used during a fight). |
| `getPartyMemberStore` | `0x0201d534` | Returns the stored record of a member, looking it up through the party, the monster keeper's list or the bar's list depending on which one is showing. |
| `getSackItemCount` | `0x0201d574` | Returns how many different items are in the party's bag. |
| `getSackItemNumber` | `0x0201d584` | Returns how many of the item at a given position are in the party's bag. |
| `status::FukuroItemInfo::getPageMax` | `0x0201d594` | Returns how many pages the bag list has, at 6 items per page. |
| `getSackItem` | `0x0201d5a8` | Returns the item id at a position in the bag, converting a position within a page into a position in the whole list when a page is given. |
| `status::FukuroItemInfo::getIndexToAll` | `0x0201d5c4` | Turns a position on a bag page into a position in the whole bag list (6 items per page). |
| `status::FukuroItemInfo::getPageItemCount` | `0x0201d5d8` | Returns how many items sit on a given bag page: up to 6, fewer on the last page, and never below 0. |
| `getSackItemFlags` | `0x0201d5f8` | Builds the flags for a bag item entry; bit 2 is set when the party can currently show something special (the same check as in the item menu). |
| `status::FukuroItemInfo::getItemId` | `0x0201d60c` | Despite its name, it throws away one item from the bag, the one at a position on a given page. |
| `throwSackItem` | `0x0201d620` | Throws one entry of an item out of the bag by looking for the item id in the list. |
| `addSackItems` | `0x0201d650` | Adds a number of copies of an item to the bag. |
| `getSackItemTotal` | `0x0201d664` | Returns how many of a given item the bag holds, or 0 if it has none. |
| `setSackName` | `0x0201d6ac` | Sets the bag's name text. |
| `getSackName` | `0x0201d6bc` | Returns the bag's name text. |
| `getSack` | `0x0201d6c4` | Returns the bag record itself. |
| `movePartyMemberItem` | `0x0201d6cc` | Moves an item from one party member to another, re-sorts both equipment lists, and refreshes the party if the first member is slot 7. |
| `givePartyMemberItemToSack` | `0x0201d72c` | Moves an item from a party member into the bag, and refreshes the party if the member is slot 7. |
| `giveSackItemToMember` | `0x0201d768` | Moves an item from the bag to a party member and re-sorts their equipment. |
| `usePartyMemberItem` | `0x0201d798` | Uses an item from a party member's list. It sets up who uses it and who is targeted (one chosen member, the user themselves for one special item, or the whole living party when no target is given), runs the item's effect and returns the result. |
| `useSackItem` | `0x0201d868` | Uses an item from the bag. The first living member acts as the user; the target is one chosen member or the whole living party, then the item's effect runs and the result is returned. |
| `usePartyMemberAction` | `0x0201d938` | Casts a spell or uses an ability for a party member, on one chosen member or on all living members, then runs its effect. Returns how many targets there were. |
| `isPartyRecoveryForMantan` | `0x0201d9ac` | Asks whether the party's full recovery step (the 'mantan' routine, which seems to restore everyone) applies now. |
| `partyRecoveryForMantan` | `0x0201d9b4` | Runs the party's full recovery step ('mantan') for the given action. |
| `isPartyPoisonForMantan` | `0x0201d9bc` | Asks whether the party's poison cleanup step ('mantan') applies now. |
| `partyDestroyPoisonForMantan` | `0x0201d9c4` | Runs the party's poison cleanup step ('mantan') for the given action. |
| `sortOutSackWithMember` | `0x0201d9cc` | Sorts the bag's contents against one party member's items. |
| `sortOutSack` | `0x0201d9e4` | Sorts the bag using the sort type chosen in the options. |
| `getActionWordIndex` | `0x0201da00` | Returns the text entry number for the name of a spell or ability. |
| `getPartyMemberPlayerStatus` | `0x0201da08` | Returns the full player record of a party member. |
| `getPartyMemberHaveAction` | `0x0201da18` | Returns the list of spells and abilities a member has, from the live party or from the stored member records depending on which list is showing. |

### `src/main/cmn/DqvTally.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTally::clear` | `0x02042bf8` | Resets the slime race betting slip: no bets, no result, all 15 pairs at zero coins. |
| `DqvTally::resetMode6` | `0x02042c30` | Resets the betting slip for the 6 slime race, keeping one stored value, with its flag off. |
| `DqvTally::resetMode5` | `0x02042c4c` | Resets the betting slip for the 5 slime race. |
| `DqvTally::resetMode6Flag` | `0x02042c64` | Resets the betting slip for the 6 slime race, keeping one stored value, with its flag on. |
| `DqvTally::add` | `0x02042c80` | Places one more coin on a pair of slimes if fewer than 50 are bet in total; returns 1 on success, 0 if the limit is reached. |
| `DqvTally::remove` | `0x02042ca0` | Takes one coin back off a pair of slimes if there is any; returns 1 on success, 0 otherwise. |
| `__sinit_0208c15c` | `0x0208c15c` | Start-up code that builds the global slime race betting slip, which clears it to its empty state. |

### `src/main/cmn/DqvTownObjectPair.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownObjectPair::setup` | `0x02041ae0` | Sets up a pair of town objects (used for the minecart rail switches) by storing the rail point and the two objects with their looks, and in one story part shows both right away. |
| `DqvTownObjectPair::toggle` | `0x02041b20` | Flips a pair of linked town objects (the minecart rail switches) between their two looks: each object queues its closing or opening animation steps and swaps its state between 1 and 3, then both animations are restarted together. |

### `src/main/cmn/DqvTownRails.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownRailSwitch::unkfunc_dqv_02041d14` | `0x02041d14` | Sets up the minecart rails' own switch at its starting position: the two town objects it can show, the first one selected, state 1, and its rail point number. |
| `DqvTownRailSwitch::unkfunc_dqv_02041d30` | `0x02041d30` | On the one town map that has the minecart rails (map 0x149), when the rail switch is in its thrown state it plays the rail change animation and returns 1; otherwise returns 0. |
| `DqvTownRailSwitch::isUid` | `0x02041d70` | Returns 1 if the given town object ID is the one the rail switch currently shows, otherwise 0. |
| `DqvTownRailSwitch::change` | `0x02041d80` | Throws the rail switch to its other position: picks the other of its two town objects and flips its state between 1 and 3. On the minecart map it also plays the matching rail animation, and the animation used depends on the flag the caller passes. |
| `unkfunc_dqv_02041e24` | `0x02041e24` | Rebuilds the minecart rail data after a place is loaded: reads the switch table and sets up each rail switch pair that has been used (flipping it if it was thrown), sets up the rails' own switch, then reads the goal table and lists the minecart goals that are active, with their map, position and facing. |
| `flipState` | `0x0204207c` | Small helper for the rail switches: turns state 3 into 1 and anything else into 3. |
| `DqvTownRailCart::DqvTownRailCart` | `0x02042088` | Constructor for a minecart rail cart record; it does nothing special, the carts are filled in later when the rail data is rebuilt. |
| `__sinit_0208c110` | `0x0208c110` | Start-up code that constructs the global minecart rail objects (the rail switch, the 20 carts and the 25 switch pairs) before the game runs. |

### `src/main/cmn/DqvUnk020a1618.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020a1618::getSingleton` | `0x02015b44` | Returns the single shared DqvUnk020a1618 object, creating it on first use. This object holds helper checks on story flags. |
| `DqvUnk020a1618::DqvUnk020a1618` | `0x02015b80` | Constructor of the DqvUnk020a1618 helper; it has nothing to set up. |
| `DqvUnk020a1618::~DqvUnk020a1618` | `0x02015b84` | Destructor of the DqvUnk020a1618 helper; it has nothing to clean up. |
| `DqvUnk020a1618::initialize` | `0x02015b88` | Initialize step of the DqvUnk020a1618 helper; it does nothing. |
| `DqvUnk020a1618::unkfunc_dqv_02015b8c` | `0x02015b8c` | Checks a story flag, but only when flag 200 (0xc8) is on as well; returns that flag's value, or 0 if flag 200 is off. Seems to gate a menu entry behind a feature unlock. |
| `DqvUnk020a1618::unkfunc_dqv_02015bb0` | `0x02015bb0` | Counts how many of the story flags 1 to 20 are on. The magic menu uses the result, so it seems to be the number of spells or abilities unlocked. |

### `src/main/cmn/DqvUnk020a2960.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvUnk020a2960::getSingleton` | `0x02018a08` | Returns the single shared DqvUnk020a2960 object, creating it on first use. This object owns one sprite that town and field screens draw. |
| `DqvUnk020a2960::DqvUnk020a2960` | `0x02018a44` | Constructor of the DqvUnk020a2960 sprite holder; it does nothing itself. |
| `DqvUnk020a2960::~DqvUnk020a2960` | `0x02018a50` | Destructor of the DqvUnk020a2960 sprite holder; it does nothing itself. |
| `DqvUnk020a2960::unload` | `0x02018a5c` | Unloads the held sprite if one is loaded. Called when a town or field screen shuts down. |
| `DqvUnk020a2960::draw` | `0x02018a70` | Draws the held sprite if one is loaded. Called each frame by the field screen. |

### `src/main/cmn/GameManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::GameManager::GameManager` | `0x02014104` | Constructor of the game manager, which does nothing. |
| `cmn::GameManager::getSingleton` | `0x02014108` | Returns the single shared game manager, creating it on first use. The game manager holds the player manager. |
| `cmn::GameManager::initialize` | `0x02014130` | Starts the game manager with no player manager attached yet. |
| `cmn::GameManager::terminate` | `0x02014138` | Shut down step of the game manager; it does nothing. |
| `cmn::GameManager::execute` | `0x0201413c` | Per frame step of the game manager; it does nothing. |
| `cmn::GameManager::resetParty` | `0x02014140` | Asks the player manager (the walking party in a town or field) to reset the party. |
| `cmn::PlayerManager::resetParty` | `0x0201414c` | Default version of the player manager's reset party step (4 bytes of ARM code); it is empty and the town and field versions replace it. |

### `src/main/cmn/NonBattleActionManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::NonBattleActionManager::getSingleton` | `0x02016490` | Returns the one shared manager that runs actions outside of battle. |
| `cmn::NonBattleActionManager::execute` | `0x02016498` | Per frame step of the non battle action manager; it does nothing. |
| `cmn::NonBattleActionManager::setAction` | `0x0201649c` | Starts a non battle action (an effect such as a spell used on the map): clears the wait counter and stops all characters' animations, on a town map by freezing the town stage and on a field map by pausing the field, then remembers the action to run. |

### `src/main/cmn/PartyTalk.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::PartyTalk::getSingleton` | `0x02016ad0` | Returns the one shared party talk object, which picks what the party members say when you use the talk command on the map. |
| `cmn::PartyTalk::unkfunc_dqv_02016ad8` | `0x02016ad8` | Resets all party talk state: empties the 50 message slots and the 20 remembered lines, and zeroes the counters, the chosen line and the remembered situation. |
| `cmn::PartyTalk::setPartyTalkMessage` | `0x02016ba4` | Chooses what the party says when the player talks to them. Special lines are used if the hero is missing or dead or nobody else is alive; otherwise it picks the talk list for the story period (child, youth, adult or ending), gathers every line that fits the current place and story, and randomly picks one, remembering it so it is not repeated soon. |
| `cmn::PartyTalk::resetPartyTalk` | `0x02016e58` | Forgets the situation tracked for party talk (last message, last item, last exit, monsters seen, last used spot) and clears the player manager's talk related value. |
| `cmn::PartyTalk::unkfunc_dqv_02016ea8` | `0x02016ea8` | Clears part of the party talk situation: the previous message, the monsters seen, and the counters that go with them. |
| `cmn::PartyTalk::setExitNo` | `0x02016edc` | Records which exit the party just took, for later party talk lines, and clears the other remembered events. If the return book was just used, it only clears that flag and leaves everything as it was. |
| `cmn::PartyTalk::setPreItem` | `0x02016f40` | Remembers the item that was just used, so party talk can mention it. |
| `cmn::PartyTalk::unkfunc_dqv_02016f4c` | `0x02016f4c` | Remembers an item number for party talk (a second item slot, seems to be an item gained or used). |
| `cmn::PartyTalk::unkfunc_dqv_02016f58` | `0x02016f58` | Remembers a unique object ID (probably what the party just interacted with) for party talk. |
| `cmn::PartyTalk::unkfunc_dqv_02016f64` | `0x02016f64` | Adds a monster to the short list (up to 4) of monsters the party met, which party talk can comment on. |
| `cmn::PartyTalk::unkfunc_dqv_02016f84` | `0x02016f84` | Searches the current place's party talk lines for every one whose conditions fit (story flags, party members, items, earlier line, indoors or outdoors), trying the higher priority levels first and collecting up to 50. If none fits, a recruited monster in the party talks instead, or a default line is used. |
| `cmn::PartyTalk::unkfunc_dqv_020173d0` | `0x020173d0` | Looks up one party talk line record by number from the talk list of the current story period (child, youth, adult or ending). |
| `cmn::PartyTalk::unkfunc_dqv_0201749c` | `0x0201749c` | Looks up one entry of the party talk index (which place has which lines) from the table of the current story period. |
| `cmn::PartyTalk::unkfunc_dqv_02017568` | `0x02017568` | Tests one condition of a party talk line and returns 1 if it holds. The kinds cover story flags, other flag sets, carrying an item, a member being in the party or alive or leading, monsters met, the last exit, being indoors or outdoors, and a few special name checks. |
| `cmn::PartyTalk::unkfunc_dqv_02017940` | `0x02017940` | Converts a party talk member number from the talk table to the game's real character index. A few numbers depend on the story period or on story flags (for example who the monster slot stands for). |
| `cmn::PartyTalk::unkfunc_dqv_020179fc` | `0x020179fc` | Returns 1 if any party member or the party's shared bag holds the given item, otherwise 0. |
| `cmn::PartyTalk::unkfunc_dqv_02017a5c` | `0x02017a5c` | Considers adding one party talk line to the candidate list: skips it if already used recently, works out from the line's type how many message pages apply, sets the voices and speakers, and stores the line in the next free slot. |
| `cmn::PartyTalk::unkfunc_dqv_02017e2c` | `0x02017e2c` | Fills in the message pages for one party talk line: how many pages come before, in the middle and after (with a yes or no question for the kinds that ask one), and the voice sound of the character who speaks. |
| `cmn::PartyTalk::unkfunc_dqv_020180ac` | `0x020180ac` | Sets or clears one flag in one of the three flag sets, depending on the kind. Used to remember that a party talk line has been heard. |
| `cmn::PartyTalk::unkfunc_dqv_02018114` | `0x02018114` | Adds the chosen party talk line to the list of the last 20 lines heard, dropping the oldest when the list is full. |
| `cmn::PartyTalk::setPreMessageNo` | `0x0201817c` | Sets the line that came before for party talk and resets the line limit counter. |
| `cmn::PartyTalk::unkfunc_dqv_0201818c` | `0x0201818c` | Finds the range of party talk lines for the current place by searching the index; returns the first line number and the end through the two pointers. |
| `cmn::PartyTalk::unkfunc_dqv_020181d8` | `0x020181d8` | Checks whether the names given to two special party members match one of two preset names, and reports 1 for each that does. Used for talk lines that depend on how those characters were named. |

### `src/main/cmn/PlayerAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::PlayerAction::PlayerAction` | `0x02014150` | Constructor of the player action object (the walking party's controls); it does nothing special. |
| `cmn::PlayerAction::~PlayerAction` | `0x0201415c` | Destructor of the player action object; it does nothing. |
| `cmn::PlayerAction::unkfunc_02030f80` | `0x02014160` | Empty placeholder step of the player action object. |
| `cmn::PlayerAction::unkfunc_02030f84` | `0x02014164` | Empty placeholder step of the player action object. |
| `cmn::PlayerAction::inputPad` | `0x02014168` | Stores a direction the pad was pressed in and marks that pad input is present, so the walking party moves that way. |
| `cmn::PlayerAction::inputClear` | `0x02014174` | Clears the pad input mark so the walking party stops taking pad movement. |

### `src/main/cmn/PlayerManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::PlayerManager::PlayerManager` | `0x0201417c` | Constructor of the player manager: sets up the map link flags, the party's collision and the scripted movement, and clears one counter. |
| `cmn::PlayerManager::~PlayerManager` | `0x020141d8` | Sets up the player manager when it is created: clears the map link flag, readies the collision data and the scripted movement, and clears one extra field. (The listed address is the empty destructor, which does nothing.) |
| `cmn::PlayerManager::setLock` | `0x020141dc` | Locks or unlocks the player's control by counting: turning the lock on adds one to a counter, turning it off takes one away, so several systems can lock the player at once. |
| `cmn::PlayerManager::isLock` | `0x020141f8` | Tells whether the player is currently locked (cannot be moved by the pad), meaning the lock counter is not zero. |
| `cmn::PlayerManager::unkfunc_dqv_0201420c` | `0x0201420c` | Adds a character's unique ID to a list of 16 slots on the player manager, unless it is already there; seems to track which field characters are tied to the player (for example party members following). |
| `cmn::PlayerManager::unkfunc_dqv_02014244` | `0x02014244` | Removes a character's unique ID from the 16 slot list on the player manager, freeing that slot. |
| `cmn::PlayerManager::unkVirtual_18` | `0x02014268` | An empty placeholder for a virtual function slot on the player manager; does nothing. |

### `src/main/cmn/ResourceStorage.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::ResourceStorage::ResourceStorage` | `0x02015bd4` | Creates a resource storage with its capacity set to zero; the real size is set up later by the specific kind of storage. |
| `cmn::ResourceStorage::~ResourceStorage` | `0x02015be4` | Empty destructor of the resource storage; nothing to clean up. |
| `cmn::ResourceStorage::initialize` | `0x02015be8` | Clears the resource storage: every slot gets a zero use count and no resource id, and the loaded count goes back to zero. |
| `cmn::ResourceStorage::terminate` | `0x02015c18` | Empty shutdown step for the resource storage; does nothing. |
| `cmn::ResourceStorage::getResource` | `0x02015c1c` | Gets a loaded resource by id: if it is already in a slot it is reused, otherwise it is loaded into a free slot, and either way its use count goes up. Returns the slot number. |
| `cmn::ResourceStorage::getRefCounter` | `0x02015c78` | Returns how many users currently hold a given resource id, or 0 if that resource is not loaded. |
| `cmn::ResourceStorage::restoreResource` | `0x02015cb4` | Gives a resource back: lowers its use count and, when nobody uses it any more, releases it and frees its slot. |
| `cmn::ResourceStorage::getEmptyArea` | `0x02015cf4` | Finds the first free slot in the resource storage (one with no resource id) and returns its number, or 0 if none is found. |
| `cmn::ResourceStorage::getResourceArea` | `0x02015d20` | Looks up which slot holds a given resource id and returns the slot number, or 0 if it is not loaded. |

### `src/main/cmn/TalkSoundManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::TalkSoundManager::setup` | `0x02018274` | Resets the talk sound manager before a conversation: clears the position in the sound order, the number of queued sounds and the speaking character, and fills the queue with the stop marker. |
| `cmn::TalkSoundManager::setVoice` | `0x02018294` | Sets which character is speaking, so the right text voice pitch can be chosen later. |
| `cmn::TalkSoundManager::setMessageSound` | `0x0201829c` | Chooses the blip sounds played as message text appears: the default voice for the speaker, or a queued custom order of sounds if one was set, or the voice of a given town character when it has its own. |
| `cmn::TalkSoundManager::getOrderMessageSound` | `0x02018324` | Takes the next sound from the queued custom order of text sounds and moves on; when the queue is used up it resets, and it returns the stop marker if nothing is left. |
| `cmn::TalkSoundManager::getDefaultMessageSound` | `0x02018368` | Looks up the current speaker in the character table and returns whether their text voice is high, middle or low pitched; returns no voice if the character is not found. |
| `cmn::TalkSoundManager::setOrderMessage` | `0x02018400` | Adds one sound to the end of the queued custom order of text sounds. |
| `cmn::TalkSoundManager::getCharacterVoice` | `0x02018418` | Returns the text voice pitch for a given town character by temporarily switching the speaker to that character, looking up its voice, and switching back. |
| `cmn::TalkSoundManager::getPlayerVoice` | `0x02018440` | Picks a text voice for the player's side: finds the first living party member and returns that character's voice pitch, or the middle pitch if nobody is found. |
| `cmn::TalkSoundManager::getPlayerVoice` | `0x020184ac` | A second copy of the player voice picker: finds the first living party member and returns that character's text voice pitch, or the middle pitch if none. |
| `cmn::TalkSoundManager::getMostHeroicVoice` | `0x020184d4` | Picks the voice used for the main hero's speech: looks for a living hero among the active party first, then any living member of the player's party, and falls back to the general player voice. |

### `src/main/cmn/UnkFunc02086df0.cpp`

| Function | Address | What it does |
|---|---|---|
| `func_02086df0` | `0x02086df0` | Tries to reserve a block of 0x190 bytes through a memory helper; if that fails it returns 1, otherwise it moves a running counter on by 0x1b and returns 0. Purpose not identified; called once from the game application code. |
| `unkfunc_dqv_02086e24` | `0x02086e24` | Returns whether a global counter has reached a specific value (0x28e7); it is checked by the global game code, and the meaning of that value is not identified. |

### `src/main/cmn/WorldLocation.cpp`

| Function | Address | What it does |
|---|---|---|
| `cmn::WorldLocation::calcWorldPos` | `0x020185b0` | Wraps a map position around the edges of the field: if x or y goes below zero or past the map's size, the map's width or height is added or taken away, so the world loops like a globe. |
| `cmn::WorldLocation::calcPaletteRate` | `0x02018614` | Blends the red, green and blue light values of two time of day colour settings by a ratio, to get the in-between screen tint (used for the day and night colour change). |
| `cmn::WorldLocation::calcPaletteRate` | `0x020186c8` | Another build of the same colour blend: mixes two time of day tint settings by a ratio and returns the in-between red, green and blue values. |
| `cmn::WorldLocation::calcYamiPaletteRate` | `0x020187a0` | Returns the dark (cave or night style) screen tint by blending two fixed colour settings at full strength. |
| `cmn::WorldLocation::setCurrentTimeZone` | `0x020187c0` | Looks at the world clock, finds which time of day period (such as morning or night) it falls in from the time zone table, and stores that period in the game state. |
| `cmn::WorldLocation::getCurrentTimeZone` | `0x02018844` | Returns the current time of day period (morning, noon, night and so on) by looking the world clock up in the time zone table; morning if nothing matches. |
| `cmn::WorldLocation::unkfunc_dqv_020188b8` | `0x020188b8` | Looks up the world clock in the time zone table and returns an extra value stored with that period; its meaning is not identified. |
| `cmn::WorldLocation::unkfunc_dqv_0201892c` | `0x0201892c` | A small function that always returns 0. |
| `cmn::WorldLocation::unkfunc_dqv_02018930` | `0x02018930` | Returns the world clock value that starts the second time of day period (the end of the one before it plus one). |
| `cmn::WorldLocation::unkfunc_dqv_02018960` | `0x02018960` | Returns the world clock value that starts the fourth time of day period (the end of the one before it plus one). |
| `cmn::WorldLocation::unkfunc_dqv_02018990` | `0x02018990` | Returns the world clock value that starts the sixth time of day period (the end of the one before it plus one). |
| `cmn::WorldLocation::unkfunc_dqv_020189c0` | `0x020189c0` | Returns the world clock value that starts the eighth time of day period (the end of the one before it plus one). |
| `cmn::WorldLocation::unkfunc_dqv_020189f0` | `0x020189f0` | Returns 1 if the current map's field type is 0, otherwise 0; the argument is not used. |
