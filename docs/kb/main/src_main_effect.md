# main: The main program: src/main/effect

[Back to the modules](../README.md)

### `src/main/effect/ScreenEffect.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffect::ScreenEffect` | `0x020282e8` | Sets up a screen effect (the transition that breaks the captured screen into tiles) with a 32 by 24 grid and no tiles yet allocated. |
| `ScreenEffect::ScreenEffect` | `0x02028324` | Sets up a screen effect (the transition that breaks the captured screen into tiles) with a 32 by 24 grid and no tiles yet allocated; a second compiled copy of the same constructor. |
| `ScreenEffect::~ScreenEffect` | `0x02028360` | Destructor of the screen effect; it does nothing. |
| `ScreenEffect::~ScreenEffect` | `0x02028364` | Destructor of the screen effect; it does nothing (a second compiled copy). |
| `ScreenEffect::start` | `0x02028368` | Starts a screen transition: resets the effect's camera, sets the blur, clears its progress flags and loads the standard flat picture shape and texture corners used for the captured screen. |
| `ScreenEffect::setupTiles` | `0x020284cc` | Prepares the transition's tiles: after a short wait it asks for a capture of the screen, then cuts the picture into a grid of small quads, each with its own corner positions, texture coordinates and centre. Returns 1 once the grid is built. |
| `ScreenEffect::terminate` | `0x02028714` | Ends the screen effect: forgets the tile grid and shuts down the effect's camera. |
| `ScreenEffect::update` | `0x0202872c` | Each frame, moves the transition along: first builds the tiles (and during that wait freezes the town or field scene), then waits until the screen capture is finished, and sets the flags that say it is ready to draw. |
| `ScreenEffect::setPolygonParams` | `0x020287e8` | Sets the 3D drawing options for the transition's tiles: which texture copy to use (it alternates every frame) and the polygon's transparency and ID. |
| `ScreenEffect::draw` | `0x02028828` | Draws the basic screen effect once it is ready: puts every tile of the captured screen back in place as a textured quad, so the picture looks unchanged until a subclass moves the tiles. |
| `ScreenEffect::isEnd` | `0x0202895c` | Tells whether the basic screen effect has run long enough to end (its counter has passed 60). |
| `__sinit_0208b6d8` | `0x0208b6d8` | Start-up code the compiler generated for this file's global objects (the shared tile shape and texture corner data of the screen effects). |

### `src/main/effect/ScreenEffectCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffectCamera::ScreenEffectCamera` | `0x02028cb4` | Constructor of the screen effect camera; it does nothing itself. |
| `ScreenEffectCamera::~ScreenEffectCamera` | `0x02028cc0` | Destructor of the screen effect camera; it does nothing. |
| `ScreenEffectCamera::getSingleton` | `0x02028cc4` | Returns the one shared screen effect camera, creating it the first time. |
| `ScreenEffectCamera::initialize` | `0x02028d00` | Sets up the effect camera with its fixed target, distance, angle and field of view. |
| `ScreenEffectCamera::terminate` | `0x02028d40` | Shuts the effect camera down; it does nothing. |
| `ScreenEffectCamera::draw` | `0x02028d44` | Applies the effect camera so the following 3D drawing uses it. |
| `__sinit_0208b8a4` | `0x0208b8a4` | Start-up code the compiler generated for this file's global objects (the effect camera's fixed settings). |

### `src/main/effect/ScreenEffectManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffectManager::initialize` | `0x020291a0` | Resets the screen effect manager. If a flag says a door transition is pending (seemingly after arriving through a door or stairs), it also starts the blur and queues the travel-through-door action. |
| `ScreenEffectManager::execute` | `0x020291ec` | Each frame, advances the running screen effect: counts frames, plays a sound at frame 15 for two of the effects, fades back in for the reversed door transition, and updates the effect. |
| `ScreenEffectManager::draw` | `0x02029280` | Draws the current screen effect: the white flash for effect 1, otherwise whichever tile effect is running. |
| `ScreenEffectManager::terminate` | `0x0202929c` | Stops the running screen effect and clears the manager's state, if there is one. |
| `ScreenEffectManager::stopEffect` | `0x020292b8` | Stops the running effect, and for the door effect restores the screen that had been set aside; also switches the blur mode off. |
| `ScreenEffectManager::startEffect` | `0x020292f0` | Starts a screen effect by number (white flash, door travel, or one of the other tile effects), including the reversed fade-in after a door, then freezes the characters' animations in town or on the field map. |
| `ScreenEffectManager::isEffectDrawing` | `0x020293b4` | Tells whether the running screen effect has reached the stage where it is drawing. |
| `ScreenEffectManager::isEffectStarted` | `0x020293d0` | Tells whether the running screen effect has started. |
| `ScreenEffectManager::isEnd` | `0x020293e8` | Tells whether the screen effect is finished (true if none is running). When it ends it unfreezes the town or field scene and the characters' animations. |
| `ScreenEffectManager::startWhiteFlash` | `0x0202944c` | Starts the white flash: fades the sprites to white over 30 frames, locks the player in town and plays a sound. |
| `ScreenEffectManager::updateWhiteFlash` | `0x020294a8` | Steps the white flash: when the fade to white is complete it starts the fade back out, and when that finishes it plays a sound, unlocks the player and ends the effect. |
| `ScreenEffectManager::~ScreenEffectManager` | `0x02029514` | Destructor of the screen effect manager; it does nothing itself. |
| `__sinit_0208b8f4` | `0x0208b8f4` | Start-up code the compiler generated for this file's global objects (the screen effect manager and its effects). |

### `src/main/effect/ScreenEffectRanaruta.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffectRanaruta::start` | `0x02028d4c` | Starts the ripple transition (seemingly the one for the Ranaruta travel spell): full grid, picks ten tiles for the wave to run along and sets the wave speed, then starts the base effect. |
| `ScreenEffectRanaruta::draw` | `0x02028d9c` | Draws the ripple transition: smooths the depth of the tiles with their neighbours so they sway like water, pushes a travelling wave through ten tiles, and tints the picture (a different tint at night). |
| `ScreenEffectRanaruta::isEnd` | `0x020290b8` | Tells whether the ripple transition is over (its frame count has passed 60). |
| `ScreenEffectRanaruta::setSharedVertexZ` | `0x020290c8` | Sets the depth of one corner of a tile and copies it to the matching corners of the neighbouring tiles, so the corner stays joined with them. |

### `src/main/effect/ScreenEffectRiremito.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffectRiremito::start` | `0x02028970` | Starts the spinning-pieces transition (seemingly the one for the Riremito spell): a single piece covering the screen, starting values cleared, then the base effect starts. |
| `ScreenEffectRiremito::draw` | `0x020289c8` | Draws the spinning-pieces transition by calling its drawing routine. |
| `ScreenEffectRiremito::isEnd` | `0x020289d0` | Tells whether the spinning-pieces transition is over (its frame count has passed 60). |
| `ScreenEffectRiremito::unkfunc_0202c6e8` | `0x020289e4` | Draws the spinning-pieces transition: copies of the captured screen spin and fly off toward the four screen corners, fading out over time. |

### `src/main/effect/ScreenEffectTravelDoor.cpp`

| Function | Address | What it does |
|---|---|---|
| `ScreenEffectBattle::start` | `0x02029548` | Starts the battle-entry transition: full tile grid, starting angles set, then the base effect starts. |
| `ScreenEffectBattle::unkfunc_020302e0` | `0x02029588` | Decides how one tile of the battle-entry transition moves this frame: if its column's turn has come it slides down and gets a tilt angle, with a random pick of which of two timers drives it. |
| `ScreenEffectBattle::draw` | `0x02029600` | Draws the battle-entry transition: every tile of the captured screen is moved and tilted as it falls away in waves, with the timers and angles advancing each frame. |
| `ScreenEffectBattle::isEnd` | `0x02029818` | Tells whether the battle-entry transition is over (its timer has passed 75). |
| `ScreenEffectTravelDoor::start` | `0x02029828` | Starts the door travel transition: full tile grid, rotation set to start and the direction set to forward, then the base effect starts. |
| `ScreenEffectTravelDoor::draw` | `0x02029868` | Draws the door travel transition: the captured screen is rotated and each tile is pulled toward the centre (or pushed back out when reversed), with extra blur at the end of the reverse version. |
| `ScreenEffectTravelDoor::isEnd` | `0x02029b64` | Tells whether the door travel transition is over (more than 50 frames), resetting the blur and the direction when it is. |
| `ScreenEffectTravelDoor::setReverse` | `0x02029ba4` | Chooses the door travel transition's direction (forward or reversed) and sets the starting rotation and speed to match. |
