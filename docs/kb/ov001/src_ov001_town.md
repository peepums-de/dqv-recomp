# ov001: Towns and dungeons: src/ov001/town

[Back to the modules](../README.md)

### `src/ov001/town/BillboardItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `BillboardItem::BillboardItem` | `0x0214e7f4` | Constructor of the item billboard (a flat picture that always faces the camera, used for items lying in the field); sets nothing up yet. |
| `BillboardItem::~BillboardItem` | `0x0214e828` | Destructor of the item billboard; nothing to do. |
| `BillboardItem::setup` | `0x0214e840` | Prepares an item billboard from a named picture file: loads the picture, waits for it, sets the quad and its texture coordinates, normal size, full opacity and a draw ID. |
| `BillboardItem::setVertex` | `0x0214e8a0` | Sets the corner positions of the item billboard's quad, passing them to the general billboard. |
| `BillboardItem::setTexCoord` | `0x0214e8a8` | Sets which part of the picture the item billboard shows, passing the texture coordinates to the general billboard. |
| `BillboardItem::setup` | `0x0214e8b0` | Prepares an item billboard that shows a menu item icon: loads the picture, unpacks the chosen icon (whichever compression it uses), rearranges its pixels into the 3D texture layout, copies the colour palette and uploads it all to video memory. |
| `BillboardItem::draw` | `0x0214ea20` | Draws the item billboard, using the general billboard drawing. |
| `BillboardItem::cleanup` | `0x0214ea28` | Removes the item billboard from the scene and frees its picture data. |
| `__sinit_ov001_02150194` | `0x02150194` | Start-up code for the billboard item file: builds the file's shared constants once, the four corner points and picture coordinates of the flat item icon and its normal size. |

### `src/ov001/town/DqvSugorokuCommand.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSugorokuCommand::initialize` | `0x0214ad44` | Empty default for the start step of a sugoroku (board game) command; commands that need no setup use it as is. |
| `DqvSugorokuCommand::terminate` | `0x0214ad48` | Empty default for the end step of a sugoroku (board game) command; commands that need no cleanup use it as is. |

### `src/ov001/town/DqvSugorokuParts.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvSugorokuPanels::DqvSugorokuPanels` | `0x0214d290` | Builds the sugoroku board's panel drawer in its empty starting state; the real setup happens later in load. |
| `DqvSugorokuPanels::~DqvSugorokuPanels` | `0x0214d394` | Tears down the sugoroku panel drawer; nothing extra to release. |
| `DqvSugorokuPanels::load` | `0x0214d3ac` | Loads the board's panel picture sheet into video memory and cuts it into 70 square 32 pixel panel pictures, so each board square can pick its picture by number. Also takes the corner shape the panels are drawn with. |
| `DqvSugorokuPanels::drawPanel` | `0x0214d568` | Draws one board panel: picks the picture for the given panel number, puts it at the given spot and draws it. |
| `DqvSugorokuPanels::cleanup` | `0x0214d590` | Frees the panel picture from video memory and releases its loaded file. |
| `DSSAScreenObject::DSSAScreenObject` | `0x0214d5a8` | Creates a screen-space animated object (a 2D animation drawn straight on the screen); nothing is set up beyond the base object. |
| `DqvSugorokuDice::DqvSugorokuDice` | `0x0214d5c8` | Builds the sugoroku die in its empty starting state; the files are loaded later. |
| `DqvSugorokuDice::~DqvSugorokuDice` | `0x0214d5f4` | Tears down the sugoroku die; nothing extra to release. |
| `DqvSugorokuDice::load` | `0x0214d614` | Loads the die's picture file and its twelve animations (the rolls and the face numbers) and marks it as not playing. |
| `DqvSugorokuDice::start` | `0x0214d684` | Starts the die rolling animation for the given result number (1 to 6). |
| `DqvSugorokuDice::execute` | `0x0214d6a8` | Each frame, while the die is rolling, draws it (on every other display frame, so it flickers by design) and advances the animation; when the roll ends it marks the die as finished. |
| `DqvSugorokuDice::drawNumber` | `0x0214d714` | Draws the resting face of the die for a given number (on every other display frame). |
| `DqvSugorokuDice::cleanup` | `0x0214d738` | Releases the die's twelve animations, its picture in video memory and its loaded file. |
| `DqvSugorokuArrow::DqvSugorokuArrow` | `0x0214d760` | Builds the sugoroku arrow drawer in its empty starting state. |
| `DqvSugorokuArrow::~DqvSugorokuArrow` | `0x0214d870` | Tears down the sugoroku arrow drawer; nothing extra to release. |
| `DqvSugorokuArrow::load` | `0x0214d888` | Loads the arrow picture sheet into video memory and cuts it into six 16 pixel animation frames. Starts the animation at frame 0 with a slowdown of 8 display frames per picture. |
| `DqvSugorokuArrow::draw` | `0x0214da30` | Draws the board arrow at a spot, turned to its direction, using the animation frame for the current time, then moves the animation on one step. |
| `DqvSugorokuArrow::cleanup` | `0x0214da7c` | Frees the arrow picture from video memory and releases its loaded file. |
| `DqvSugorokuArrow::setDirection` | `0x0214da94` | Sets which way the board arrow points (its turn around the up axis). |

### `src/ov001/town/DqvTownAction13.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction13::setup` | `0x0212f8d4` | Gets the town version of the Ranaruta (day and night swap) action ready and lets it take over right away. |
| `DqvTownAction13::execute` | `0x0212f8e0` | Each frame while the Ranaruta action runs, just calls its update. |
| `DqvTownAction13::update` | `0x0212f8ec` | Waits for the screen effect to finish, then hands control back to the player. If the spell was really cast, it swaps day and night: night becomes day and any other time becomes night. Returns the walking action to switch to when done, or -1 to keep going. |
| `DqvTownAction13::unkfunc_dqv_0212f96c` | `0x0212f96c` | Starts the Ranaruta spell in town: locks the player's controls, starts the screen effect (set up to match whether it is night now) and marks the action as running. |
| `DqvTownAction13::isEnd` | `0x0212f9b0` | Tells whether the screen effect used by the Ranaruta action has finished. |

### `src/ov001/town/DqvTownAction14.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction14::setup` | `0x0212f9c0` | Gets the town version of the Riremito (leave the place) action ready and lets it take over right away. |
| `DqvTownAction14::execute` | `0x0212f9c8` | Each frame while the Riremito action runs, just calls its update. |
| `DqvTownAction14::update` | `0x0212f9d4` | Waits for the screen effect to finish, then gives the player control back and sets the exit. Going to the world map, it puts the party on the ship for the sea maps that need it and leaves by the world map exit; otherwise it leaves to another town by the stored exit. Returns the walking action when done, or -1 to keep going. |
| `DqvTownAction14::isEnd` | `0x0212fa90` | Tells whether the screen effect used by the Riremito action has finished. |
| `DqvTownAction14::unkfunc_dqv_0212faa0` | `0x0212faa0` | Starts the Riremito spell in town: locks the player's controls, starts its screen effect and takes the party off any ride. |

### `src/ov001/town/DqvTownAction15.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction15::setup` | `0x0212fd08` | Gets action 15 ready and lets it take over right away. |
| `DqvTownAction15::execute` | `0x0212fd10` | Does nothing; action 15 needs no per-frame work. |
| `DqvTownAction15::update` | `0x0212fd14` | Once the screen fade is done, fades in from white, plays a sound and opens a message. The message is a different one when the only member left outside the carriage is alone. Then returns to the walking action. |
| `DqvTownAction15::unkfunc_dqv_0212fd94` | `0x0212fd94` | Fades the screen out to white and rewinds action 15 to its first step. |

### `src/ov001/town/DqvTownAction16.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction16::setup` | `0x0212facc` | Gets the travel door action ready, with no exit chosen and not in reverse. |
| `DqvTownAction16::execute` | `0x0212fad8` | Each frame while the travel door action runs, just calls its update. |
| `DqvTownAction16::update` | `0x0212fae4` | When the screen effect ends, finishes the travel door. Going in, it leaves by the chosen exit (to a town or another place) and notes it in the party info. Coming back (reverse), it rebuilds the map: reloads the characters and shadows, turns the map's drawing and update parts back on and reloads the stage. Meanwhile it keeps the player's feet on the ground and flags the map link. |
| `DqvTownAction16::unkfunc_dqv_0212fcb4` | `0x0212fcb4` | Starts a travel door: starts the screen effect (played backwards when coming back), locks the player's controls and the map link, and remembers the exit. |
| `DqvTownAction16::isEnd` | `0x0212fcf8` | Tells whether the screen effect used by the travel door has finished. |

### `src/ov001/town/DqvTownAction18.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction18::setup` | `0x0212f580` | Gets the ice sliding action ready. If a slide was interrupted by a battle, it takes the saved slide back up and locks the controls; otherwise it does not start. |
| `DqvTownAction18::execute` | `0x0212f5c0` | Each frame while sliding on ice, moves the player one step the way they face and checks for walls. The slide stops when the player is blocked, leaves the ice, or slides too long,. Also checks for damage floors under the player. |
| `DqvTownAction18::update` | `0x0212f740` | Decides what ends the ice slide each frame: a fall, stairs or a door being entered, or the slide stopping after a short delay. While still sliding it checks damage floors and random battles; a battle saves the slide so it can go on after. Returns the next action, or -1 to keep sliding. |
| `DqvTownAction18::unkfunc_dqv_0212f84c` | `0x0212f84c` | Starts an ice slide when the player steps onto ice and has moved: snaps the facing to the nearest of four directions, remembers the start spot and locks the controls. Returns the slide action, or -1 if not on ice. |

### `src/ov001/town/DqvTownAction19.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction19::setup` | `0x02129e38` | Gets the minecart ride ready: clears its state and sound flags. If the ride is continuing from another map, it puts the cart back on the rails near the party, locks the controls and restores the dust or sparks effect, then takes over the player. |
| `DqvTownAction19::execute` | `0x02129fa4` | Each frame moves the minecart according to its state: following a path, rolling along the rails (with wall checks, cart position update and rising dust or sparks), a jump arc over a gap, or forward moves of a jump. In one state the cart carries a second object with the second party member. |
| `DqvTownAction19::unkVirtual_0c` | `0x0212a2f4` | Stops the minecart's rolling, braking and running sounds if they are playing; used when the ride ends. |
| `DqvTownAction19::unkfunc_dqv_0212a340` | `0x0212a340` | Applies the effects of the rail point the cart has just reached: a shake and braking sound for a stop point, rolling sounds and sparks on some rails, a jump on the next gap, a rail switch that toggles, and dust puffs by the cart's heading. |
| `DqvTownAction19::unkfunc_dqv_0212a63c` | `0x0212a63c` | Picks the dust or spark sprite that matches which way the cart is heading, and whether to flip it. Returns the sprite number. |
| `DqvTownAction19::unkfunc_dqv_0212a6d0` | `0x0212a6d0` | If a jump is waiting, starts it: aims at the next rail point, sets a fixed jump length and switches the cart to its jump state. Returns 1 if a jump started, otherwise 0. |
| `DqvTownAction19::unkfunc_dqv_0212a7b0` | `0x0212a7b0` | Sets up a second rail object (by its id) to move toward the next rail point from where it is now. |
| `DqvTownAction19::unkfunc_dqv_0212a844` | `0x0212a844` | Moves that second rail object one step along its path and updates its position. At each point it heads for the next one; at the end of the line it stops and stops the running sound. |
| `DqvTownAction19::unkfunc_dqv_0212a8d8` | `0x0212a8d8` | Puts the cart on the rail point nearest to it and sets it moving toward the next point, ready for the rolling state. |
| `DqvTownAction19::unkfunc_dqv_0212a980` | `0x0212a980` | Sends the cart toward the given rail point at the given speed. If that is the last point of a line, it also faces the cart the way it was heading. |
| `DqvTownAction19::unkfunc_dqv_0212aa34` | `0x0212aa34` | Handles the cart reaching the end of a rail line: snaps its facing to the nearest of eight directions. If the line leads to another map, it queues that map change and hands control back; otherwise it begins the final hop off the end. |
| `DqvTownAction19::update` | `0x0212ab54` | The minecart's main update, one step per frame by state: the first approach, rolling along the rails, picking the next point or ending the line, a jump, a braking stop with camera shake, and a slow roll in. At the end it releases the player back to walking. Returns the walking action when done, or -1 to keep going. |
| `TownPlayerManager::unkVirtual_1c` | `0x0212af0c` | Tells the party to start walking up to the leader (sets the move-first flag). |
| `TownPlayerManager::unkVirtual_20` | `0x0212af20` | Tells whether the party is still walking up to the leader. |
| `__sinit_ov001_0214f068` | `0x0214f068` | Start-up code for the minecart file: builds its shared constants once (the cart's speeds, the jump length and two other values). |

### `src/ov001/town/DqvTownAction20.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction20::setup` | `0x0212e10c` | Gets the map object action ready: empties its list of five handlers, registers four handlers with their own number sets, and prepares each one. |
| `DqvTownAction20::execute` | `0x0212e1d4` | Each frame, runs the per-frame step of the current handler, if there is one. |
| `DqvTownAction20::update` | `0x0212e1ec` | Asks the current handler whether it is finished; if so, returns the next action to switch to, otherwise -1. |
| `DqvTownAction20::unkfunc_dqv_0212e210` | `0x0212e210` | Looks through the five handlers for one that wants to start (one that does not answer -1). The first that does becomes current and the given next action is stored. Returns its answer, or -1 if none start. |
| `DqvTownAction20::add` | `0x0212e240` | Adds a handler to the first free place of the action's list of five. |

### `src/ov001/town/DqvTownBattleTables.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvBattleTables::unkfunc_dqv_0214e1a4` | `0x0214e1a4` | Loads the eight level data tables a town needs: fog, background colour, colour correction, furniture, furniture parameters, mirror messages, booby traps and map camera. |
| `DqvBattleTables::unkfunc_dqv_0214e1c8` | `0x0214e1c8` | Frees the eight level data tables loaded for a town (fog, background colour, colour correction, furniture, furniture parameters, mirror messages, booby traps, map camera). |

### `src/ov001/town/DqvTownPart02129554.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart02129554::DqvTownPart02129554` | `0x02129554` | Builds town part 20 in its empty starting state. |
| `DqvTownPart02129554::~DqvTownPart02129554` | `0x02129568` | Tears down town part 20; nothing extra to release. |
| `DqvTownPart02129554::initialize` | `0x02129574` | Starts town part 20 by starting the specialty marks object it forwards to. |
| `DqvTownPart02129554::terminate` | `0x02129580` | Shuts down the town's specialty marks (the rising icons that show each town's specialty over its map objects) when this town part is closed. |
| `DqvTownPart02129554::execute` | `0x0212958c` | Each frame, runs the specialty marks (the rising icons shown over map objects on the specialty map). |
| `DqvTownPart02129554::draw` | `0x02129598` | Draws the specialty marks. |

### `src/ov001/town/DqvTownPart02129df8.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart02129df8::DqvTownPart02129df8` | `0x02129df8` | Creates the town part that runs the world image map. |
| `DqvTownPart02129df8::~DqvTownPart02129df8` | `0x02129e0c` | Destroys the town part that runs the world image map. |
| `DqvTownPart02129df8::initialize` | `0x02129e18` | Does nothing; the world image map part needs no setup here. |
| `DqvTownPart02129df8::terminate` | `0x02129e1c` | Does nothing; the world image map part needs no cleanup here. |
| `DqvTownPart02129df8::execute` | `0x02129e20` | Each frame, runs the world image map object. |
| `DqvTownPart02129df8::draw` | `0x02129e2c` | Draws the world image map object. |

### `src/ov001/town/DqvTownPart0212d8bc.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger0212d84c::check` | `0x0212d84c` | Town trigger that fires while the scene is not being drawn or the rename circle is running. It then stops every character's walking animation so nobody moves in the background. |
| `DqvTownTrigger0212d84c::start` | `0x0212d874` | Starts the event that follows the character-freeze trigger by calling a helper that is not yet named. |
| `DqvTownTrigger0212d84c::isEnd` | `0x0212d87c` | Reports this trigger as finished straight away. |
| `DqvTownTrigger0212d880::check` | `0x0212d880` | Town trigger that fires while a screen effect (a full-screen flash or colour change) is active. |
| `DqvTownTrigger0212d880::isEnd` | `0x0212d894` | Reports whether the running screen effect has finished; when it has, stops the effect and lets the town carry on. |
| `DqvTownTrigger0212d880::start` | `0x0212d8b4` | Starts the event that follows the screen effect trigger by calling a helper that is not yet named. |
| `DqvTownPart0212d8bc::DqvTownPart0212d8bc` | `0x0212d8bc` | Creates the town part that runs screen effects. |
| `DqvTownPart0212d8bc::~DqvTownPart0212d8bc` | `0x0212d8d0` | Destroys the town part that runs screen effects. |
| `DqvTownPart0212d8bc::initialize` | `0x0212d8dc` | Sets up the screen effect manager when the town opens. |
| `DqvTownPart0212d8bc::terminate` | `0x0212d8ec` | Shuts down the screen effect manager when the town closes. |
| `DqvTownPart0212d8bc::execute` | `0x0212d8fc` | Each frame, when a screen effect has just started, switches off drawing of fifteen of the scene's other parts so the effect shows alone, then runs the effect manager. |
| `DqvTownPart0212d8bc::draw` | `0x0212d9c8` | Draws the current screen effect. |

### `src/ov001/town/DqvTownPart0212e640.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart0212e640::DqvTownPart0212e640` | `0x0212e640` | Creates one of the town's parts (the one that runs a stage-level object, as the world map does). |
| `DqvTownPart0212e640::~DqvTownPart0212e640` | `0x0212e654` | Destroys that town part. |
| `DqvTownPart0212e640::initialize` | `0x0212e660` | Starts the stage-level object this part runs, by calling its setup function. |
| `DqvTownPart0212e640::terminate` | `0x0212e66c` | Shuts that object down when the part closes. |
| `DqvTownPart0212e640::execute` | `0x0212e678` | Each frame, runs that stage-level object. |
| `DqvTownPart0212e640::draw` | `0x0212e684` | Draws that stage-level object. |

### `src/ov001/town/DqvTownPart0212f530.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart0212f530::DqvTownPart0212f530` | `0x0212f530` | Creates the town part that runs the stage effects. |
| `DqvTownPart0212f530::~DqvTownPart0212f530` | `0x0212f544` | Destroys the town part that runs the stage effects. |
| `DqvTownPart0212f530::initialize` | `0x0212f550` | Sets up the town's stage object (time-of-day colours, darkness, booby traps, the block puzzle and lights) when the town opens. |
| `DqvTownPart0212f530::terminate` | `0x0212f55c` | Shuts the town's stage object down when the town closes. |
| `DqvTownPart0212f530::execute` | `0x0212f568` | Each frame, runs the town's stage object (colour changes, darkness, traps, block puzzle, lights). |
| `DqvTownPart0212f530::draw` | `0x0212f574` | Draws the town's stage object. |

### `src/ov001/town/DqvTownPart02130698.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart02130698::DqvTownPart02130698` | `0x02130698` | Creates the town part that runs the shop list. |
| `DqvTownPart02130698::~DqvTownPart02130698` | `0x021306ac` | Destroys the town part that runs the shop list. |
| `DqvTownPart02130698::initialize` | `0x021306b8` | When the town opens, hands the town's shop list map to the shop control so shops can be listed on the town map. |
| `DqvTownPart02130698::terminate` | `0x021306cc` | Clears the shop list map when the town closes. |
| `DqvTownPart02130698::execute` | `0x021306dc` | Each frame, runs the shop control and then the shop list map. |
| `DqvTownPart02130698::draw` | `0x021306f4` | Draws the shop list map. |
| `__sinit_ov001_0214f4f4` | `0x0214f4f4` | Static start-up code for this unit; seems to build the shop list map object and register its clean-up, so it exists before the town opens. |

### `src/ov001/town/DqvTownPart02130704.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart02130704::DqvTownPart02130704` | `0x02130704` | Creates the town's main controller part, which holds the list of the town's triggers (the checks that start events). |
| `DqvTownPart02130704::~DqvTownPart02130704` | `0x0213094c` | Destroys the town's main controller part and the objects it holds. |
| `DqvTownPart02130704::initialize` | `0x02130a8c` | Sets up the town when it opens: fills the trigger list with the town's 29 triggers in priority order (screen effect, messages, X button menu, shop, falling, actions, walking animation, locks and so on), then switches on the scene parts that should run and holds the ones that events start later. |
| `DqvTownPart02130704::terminate` | `0x02130d10` | Does nothing; the main controller needs no cleanup here. |
| `DqvTownPart02130704::execute` | `0x02130d14` | Each frame, runs the trigger list so the highest-priority trigger that fires can start its event. |
| `DqvTownPart02130704::draw` | `0x02130d20` | Does nothing; the main controller draws nothing itself. |
| `DqvTownTrigger02130d24::check` | `0x02130d24` | Town trigger for the X button: when X is pressed and no fade is running, opens the field menu. |
| `DqvTownTrigger02130d24::isEnd` | `0x02130d5c` | Reports the menu trigger as finished once the menu has closed. |
| `DqvTownTrigger02130d24::start` | `0x02130d70` | Starts the event that follows the X button menu trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130d78::check` | `0x02130d78` | Town trigger for message windows: when the town has asked for a message, opens the message window and clears the request. |
| `DqvTownTrigger02130d78::isEnd` | `0x02130da4` | Waits until the message window has closed. If a fade was requested meanwhile, it fades the sprites out (to white if they were fading in from black, otherwise to black) over 30 frames and restarts the town's music. |
| `DqvTownTrigger02130d78::start` | `0x02130e0c` | Starts the event that follows the message trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130e14::check` | `0x02130e14` | Town trigger for shops: fires when the shop menu has been asked for, and sets the shop control up. |
| `DqvTownTrigger02130e14::isEnd` | `0x02130e30` | Reports the shop trigger as finished once the shop menu has closed. |
| `DqvTownTrigger02130e14::start` | `0x02130e44` | Starts the event that follows the shop trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130e4c::check` | `0x02130e4c` | Town trigger that fires while the player character is locked and cannot be moved. |
| `DqvTownTrigger02130e4c::isEnd` | `0x02130e64` | Reports the locked-player trigger as finished straight away. |
| `DqvTownTrigger02130e4c::start` | `0x02130e68` | Starts the event that follows the locked-player trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130e70::check` | `0x02130e70` | Town trigger for the first check of the falling system (seems to be the landing after a fall); passes along that object's answer. |
| `DqvTownTrigger02130e70::isEnd` | `0x02130e7c` | Reports the landing trigger as finished straight away. |
| `DqvTownTrigger02130e70::start` | `0x02130e80` | Starts the event that follows the landing trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130e88::check` | `0x02130e88` | Town trigger for the second check of the falling system (seems to be its counter); passes along that object's answer. |
| `DqvTownTrigger02130e88::isEnd` | `0x02130e94` | Reports the falling counter trigger as finished straight away. |
| `DqvTownTrigger02130e88::start` | `0x02130e98` | Starts the event that follows the falling counter trigger by calling a helper that is not yet named. |
| `DqvTownTrigger02130ea0::check` | `0x02130ea0` | Town trigger for the player's actions. Fires on a menu action chosen from the field menu, while a booby trap is running (one map type), while the sliding-block puzzle is active or pushed (one map), on a map link such as stairs or a door, when the player is remotely controlled, or when a town message is waiting. |
| `DqvTownTrigger02130ea0::isEnd` | `0x02130f58` | Reports the player action trigger as finished straight away. |
| `DqvTownTrigger02130ea0::start` | `0x02130f5c` | Starts the event that follows the action trigger: the message event if a message is waiting, otherwise the ordinary action event. |
| `DqvTownTrigger02130f78::check` | `0x02130f78` | Town trigger that always fires and calls one shared check each frame (the same one the world map uses). |
| `DqvTownTrigger02130f78::isEnd` | `0x02130f88` | Reports that trigger as finished straight away. |
| `DqvTownTrigger02130f78::start` | `0x02130f8c` | Starts the event that follows that trigger by calling a helper that is not yet named. |

### `src/ov001/town/DqvTownPart0213140c.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart0213140c::DqvTownPart0213140c` | `0x0213140c` | Constructor of the town part that runs the town's walking characters (townspeople and the like). It only sets the part up as an object, with no other work. |
| `DqvTownPart0213140c::~DqvTownPart0213140c` | `0x02131420` | Destructor of the town characters part; nothing to clean up itself. |
| `DqvTownPart0213140c::initialize` | `0x0213142c` | Starts the town characters part by telling the town character manager to initialize. |
| `DqvTownPart0213140c::terminate` | `0x02131438` | Shuts the town characters part down: puts back the default offsets and height used for drawing a sleeping character (for example in an inn bed), then tells the town character manager to terminate. |
| `DqvTownPart0213140c::execute` | `0x02131490` | Each frame, lets the town character manager update all the characters (movement, talking, animation). |
| `DqvTownPart0213140c::draw` | `0x0213149c` | Draws the town's characters through the town character manager. |

### `src/ov001/town/DqvTownParts.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownPart02130f94::DqvTownPart02130f94` | `0x02130f94` | Constructor of the town part that sets up monster encounters in town. It only builds the object. |
| `DqvTownPart02130f94::~DqvTownPart02130f94` | `0x02130fa8` | Destructor of the town encounter part; nothing to clean up itself. |
| `DqvTownPart02130f94::initialize` | `0x02130fb4` | Tells the encounter system which random encounters belong to this town or dungeon map, from the current map number, the time of day and a state value, when the field starts. |
| `DqvTownPart02130f94::terminate` | `0x02130fe4` | Nothing to do when this town part shuts down. |
| `DqvTownPart02130f94::execute` | `0x02130fe8` | Nothing to do each frame for this town part. |
| `DqvTownPart02130f94::draw` | `0x02130fec` | Nothing to draw for this town part. |
| `DqvTownPart02130ff0::DqvTownPart02130ff0` | `0x02130ff0` | Constructor of the town part that handles furniture and similar map objects. It only builds the object. |
| `DqvTownPart02130ff0::~DqvTownPart02130ff0` | `0x02131004` | Destructor of the town furniture part; nothing to clean up itself. |
| `DqvTownPart02130ff0::initialize` | `0x02131010` | Starts the town furniture part by telling the furniture manager to initialize. |
| `DqvTownPart02130ff0::terminate` | `0x0213101c` | Shuts the town furniture part down through the furniture manager. |
| `DqvTownPart02130ff0::execute` | `0x02131028` | Each frame, lets the town furniture manager update the furniture objects. |
| `DqvTownPart02130ff0::draw` | `0x02131034` | Draws the town's furniture through the furniture manager. |
| `DqvTownPart02131040::DqvTownPart02131040` | `0x02131040` | Constructor of a town part that only runs one global helper each frame. It only builds the object. |
| `DqvTownPart02131040::~DqvTownPart02131040` | `0x02131054` | Destructor of that town part; nothing to clean up itself. |
| `DqvTownPart02131040::initialize` | `0x02131060` | Nothing to set up for this town part. |
| `DqvTownPart02131040::terminate` | `0x02131064` | Nothing to shut down for this town part. |
| `DqvTownPart02131040::execute` | `0x02131068` | Each frame, runs one global object's update step. What that object is was not identified. |
| `DqvTownPart02131040::draw` | `0x02131078` | Nothing to draw for this town part. |
| `DqvTownPart0213107c::DqvTownPart0213107c` | `0x0213107c` | Constructor of the town part that runs the menus on the field. It only builds the object. |
| `DqvTownPart0213107c::~DqvTownPart0213107c` | `0x02131090` | Destructor of the town menu part; nothing to clean up itself. |
| `DqvTownPart0213107c::initialize` | `0x0213109c` | Nothing to set up for this town part. |
| `DqvTownPart0213107c::terminate` | `0x021310a0` | Nothing to shut down for this town part. |
| `DqvTownPart0213107c::execute` | `0x021310a4` | Each frame, lets the global menu controller handle the field menus (command menu, shop and inn choices, and so on). |
| `DqvTownPart0213107c::draw` | `0x021310b4` | Nothing to draw here; the menus draw themselves elsewhere. |
| `DqvTownPart021310b8::DqvTownPart021310b8` | `0x021310b8` | Constructor of the town part that runs message windows. It only builds the object. |
| `DqvTownPart021310b8::~DqvTownPart021310b8` | `0x021310cc` | Destructor of the town message part; nothing to clean up itself. |
| `DqvTownPart021310b8::initialize` | `0x021310d8` | Nothing to set up for this town part. |
| `DqvTownPart021310b8::terminate` | `0x021310dc` | Nothing to shut down for this town part. |
| `DqvTownPart021310b8::execute` | `0x021310e0` | Each frame, lets the global message controller advance the text boxes (talk text, scrolling and waiting for a button). |
| `DqvTownPart021310b8::draw` | `0x021310f0` | Nothing to draw here; message windows draw themselves elsewhere. |
| `DqvTownPart021310f4::DqvTownPart021310f4` | `0x021310f4` | Constructor of the town part that controls the player's character. It only builds the object. |
| `DqvTownPart021310f4::~DqvTownPart021310f4` | `0x02131108` | Destructor of the town player part; nothing to clean up itself. |
| `DqvTownPart021310f4::initialize` | `0x02131114` | Starts the player's character in town: initializes the player manager and then sets the hero up on the map. |
| `DqvTownPart021310f4::terminate` | `0x02131128` | Shuts the player part down: cleans up the player manager, clears the lock on billboard sprite animations, then terminates the manager. |
| `DqvTownPart021310f4::execute` | `0x02131148` | Each frame, lets the normal field controls read the buttons and touch screen, then updates the player's character (walking, talking, using doors). |
| `DqvTownPart021310f4::draw` | `0x02131160` | Draws the player's character through the player manager. |
| `DqvTownPart0213116c::DqvTownPart0213116c` | `0x0213116c` | Constructor of the town part that handles things rising out of the ground (map objects that pop up). It only builds the object. |
| `DqvTownPart0213116c::~DqvTownPart0213116c` | `0x02131180` | Destructor of that town part; nothing to clean up itself. |
| `DqvTownPart0213116c::initialize` | `0x0213118c` | Starts the rise-up manager when the field starts. |
| `DqvTownPart0213116c::terminate` | `0x02131198` | Shuts the rise-up manager down. |
| `DqvTownPart0213116c::execute` | `0x021311a4` | Each frame, lets the rise-up manager update its objects. |
| `DqvTownPart0213116c::draw` | `0x021311b0` | Draws the rising objects through the rise-up manager. |
| `TownEventCount::TownEventCount` | `0x021311bc` | Constructor of the town event part, which runs the field's event scripts (cutscenes and map events). It only builds the object. |
| `TownEventCount::~TownEventCount` | `0x021311d0` | Destructor of the town event part; nothing to clean up itself. |
| `TownEventCount::initialize` | `0x021311dc` | Starts the town event part: clears its counters, resets the current event record, starts the script system for this map (with a special case after a certain battle result), and if the player's action state asks for it, stops the start event. For a normal stage it also looks up the town's field type from the map number and stores it, with one map number swapped for another in one state. |
| `TownEventCount::terminate` | `0x0213128c` | Shuts the town event part down by terminating the script system. |
| `TownEventCount::execute` | `0x02131298` | Each frame, marks the event part as running, lets the script system run its commands, and then clears a per-frame flag. |
| `TownEventCount::draw` | `0x021312b0` | Nothing to draw for the event part. |
| `TownEventCount::unkfunc_dqv_021312b4` | `0x021312b4` | Adds one to a counter when given 1 and takes one off for anything else; seems to track how many things currently hold the event part busy. |
| `TownEventCount::isActive` | `0x021312c8` | Returns whether that counter is above zero, meaning an event is currently active. |
| `DqvTownPart021312d8::DqvTownPart021312d8` | `0x021312d8` | Constructor of the town part that handles the map itself (stage and camera). It only builds the object. |
| `DqvTownPart021312d8::~DqvTownPart021312d8` | `0x021312ec` | Destructor of the town map part; nothing to clean up itself. |
| `DqvTownPart021312d8::initialize` | `0x021312f8` | Starts the map part: sets up the camera, the stage manager that builds the 3D map cells, a global setup call and the extra map objects. |
| `DqvTownPart021312d8::terminate` | `0x02131320` | Shuts the map part down through the stage manager. |
| `DqvTownPart021312d8::execute` | `0x0213132c` | Each frame, lets the stage manager update the map. |
| `DqvTownPart021312d8::draw` | `0x02131338` | Draws the town map through the stage manager. |
| `DqvTownPart02131344::DqvTownPart02131344` | `0x02131344` | Constructor of the town part that runs the board game (sugoroku) object. It only builds the object. |
| `DqvTownPart02131344::~DqvTownPart02131344` | `0x02131358` | Destructor of that town part; nothing to clean up itself. |
| `DqvTownPart02131344::initialize` | `0x02131364` | Starts the board game object (its board pieces, arrows and die) when the field starts. |
| `DqvTownPart02131344::terminate` | `0x02131370` | Shuts the board game object down. |
| `DqvTownPart02131344::execute` | `0x0213137c` | Each frame, updates the board game object. |
| `DqvTownPart02131344::draw` | `0x02131388` | Draws the board game object. |
| `DqvTownPart02131394::DqvTownPart02131394` | `0x02131394` | Constructor of another town part. It only builds the object; what the part does was not identified here. |
| `DqvTownPart02131394::~DqvTownPart02131394` | `0x021313a8` | Destructor of that town part; nothing to clean up itself. |
| `DqvTownPart02131394::initialize` | `0x021313b4` | Setup step of a town part (one of the pieces that run every frame in the town); it does nothing. |
| `DqvTownPart02131394::terminate` | `0x021313b8` | Shutdown step of this town part: shuts the town camera down. |
| `DqvTownPart02131394::execute` | `0x021313c4` | Per-frame update of this town part: runs the town camera's update. |
| `DqvTownPart02131394::draw` | `0x021313d0` | Per-frame drawing of this town part: draws through the town camera, then records in the town stage whether the camera in use is the main one (camera number 0) or another. |

### `src/ov001/town/DqvTownTrigger021286b0.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger021286b0::check` | `0x021286b0` | A town event trigger that fires when the party info holds request number 0x13. It puts the player at the map origin, resets the camera angle and view distance, and locks the player, which seems to set up a fixed camera scene. |
| `DqvTownTrigger021286b0::isEnd` | `0x02128740` | Ends that fixed camera scene when the player presses one of four buttons (A, B and two others): it sets up a link to extra town 0xa9, restores the normal view distance, and reports the scene as finished. |
| `DqvTownTrigger021286b0::start` | `0x021287c8` | Starts that fixed camera scene by calling a shared start routine. |
| `__sinit_ov001_0214ee78` | `0x0214ee78` | Compiler generated startup routine for the constants of this unit (the camera angle and view distance values the trigger uses); runs once when the overlay loads. |

### `src/ov001/town/DqvTownTrigger02129270.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger02129270::check` | `0x02129270` | Trigger for coming back to the town after a defeat or fall with the hero down: checks the party and the carriage record for the map, and if the hero can be revived (and no other member still walks, unless the map always allows it) it revives the hero, shows a message, resets the screen fade and starts a scene change. Returns 1 when it fired. |
| `DqvTownTrigger02129270::start` | `0x02129488` | Starts that revival scene by switching off almost all the town's running parts (menus, effects, windows) and leaving only the main one running. |
| `DqvTownTrigger02129270::isEnd` | `0x0212954c` | Says this trigger is already finished (always returns 1). |

### `src/ov001/town/DqvTownTrigger02129c08.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger02129c08::DqvTownTrigger02129c08` | `0x02129be4` | Constructor of the church recovery trigger: sets its delay counter to 30 frames. |
| `DqvTownTrigger02129c08::~DqvTownTrigger02129c08` | `0x02129bfc` | Destructor of the church recovery trigger; it only resets the delay counter to 30. |
| `DqvTownTrigger02129c08::check` | `0x02129c08` | Church trigger that runs after the party arrives at a church: locks the player, waits 30 frames, then looks up the church and its message table and shows the priest's or the sister's greeting (with the matching voice or sound), unlocks the player and resets itself. |
| `DqvTownTrigger02129c08::isEnd` | `0x02129dec` | Says this church trigger is finished (always returns 1). |
| `DqvTownTrigger02129c08::start` | `0x02129df0` | Starts the church trigger by calling a shared start routine. |

### `src/ov001/town/DqvTownTrigger0212c004.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger0212c004::DqvTownTrigger0212c004` | `0x0212bfe0` | Constructor of the church trigger for the party after a defeat: sets its delay counter to 30 frames. |
| `DqvTownTrigger0212c004::~DqvTownTrigger0212c004` | `0x0212bff8` | Destructor of that trigger; it only resets the delay counter to 30. |
| `DqvTownTrigger0212c004::check` | `0x0212c004` | Trigger for the return to a church after a wipe-out. On its first frame it revives the hero and rebuilds the party order (hero first, then humans, monsters and others at the back, wagon members reordered), then after 30 frames shows the priest's or sister's message, unlocks the player and works out where the party stands (a vehicle position from the church data) and the story flag to set. |
| `DqvTownTrigger0212c004::isEnd` | `0x0212c508` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger0212c004::start` | `0x0212c50c` | Starts the after-defeat church trigger by calling a shared start routine. |

### `src/ov001/town/DqvTownTriggers1.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownTrigger0212fdcc::DqvTownTrigger0212fdcc` | `0x0212fdac` | Constructor of the trigger that opens menus and shops from the field: starts its counter at 0 with the menu marked as open and the extra part switched off. |
| `DqvTownTrigger0212fdcc::check` | `0x0212fdcc` | Trigger that opens a field menu when one has been requested. By the request number it picks which menu to open (items, equipment, shop-like screens and so on), sometimes waiting about 30 frames first, or locking the player and waiting for a screen fade to finish, then sets up the menu system. Returns 1 while it is busy. |
| `DqvTownTrigger0212fdcc::start` | `0x0212ff38` | Starts the menu trigger: calls a shared start routine, switches one part off if the menu is not open yet, and turns another part on or off depending on the saved flag. |
| `DqvTownTrigger0212fdcc::isEnd` | `0x0212ff74` | Reports whether the menu is done: finished at once if it was not open, otherwise when the menu system has reached its closed state (8). |
| `DqvTownTrigger0212ff94::check` | `0x0212ff94` | Trigger that fires when the player has started walking onto a link to another map. |
| `DqvTownTrigger0212ff94::start` | `0x0212ffb0` | Starts the map link trigger by calling a shared start routine. |
| `DqvTownTrigger0212ff94::isEnd` | `0x0212ffb8` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger0212ffc0::check` | `0x0212ffc0` | Trigger that fires while a scripted event of the town is running. |
| `DqvTownTrigger0212ffc0::start` | `0x0212ffd4` | Starts the scripted event trigger by calling a shared start routine. |
| `DqvTownTrigger0212ffc0::isEnd` | `0x0212ffdc` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger0212ffe0::check` | `0x0212ffe0` | Trigger for the town map: when the Y button is pressed, the map icon is available and no fade is running, it opens the map screen. |
| `DqvTownTrigger0212ffe0::isEnd` | `0x02130034` | Keeps the town map open: after 30 frames it closes the map on Y (and marks that the shop list should open next) or on A or B, and finishes once the map is fully closed. |
| `DqvTownTrigger0212ffe0::start` | `0x021300ac` | Starts the town map trigger by calling a shared start routine. |
| `DqvTownTrigger021300b4::check` | `0x021300b4` | Trigger that fires when the party info holds request number 6, clearing the request. |
| `DqvTownTrigger021300b4::start` | `0x021300d8` | Starts that trigger by calling a shared start routine. |
| `DqvTownTrigger021300b4::isEnd` | `0x021300e0` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger021300e4::check` | `0x021300e4` | Trigger that fires when the game has flagged that the town's parts should change. |
| `DqvTownTrigger021300e4::start` | `0x021300f0` | Starts the part change: turns most of the town's running parts off (and two on), then runs one of two shared start routines depending on whether the player is falling. |
| `DqvTownTrigger021300e4::isEnd` | `0x021301d0` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger021301f0::DqvTownTrigger021301f0` | `0x021301d4` | Constructor of a short timed trigger: sets a 15 frame countdown and marks it active. |
| `DqvTownTrigger021301f0::check` | `0x021301f0` | Reports whether this short timed trigger is active. |
| `DqvTownTrigger021301f0::start` | `0x021301f4` | Starts the short timed trigger by calling a shared start routine. |
| `DqvTownTrigger021301f0::isEnd` | `0x021301fc` | Counts down the 15 frames; when it reaches zero the trigger turns itself off and finishes. |
| `DqvTownTrigger02130210::check` | `0x02130210` | Trigger for pressing the action button in the field when the party info holds request 7 (the talk or check command). It looks for a scripted event in front of the player, a searchable spot, or a map link; if none, it opens a common message (different ones on a ship or raft than on foot). |
| `DqvTownTrigger02130210::start` | `0x02130300` | Starts the talk or check trigger: runs a different shared start routine depending on whether a searchable spot, a scripted event, or neither was found. |
| `DqvTownTrigger02130210::isEnd` | `0x02130320` | Keeps the talk or check trigger running until the message window has finished (the shown message is closed and the message control is idle); ends at once if it was only a map link or nothing was found. |
| `DqvTownTrigger02130378::check` | `0x02130378` | Trigger for the B button in the field: if no fade is running it requests the main menu (menu 4) to open. |
| `DqvTownTrigger02130378::start` | `0x021303b8` | Starts the B button trigger by calling a shared start routine. |
| `DqvTownTrigger02130378::isEnd` | `0x021303c0` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger021303c4::check` | `0x021303c4` | Each frame checks the first party member for pending status effect messages (three kinds) and shows them in the town's message window with the right sound. Some spell actions add the spell or item name into the text first. Always returns 0, so it never takes over the field. |
| `DqvTownTrigger021303c4::isEnd` | `0x021304e4` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger021303c4::start` | `0x021304e8` | Starts the status message trigger by calling a shared start routine. |
| `DqvTownTrigger021304f0::check` | `0x021304f0` | Trigger for pressing A in the field: looks for a scripted event in front of the player, a searchable spot, or a map link (opening a common message for the link) and fires if it finds one. |
| `DqvTownTrigger021304f0::start` | `0x0213056c` | Starts the A button trigger: runs a different shared start routine depending on whether a searchable spot, a scripted event or neither was found. |
| `DqvTownTrigger021304f0::isEnd` | `0x0213058c` | Keeps the A button trigger running until the shown message has been closed and the message control is idle (map links end at once). |
| `DqvTownTrigger021305d4::check` | `0x021305d4` | Trigger that fires when A is pressed and the player manager reports a condition in front of the player (what exactly is not identified). |
| `DqvTownTrigger021305d4::start` | `0x021305fc` | Starts that trigger by calling a shared start routine. |
| `DqvTownTrigger021305d4::isEnd` | `0x02130604` | Says this trigger is finished (always returns 1). |
| `DqvTownTrigger0213060c::check` | `0x0213060c` | Trigger that opens the shop list from the town map: only when the map asked for it, the shop icon is available and the chosen shop is valid, it sets up the shop screen. |
| `DqvTownTrigger0213060c::isEnd` | `0x02130668` | Reports whether the shop trigger is done: the map must be closed and the shop screen in its finished state (6). |
| `DqvTownTrigger0213060c::start` | `0x02130690` | Starts the shop trigger by calling a shared start routine. |

### `src/ov001/town/DqvTownUnk020f3db8_ov001.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk020f3db8::unkfunc_dqv_0214eaa8` | `0x0214eaa8` | Resets a moving map piece helper: clears which map piece it controls and its size value. |
| `DqvTownUnk020f3db8::unkfunc_dqv_0214eab8` | `0x0214eab8` | Picks a map piece by its ID to move (a platform or moving block, it seems). If it is already the chosen piece it applies the current offset to the piece and its collision; otherwise it selects the new piece and remembers its starting position. |
| `DqvTownUnk020f3db8::unkfunc_dqv_0214eb70` | `0x0214eb70` | Each frame, slides the chosen map piece from its old spot to its new one over the set number of frames, moving its collision along, and stops when it arrives. |
| `DqvTownUnk020f3db8::unkfunc_dqv_0214ec04` | `0x0214ec04` | Starts moving the chosen map piece one step in a direction (4 directions) at a given speed, unless a wall is in the way; works out the travel time and the next target position. |
| `__sinit_ov001_021503d4` | `0x021503d4` | Compiler generated startup routine that builds the move speed constant used by the map piece mover; runs once when the overlay loads. |

### `src/ov001/town/DqvTownUnk02128074.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02128074::DqvTownUnk02128074` | `0x02128060` | Constructor of the town's dark mask effect helper (the one with holes, apparently): marks it as done, not closing, with size 0 and alpha 0. |
| `DqvTownUnk02128074::~DqvTownUnk02128074` | `0x02128070` | Destructor of that helper; it does nothing. |
| `unkfunc_dqv_02128074` | `0x02128074` | Returns the single shared copy of the town mask effect helper, creating it on first use. |
| `DqvTownUnk02128074::unkfunc_dqv_021280b0` | `0x021280b0` | Starts a spotlight effect in a town: sets a dark mask with a round hole centred on the player, at full size and not yet dark, and marks it as closing in. |
| `DqvTownUnk02128074::unkfunc_dqv_02128100` | `0x02128100` | Each frame, plays the spotlight effect. The hole shrinks and the mask darkens while the party is frozen and the characters stop animating; once the hole is small it hands over to the next step, then the hole widens again and, when fully open, the mask is cleared, the player is unlocked and the characters move again. |

### `src/ov001/town/DqvTownUnk021296d0.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk021296d0::DqvTownUnk021296d0` | `0x021296c8` | Empty constructor of the town map marks object; does nothing. |
| `DqvTownUnk021296d0::~DqvTownUnk021296d0` | `0x021296cc` | Empty destructor of the town map marks object; does nothing. |
| `DqvTownUnk021296d0::getSingleton` | `0x021296d0` | Returns the one shared town map marks object, creating it on first use. |
| `DqvTownUnk021296d0::initialize` | `0x0212970c` | Sets up the marks (small icons floating above map objects) when a town of one particular map type is entered: clears the 32 mark slots, then for each entry of the icon table that belongs to this map, puts its icon above the matching object and remembers which object it marks. |
| `DqvTownUnk021296d0::terminate` | `0x021297a4` | Empty shutdown step of the town map marks; does nothing. |
| `DqvTownUnk021296d0::execute` | `0x021297a8` | Empty per-frame step of the town map marks; does nothing. |
| `DqvTownUnk021296d0::draw` | `0x021297ac` | Empty draw step of the town map marks; does nothing. |
| `DqvTownUnk021296d0::getMarkIndex` | `0x021297b0` | Looks up which of the 32 mark slots belongs to a given map object ID (0 finds a free slot). Returns the slot number, or -1 if none. |
| `DqvTownUnk021296d0::showMark` | `0x021297d0` | Shows a new icon above the map object with the given ID: takes a free mark slot, places the icon a little above the object, and records the object so the mark can be removed later. |
| `DqvTownUnk021296d0::hideMark` | `0x02129838` | Removes the mark above the given map object: tells the icon to end and frees its slot. |

### `src/ov001/town/DqvTownUnk0212bf64.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownAction19::unkfunc_dqv_0212af30` | `0x0212af30` | Starts the rail cart ride from the current spot: picks the distance and duration (longer and faster for the two faster rail kinds), swaps the sound effects, and begins moving the party along the rail in the facing direction. |
| `DqvTownAction19::unkfunc_dqv_0212b050` | `0x0212b050` | Checks whether the party is standing on another rail cart spot (only on the rail cart map type). Returns 1 when it found a different one, remembering its ID, otherwise 0. |
| `DqvTownAction19::unkfunc_dqv_0212b090` | `0x0212b090` | Starts moving the party onto the rail cart spot picked earlier: finds the cart's position in the cart list, hands control to the move, and switches to the next state. |
| `DqvTownAction19Record::unkfunc_dqv_0212b120` | `0x0212b120` | Resets one rail piece record: no links to other pieces (999 means none), no flags, no ID, exit, map or link count. |
| `DqvTownAction19Record::unkfunc_dqv_0212b148` | `0x0212b148` | Fills in a rail piece record with its ID, kind flags, exit and the map it leads to. |
| `DqvTownAction19Record::unkfunc_dqv_0212b164` | `0x0212b164` | Adds a link to a neighbouring rail piece in the record, unless it is already there (a piece holds up to three links). |
| `DqvTownAction19Record::unkfunc_dqv_0212b194` | `0x0212b194` | Picks which neighbour the cart goes to next from this piece: the first link that is neither the preset next piece nor the piece it came from. |
| `DqvTownAction19Record::unkfunc_dqv_0212b1c4` | `0x0212b1c4` | Switches this piece to a different way onward: the first valid link that is neither the next piece nor the way already chosen. Used when a track switch is thrown. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b204` | `0x0212b204` | Builds the rail network of a rail cart (mine cart) map from the rail table: makes one record per rail piece of this map with its kind, links neighbours both ways, sets the preset next pieces and a few hard-coded special cases, then applies the current switch and map-specific object settings. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b614` | `0x0212b614` | Finds the rail record with the given ID. Returns its index, or 999 if there is none. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b640` | `0x0212b640` | Chooses the next rail piece the cart goes to from a piece, given the one it came from: takes the preset next piece when allowed, otherwise the first link that is not where it came from. Returns the index, or 999 for none. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b6fc` | `0x0212b6fc` | Checks whether a position is close to one of the rail carts on the current map, other than the one already in use. Returns that cart's ID, or 0 if none. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b798` | `0x0212b798` | Works out the point on a rail piece's floor where the cart should aim: the middle of the piece's far edge when the piece branches, otherwise the middle of the whole piece. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b8d8` | `0x0212b8d8` | Returns the rail cart record with the given ID, or the first one if none matches. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b910` | `0x0212b910` | Finds the rail piece whose floor is nearest to a position. Returns its index, or -1 if none. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212b9b8` | `0x0212b9b8` | Places a rail cart on the map: if it is already known, puts it back at its saved position and turning on this map or hides it when it belongs to another map; if it is new, records its map, position and turning and removes its collision. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212bae4` | `0x0212bae4` | For each rail cart map, places the carts that belong to it (a fixed list of cart IDs per map). |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212bbf0` | `0x0212bbf0` | Registers or updates a track switch for the rail carts: if the switch is known, sets which way it points and redraws both of its parts; otherwise adds it as new. The next piece of the rail is chosen to match. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212bcd4` | `0x0212bcd4` | Throws a track switch when its object is used: toggles it and re-picks the rail way onward from its piece. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212bd20` | `0x0212bd20` | Works out the rail puzzle's progress and stores it in the game's state: which track switches exist and which are thrown, and which carts have reached their goal spots (within a small distance), as bit flags. |
| `DqvTownUnk0212bf64::unkfunc_dqv_0212bf64` | `0x0212bf64` | Clears the rail cart and switch lists, unless the game is in the middle of the rail cart puzzle on its map type. |
| `DqvTownTrigger0212bfa0::check` | `0x0212bfa0` | Checks whether the menu was requested by the field (code 4). If so, clears the request, tells the menu system and returns 1, otherwise 0. |
| `DqvTownTrigger0212bfa0::start` | `0x0212bfc4` | Starts this trigger by calling the shared start routine. |
| `DqvTownTrigger0212bfa0::isEnd` | `0x0212bfcc` | Returns 1 when the menu system has reached its finished state, otherwise 0. |

### `src/ov001/town/DqvTownUnk0212d9d8.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0212d9d8::DqvTownUnk0212d9d8` | `0x0212d9d8` | Constructor of the booby trap handler; starts switched off. |
| `DqvTownUnk0212d9d8::~DqvTownUnk0212d9d8` | `0x0212d9e0` | Destructor of the booby trap handler; switches it off. |
| `DqvTownUnk0212d9d8::terminate` | `0x0212d9e4` | Shuts the booby trap handler down by switching it off. |
| `DqvTownUnk0212d9d8::unkfunc_dqv_0212d9ec` | `0x0212d9ec` | Checks whether the party has just stepped on a booby trap floor. If so, locks the player, sets the trap off (rocks), notes which floor it was, damages the party when the rocks will hit, and returns 1; stepping off the floor rearms it. |
| `DqvTownUnk0212d9d8::execute` | `0x0212da54` | Each frame, runs a booby trap that has gone off. While the rocks fall it flashes the party in a damage colour at the hit moment; when the rocks are done it unlocks the player, or, if everyone is dead, shows a message, then sends the party back (reloads a saved place) and halves the gold. |
| `TownPlayerManager::getPartyCount` | `0x0212dbf8` | Returns how many party members are shown walking in the town. |

### `src/ov001/town/DqvTownUnk0212dc04.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0212d9d8::getTrapIndex` | `0x0212dc04` | Finds which booby trap in the trap table matches the floor the player is standing on. Returns its index, or -1 if there is none. |
| `DqvTownUnk0212d9d8::setTrap` | `0x0212dc6c` | Sets off the chosen trap: drops rocks from the trap's right side object and/or its left side object and remembers the effect to wait for. |
| `DqvTownUnk0212d9d8::dropRocks` | `0x0212dd3c` | Makes a line of 8 falling rocks sprites travel sideways from a trap object toward the player, working out whether they hit the party (and when, so it can flash) or are blocked by another character. Returns the ID of the last effect. |
| `DqvTownUnk0212d9d8::damageParty` | `0x0212de8c` | Hurts every party member for 25 HP, not below 0, when a booby trap hits. |
| `DqvTownUnk0212d9d8::isPartyDead` | `0x0212dee0` | Checks whether the whole party has been knocked out by a trap. Resets the party if anyone is at 0 HP. Returns true only when nobody is left standing. |
| `__sinit_ov001_0214f3f8` | `0x0214f3f8` | Compiler generated startup code for this file's fixed values (the rock step and hit range of the booby trap); no game logic of its own. |

### `src/ov001/town/DqvTownUnk0212e2e4.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0212e2e4::DqvTownUnk0212e2e4` | `0x0212e2e4` | Constructor of a group of switchable map objects (such as hidden or one-time things); starts with no objects and no flags. |
| `DqvTownUnk0212e2e4::unkfunc_dqv_0212e314` | `0x0212e314` | Restores the group's objects when the area is loaded: hides them all if they start hidden, and for objects already used (marked in the saved flags) puts them in the used state, removing or resetting their collision as set up. |
| `DqvTownUnk0212e2e4::unkVirtual_00` | `0x0212e418` | Empty hook that a subclass can fill in for an object already used; does nothing here. |
| `DqvTownUnk0212e2e4::unkfunc_dqv_0212e41c` | `0x0212e41c` | Finds which object of the group the player is touching, from the floor surface or the polygon underfoot, and if it is in range, uses it. Returns the result of using it or -1. |
| `DqvTownUnk0212e2e4::unkfunc_dqv_0212e4b0` | `0x0212e4b0` | Uses one object of the group (for example a one time pickup or a hole): skips it if already used, records it as used in the saved flags, removes or resets its collision, may play a hook, and returns a code for what should follow (20 for one effect, 3 to make the player fall) or -1. |
| `DqvTownUnk0212e2e4::unkfunc_dqv_0212e630` | `0x0212e630` | Sets the group's range of object IDs, its floor type and extra flags. |

### `src/ov001/town/DqvTownUnk0212e7fc.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0212e690::DqvTownUnk0212e690` | `0x0212e690` | Constructor of one hole in the dark mask (used by the spotlight effect); starts hidden at no position. |
| `DqvTownUnk0212e690::~DqvTownUnk0212e690` | `0x0212e6ac` | Destructor of one mask hole; does nothing. |
| `DqvTownUnk0212e690::show` | `0x0212e6b0` | Shows a mask hole that follows a world position, with a starting size and see-through level. |
| `DqvTownUnk0212e690::hide` | `0x0212e6c0` | Hides the mask hole and forgets the position it followed. |
| `DqvTownUnk0212e690::loadSprites` | `0x0212e6c8` | Loads the two picture files used for mask holes and sets them up to cover both screens at the mask's depth and transparency. |
| `DqvTownUnk0212e690::unloadSprites` | `0x0212e73c` | Frees the two mask hole pictures. |
| `DqvTownUnk0212e690::draw` | `0x0212e758` | Draws the mask hole in the given picture at its screen spot, size, see-through level and colour (scaled down for the DS screen), if it is shown. |
| `DqvTownUnk0212e690::updateScreenPosition` | `0x0212e7c0` | Moves the mask hole to where its world position appears on the screen, centring it on that point. |
| `DqvTownUnk0212e7fc::DqvTownUnk0212e7fc` | `0x0212e7fc` | Constructor of the dark mask with holes (spotlight); starts hidden. |
| `DqvTownUnk0212e7fc::~DqvTownUnk0212e7fc` | `0x0212e838` | Destructor of the dark mask with holes; does nothing more. |
| `DqvTownUnk0212e7fc::setup` | `0x0212e850` | Sets up the dark mask: clears any earlier one, makes a black full-size sprite on both screens at a mid see-through level, and loads the hole pictures. |
| `DqvTownUnk0212e7fc::showHole` | `0x0212e8b4` | Shows one of the mask's holes around the given world position. |
| `DqvTownUnk0212e7fc::hideHole` | `0x0212e8c4` | Hides one of the mask's holes. |
| `DqvTownUnk0212e7fc::cleanup` | `0x0212e8d4` | Tears the dark mask down if it was set up: frees the hole pictures, hides it and all 8 holes. |
| `DqvTownUnk0212e7fc::execute` | `0x0212e900` | Each frame, moves all 8 holes to follow their world positions on screen, while the mask is visible. |
| `DqvTownUnk0212e7fc::draw` | `0x0212e920` | Draws the dark mask when visible: each hole twice (once per picture) and then the dark layer over the screen. |
| `DqvTownUnk0212e7fc::setVisible` | `0x0212e95c` | Shows or hides the town's darkness mask (the dark overlay with holes of light) and sets the global flag that lets on-screen positions be computed for it. |
| `DqvTownUnk0212e7fc::unkfunc_dqv_0212e968` | `0x0212e968` | Sets how see-through the darkness mask's sprite is. |
| `DqvTownUnk0212e7fc::unkfunc_dqv_0212e974` | `0x0212e974` | Sets the colour (red, green, blue) of the darkness mask's sprite. |
| `__arraydtor$713` | `0x0212e980` | Compiler-made helper that destroys the array of two menu sprites used by the mask's light holes when the program shuts down; seems to belong to that file's static sprite array. |
| `__sinit_ov001_0214f46c` | `0x0214f46c` | Compiler-made start-up helper that builds the file's static array of two menu sprites (the mask's hole pictures) before the game uses them. |

### `src/ov001/town/DqvTownUnk02148084.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02148084::DqvTownUnk02148084` | `0x02148014` | Builds the world map display for the town's lower screen in its starting state: switched off, fade at zero, no phase. |
| `DqvTownUnk02148084::~DqvTownUnk02148084` | `0x02148060` | Destructor for the world map display; nothing to tidy up beyond the compiler's own cleanup of its sprites. |
| `DqvTownUnk02148084::getSingleton` | `0x02148084` | Returns the one shared world map display object, creating it the first time it is asked for. |
| `DqvTownUnk02148084::loadMap` | `0x021480c0` | Loads the world map picture and puts it on the lower screen, fully transparent to start, ready to fade in. |
| `DqvTownUnk02148084::cleanup` | `0x021480f0` | If the world map display is on, unloads the map and the two position marks and hides them. |
| `DqvTownUnk02148084::execute` | `0x02148120` | Each frame, runs the world map's fade: fading in (phase 1) up to full strength, holding (phase 2), or fading out (phase 3) and then switching off. The fade level is applied to the map and both marks. |
| `DqvTownUnk02148084::draw` | `0x021481c4` | Draws the world map and its two position marks on the lower screen when the display is on. |
| `DqvTownUnk02148084::setPoint` | `0x021481ec` | Places one of the two marks on the world map at the given spot, loading the first or second mark picture as needed. |
| `DqvTownUnk02148084::unloadPoints` | `0x02148284` | Unloads the two position marks from the world map if they are loaded. |
| `DqvTownUnk02148084::open` | `0x021482b0` | Starts showing the world map: turns the display on and begins fading it in. |
| `DqvTownUnk02148084::close` | `0x021482c0` | Starts fading the world map out. |
| `DqvTownUnk02148084::isOpen` | `0x021482cc` | Returns true when the world map has finished fading in and is fully shown. |
| `DqvTownUnk02148084::isClose` | `0x021482e0` | Returns true when the world map is completely closed (idle). |
| `DqvTownUnk02148084::isEnable` | `0x021482f4` | Returns whether the world map display is switched on. |

### `src/ov001/town/DqvTownUnk0214baa8.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0214baa8::DqvTownUnk0214baa8` | `0x0214ad4c` | Builds the board game (sugoroku) manager in its starting state, with all its parts (dice, panels, arrows, picture, command list); the large size comes from building those members. |
| `DqvTownUnk0214baa8::initialize` | `0x0214b6b0` | Prepares the board game when its map is entered: clears the command table, and if this map is a board, builds the board. If a board game was already in progress it either loads it back or, after a lost fight, leaves the hero at 1 HP and sets up the return. |
| `DqvTownUnk0214baa8::terminate` | `0x0214b77c` | Shuts the board game down when the map is left: frees the panels, arrows and board data, and decides how the party continues (back to the field, fall, or return to the arena) depending on how the game ended. |
| `DqvTownUnk0214baa8::execute` | `0x0214b8b8` | Each frame, runs the board game's current step. It starts a newly requested step, runs it, and when a step reports it is done moves on to the next one or ends; at the end it restores the town music and shop index. |
| `DqvTownUnk0214baa8::draw` | `0x0214b9a0` | Draws the board game: the rolling dice and its number, the background picture, the two direction arrows, the timer, and every square's panel on the board. |
| `unkfunc_dqv_0214baa8` | `0x0214baa8` | Returns the one shared board game manager, creating it the first time it is asked for. |
| `DqvTownUnk0214baa8::~DqvTownUnk0214baa8` | `0x0214bae4` | Destructor for the board game manager; the compiler's cleanup of its members does the work. |
| `DqvTownUnk0214baa8::setMessages` | `0x0214bb20` | Fills the table of four board game messages (consecutive text numbers, two on the first line and two on the second). |
| `DqvTownUnk0214baa8::setup` | `0x0214bb7c` | Builds the board for the current map: loads the panel and arrow graphics, reads the stage table, and for each square of this map finds where it lies in the town, records it with its exit and kind, and links it to the next, alternate and previous squares. It also gives the camera the area the board covers. |
| `DqvTownUnk0214baa8::isBoardMap` | `0x0214c25c` | Returns true if the current map is one of the board game maps. |
| `DqvTownUnk0214baa8::loadBoard` | `0x0214c2e0` | Loads a board game in progress: loads the dice, the drop points, and the board's data tables, registers its commands, picks the first step based on how the player arrived (new, returning from a fight, and so on), and finds the square the player is on. |
| `DqvTownUnk0214baa8::unkfunc_dqv_0214c584` | `0x0214c584` | Returns true while a board game step is running and the game is not in the timed mode. |
| `DqvTownUnk0214baa8::unkfunc_dqv_0214c5a4` | `0x0214c5a4` | Returns true when the board game is in its timed mode. |
| `DqvTownUnk0214baa8::setCommand` | `0x0214c5b8` | Stores a step object in the board game's command table under the given number. |
| `DqvTownUnk0214baa8::loadPicture` | `0x0214c5c8` | Loads and shows a full picture on the main screen for the board game, either the inn picture or the general shop picture. |
| `DqvTownUnk0214baa8::unloadPicture` | `0x0214c64c` | Unloads the board game's picture if one is loaded. |
| `DqvTownUnk0214baa8::unloadBoard` | `0x0214c66c` | Frees the board game's data tables, puts the shop index back to the town's, clears a flag, removes the picture and shuts down the dice. |
| `DqvTownUnk0214baa8::showArrow` | `0x0214c6dc` | Turns one of the board game's two direction arrows on or off. |
| `DqvTownUnk0214baa8::showDie` | `0x0214c70c` | Turns the board game's die display on or off. |
| `DqvTownUnk0214baa8::drawTimer` | `0x0214c724` | Draws the board game's timer on the lower screen: turns the elapsed frame count into minutes and hundredths of a second, then draws the frame and the digits (using fewer digit slots when the time is short). |
| `DqvTownUnk0214baa8::showTimer` | `0x0214c818` | Turns the board game's timer on or off; turning it on also switches the menu layer to normal mode. |
| `DqvTownUnk0214baa8::setBoardNo` | `0x0214c838` | Sets the board number (1 to 14) from the current map, so each board map gets its own number. |
| `DqvTownUnk0214baa8::getBoardMessage` | `0x0214c928` | Returns the starting message number for the given board map, or 0 for maps that have none. |
| `DqvTownUnk0214baa8::getBoardExit` | `0x0214c99c` | Works out where to send the party for the board game. First call picks a random one of three boards for the current town, remembers the town to return to, and gives the board's map and message. The second call hands back the remembered town. |
| `DqvTownUnk0214baa8::registerCommands` | `0x0214ca4c` | Registers every board game step (about 130 of them) in the command table by number, so the manager can run each one by its ID. |
| `DqvTownUnk0214baa8::isDiceIdle` | `0x0214d244` | Returns true once the dice have stopped rolling, and stops the rolling sound at that moment. |
| `DqvTownUnk0214baa8::rollDice` | `0x0214d270` | Starts the dice rolling toward the given number and plays the rolling sound. |

### `src/ov001/town/DqvTownUnk0214da98.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0214da98::DqvTownUnk0214da98` | `0x0214da98` | Builds the sliding block puzzle in its starting state (switched off). |
| `DqvTownUnk0214da98::~DqvTownUnk0214da98` | `0x0214daa0` | Destructor for the sliding block puzzle; nothing to tidy up. |
| `DqvTownUnk0214da98::reset` | `0x0214daa4` | Puts the 3 by 3 block puzzle back to its start order in the game's saved layout, then places the blocks on the map. |
| `DqvTownUnk0214da98::setup` | `0x0214dadc` | Sets the sliding block puzzle up: turns it on, clears its state and movement, and moves each block in the town to the spot the saved layout says it should be at. |
| `DqvTownUnk0214da98::placeBlock` | `0x0214db20` | Moves one block's model and its collision area from its starting spot to its grid square, shifting by half a unit per square. |
| `DqvTownUnk0214da98::terminate` | `0x0214dbc4` | Does nothing; the sliding block puzzle has nothing to clean up. |
| `DqvTownUnk0214da98::execute` | `0x0214dbc8` | Each frame, runs the block pushing steps: walk the hero to the block, wait, move the block and the hero together, then finish (restore control, play a sound) and wait until the hero leaves the block. |
| `DqvTownUnk0214da98::checkPush` | `0x0214dce4` | Checks whether the hero is touching a block that can be pushed. If an empty gap lies beside it, updates the saved layout, picks the push direction and starts the push; otherwise nothing happens. Returns whether a push began. |
| `DqvTownUnk0214da98::moveBlock` | `0x0214de34` | Starts the block sliding one square in the chosen direction, moving its collision area, the block and the hero (with its party) together, and plays the sliding sound. |
| `DqvTownUnk0214da98::isActive` | `0x0214df68` | Returns true while a block is being pushed (any state other than idle or finished). |

### `src/ov001/town/DqvTownUnk0214df7c.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0214df7c::DqvTownUnk0214df7c` | `0x0214df7c` | Builds a light flicker effect object in its starting state (off). |
| `DqvTownUnk0214df7c::~DqvTownUnk0214df7c` | `0x0214df9c` | Destructor for the light flicker effect; nothing to tidy up. |
| `DqvTownUnk0214df7c::setup` | `0x0214dfb4` | Sets up the light flicker effect: switches it on, shows the lit object in the map and loads two light colour animation files. |
| `DqvTownUnk0214df7c::start` | `0x0214e01c` | Starts one burst of the light effect lasting the given number of steps. |
| `DqvTownUnk0214df7c::terminate` | `0x0214e028` | Releases the light effect's data and switches it off. |
| `DqvTownUnk0214df7c::execute` | `0x0214e044` | Every second frame, plays the light effect: it feeds the next colour table into the lit object's palette and fades a character's see-through level, with a sound when a burst starts. Bursts begin at three set frames in a repeating cycle of about 180 frames. |
| `DqvTownUnk0214df7c::setEnable` | `0x0214e178` | Turns the light effect on or off, and shows or hides the lit object in the map to match. |

### `src/ov001/town/DqvTownUnk0214e56c.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk0214e56c::DqvTownUnk0214e56c` | `0x0214e4ec` | Builds the prize draw (fukubiki, a lottery) in its starting state, finished and idle. |
| `DqvTownUnk0214e56c::~DqvTownUnk0214e56c` | `0x0214e540` | Destructor for the prize draw; nothing to tidy up. |
| `unkfunc_dqv_0214e56c` | `0x0214e56c` | Returns the one shared prize draw object, creating it the first time it is asked for. |
| `DqvTownUnk0214e56c::start` | `0x0214e5a8` | Starts a prize draw for the given prize: loads the pictures, sets up the drawn ball and prize, and shows the draw's object in the map. |
| `DqvTownUnk0214e56c::execute` | `0x0214e5e0` | Each frame, plays the prize draw: a rolling sound for about 50 frames, then the ball and prize are drawn with another sound, and after a wait it ends on its own or when the player presses a button, putting characters back to normal. |
| `DqvTownUnk0214e56c::loadTexture` | `0x0214e694` | Loads the prize draw's picture file and gives it to the video memory so it can be drawn. |
| `DqvTownUnk0214e56c::setupObjects` | `0x0214e6c8` | Loads the ball and prize animation files for the chosen prize, links them to the picture, and starts the ball animation. |
| `DqvTownUnk0214e56c::cleanupObjects` | `0x0214e764` | Cleans up the lottery draw's animation objects (the ball and the prize) and their data, and marks the draw as not set up. |
| `DqvTownUnk0214e56c::unloadTexture` | `0x0214e790` | Frees the lottery draw's texture from video memory and releases its data. |
| `DqvTownUnk0214e56c::draw` | `0x0214e7a4` | Draws the lottery draw in town: first the ball animation, then, once that has ended, the prize's animation. It draws only every other frame, which makes the effect flicker. |

### `src/ov001/town/DqvTownUnk02150a94.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02150a94::unkVirtual_00` | `0x0212e020` | When one of the field's special map objects (the kind that does something when the player steps on it) is finished, shows it in its second look. |
| `DqvTownUnk02150a94::unkVirtual_0c` | `0x0212e034` | Does nothing; this kind of map object has no animation to start. |
| `DqvTownUnk0212e2e4::unkVirtual_08` | `0x0212e038` | Tiny shared default for the map object handlers: asks whether the object is finished and always answers yes (1). |
| `DqvTownUnk0212e2e4::unkVirtual_04` | `0x0212e03c` | Tiny shared default for the map object handlers: a per-frame update that does nothing. |

### `src/ov001/town/DqvTownUnk02150aac.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02150aac::unkVirtual_00` | `0x0212e040` | When this kind of special map object is finished, shows it in its third look. |
| `DqvTownUnk02150aac::unkVirtual_0c` | `0x0212e054` | Starts this special map object: queues its two animations, plays them, plays a sound effect and resets the frame counter. |
| `DqvTownUnk02150aac::unkVirtual_08` | `0x0212e090` | Counts one frame and reports finished once 15 frames have passed since this map object started. |

### `src/ov001/town/DqvTownUnk02150ac4.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02150ac4::unkVirtual_0c` | `0x0212e0b0` | Starts this special map object by queueing its two animations and playing them. |

### `src/ov001/town/DqvTownUnk02150adc.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02150adc::unkVirtual_0c` | `0x0212e0d8` | Starts this special map object by queueing its two animations, playing them and playing a sound effect. |

### `src/ov001/town/DqvTownUnk02152b9c.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownUnk02152b9c::DqvTownUnk02152b9c` | `0x0212ef4c` | Constructor of the town stage helper object that holds the lights puzzle, the sliding block puzzle, the booby traps and the darkness mask; the body is empty and the parts build themselves. |
| `DqvTownUnk02152b9c::~DqvTownUnk02152b9c` | `0x0212ef90` | Destructor of the same town stage helper object; the body is empty and the parts clean themselves up. |
| `DqvTownUnk02152b9c::getSingleton` | `0x0212efd8` | Returns the one shared copy of this town stage helper object, building it the first time it is asked for. |
| `DqvTownUnk02152b9c::initialize` | `0x0212f014` | Sets the town stage helper up when a town map opens: loads the stage data and turns on the special features for particular maps (the flashing lights on one map until a story flag is set, the booby traps on the trap maps, and the starting state of ten trap flags). |
| `DqvTownUnk02152b9c::terminate` | `0x0212f0d4` | Shuts the town stage helper down: ends the stage data, the map effect, the darkness mask and the puzzle and trap objects. |
| `DqvTownUnk02152b9c::execute` | `0x0212f110` | Each frame, runs the darkness mask and the three special town objects (lights, puzzle and traps). |
| `DqvTownUnk02152b9c::draw` | `0x0212f13c` | Draws the darkness mask. |
| `DqvTownUnk02152b9c::loadStage` | `0x0212f148` | Loads the town's stage data; a thin wrapper. |
| `DqvTownUnk02152b9c::setRGBRate` | `0x0212f150` | Passes a colour tint (red, green, blue rates) and the real time flag on to the town data; a thin wrapper used for day and night style colouring. |
| `DqvTownUnk02152b9c::setLastModelLight` | `0x0212f158` | Switches the lighting of the most recently loaded 3D model: turns the map's flashing lights on or off and sets the model's palette to full brightness or to a darkened setting. |
| `DqvTownUnk02152b9c::setMaskAroundPlayer` | `0x0212f1d8` | Puts the darkness mask around the player: seven rings of different sizes and transparency centred on the player, in a dark blue colour, so only the area near the player is visible. Also removes character 0x4D. |
| `DqvTownUnk02152b9c::setMaskAround` | `0x0212f268` | Puts the darkness mask around a given position: seven rings of growing size and transparency, in a white colour, centred on that point. |
| `DqvTownUnk02152b9c::clearMask` | `0x0212f2e8` | Removes the darkness mask by hiding all seven rings and turning it off. |
| `DqvTownUnk02152b9c::setMaskHoleSize` | `0x0212f30c` | Resizes the darkness mask's seven rings so the clear area has the given size, with each ring a bit larger than the one before. |
| `DqvTownUnk02152b9c::setMaskHoleAlpha` | `0x0212f334` | Sets the same transparency on all seven rings of the darkness mask. |
| `DqvTownUnk02152b9c::setTextureScaling` | `0x0212f348` | Sets how much the map effect stretches its texture, sideways and up and down. |
| `DqvTownUnk02152b9c::getTextureScaling` | `0x0212f368` | Reads back how much the map effect stretches its texture, sideways and up and down. |
| `DqvTownUnk02152b9c::setEffect` | `0x0212f37c` | Starts a map effect of the given type. |
| `DqvTownUnk02152b9c::unkfunc_dqv_0212f38c` | `0x0212f38c` | On the booby trap map, keeps the characters of one kind (id 0x5A) and the player from standing on each other: puts characters that fell back on the ground, limits them to a strip of the map, and shoves anyone too close to another along until nobody overlaps. |
| `__sinit_ov001_0214f4a0` | `0x0214f4a0` | Startup code that runs once when the overlay loads and builds the shared objects of this file (for example the fixed numbers and singleton); not game logic. |

### `src/ov001/town/TownActionCalculate.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownActionCalculate::IntersectRaySphere` | `0x0213af84` | Works out whether and where a straight line (a moving object's path) hits a sphere (a character's body), and gives the hit point; used in collision. |
| `TownActionCalculate::crossCheck` | `0x0213b084` | Checks if the player's next step would run into a character: if so, stops the step at the character's edge or pushes the player back, so they do not walk through each other. Returns whether a collision happened. |
| `TownActionCalculate::townCharaColl` | `0x0213b19c` | Checks whether the player is facing something to talk to: a surface, a map object or a character. It applies special rules for particular objects (some only talk from the front, some from further away) and then searches the characters in front of the player. |
| `TownActionCalculate::townCharaCollMove` | `0x0213b4d4` | Moves the player out of other characters' bodies for a step by running the town character collision. |
| `TownActionCalculate::townStageColl` | `0x0213b508` | Moves the player through the town's walls and floors for one step: works out where the player ends up, how high the floor is, whether they would fall, and stops tiny moves or blocked steps against objects. |
| `TownActionCalculate::townShipStageColl` | `0x0213b6d0` | Same as the player's wall and floor check, but for the ship: finds where the ship ends up and its floor height. |
| `TownActionCalculate::directionCheckByPosition` | `0x0213b7dc` | Checks whether a target position lies in front of something facing a given direction, within an angle given by the value. |
| `TownActionCalculate::getDirByIdx` | `0x0213b838` | Turns a facing angle into a direction vector; passes the work to a shared helper. |
| `TownActionCalculate::getDir4ByIdx` | `0x0213b840` | Turns a facing angle into one of the four straight directions (north, east, south or west) as a direction vector. |
| `TownActionCalculate::getIdxByVec` | `0x0213b8a0` | Turns a direction vector into a facing angle, unless it points straight up or down. |
| `TownActionCalculate::searchPairWdoor` | `0x0213b8e8` | Finds the other half of a double door: looks at the neighbouring map objects with the same kind of door and close enough, and returns the object's id (or -1), along with both door positions. |
| `TownActionCalculate::checkTalking` | `0x0213ba58` | Checks whether the player can talk to someone: refuses while the camera is turning, handles a monster standing as a special collision character, and otherwise looks for a town character close in front of the player. |
| `TownActionCalculate::checkIkadaTalk` | `0x0213bae0` | Checks whether the player can talk to a character on a raft: refuses while the camera turns, and requires the player to face the raft's surface head on before looking for the person. |
| `TownActionCalculate::normalMove` | `0x0213bbc8` | Walks the player one step from the control pad: turns the pad's direction by the camera's angle, moves the position by the speed, and sets the facing. On some floors only the four straight directions work. |
| `TownActionCalculate::checkGetOnShipAndIkada` | `0x0213bcbc` | Checks whether the player is close enough to a ship or raft, and facing it, to get on. |
| `TownActionCalculate::checkGetDownShipAndIkada` | `0x0213bd58` | Checks whether the player can get off a ship or raft onto the shore in front of them: finds the shore position, checks the ground there is free of walls and people, and gives the landing spot. |
| `TownActionCalculate::getParamDir4ByIdx` | `0x0213c034` | Turns a facing angle into a direction number from 0 to 3 (the four sides). |
| `TownActionCalculate::getParamVec` | `0x0213c078` | Turns a direction number from 0 to 3 into a direction vector. |
| `TownActionCalculate::getIdxByParam` | `0x0213c0c8` | Turns a direction number into a facing angle; passes the work to a shared helper. |
| `TownActionCalculate::checkLineOver` | `0x0213c0d0` | Checks whether a position is on the far side of a line, given the line's facing. |
| `TownActionCalculate::setAngle` | `0x0213c10c` | Builds a rotation angle that is zero on all axes except the chosen one. |
| `TownActionCalculate::checkGetDownIkada` | `0x0213c148` | Checks whether the player can get off a raft onto land in front of them: finds the landing position, checks that it is free of walls and people, and returns the landing spot. |
| `__sinit_ov001_0214fa14` | `0x0214fa14` | Startup code that runs once when the overlay loads and builds the fixed values of this file; not game logic. |

### `src/ov001/town/TownActionRura.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownActionRura::setup` | `0x021335b4` | Starts the Zoom (return) spell's rising action: resets its frame counter. |
| `TownActionRura::execute` | `0x021335bc` | Each frame of the Zoom spell's rise: moves the player up, keeps them on the floor, and every 12 frames shows a sparkle behind them (when a video memory check at the start allowed it). |
| `TownActionRura::update` | `0x021336e4` | Checks whether the Zoom spell's rise has finished; if so, marks the party as travelling to the Zoom town, locks the player, clears the ship and raft links and gets the camera ready for the next map. |
| `TownActionRura::startCheck` | `0x02133744` | Starts the Zoom spell's rise: remembers the start spot, sets the target high above the player, locks the camera, plays the casting sound and returns the Zoom action. |

### `src/ov001/town/TownActionRuraFailed.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownActionRuraFailed::setup` | `0x02132dc4` | Starts the failed Zoom action (the party tries to rise indoors); nothing to set up. |
| `TownActionRuraFailed::execute` | `0x02132dcc` | Each frame of the failed Zoom: moves the player while they rise or fall, or counts frames while they stay at the top. |
| `TownActionRuraFailed::update` | `0x02132e10` | Runs the stages of a failed Zoom: the party rises, hits the ceiling with a camera shake and sound, waits a second, comes back down to where it started, then a message is shown and control returns to the earlier action. |
| `TownActionRuraFailed::startCheck` | `0x02133054` | Starts the failed Zoom: remembers the start spot, locks the camera, plays the casting sound and begins the rise, remembering which action the player was in. |

### `src/ov001/town/TownActionWalk.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownActionWalk::setup` | `0x0213387c` | Starts the player's walking action: clears what was searched on the last step and reads again what the player is standing on and facing (talk spot, door surface, search object). |
| `TownActionWalk::execute` | `0x02133908` | Each frame of walking: moves the player with the pad, bumps them off characters, walls and floors, forgets what was searched if they turned or moved, finds the new thing in front, then checks damage floors. |
| `TownActionWalk::update` | `0x02133b0c` | After a walking step, decides whether the player starts another action: falling, stairs, sliding, ropes, ship, raft, door, ladder, the special map object handlers, the balloon horn spot and so on. Returns the next action or -1 to keep walking. |
| `TownActionWalk::clearSearch` | `0x02133cf8` | Forgets what the walking action had found in front of the player. |
| `TownActionWalk::getMapUid` | `0x02133d08` | Finds the map object id of what the player is facing: the searched object if the player faces its position, otherwise the object under the player's feet. |
| `TownActionWalk::checkMapUidObject` | `0x02133d6c` | Does nothing and returns 0; a leftover hook for checking a map object. |

### `src/ov001/town/TownAnimQueue.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownAnimQueue::TownAnimQueue` | `0x0212e264` | Constructor of a map object's animation queue; empties it. |
| `TownAnimQueue::hasNext` | `0x0212e270` | Tells whether the queue of up to four animations still has another one waiting after the current one. |
| `TownAnimQueue::clear` | `0x0212e294` | Empties the animation queue: all four slots are marked unused and the position and count go back to the start. |
| `TownAnimQueue::push` | `0x0212e2ac` | Adds an animation to the end of the queue, unless all four slots are taken. Returns whether it was added. |
| `TownAnimQueue::next` | `0x0212e2c8` | Steps the queue to the next animation and returns it, or 0 when the queue has run out. |

### `src/ov001/town/TownCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCamera::TownCamera` | `0x0213edb8` | Builds the town camera object and its parts (the two cameras, the move and shake helpers). Nothing game specific happens here. |
| `TownCamera::~TownCamera` | `0x0213ef5c` | Empty clean-up for the town camera; nothing needs releasing. |
| `TownCamera::getSingleton` | `0x0213ef60` | Returns the one shared town camera, creating it the first time it is asked for. |
| `TownCamera::initialize` | `0x0213ef9c` | Sets the town camera up when a town or dungeon loads: default height, distance, tilt, field of view and zoom, restores the turn angle saved from the last visit, and clears every lock, shake and scripted move. |
| `TownCamera::terminate` | `0x0213f108` | Shuts the town camera down when leaving the map. Keeps the current sideways turn if the map had its own default angle, falls back to the default tilt in a special map or when flagged, then saves the angle for the next map. |
| `TownCamera::execute` | `0x0213f17c` | Runs once per frame. While the camera is free it just follows the party leader. While a script has taken it over it runs the scripted move, turn, zoom, shake and point of view steps in turn, then flags whether the angle changed so the billboard sprites know to re-face the camera. |
| `TownCamera::executeRemoteTarget` | `0x0213f254` | Moves the camera's target point according to the script mode: follow the player, follow a chosen character, follow a point kept inside a box, or glide along a scripted path. |
| `TownCamera::executeAngleChange` | `0x0213f304` | Applies one step of a scripted camera turn, and ends the turn when it is finished. |
| `TownCamera::executeDistanceChange` | `0x0213f364` | Applies one step of a scripted camera zoom, easing the distance from the start value to the end value over the set number of frames. |
| `TownCamera::executeShake` | `0x0213f3ec` | Applies one step of the screen shake effect to the camera's target, locking the shake in place when the camera follows a character, and clears the effect when it ends. |
| `TownCamera::executePointOfView` | `0x0213f478` | While a scripted point of view is active, works out where the camera itself sits (behind the followed character, plus any scripted offset or move), then aims it at the target and refreshes its distance and direction. |
| `TownCamera::executeRemoteEnd` | `0x0213f5b4` | Hands the camera back to normal following when a scripted move has ended, except for the modes that are meant to stay on until the script switches them off. |
| `TownCamera::draw` | `0x0213f600` | Sets the camera up for drawing the frame. On most maps it uses the town camera as is. On maps that fix their camera positions in the map data it copies that position, aim and up direction in instead. Also picks the camera the character sprites use and clears the turn button flags. |
| `TownCamera::setAngleNorth` | `0x0213f750` | Turns the camera one step toward facing north, snapping to exactly north when close enough. Returns true once it is facing north and reports the step size taken. |
| `TownCamera::rotateL` | `0x0213f7e0` | Turns the camera one step to the left (the shoulder button), keeping within the map's allowed turn limit if it has one. Returns whether the angle actually changed. |
| `TownCamera::rotateR` | `0x0213f8cc` | Turns the camera one step to the right (the shoulder button), keeping within the map's allowed turn limit if it has one. Returns whether the angle actually changed. |
| `TownCamera::setLimitL` | `0x0213f9b8` | Sets how far the camera may turn to the left on this map, and pulls the current angle back inside that limit. A special value sets the default angle instead. |
| `TownCamera::setLimitR` | `0x0213fa84` | Sets how far the camera may turn to the right on this map, and pulls the current angle back inside that limit. A special value sets the default angle instead. |
| `TownCamera::resetAngle` | `0x0213fb54` | Straightens the camera back to facing straight ahead (sideways turn of zero) and notes the angle as unchanged. |
| `TownCamera::restore` | `0x0213fbb8` | Takes the camera angle saved from the previous map out of the shared game data and applies it, unless nothing was saved. |
| `TownCamera::store` | `0x0213fc30` | Saves the camera's current angle into the shared game data so the next map can restore it. |
| `TownCamera::setMoveTo` | `0x0213fc70` | Starts a scripted camera move to a point, either an absolute spot or relative to where the camera looks now, over a number of frames. The first time, it remembers where the camera was so it can return later. |
| `TownCamera::setRotTo` | `0x0213fd28` | Starts a scripted camera turn to an angle, absolute or relative, over a number of frames (or at once if the time is zero). Remembers the starting view the first time so it can be restored. |
| `TownCamera::resetCameraMove` | `0x0213fe48` | Eases the camera back to the player over a number of frames: moves the target to the player, turns to the default angle and zooms back to the normal distance. Used after a script has moved the camera elsewhere. |
| `TownCamera::setShake` | `0x0213ffec` | Starts a screen shake of a chosen kind (a random sideways shake, or small, medium and large up and down bounces) lasting a given count. |
| `TownCamera::setChangeDistance` | `0x02140108` | Starts a scripted zoom to a new camera distance over a number of frames, or sets it at once if the time is zero. |
| `TownCamera::resetDistance` | `0x021401e4` | Starts easing the camera back to its normal distance over a number of frames, or snaps there if it is already close or the time is zero. |
| `TownCamera::isEndChangeDistance` | `0x02140330` | Tells whether the scripted zoom has finished. |
| `TownCamera::setPovMove` | `0x02140344` | Starts a scripted move of the camera's own position (its point of view), to a spot or by an amount, over a number of frames. |
| `TownCamera::calculatePursue` | `0x021403a0` | Works out where the camera should sit so that it looks at the target from the current distance and angle, i.e. the position behind the target that matches the turn and tilt. |
| `TownCamera::setTargetPlayer` | `0x02140434` | Script switch: makes the camera follow the player, or releases it when turned off. |
| `TownCamera::setMoveTargetPlayer` | `0x02140454` | Moves the camera over to the player's position over a number of frames. |
| `TownCamera::setMoveTragetChara` | `0x02140494` | Script switch: makes the camera follow one chosen character from now on. |
| `TownCamera::setCameraLock` | `0x021404ac` | Locks or unlocks the camera to scripted control. Unlocking also cancels any scripted follow mode. |
| `TownCamera::calcDistanceAngle` | `0x021404c0` | Works backward from where the camera is and where it looks to find its distance, sideways turn and tilt, so that later turns carry on from the current view. Used when a scripted point of view is released. |
| `TownCamera::setLockPov` | `0x02140688` | Turns the scripted point of view on or off. Turning it off recalculates the camera's distance and angles from where it ended up. |
| `TownCamera::setDefaultAngle` | `0x021406c0` | Sets a new default camera angle for this map and applies it at once, keeping the current sideways turn if none is given. |
| `TownCamera::clampFollowPos` | `0x0214071c` | Keeps the follow point inside its allowed box on the ground (left, right, front and back limits). |
| `TownCamera::setFollowBox` | `0x021407a8` | Sets the box that the follow point is kept inside. |
| `TownCamera::setFollowRemote` | `0x021407c8` | Script switch: turns the box-limited camera follow on (taking control of the camera) or off. |
| `__sinit_ov001_0214fa50` | `0x0214fa50` | Compiler generated start-up code that runs when the overlay loads and builds the town camera's fixed starting values (position, default angle, distance, offset) from plain numbers into the game's fixed point form. |

### `src/ov001/town/TownDamageFloor.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownDamageFloor::getSingleton` | `0x0213c3d8` | Returns the one shared damage floor checker, creating it the first time it is asked for. |
| `TownDamageFloor::setup` | `0x0213c418` | Sets the damage floor checker up with its step spacing for the leader and the party, clears the pending check, and runs the shared walking damage setup. |
| `TownDamageFloor::checkBarrier` | `0x0213c438` | Tells whether the party is standing on a barrier floor tile (surface type 3). |
| `TownDamageFloor::checkPoison` | `0x0213c454` | Tells whether the party is standing on a poison floor tile (surface type 2). |
| `TownDamageFloor::checkSurface15` | `0x0213c470` | Tells whether the party is standing on a floor tile of surface type 15. |
| `TownDamageFloor::checkSurface9` | `0x0213c48c` | Tells whether the party is standing on a floor tile of surface type 9. |
| `TownDamageFloor::setMemberEffect` | `0x0213c4a8` | Shows the damage effect behind a party member who just took floor damage: puts a small rising sprite near them (if few are already showing) and plays a sound the first time. |
| `TownDamageFloor::setPartyMemberColor` | `0x0213c58c` | Tints a party member's sprite in the damage colour for the floor type they stepped on and plays the matching sound, or queues the sound if another is still playing. Allows for the wagon changing the party order. |
| `TownDamageFloor::checkDamageFloor` | `0x0213c66c` | Asks for a damage floor check this frame by storing the position the party is leaving and the one it is stepping to. |
| `TownDamageFloor::execute` | `0x0213c68c` | Each frame, if a check was asked for, runs the walking damage check between the two stored positions, then clears the request. |
| `__sinit_ov001_0214fa28` | `0x0214fa28` | Compiler generated start-up code that runs when the overlay loads and builds the damage floor distance value (one half) in the game's fixed point form. |

### `src/ov001/town/TownDataManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownDataManager::TownDataManager` | `0x0212e998` | Builds the town data manager, with its colour correction time starting at zero. |
| `TownDataManager::~TownDataManager` | `0x0212e9b4` | Empty clean-up for the town data manager. |
| `TownDataManager::terminate` | `0x0212e9c4` | Shuts the town's fog off when leaving the map. |
| `TownDataManager::loadStage` | `0x0212e9d0` | Sets up the look of the town for the time of day when a map loads: works out which colour setting applies (morning, daytime, evening or night, or the map's own choice), then applies the floor fog, the colour tint and the background colours for it. |
| `TownDataManager::setFloorfog` | `0x0212ea68` | Turns on the fog for the chosen colour setting and sets its two colours, strengths and distances from the fog table, or turns the fog off if that setting has none. |
| `TownDataManager::setTimezone` | `0x0212eb44` | Looks up the red, green and blue tint for the chosen colour setting and stores it as the town's current colour rate. |
| `TownDataManager::getDefaultPaletteRate` | `0x0212ebb0` | Returns the red, green and blue tint for the colour setting now in use. |
| `TownDataManager::setBackcolor` | `0x0212ec20` | Reads the eight corner colours of the sky background (top and bottom, left and right) for the chosen colour setting and applies them as the backdrop gradient. |
| `TownDataManager::setRGBRate` | `0x0212ed00` | Stores a new colour tint and applies it to the town's map, at once or over time. |
| `TownDataManager::getCurrentBackColor` | `0x0212ed1c` | Returns which background colour set the current colour setting uses. |

### `src/ov001/town/TownDoorAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownDoorAction::setup` | `0x02133d70` | Checks for a door in front of the player and, if there is one that can be opened (right type, not locked against the player, still present), starts opening it, including both leaves of a double door. Returns -1 either way. |
| `TownDoorAction::execute` | `0x02133f4c` | On the first frame of a door opening, starts the right door animation (single, double or the third type) and plays its sound. |
| `TownDoorAction::update` | `0x02133fa4` | Each frame of a door opening, waits for the door animation to finish, then removes the door's collision so the party can walk through and returns the next action. Also gives the player control of walking back. |
| `TownDoorAction::resetDoorObjects` | `0x0213410c` | Forgets every door the door action was tracking, including the previous ones, and clears its message. |
| `TownDoorAction::startCheck` | `0x02134128` | Each frame in town, checks whether the player is walking into a door (by touching its wall surface or by facing a door object). If so it locks the map exits, hands control to the door action and returns the door action type. When a door will not open (needs a key, waits for a story event, or has no map link) it also plays a sound and opens the matching message once per door. |
| `TownDoorAction::checkSurface` | `0x021342a8` | Checks whether the player has bumped into a door through the walls the collision system flags as exit surfaces. It casts a short line through that wall to find the door object behind it and asks whether that door can be opened. |
| `TownDoorAction::checkObject` | `0x02134408` | Checks whether the object the player is facing is a door that can be opened; returns false if the object is not a door at all. |
| `TownDoorAction::checkOpen` | `0x02134454` | Decides whether a given door object should open now. It confirms the object is a door and is placed on the map, checks the player is facing the door's face (unless told to skip that), then looks up how the door opens, and accepts it only if it opens by key or by event. |
| `TownDoorAction::isDoorObject` | `0x02134514` | Identifies a map object as a door by its common ID and records its kind (single, double wing or the special one) and which key it needs (none, thief key, magic key or the final key). Returns false for anything that is not a door. |
| `TownDoorAction::setDoorT` | `0x0213459c` | Marks the special door type as the active one and softly erases that door's object from the map so it vanishes as the party passes through. |
| `TownDoorAction::setDoorS` | `0x021345c0` | Starts the opening animation of a single door. It works out whether the player stands on the front or the back side of the door and plays the swing that opens away from the player. |
| `TownDoorAction::setDoorW` | `0x021346b4` | Starts the opening animation of a double door: finds the partner wing, works out which side the player comes from, and swings the two wings in opposite directions. |
| `TownDoorAction::getOpenType` | `0x02134770` | Works out how the door in front of the player opens: a story-event door set up earlier, a locked door, or one that needs a key. It checks which key the party owns (thief, magic or final key) and returns whether that is enough to open it, flagging that a message should be shown when it is not. |
| `TownDoorAction::checkOpenMessage` | `0x02134824` | Decides whether the closed-door message should be shown for this door. It returns true only when it is a different door from the one the player last bumped, and remembers it as the current one. |
| `TownDoorAction::setEventDoor` | `0x02134860` | Records that the door with a given unique ID is now open, locked or waiting for an event, adding a new entry to the door list or updating the existing one. |
| `TownDoorAction::scriptOpen` | `0x021348ac` | Runs a door command from an event script on one or two doors (a pair of wings): opens them in either direction, closes them in either direction, or snaps them straight to open or closed. It starts the swing animations and updates each door's collision and furniture state. |
| `TownDoorAction::scriptEnd` | `0x02134afc` | Tells a running door script whether its door animations have finished. Once a door that was opening has finished, it starts its fade-out. Returns true when all the script's doors are done. |
| `TownDoorAction::setDoorFlag` | `0x02134b90` | Applies the final state of a scripted door: for an open door it removes the wall's collision, opens the door in the furniture list and makes it solid-looking or see-through; for a closed door it brings the wall and collision back, fading it in when requested. |
| `__sinit_ov001_0214f820` | `0x0214f820` | Compiler-generated start-up code for this file that builds its static door direction vectors; no gameplay logic of its own (seems to, from the name and size). |

### `src/ov001/town/TownExtraCollManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownExtraCollManager::getSingleton` | `0x02133158` | Returns the single shared manager that tracks extra collision boxes for characters, creating it the first time it is asked for. |
| `TownExtraCollManager::setup` | `0x0213319c` | Resets the extra collision manager when a town is set up: clears all collision slots, sets the size of the box used for a sleeping character, and zeroes the counters of boxes and rectangles. |
| `TownExtraCollManager::resetCharaColl` | `0x021331d4` | Turns off the extra collision box of a given character, so the party can walk through the spot it used to block. |
| `TownExtraCollManager::addCharacterColl` | `0x0213320c` | Gives a walking monster or character a collision box at its position so the party cannot walk through it. It reuses a switched-off box of that character if one exists, otherwise adds a new one; a box size set by the party info can override the default. |
| `TownExtraCollManager::isExtraCollChara` | `0x02133348` | Looks up which character owns a given collision object. Returns the character kind (or -1 if the object is not one of these boxes) and gives back the character number. |
| `TownExtraCollManager::addSleepChara` | `0x0213337c` | Adds a collision box for a sleeping character (for example someone lying in a bed) at its position and facing, using the wide, flat sleeping size. It reuses the character's old box when it has one. |
| `TownExtraCollManager::addMoveColl` | `0x02133480` | When a character with a collision box moves, passes its old and new positions on so the box follows it. Models and monsters are treated as one kind and sleeping characters as another. |
| `TownExtraCollManager::isInRect` | `0x021334e0` | Checks whether a position lies inside any of the stored rectangles on the floor plan (compared in the horizontal plane only). Returns 1 if so, else 0. |
| `TownExtraCollManager::addRect` | `0x02133570` | Stores a new rectangular area on the floor plan, given as its smallest and largest horizontal coordinates. |
| `__sinit_ov001_0214f7dc` | `0x0214f7dc` | Compiler-generated start-up code for this file that builds its static objects (seems to, from the name and size); no gameplay logic of its own. |

### `src/ov001/town/TownExtraMapObjManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownExtraMapObjManager::getSingleton` | `0x021441d0` | Returns the single shared manager for extra floor-bound map objects, creating it the first time it is asked for. |
| `TownExtraMapObjManager::setup` | `0x0214420c` | Empties the list of floor map objects. |
| `TownExtraMapObjManager::setData` | `0x02144214` | Stores the position of a floor map object by its unique ID, updating an existing entry or adding a new one. Note it seems to write the position into the slot after the last entry rather than the matching one, which looks like a quirk of the original. |
| `TownExtraMapObjManager::checkFloorMapUid` | `0x02144260` | Finds which stored floor map object is nearest to a given position and close enough to the player (within about two body radii horizontally and vertically). Returns its unique ID, or 0 if none. |
| `TownExtraMapObjManager::getPosition` | `0x02144314` | Gets the position of a map object by its unique ID. A few special IDs mean the player's own position; the rest are looked up in the stored list. Returns whether it was found. |

### `src/ov001/town/TownFallAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFallAction::setup` | `0x02134c30` | Sets up the fall action when the player arrives in a map. If the party is arriving by falling (for example through a hole from above), it puts the player high above the ground, locks the camera, switches to the falling pose and starts the fall. Otherwise it just places the player on the floor, snapping to the ground if there is one beneath. |
| `TownFallAction::execute` | `0x02134e54` | Each frame of a fall. While dropping from the start position it moves the player toward the ground and starts the landing when a floor is hit. In the later stage it first slides the player a little, plays the fall sound, then lowers the player until the floor is reached, and finally moves the rest of the party in after the leader. |
| `TownFallAction::update` | `0x02135024` | Checks whether the fall has ended. When the player has landed it gives camera and control back, resets the shadow and walking pose and returns to the walking action; it also notes if a map exit is being used so the next map starts with a fall. |
| `TownFallAction::startCheck` | `0x021350f4` | Checks whether the player has stepped onto a hole or ledge with no floor under it. If so it starts a fall and returns the fall action type. |
| `TownFallAction::setCollFall` | `0x02135128` | Starts a fall caused by stepping on a hole: sets the falling state, tells the party to follow, shows the shadow, locks control and switches to the falling pose. |
| `TownFallAction::setFixXZ` | `0x02135188` | While falling, works out a small sideways push so the player slides along the edge of a hole instead of hitting the wall, checking the floor on both sides and a short way ahead. |
| `TownFallAction::exitFall` | `0x021353f8` | Locks the camera and lowers the player by one fall step as the player leaves the map by falling. |
| `__sinit_ov001_0214f834` | `0x0214f834` | Compiler-generated start-up code for this file that builds its static objects (seems to, from the name and size); no gameplay logic of its own. |

### `src/ov001/town/TownIkadaAction2.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownIkadaAction2::setup` | `0x0213541c` | Sets up the raft action when a town map loads. It finds the raft object, and if the party is riding it, places the player on it and returns the raft action type. If the party is not riding, it puts the raft where it was last left, or removes it from this map if it was left on another. |
| `TownIkadaAction2::execute` | `0x02135568` | Each frame of the raft action: moves the raft while sailing, or runs the move while the party climbs onto or off the raft. |
| `TownIkadaAction2::update` | `0x0213558c` | Updates the raft action. While sailing it checks whether the player can talk to something from the raft, whether the player may get off (or a script forces it) and starts that move, and checks for doors. While boarding it finishes by marking the party as riding; while disembarking it switches damage floors back on and returns to walking when done. |
| `TownIkadaAction2::startCheck` | `0x02135770` | Checks whether the player is close enough to the raft to board it (or a script asks for it) and, if so, starts the boarding move toward the raft and returns the raft action type. |
| `TownIkadaAction2::ikadaMove` | `0x02135854` | Moves the raft one step in the direction the player faces, slides it along the water's edge via the collision system, updates the raft object's position and checks damage floors along the way. |
| `TownIkadaAction2::setIkadaDataByScript` | `0x02135970` | Lets an event script put the raft at a given map and position. If it is this map the raft object is moved there, otherwise the raft is removed from this map. |
| `TownIkadaAction2::setIkadaPosition` | `0x021359d0` | Moves the raft object to a position and remembers that position. |

### `src/ov001/town/TownImageMap.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownImageMap::TownImageMap` | `0x021482fc` | Builds the town image map (the picture map shown on the bottom screen): starts it switched off, at frame zero and in its idle phase. |
| `TownImageMap::~TownImageMap` | `0x02148354` | Destructor of the town image map; has no work of its own to do (the listing here appears to show the constructor's body by mistake). |
| `TownImageMap::setup` | `0x02148378` | Prepares the picture map for showing: checks that a map picture exists for this area, and if so loads the map image and the small marker image for the player, puts both on the bottom screen and starts them see-through. |
| `TownImageMap::cleanup` | `0x02148454` | Frees the map picture and the marker, and marks the picture map as off. |
| `TownImageMap::execute` | `0x0214847c` | Each frame of the picture map. In the opening phase it follows the player's position, shows the map and marker and fades them in; when closing it fades them out and cleans up; a black close fades in a black cover instead. It also keeps the player's marker inside the screen edges. |
| `TownImageMap::exitFloor` | `0x021485f0` | When leaving a floor that has a picture map, remembers where the player was so the marker can still be shown on the next screen. |
| `TownImageMap::checkData` | `0x02148620` | Checks whether this area has a picture map: the area must allow map icons and the matching map image file must exist. Stores the answer in the enabled flag and builds the image file name from the area's camera record. |
| `TownImageMap::draw` | `0x021486bc` | Draws the picture map and the player's marker, then the dark cover, on the bottom screen; does nothing if the map is not enabled. |
| `TownImageMap::open` | `0x021486f8` | Opens the picture map: sets it up, applies its camera and starts the fade-in phase. |
| `TownImageMap::close` | `0x02148718` | Starts closing the picture map by fading it out. |
| `TownImageMap::closeBlack` | `0x02148724` | Starts closing the picture map by fading in a black cover. |
| `TownImageMap::isOpen` | `0x02148730` | Returns whether the picture map is fully open. |
| `TownImageMap::isClose` | `0x02148744` | Returns whether the picture map is fully closed. |
| `TownImageMap::calcTargetPos` | `0x02148758` | Works out where on the map the player's marker belongs: the player's current position if this map has a picture, otherwise the last remembered position. |
| `TownImageMap::updatePointScreenPos` | `0x021487c4` | Reads the marker's position on the screen from the 3D position that was set for it. |
| `TownImageMap::initialize` | `0x021487d8` | Sets up the camera used to draw the picture map, copying the town camera and then applying this area's own angles, distance and target from its map camera record. |
| `TownImageMap::isEnable` | `0x02148a24` | Returns whether the picture map is enabled for the current area. |

### `src/ov001/town/TownKaidanAction2.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownKaidanAction2::setup` | `0x021359f0` | Sets up the staircase action when a map loads. If the party arrives next to a staircase, it finds the stair object, works out its sides and back wall, and prepares the party to walk down it (first-down mode). Always returns no action. |
| `TownKaidanAction2::execute` | `0x02135bac` | Each frame of the staircase action: runs the walking move toward the current target unless the stairs move is stopped. |
| `TownKaidanAction2::update` | `0x02135bc4` | Steps through the stair climbing in stages: first walking back, then to the side, then up in front of the steps, then up the stairs themselves with a sound, handing control back to the player at the top. Each stage sets the next target and walking speed. |
| `TownKaidanAction2::startCheck` | `0x02135e84` | Checks whether the player is walking onto a staircase and wants to climb it (pushing the pad toward it). If so it locks the map exits, plans the first move and returns the stair action type. After arriving at the bottom of a staircase it also frees the stair collision once the player has walked away from it. |
| `TownKaidanAction2::checkObject` | `0x02136014` | Looks at the object the player touched and, if it is a staircase, stores its position, sides and direction for the up-climb, flattening the direction to the horizontal. |
| `TownKaidanAction2::checkSurface` | `0x021360bc` | Checks whether the player is standing on a sloped floor that works as stairs, by comparing the surface slope against two limits. If so it locks map exits so the stairs do not count as a map exit; if not, it clears the "just came down" flag. |
| `TownKaidanAction2::setKaidanByObject` | `0x0213620c` | Stores a staircase's details from its object: its centre position, the two side end points and the direction it faces, taken from the stair's wall. It also locks map exits while on the stairs. |
| `TownKaidanAction2::checkKaidanMoveStart` | `0x02136280` | Chooses where to begin climbing the stairs depending on how the player is standing: behind them, beside them or already in front. It sets the first stage and the first target, then starts the move. |
| `TownKaidanAction2::checkKaidanSide` | `0x021363d8` | While the hero is on a staircase, works out which end of the stairs he is heading for (the upper or lower end, depending on whether he is moving back or on), the direction along the stairs, and how far he still is from that end. |
| `TownKaidanAction2::setPlayerFixPosition` | `0x02136670` | Keeps the hero inside the stairs while he walks down them: slides his new position along the side walls instead of through them, and when he reaches the bottom height clamps him there (or puts him back if there is a wall behind). |
| `TownKaidanAction2::setSideFix` | `0x02136790` | Looks from the stairs' centre along the sideways direction to see whether a wall stands beside the stairs. If so it returns true and gives the wall line and its facing, so the hero can be kept from walking into it. |
| `TownKaidanAction2::setKaidanArea` | `0x02136808` | Loads a stairs area from the map's collision data, stores its two corner points, and works out the lowest height the hero can be at on those stairs. |
| `TownKaidanAction2::isSaveOK` | `0x02136854` | Tells whether saving is allowed on the stairs: true only when the hero has not started going down them. |
| `__sinit_ov001_0214f858` | `0x0214f858` | Startup code for this file that builds its fixed number constants (stair distances and offsets) before the game runs. |

### `src/ov001/town/TownMapEffect.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownMapEffect::setup` | `0x0212ed4c` | Sets up a full screen map effect (the two dream looks or the Pisaro death look). It checks the effect's picture exists, loads it, places it on the top screen with transparency (and for the dream looks also prepares the bottom screen) and resets its colour and counter. |
| `TownMapEffect::cleanup` | `0x0212ee94` | Shuts the map effect down: unloads its picture and marks it as gone. |
| `TownMapEffect::checkTextureExist` | `0x0212eebc` | Checks whether the picture file for the chosen map effect exists in the game data and remembers the answer, so the effect is skipped when the file is missing. |
| `TownMapEffect::setScaleX` | `0x0212ef44` | Empty placeholder for setting the effect's horizontal scale; it does nothing. |
| `TownMapEffect::setScaleY` | `0x0212ef48` | Empty placeholder for setting the effect's vertical scale; it does nothing. |

### `src/ov001/town/TownPartyAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownPartyAction::setup` | `0x02143508` | Prepares the party that follows the hero in town. On a normal start it places all the followers behind the hero and clears their fade flags, then resets the movement mode and counters. |
| `TownPartyAction::cleanup` | `0x0214357c` | Empty clean up for the following party; nothing to release. |
| `TownPartyAction::unkVirtual_04` | `0x02143580` | Empty function in the following party's virtual table; it does nothing. |
| `TownPartyAction::resetFixPos` | `0x02143584` | If the followers were pinned to fixed spots, puts members 2 to 8 back at their saved positions. |
| `TownPartyAction::unkVirtual_00` | `0x021435ac` | Returns how many party members are shown following the hero. |
| `TownPartyAction::getMemberPosition` | `0x021435bc` | Returns the position of one following party member. |
| `TownPartyAction::getMemberDirIdx` | `0x021435cc` | Returns the facing direction of one following party member. |
| `TownPartyAction::setPosition` | `0x021435dc` | Moves the following party members each frame according to the current mode (trailing the hero, catching up, or a jump or formation move). It also fades members in once they start moving and sets a flag when all have fully appeared, ending the fade. |
| `TownPartyAction::setAllPotition` | `0x02143768` | Puts every following member at one given position, facing the hero's current direction. |
| `TownPartyAction::getDrawCount` | `0x0214377c` | Returns how many party members are drawn. |
| `TownPartyAction::isEqalNextPos` | `0x0214378c` | Tells whether a following member has already reached the spot it was heading to. Always false for the hero (first member) or an index past 8. |
| `TownPartyAction::jumpInPlace` | `0x021437c4` | Makes one following party member jump on the spot, switching the party to the jump and formation movement mode. |
| `TownPartyAction::setFormation` | `0x021437fc` | Lines the followers up in a new formation. It rewrites the trail of past hero positions along the given direction, places every follower on that trail, and either has them walk to their new spots at a given speed or snaps them there at once. |
| `TownPartyAction::formationMove` | `0x0214395c` | Each frame moves the followers toward their formation spots, turning them as they go. When all have arrived it returns to the normal trailing mode, and followers that have arrived face the same way as the hero. |
| `TownPartyAction::isFormationEnd` | `0x02143a58` | Tells whether the formation move is finished (back to the normal mode). |
| `TownPartyAction::setMoveToFirstHalfSpeed` | `0x02143a6c` | Chooses how closely the followers trail the hero, a short gap of 2 steps or a longer gap of 4, depending on the speed type. |
| `TownPartyAction::isMoveFirst` | `0x02143a98` | Tells whether the followers are in the move first mode, where the hero goes ahead of them. |
| `TownPartyAction::setMoveFirst` | `0x02143aac` | Turns the move first mode on or off for the followers, unless a special party arrangement is active. |
| `__sinit_ov001_0214fad8` | `0x0214fad8` | Startup code for this file that builds its fixed number constant (follow distance) before the game runs. |

### `src/ov001/town/TownPartyDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownPartyDraw::TownPartyDraw` | `0x02142728` | Creates the party's town drawing: every party slot starts fully visible (opacity 31, the most) and its sprite is reset. |
| `TownPartyDraw::~TownPartyDraw` | `0x021427ac` | Destroys the party's town drawing; seems to reset each slot as the constructor does. |
| `TownPartyDraw::setupWagonMembers` | `0x021427f8` | Sets up the party when travelling with the wagon: the hero, the wagon and its horse, then the other members, each with the right character picture (a gravestone like picture for the dead). Then it hides unused slots and shows the ones in use. |
| `TownPartyDraw::setup` | `0x0214292c` | Loads the sprites for the party members walking in town: each member's character picture (a special one for the dead), sized from the character data, plus members left behind on this map, a special character on map 10, and the wagon arrangement when it applies. Finally sets each member's opacity. |
| `TownPartyDraw::setupLeftMembers` | `0x02142c60` | Loads the sprites of party members who were left behind on this map (up to 4), puts them at their stored spots and facings, and counts them. |
| `TownPartyDraw::storeMemberPositions` | `0x02142de8` | Saves the position and facing of the followers into the party record, so they can be put back there later. |
| `TownPartyDraw::cleanup` | `0x02142e44` | Frees all the party's town sprites and their loaded picture data, including the left behind members and the special character. |
| `TownPartyDraw::drawMembers` | `0x02142ed0` | Draws all party members, then the members left behind if this is their map, and the special character on map 10, which is placed just in front of the hero when switched on. |
| `TownPartyDraw::setPosition` | `0x02142fe8` | Places one party member's sprite at a position, nudged up slightly so it stands on the ground. |
| `TownPartyDraw::setRotate` | `0x02143028` | Turns one party member's sprite to face a direction. |
| `TownPartyDraw::resetAlpha` | `0x0214303c` | Resets every party member's opacity to full, except one special character (id 0xe3), who stays half see through on certain map types. |
| `TownPartyDraw::resetDrawPartyCount` | `0x0214309c` | Makes every party member visible again. |
| `TownPartyDraw::setDrawPartyOne` | `0x021430cc` | Shows only the hero: hides all other party members and makes them fully transparent. |
| `TownPartyDraw::isNoMemberShown` | `0x02143108` | Returns 1 if no party member is currently shown, otherwise 0. |
| `TownPartyDraw::setDrawPartyNone` | `0x02143140` | Hides every party member and makes them fully transparent. |
| `TownPartyDraw::setAnimationOne` | `0x02143178` | Sets the animation of the first party member (the hero) only. |
| `TownPartyDraw::setAnimation` | `0x02143180` | Sets the walking animation of all party members. When a special animation mode is on, the running animation is swapped for another one. |
| `TownPartyDraw::setWriggleCharacter` | `0x021431c0` | Turns the wriggle effect on or off for the first party member. |
| `TownPartyDraw::setWriggleCharaAll` | `0x021431c8` | Turns the wriggle effect on or off for every party member. |
| `TownPartyDraw::setAlpha` | `0x021431f8` | Sets one party member's opacity and applies it to the sprite. |
| `TownPartyDraw::addAlpha` | `0x02143218` | Adds to (or subtracts from) one party member's opacity, keeping it between 0 and 31 (16 at most for the special character on certain maps), and applies it. |
| `TownPartyDraw::getMin` | `0x02143278` | Returns the smaller of two numbers. |
| `TownPartyDraw::getMax` | `0x02143280` | Returns the larger of two numbers. |
| `TownPartyDraw::execute` | `0x02143288` | Each frame, when active, makes the party blink by showing the sprites on odd frames and hiding and updating them on even ones. |
| `TownPartyDraw::setExcute` | `0x021432e4` | Turns the blinking update on or off; turning it off makes all party sprites visible again. |
| `TownPartyDraw::changePose` | `0x02143318` | Changes a party member's picture to another pose (for example a different form of the character). Finds the member, frees the old picture, loads the new pose file and resizes the sprite. |
| `TownPartyDraw::setSpriteSize` | `0x021433e4` | Sets a party member sprite's size from the character data, using at least 32 as the width. |
| `TownPartyDraw::setSleep` | `0x02143480` | Puts every party member's sprite to sleep or wakes it. |
| `TownPartyDraw::requestCharacterReload` | `0x021434b0` | Asks every party sprite to reload its picture. |
| `TownPartyDraw::setVanAndBasha` | `0x021434dc` | Switches the party display to the wagon arrangement: the hero, wagon and horse only. Frees the old sprites first. |
| `__sinit_ov001_0214fac4` | `0x0214fac4` | Startup code for this file that builds its fixed default position (all zeros) before the game runs. |

### `src/ov001/town/TownPlayerAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownPlayerAction::TownPlayerAction` | `0x02143ad0` | Creates the hero's town actions: the objects for walking, stairs, falling, sliding, rope, ship, raft, doors and the other special movements. |
| `TownPlayerAction::~TownPlayerAction` | `0x02143ea8` | Destroys the hero's town actions, with all the objects for walking, stairs, falling and the rest. |
| `TownPlayerAction::setup` | `0x02143ee8` | Sets up all the hero's movement kinds at the start of a town map. It lists them, picks the starting kind (falling in from the sky, rope, ship, raft, or normal walking), restores the position after a map link, sets up the damage floors, and for a ship or raft starts with the party hidden. |
| `TownPlayerAction::cleanup` | `0x02144174` | Cleans up every hero movement kind that exists. |
| `TownPlayerAction::execute` | `0x02144190` | Runs one frame of whichever movement kind the hero is currently using. |
| `TownPlayerAction::update` | `0x021441a4` | Asks the current movement kind what comes next, and switches the hero to that kind when it says to change (for example from walking to stairs). |
| `TownPlayerAction::unkfunc_0213c9b0` | `0x021441c8` | Empty function; does nothing. |
| `TownPlayerAction::unkfunc_0213c9b4` | `0x021441cc` | Empty function; does nothing. |
| `__sinit_ov001_0214faec` | `0x0214faec` | Startup code for this file that builds its fixed number constants (collision radii, walking, rope, ship and raft speeds, and similar) before the game runs. |

### `src/ov001/town/TownPlayerManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownPlayerManager::TownPlayerManager` | `0x0213ce30` | Constructor of the town party manager, the object that controls the hero and followers while walking around a town or dungeon. |
| `TownPlayerManager::getSingleton` | `0x0213cf04` | Returns the one shared town party manager, creating it on first use. |
| `TownPlayerManager::~TownPlayerManager` | `0x0213cf40` | Destructor of the town party manager; does nothing special. |
| `TownPlayerManager::initialize` | `0x0213cf64` | Gets the town party manager ready when a town or dungeon starts: clears its flags and counters, sets up the party's drawing, picks the default wall-collision mode (off for one special map), and tells the party info when the kind of map has changed. |
| `TownPlayerManager::terminate` | `0x0213d024` | Shuts the town party manager down when leaving a map: plays the map-change sound effect after an area change, remembers the map link flag for the next part of the game, clears the fall flag when heading into a battle-type part, and frees the party's drawing. |
| `TownPlayerManager::execute` | `0x0213d08c` | Runs the party for one frame: records the previous position, applies any camera turn, then runs the normal walking or scripted movement and the special follower update. |
| `TownPlayerManager::unkfunc_dqv_0213d0e8` | `0x0213d0e8` | Updates the player's walking state, but only while it is not locked (or when the lock is overridden). |
| `TownPlayerManager::draw` | `0x0213d118` | Draws the party each frame: updates the shadows, places the hero and then each follower at their position and facing (using a forced effect position when one is set), and draws them all. |
| `TownPlayerManager::setup` | `0x0213d220` | Sets up the party when a town or dungeon loads: puts the hero at the entrance they came through, faces them the right way, prepares the player and follower movement, resets event flags and the camera, and points the camera at the hero (unless falling). |
| `TownPlayerManager::cleanup` | `0x0213d430` | Cleans up the player's and followers' movement state. |
| `TownPlayerManager::unkfunc_02133764` | `0x0213d450` | Empty placeholder function; does nothing. |
| `TownPlayerManager::normalExec` | `0x0213d454` | The main movement step. When free, runs the player's walking and tracks steps (counting them and nudging the party's chatter every 240 steps). When locked by an event script, moves the party along the script's route (including following a map object) and turns them. |
| `TownPlayerManager::mormalMapLink` | `0x0213d68c` | Checks whether the hero stepped onto an ordinary exit and, if so, starts the change to the linked town map or the world map, and locks the party. Returns whether a map change began. |
| `TownPlayerManager::execMapLink` | `0x0213d78c` | Each frame, checks whether the hero is standing on an exit and starts the map change if so. Handles special stair-like links, looping exits and links to other maps, then falls back to the ordinary exit check. Returns whether a change began. |
| `TownPlayerManager::inputPad` | `0x0213d8fc` | Passes the pad direction on to the player's walking. |
| `TownPlayerManager::inputClear` | `0x0213d90c` | Clears the stored pad input of the player. |
| `TownPlayerManager::resetParty` | `0x0213d91c` | Rebuilds the on-screen party after the party members change: redraws the lineup, puts each member back at their position and facing, reloads their body widths, and keeps boat or raft handling consistent. |
| `TownPlayerManager::lockMapLink` | `0x0213d9cc` | Adds a reason to block exits, so stepping on an exit does nothing while it is set. |
| `TownPlayerManager::resetMapLink` | `0x0213d9dc` | Removes a reason that was blocking exits. |
| `TownPlayerManager::setPosition` | `0x0213d9ec` | Sets the hero's position. |
| `TownPlayerManager::getPosition` | `0x0213d9fc` | Returns the hero's position. |
| `TownPlayerManager::setPartyToFirst` | `0x0213da04` | Moves the hero to a position and puts every follower at the same spot. |
| `TownPlayerManager::setDirection` | `0x0213da24` | Sets which way the hero faces. |
| `TownPlayerManager::getDirection` | `0x0213da34` | Returns which way the hero faces. |
| `TownPlayerManager::setFormation` | `0x0213da40` | Arranges the party in a line for an event: faces the hero, lines the followers up in a given direction and speed, and remembers the facing. |
| `TownPlayerManager::setRemote` | `0x0213dadc` | Turns the remote (hands off) state on or off. Turning it on also cancels any damage floor check. |
| `TownPlayerManager::isLock` | `0x0213dafc` | Returns whether the party is locked out of the player's control, either by the remote state or the general lock. |
| `TownPlayerManager::setLock` | `0x0213db1c` | Locks or unlocks the party for events. Locking stops party drawing, freezes townspeople and switches the party to a standing pose and no wall collision; unlocking restores walking, townspeople and collision. |
| `TownPlayerManager::setCameraRotToNorth` | `0x0213dbd4` | Starts turning the camera so it points north, locking the party meanwhile, unless that turn is already under way. |
| `TownPlayerManager::setCameraRot` | `0x0213dbf8` | Applies the camera turn requested this frame (to north, right or left) and turns the hero with the camera so the walking direction stays sensible. Not done on a rope. |
| `TownPlayerManager::setSimpleMove` | `0x0213dd34` | Starts a scripted walk from one point to another over a set number of frames, locking the party and making the followers follow the script. |
| `TownPlayerManager::setSpeedMove` | `0x0213dd74` | Starts a scripted walk between two points at a chosen speed (scaled from a default walking speed), locking the party. |
| `TownPlayerManager::setJumpMove` | `0x0213ddf8` | Starts a scripted jump to a position over a number of frames, switches off the party's shadows during the jump and locks the party. |
| `TownPlayerManager::isFinish` | `0x0213de74` | Returns whether the current scripted movement has finished. |
| `TownPlayerManager::setMapUidMove` | `0x0213de88` | Makes the hero stick to a map object (with an offset), or stops that, for an event script. |
| `TownPlayerManager::setCameraRotType` | `0x0213deb4` | Requests a camera turn type, ignoring it while a turn to north is still in progress (only allowing it to stop once that has finished). |
| `TownPlayerManager::isIdoLinkPos` | `0x0213dee0` | Checks whether the hero is facing a well-style link spot (type 5 surface), by measuring how directly they face it. |
| `TownPlayerManager::getDamageColor` | `0x0213df48` | Returns the screen tint colour used for a kind of damage floor (poison, barrier, or a third kind), with a default of white for others. |
| `TownPlayerManager::setShadow` | `0x0213df7c` | Updates the shadows under the party. While the shadow mode is on it places each member's shadow on the floor below and fades it with height above the ground; when off it restores normal shadows once members are back on the ground. |
| `TownPlayerManager::checkMenuAction` | `0x0213e210` | Reacts to a choice made in the field menu: sets the party hands off, then starts the matching action such as the return spell and its failure, a talk-style change, a search-style flight, or a special link movement. |
| `TownPlayerManager::scriptExecute` | `0x0213e354` | Runs one frame of a scripted move: steps along the script, faces the direction of travel, applies collision with the map and townspeople, moves the raft if needed, and when the move ends, finishes jumps and unlocks the party. |
| `TownPlayerManager::setScriptRot` | `0x0213e574` | Starts a scripted turn of the hero over a number of frames, in a chosen amount and direction. |
| `TownPlayerManager::setStartEraseParty` | `0x0213e5d8` | Makes all the followers invisible at the start of an event that erases them. |
| `TownPlayerManager::rizeupSet` | `0x0213e610` | Starts a small icon floating up from the hero's position (for example a surprise mark) and remembers which one. |
| `TownPlayerManager::rizeupEnd` | `0x0213e654` | Returns whether the hero's floating icon has finished. |
| `TownPlayerManager::getInpasMapObj` | `0x0213e66c` | Returns the ID of the map object the player's walking is currently touching. |
| `TownPlayerManager::getPlayerCopyInfo` | `0x0213e67c` | Looks up one party member by character number and returns their position, facing and icon number, hiding their normal figure. Returns false when that character is not out of the carriage. |
| `TownPlayerManager::setIkadaSpeedMove` | `0x0213e708` | Starts a scripted raft move between two points at a speed. |
| `TownPlayerManager::setIkadaFrameMove` | `0x0213e734` | Starts a scripted raft move between two points over a number of frames. |
| `TownPlayerManager::unkfunc_dqv_0213e748` | `0x0213e748` | Puts the player into the raft mode for a scripted move. |
| `TownPlayerManager::rizeupSetParty` | `0x0213e768` | Starts a floating icon above a chosen party member, found by their character number. |
| `TownPlayerManager::setVanAndBasha` | `0x0213e7e0` | Sets the party drawing to show the wagon (van and carriage). |
| `TownPlayerManager::isSaveAndBattleOK` | `0x0213e7ec` | Returns whether the party may be saved or sent into a battle right now; not while on a rope, falling, or on a stairway that cannot be saved on. |
| `TownPlayerManager::unkVirtual_3c` | `0x0213e818` | Empty placeholder function; does nothing. |
| `TownPlayerManager::unkfunc_dqv_0213e81c` | `0x0213e81c` | Checks whether the hero can interact with something in front of them (a piece of furniture, chest or similar map object) and starts that interaction. Returns whether something was found. |
| `TownPlayerManager::unkfunc_dqv_0213e93c` | `0x0213e93c` | Checks whether the hero is lined up to enter a well-style link and, if so, records the position and facing and clears the map link flag. Returns whether it was triggered. |
| `TownPlayerManager::unkfunc_dqv_0213e9e8` | `0x0213e9e8` | Checks whether a townsperson or map object in front of the hero is close enough to talk to. |
| `TownPlayerManager::unkfunc_dqv_0213ea50` | `0x0213ea50` | Checks whether the hero stands in front of a map object (rather than beside or behind it), by comparing the hero's direction from the object with the way the object faces. |
| `TownPlayerManager::unkVirtual_40` | `0x0213eac0` | Checks whether the map object in front of the hero is one that can be searched or interacted with, skipping chests and objects with a reveal message. Returns 1 when a usable object is found. |
| `TownPlayerManager::unkfunc_dqv_0213eb8c` | `0x0213eb8c` | Each frame, when a special action is running, updates it and the townspeople of one certain movement kind. |
| `TownPlayerManager::unkfunc_dqv_0213ebd8` | `0x0213ebd8` | Loads each party member's body widths from the character width table (with a default when a value is zero) and gives them to the follower movement so members space themselves properly. |
| `TownPlayerManager::unkVirtual_30` | `0x0213ed70` | Reports whether the given party member is standing at the spot they are heading for. |
| `TownPlayerManager::unkVirtual_38` | `0x0213ed80` | Adds to the given party member's see-through (alpha) value. |
| `TownPlayerManager::unkVirtual_34` | `0x0213ed8c` | Returns the given party member's see-through (alpha) value. |
| `cmn::DqvPartyActionBase::getMemberDirIdx` | `0x0213ed98` | Returns the facing of the given party member. |
| `cmn::DqvPartyActionBase::getMemberPosition` | `0x0213eda8` | Returns the position of the given party member. |
| `__sinit_ov001_0214fa3c` | `0x0214fa3c` | Start-up code that builds this file's static objects (a compiler generated initialiser, no game logic). |

### `src/ov001/town/TownRopeAction2.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRopeAction2::setup` | `0x02136864` | Starts rope climbing when the hero touches a rope: works out whether they are at the top or bottom end, places the start point beside the rope, turns the hero to face it and switches to the rope mode. Returns the rope mode, or -1 if none. |
| `TownRopeAction2::execute` | `0x021369cc` | Runs one frame of the rope action: the climb itself, or the walk onto or off the rope. |
| `TownRopeAction2::update` | `0x021369fc` | Updates the rope action after movement: moves along the rope and tracks whether the top or bottom was reached or a link was hit, and finishes the get-on or get-off walks, returning to walking at the end. |
| `TownRopeAction2::startCheck` | `0x02136b4c` | Checks whether the hero can grab a climbable rope: he must be touching a rope surface and facing it, then he walks to the foot or the top of the rope, depending on whether he stands below or above its middle, and the party is put under automatic control. Returns the rope action type, or -1 if nothing happens. |
| `TownRopeAction2::getRopeSide` | `0x02136d90` | Looks at the four corners of the rope's collision polygon and stores its lowest and highest height, which later limit how far up and down the hero can climb. |
| `TownRopeAction2::ropeMove` | `0x02136ddc` | While climbing, moves the hero up or down the rope each frame when the d-pad is held up or down. |
| `TownRopeAction2::ropeMoveUpdate` | `0x02136e2c` | Each frame of climbing, checks whether the hero has reached the bottom (steps off backwards) or the top (steps onto the ledge, if there is solid ground there), and starts the walk off the rope with the party under automatic control. |
| `__sinit_ov001_0214f89c` | `0x0214f89c` | Static initializer for the rope action file: builds the constant number values (the rope's cosine limit and offsets) before the game uses them; seems to be compiler generated start-up code. |

### `src/ov001/town/TownShipAction2.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownShipAction2::setup` | `0x02137048` | Sets up the ship (and raft) for a town map: finds the ship and its wave ring in the map, then either keeps the player on board if he arrived sailing, or places the parked ship where the saved party data says, or removes it from this map if it is parked elsewhere. |
| `TownShipAction2::execute` | `0x02137200` | Each frame, runs the part of the ship logic for the current mode: sailing, gliding to a dock, or boarding and leaving, which also fades the wave ring. |
| `TownShipAction2::update` | `0x0213727c` | Per frame ship state logic. While sailing it checks for the raft talk spot, for a shore to land at (and starts the docking move) and for doors; then it steps through docking, boarding and leaving, and updates the party's ride state when the hero gets on or off. Returns the next action type if the hero changes action. |
| `TownShipAction2::startCheck` | `0x021375f0` | Checks whether the hero is close enough to the parked ship, standing at a boarding spot, to climb on. If so it starts walking him aboard and works out the docking position beside the ship using two collision probes to each side. |
| `TownShipAction2::setDirection` | `0x021377ec` | Turns the ship smoothly toward the direction the hero is steering, blending 1/12 of the new heading with the old one each frame (with a second path for when the turn crosses the wrap point), and rotates the ship and its wave ring in the map. |
| `TownShipAction2::setShipNamiAlpha` | `0x021378b0` | Fades the ship's wave ring in while the ship is moving or turning, and out when it is still, keeping the transparency between 0 and 31. |
| `TownShipAction2::setShipPosition` | `0x02137930` | Moves the ship and its wave ring to a position on the map and remembers it. |
| `TownShipAction2::shipMove` | `0x02137968` | Moves the ship one step forward in its heading, bumping it off characters and the map's walls, then updates the ship's position, direction and wave ring, clears the saved raft talk spot if it moved, and checks damage floors under it. |
| `TownShipAction2::setShipLocation` | `0x02137a6c` | Records where the ship is parked in the party data and, if that is this map, puts the ship there; if it is another map, removes the ship from this one. |
| `__sinit_ov001_0214f900` | `0x0214f900` | Static initializer for the ship action file: builds constant number values before the game uses them; seems to be compiler generated start-up code. |

### `src/ov001/town/TownShopListMap.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownShopListMap::TownShopListMap` | `0x02148a2c` | Constructor of the shop list map (the small overview of the town's shops): starts switched off, at frame 0 and in phase 0. |
| `TownShopListMap::~TownShopListMap` | `0x02148a64` | Destructor of the shop list map; nothing to free. |
| `TownShopListMap::initialize` | `0x02148a80` | Loads the shop map picture for the bottom screen and a black cover, both starting see-through, if this town has a shop map, then starts the opening phase. |
| `TownShopListMap::cleanup` | `0x02148afc` | Unloads the shop map picture and switches the shop map off. |
| `TownShopListMap::execute` | `0x02148b18` | Each frame, animates the shop map by phase: fading the picture in, fading the black cover away, holding it open, or fading it out and cleaning up when finished. |
| `TownShopListMap::checkData` | `0x02148c44` | Asks the stage whether this town has a shop icon map, and switches the shop map on or off accordingly. |
| `TownShopListMap::draw` | `0x02148c68` | Draws the shop map picture and then the black cover, if the shop map is on. |
| `TownShopListMap::open` | `0x02148c8c` | Starts showing the shop map with a fade in. |
| `TownShopListMap::openBlack` | `0x02148c9c` | Starts showing the shop map by fading a black cover away. |
| `TownShopListMap::close` | `0x02148cac` | Starts closing the shop map with a fade out. |
| `TownShopListMap::isOpen` | `0x02148cb4` | Returns whether the shop map is fully open. |
| `TownShopListMap::isClose` | `0x02148cc4` | Returns whether the shop map is fully closed. |
| `TownShopListMap::isEnable` | `0x02148cd4` | Returns whether this town has a shop map switched on. |
| `__sinit_ov001_0214fcbc` | `0x0214fcbc` | Static initializer for the shop list map file: builds objects that exist for the whole game before they are used; seems to be compiler generated start-up code. |

### `src/ov001/town/TownStageManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownStageManager::TownStageManager` | `0x02141950` | Constructor of the town stage manager (the object that owns the town map); nothing is set here beyond its parts being built. |
| `TownStageManager::~TownStageManager` | `0x02141994` | Destructor of the town stage manager. |
| `TownStageManager::getSingleton` | `0x021419ac` | Returns the one shared town stage manager, creating it on first use. |
| `TownStageManager::initialize` | `0x021419e8` | Loads the town map and gets it ready: reads the map file, sets up its collision and the stage helper, picks a map specific setup (a few special maps skip the normal one), sets the camera limits and starting angle, clears the list of fading objects and starts the common effects. |
| `TownStageManager::terminate` | `0x02141b78` | Shuts down the town map: ends the common effects and frees the stage. |
| `TownStageManager::execute` | `0x02141b98` | Each frame, runs the town's common effects, fades out objects being removed, and runs the map's queued animations. |
| `TownStageManager::draw` | `0x02141bbc` | Draws the town map (unless a special render path draws it) after running a helper that prepares the frame. |
| `TownStageManager::unkfunc_dqv_02141be0` | `0x02141be0` | Turns a stage display flag on or off in the map and in a related shared setting. |
| `TownStageManager::isStageExist` | `0x02141c00` | Returns whether a compressed map file with the given name exists in the town map folder. |
| `TownStageManager::compute` | `0x02141c3c` | Works out where a character ends up when moving from one spot to the next against the town's collision, after telling it which way the player faces. Also gives back the ground height. |
| `TownStageManager::getLinkMapName` | `0x02141c94` | Returns the name of the map that the exit the hero is standing at leads to, or 0 if he is not on an exit. |
| `TownStageManager::setExitPosition` | `0x02141cc4` | Stores an exit's position in the collision data. |
| `TownStageManager::getMapUidPos` | `0x02141cd4` | Returns the position of a map object looked up by its map ID number. |
| `TownStageManager::getMapUidRot` | `0x02141d08` | Returns the rotation of a map object looked up by its map ID number. |
| `TownStageManager::addMapUidPosFX32` | `0x02141d44` | Moves a map object (and its collision) by a given amount. |
| `TownStageManager::setMapUidPosFX32` | `0x02141d60` | Puts a map object at a given position. |
| `TownStageManager::getRiseupPos` | `0x02141d6c` | Returns the position where a character should appear for a certain kind of event (three kinds look for a specific object among those sharing the ID; one asks the extra object manager; the rest use the plain map position). |
| `TownStageManager::setObjectDraw` | `0x02141eb8` | Shows or hides a map object by ID: showing it brings it back into the map first, then its animation is started or stopped. |
| `TownStageManager::getObjectIDfromMapUid` | `0x02141ed8` | Returns the first object number belonging to a map ID. |
| `TownStageManager::rotObjectUid` | `0x02141ee4` | Turns a map object, found by ID, to face a given direction. |
| `TownStageManager::unkfunc_dqv_02141f10` | `0x02141f10` | Passes a collision surface number to a helper that changes that surface (seems to switch it off); a thin wrapper. |
| `TownStageManager::unkfunc_dqv_02141f20` | `0x02141f20` | Passes a collision surface number to a helper that changes that surface (seems to switch it back on); a thin wrapper. |
| `TownStageManager::addBoxCollision` | `0x02141f30` | Adds an invisible box-shaped collision to the map and returns whether it worked (false when out of memory or over the limits). |
| `TownStageManager::getSurfaceDir` | `0x02141f60` | Returns the direction a collision surface faces (its first polygon's normal). |
| `TownStageManager::checkCrossPolygon` | `0x02141f9c` | Asks the collision system whether a move from one point to another crosses a given polygon. |
| `TownStageManager::checkCrossNumCheckUnder` | `0x02141fe0` | Counts how many collision polygons a move from one point to another crosses, using the variant that checks underneath. |
| `TownStageManager::checkCrossNum` | `0x02142024` | Counts how many collision polygons a move from one point to another crosses. |
| `TownStageManager::checkCrossNumEraseSurface` | `0x02142068` | Counts the crossings of a move against a given erasable surface and gives back the polygon number hit. |
| `TownStageManager::getSearchPolyDirection` | `0x021420c0` | Returns the direction the polygon found by the last search faces. |
| `TownStageManager::getPolyDirection` | `0x021420dc` | Reads the direction a polygon faces from the stage; returns false if the polygon does not exist. |
| `TownStageManager::getHitSurfaceIdByType` | `0x02142110` | Returns which surface of a given type (door, rope, exit and so on) the hero is currently touching, or -1. |
| `TownStageManager::getHitSurfaceDirByType` | `0x02142120` | Returns the facing direction of the touched surface of a given type. |
| `TownStageManager::setSoftErase` | `0x02142150` | Adds an object to the list of up to four objects that are about to fade out and disappear. |
| `TownStageManager::execSoftErase` | `0x02142170` | Each frame, lowers the see-through level of the objects being faded away and removes each from the map when it has vanished. |
| `TownStageManager::isEndSoftErase` | `0x021421dc` | Returns whether an object has finished fading away (it is no longer in the fade list). |
| `TownStageManager::getHitSurfacePosByType` | `0x02142200` | Returns the position of the touched surface of a given type. |
| `TownStageManager::getExitIndex` | `0x02142230` | Finds which exit the hero is standing at: the direct exit type, or a door, stair or other exit, which only counts if the hero is in front of its face. Returns the exit number or -1. |
| `TownStageManager::isPolyFacePosition` | `0x021422e4` | Checks whether the hero stands in front of a wall type exit polygon (a narrow one is judged by his side positions); true for floor polygons or wide ones. This copy and the next one look like the same check. |
| `TownStageManager::isPolyFacePosition` | `0x021423e4` | Same check as the previous function, whether the hero is in front of the exit polygon; a second, larger copy of it. |
| `TownStageManager::getObjectPos` | `0x02142524` | Asks the collision system for the position of a map object. |
| `TownStageManager::addMovePosByObjNo` | `0x02142534` | Moves a map object by the difference between two positions. |
| `TownStageManager::getCrossPolygonOtherSurface` | `0x02142554` | Asks the town stage which surfaces a line between two points crosses (other than a chosen one) and passes the answer back; a thin pass-through used for collision checks. |
| `TownStageManager::collEraseMapUid` | `0x02142570` | Removes a map object from the town's collision data and clears the player's remembered 'object being searched' so the player does not keep interacting with something that is gone. |
| `TownStageManager::restartAnimQueue` | `0x021425a0` | Restarts the queued animation list of a map object from its first entry and plays that first animation again. |
| `TownStageManager::pushAnimQueue` | `0x021425e4` | Adds an animation to the list of animations queued for a map object. It reuses the object's list if it has one, otherwise takes a free one of the four slots; returns 0 when all four are busy. |
| `TownStageManager::execAnimQueue` | `0x02142664` | Each frame, advances the queued animations of up to four map objects: when an object's current animation has finished it starts the next queued one, and it drops lists whose object no longer exists. |
| `TownCollisionFilter::isTarget` | `0x021426e4` | Says whether a map object belongs to a group of 13 special object types (IDs 0x1130 to 0x113c) that the town's collision check treats as targets. |
| `__sinit_ov001_0214fab0` | `0x0214fab0` | Compiler-generated start-up function that seems to construct the static objects of the town stage unit; the source is not recovered. |

### `src/ov001/town/TownSubeAction.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownSubeAction::setup` | `0x02137ae4` | Prepares the slippery floor slide: clears the slide direction and builds the four step vectors (north, east, south, west) from the slide speed. |
| `TownSubeAction::execute` | `0x02137c24` | Moves the player one step while sliding on a slippery floor: finds the slide tile underneath, takes its direction, nudges the player onto the lane of that tile and then pushes along the direction. Off the floor it keeps going a few frames, and the slide sound stops once an exit is reached. |
| `TownSubeAction::update` | `0x02137e00` | Decides what happens after a slide step. A few frames after leaving the slippery floor the player either falls (if there is no ground or a hole) or is handed back to walking with the party animation restored. |
| `TownSubeAction::startCheck` | `0x02137ea0` | Checks whether the player has stepped onto a slippery floor tile. If so it starts the slide: locks player control, switches the party animation, plays the sliding sound and returns the slide action. |
| `__sinit_ov001_0214f914` | `0x0214f914` | Compiler-generated start-up function that seems to construct the static objects of the slippery floor unit; the source is not recovered. |

### `src/ov001/town/TownSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownRenderPart::initialize` | `0x0213c6a8` | Called when the town's drawing part starts; sets up the town's rendering. |
| `DqvTownRenderPart::terminate` | `0x0213c6b4` | Called when the town's drawing part ends; cleans up the town's rendering. |
| `DqvTownRenderPart::execute` | `0x0213c6c0` | The town drawing part's per-frame logic step; does nothing. |
| `DqvTownRenderPart::draw` | `0x0213c6c4` | Draws everything in the town scene for the current frame. |
| `TownSystem::TownSystem` | `0x0213c6d0` | Constructor of the town system, the object that runs the whole town and dungeon field; its member parts are built automatically. |
| `TownSystem::getSingleton` | `0x0213c7d8` | Returns the one shared town system object, creating it on first use. |
| `TownSystem::~TownSystem` | `0x0213c814` | Destructor of the town system; its member parts are torn down automatically. |
| `TownSystem::initialize` | `0x0213c90c` | Starts the town or dungeon field. It registers the player, loads the shadow graphics, sets up all the field's parts (rendering, windows, events, camera and so on) with their run and draw order, starts the town music, prepares the party chat for the exit used, and sets sprite scale and the camera for the draw code. |
| `TownSystem::terminate` | `0x0213cc34` | Shuts the town or dungeon field down. It stops effects, unloads shared data, and when the area really changes it remembers the previous map and the exit used, clears saved field state, resets the camera angle and marks the shop state done before the parts and the game manager are terminated. |
| `TownSystem::execute` | `0x0213cdac` | Per-frame update of the town field: runs every registered part, then the common game manager. |
| `TownSystem::draw` | `0x0213cdc0` | Per-frame draw of the town field: draws every registered part. |
| `TownSystem::unkfunc_dqv_0213cdcc` | `0x0213cdcc` | Empty function in the town system; does nothing. |
| `unkfunc_dqv_ov001_0213cdd0` | `0x0213cdd0` | Picks the music number for the current map. A special state gives track 0x1c, otherwise the map record's first track is used for time zones 1 to 3 and its second track for time zone 4 (seems to be night); returns 0 for no music. |

### `src/ov001/town/TownWindowSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownWindowSystem::TownWindowSystem` | `0x02148cdc` | Constructor of the town's message window helper; starts with no town message open. |
| `TownWindowSystem::getSingleton` | `0x02148ce4` | Returns the one shared town message window helper, creating it on first use. |
| `TownWindowSystem::initialize` | `0x02148d0c` | Resets the helper so no town message is considered open. |
| `TownWindowSystem::terminate` | `0x02148d14` | Empty shutdown function; does nothing. |
| `TownWindowSystem::unkfunc_dqv_02148d18` | `0x02148d18` | Opens a run of messages by index and count through the menu system and marks a town message as open. |
| `TownWindowSystem::unkfunc_dqv_02148d28` | `0x02148d28` | Opens the common message window and marks a town message as open. |
| `TownWindowSystem::openMessage` | `0x02148d3c` | Marks a town message as open, opens the town's message menu and message window, then queues a number of consecutive messages starting at the given index. |
| `TownWindowSystem::unkfunc_dqv_02148d6c` | `0x02148d6c` | Opens a run of messages by index and count through the menu system and marks a town message as open (same as the other variant at 0x02148d18). |
| `TownWindowSystem::openCommonMessage` | `0x02148d7c` | Opens the town's message menu and message window and marks a town message as open. |
| `TownWindowSystem::unkfunc_dqv_02148d94` | `0x02148d94` | Opens the common message window and marks a town message as open (same as the other variant at 0x02148d28). |
| `TownWindowSystem::addCommonMessage` | `0x02148da8` | Adds one message to the common message window by its index. |
| `TownWindowSystem::serialCommonMessage` | `0x02148db8` | Adds a message to the window's chain of messages that follow each other, and marks a town message as open. |
| `TownWindowSystem::waitCommonMessage` | `0x02148dcc` | Tells the common message window to wait, for example for the player to press a button. |
| `TownWindowSystem::clearCommonMessage` | `0x02148ddc` | Clears the common message window's queued messages. |
| `TownWindowSystem::unkfunc_dqv_02148dec` | `0x02148dec` | Returns whether a town message is marked as open. |
| `TownWindowSystem::isOpen` | `0x02148df0` | Returns true while the message window is in any state other than closed. |
| `TownWindowSystem::unkfunc_dqv_02148e04` | `0x02148e04` | Sets the 'town message is open' flag to the given value. |
| `TownWindowSystem::isWait` | `0x02148e08` | Returns whether the menu system is currently waiting on a message, for example for a button press. |
| `DqvTownUnk02148e10::DqvTownUnk02148e10` | `0x02148e10` | Constructor of the helper part that runs the town map (the image map); it does nothing itself. |
| `DqvTownUnk02148e10::~DqvTownUnk02148e10` | `0x02148e24` | Destructor of the town map helper part; does nothing itself. |
| `DqvTownUnk02148e10::initialize` | `0x02148e30` | Starts the town map: registers it with the shared map manager, initialises it and works out where the player's marker should be. |
| `DqvTownUnk02148e10::terminate` | `0x02148e50` | Closes the town map: leaves the current floor and frees its data. |
| `DqvTownUnk02148e10::execute` | `0x02148e64` | Per-frame update of the town map and the shared map manager. |
| `DqvTownUnk02148e10::draw` | `0x02148e7c` | Draws the town map. |
| `__sinit_ov001_0214fcdc` | `0x0214fcdc` | Compiler-generated start-up function that seems to construct the static objects of the town window unit; the source is not recovered. |

### `src/ov001/town/character/TownCharacterBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCharacterBase::TownCharacterBase` | `0x02137ee8` | Constructor of the base object for characters in the town (townspeople and similar); starts with collision with the stage switched on. |
| `TownCharacterBase::~TownCharacterBase` | `0x02137fa8` | Destructor of the town character base; does nothing. |
| `TownCharacterBase::setup` | `0x02137fac` | Sets a town character up from its placement record: marks it active, copies its character index, facing and position, resets its movement, animation and fade state, and picks its talking voice pitch (none, high, middle or low) from the character data. If a town event is running, it also locks the character from personal events. |
| `TownCharacterBase::setDir` | `0x02138088` | Sets the direction the character faces. |
| `TownCharacterBase::getDir` | `0x0213808c` | Base version of 'get facing direction'; always returns 0 (real characters override it). |
| `TownCharacterBase::setRotation` | `0x02138090` | Base version of 'set rotation'; does nothing (real characters override it). |
| `TownCharacterBase::setDrawDir` | `0x02138094` | Base version of 'set drawn direction'; does nothing (real characters override it). |
| `TownCharacterBase::setShadow` | `0x02138098` | Base version of 'turn the shadow on or off'; does nothing (real characters override it). |
| `TownCharacterBase::setAnimation` | `0x0213809c` | Base version of 'set animation'; does nothing (real characters override it). |
| `TownCharacterBase::setNearCharacter` | `0x021380a0` | Base version of 'mark as near the player'; does nothing (real characters override it). |
| `TownCharacterBase::setDisplay` | `0x021380a4` | Base version of 'show or hide the character'; does nothing (real characters override it). |
| `TownCharacterBase::isDisplay` | `0x021380a8` | Base version of 'is the character shown'; always returns 0 (real characters override it). |
| `TownCharacterBase::setSleepCharacter` | `0x021380ac` | Base version of 'put the character to sleep'; does nothing (real characters override it). |
| `TownCharacterBase::setWriggleCharacter` | `0x021380b0` | Base version of 'make the character wriggle'; does nothing (real characters override it). |
| `TownCharacterBase::setAlpha` | `0x021380b4` | Base version of 'set transparency'; does nothing (real characters override it). |
| `TownCharacterBase::changePose` | `0x021380b8` | Base version of 'change pose'; does nothing (real characters override it). |
| `TownCharacterBase::restorePose` | `0x021380bc` | Base version of 'restore the previous pose'; does nothing (real characters override it). |
| `TownCharacterBase::requestReload` | `0x021380c0` | Base version of 'ask for the character's graphics to be reloaded'; does nothing (real characters override it). |
| `TownCharacterBase::unkVirtual_50` | `0x021380c4` | Unidentified overridable slot (number 50) of the character base; the base version does nothing. |
| `TownCharacterBase::unkVirtual_54` | `0x021380c8` | Unidentified overridable slot (number 54) of the character base; the base version returns 0. |
| `TownCharacterBase::setBoxTestOff` | `0x021380cc` | Does nothing; an empty hook for switching off a character's hit box test that this base kind of town character does not use. |
| `TownCharacterBase::setScale` | `0x021380d0` | Does nothing; an empty hook for resizing a character that this base kind of town character does not use. |
| `TownCharacterBase::setScriptData` | `0x021380d4` | Gives the character a new event script step to run (a copy of the step's data) and clears its finished flag so the step starts fresh. |
| `TownCharacterBase::isScriptEnd` | `0x02138124` | Tells whether the character's current event script step has finished. |
| `TownCharacterBase::execWait` | `0x02138128` | Event script step that makes the character wait: counts frames until the requested number has passed, then marks the step finished. It does not count while the character is frozen by an event lock. |
| `TownCharacterBase::execMove` | `0x0213815c` | Moves a town character one step along a scripted walk. It stops if someone is talking to the character, backs off when it would bump into the player or the walls, avoids other characters, turns to face its walking direction, and finishes the step when the walk is done (or starts the next leg of a walk toward the party). |
| `TownCharacterBase::setPosition` | `0x02138358` | Stores a new position for the character in the town. |
| `TownCharacterBase::execRiseup` | `0x02138364` | Event script step that starts a rising effect (a visual that floats up from the character's position) on the first frame and finishes when that effect is done. |
| `TownCharacterBase::setColor` | `0x021383cc` | Does nothing; an empty hook for tinting a character with a colour that this base kind of town character does not use. |
| `TownCharacterBase::execTremble` | `0x021383d0` | Event script step that shakes the character back and forth for a set number of frames along one axis (up and down, or one of the two ground directions), with a chosen strength and speed, then puts the character back where it started and finishes the step. |
| `TownCharacterBase::setCollFlag` | `0x02138520` | Sets whether the character collides with other things in the town. |
| `TownCharacterBase::getCollFlag` | `0x02138524` | Returns whether the character collides with other things in the town. |
| `TownCharacterBase::execute` | `0x02138528` | The per frame update of a town character. Does nothing while the character is frozen by an event lock, holds wandering characters still during an event, then runs the current kind of movement (wander in an area, follow the party, scripted walk, jump, keep away from the player, random steps, and so on), plus any turning, fading and colour change in progress. |
| `TownCharacterBase::changeRGB` | `0x021386e0` | One frame of a colour change on the character: either steps the tint toward the target colour or blends it over the planned number of frames, then counts the frames down. |
| `TownCharacterBase::setPaletteRate` | `0x021387bc` | Does nothing; an empty hook for setting a character's palette blend that this base kind of town character does not use. |
| `TownCharacterBase::changeAlpha` | `0x021387c0` | One frame of the character's fading in, fading out, blinking in or out, or smooth change of see through level. At the end of a fade out the character is hidden, and the fade state is cleared when the time is up. |
| `TownCharacterBase::execPursueMove` | `0x021389a0` | Movement for a character that chases the party: every 60 frames it walks toward the party member behind the leader for half that time and rests the other half, stops when close enough, avoids the walls, and turns to face where it walks. |
| `TownCharacterBase::checkMoveColl` | `0x02138b50` | Used while a wandering character plans a walk: tests a line through the town's walls and, if it hits one closer than the best found so far, records how many frames of walking are safe before reaching it. |
| `TownCharacterBase::execAreaMove` | `0x02138bf0` | Movement for a character that wanders inside a set area. Every 80 frames it picks one of four directions, checks for walls ahead on three lines (left, right and centre), then walks for up to 35 frames, stopping at the area's edge, the walls, the player or other characters. |
| `TownCharacterBase::execRootMove` | `0x02139020` | Does nothing; the follow a fixed route movement is not used by this base kind of town character. |
| `TownCharacterBase::setMoveToParty` | `0x02139024` | Sets up a scripted walk toward the party in two legs (first along one ground axis, then the other, depending on the script), and splits the script's frame count between the legs in proportion to their lengths. Cancels the move if the script gives no usable mode. |
| `TownCharacterBase::setNextMoveToParty` | `0x02139104` | Switches to the second leg of a walk toward the party: the current spot becomes the start, the next planned point the target, and the leg's own frame count is loaded. |
| `TownCharacterBase::setSimpleMove` | `0x0213912c` | Prepares a straight scripted walk between two points over the planned number of frames, and works out which way the character will face while walking. |
| `TownCharacterBase::setSimpleRot` | `0x0213918c` | Starts a smooth turn of the character from its current facing to a requested one over a number of frames, in a chosen turning style. |
| `TownCharacterBase::setJumpMove` | `0x02139204` | Starts a jump of the character from where it stands to a target spot over a number of frames, and marks the script step as not finished. |
| `TownCharacterBase::jumpMove` | `0x02139248` | One frame of a jump: moves the character along the jump path and marks the step finished when it lands. |
| `TownCharacterBase::setLockRot` | `0x02139298` | Turns the lock on or off that stops the character from turning to face its walking direction. |
| `TownCharacterBase::setPosing` | `0x021392b0` | Switches the character's pose: asks to restore the normal one if the requested pose is the current model, otherwise changes to the new one. |
| `TownCharacterBase::setMotion` | `0x021392c8` | Does nothing; an empty hook for playing a motion on a character that this base kind of town character does not use. |
| `TownCharacterBase::isMotion` | `0x021392cc` | Always reports that no motion is playing; this base kind of character has no motions. |
| `TownCharacterBase::setMovePassive` | `0x021392d0` | Sets the character to move in the keep away from the player style (it steps away from the player when approached), at a slow speed. |
| `TownCharacterBase::unkfunc_dqv_0213931c` | `0x0213931c` | Helper for characters pushed away from the player: slides a position along a wall direction by one step, trying the direction and then the opposite one, and only moving if the way is clear of walls. Name is a guess from the code; seems to be a wall sliding step. |
| `TownCharacterBase::execMovePassive` | `0x021394f8` | Movement for a character that gets out of the player's way: when the player walks close, it steps away in one of four directions every few frames, slides along walls it hits, sidesteps other characters, and refuses to move into blocked rectangles. Sleeping characters use a bigger bump size and record their move for the town's extra collision list. |
| `TownCharacterBase::setMoveReverse` | `0x021398b4` | Sets the character to the mirror move style (it moves opposite to the player's walking) at a slow speed. |
| `TownCharacterBase::execMoveReverse` | `0x021398dc` | Movement for the mirror style: when the player moved this frame, the character moves the opposite way along one axis, unless the player, a wall or another character is in the way. |
| `TownCharacterBase::setMoveRandom` | `0x02139a54` | Sets the character to wander in random directions at a slow speed, and resets its movement counters. |
| `TownCharacterBase::execMoveRandom` | `0x02139a88` | Movement for random wandering: picks one of four directions, walks that way for 30 frames, then waits until the player moves before picking again. It stops if the player, a wall or another character blocks the step. |
| `TownCharacterBase::checkPlayerColl` | `0x02139c20` | Tells whether a planned step would run into the player: true when the spot is close to the player and the character is heading toward them. |
| `TownCharacterBase::setSwingRoundIdx` | `0x02139cbc` | Remembers the character's current facing as the direction to return to after swinging round, the first time it is called while no swing is pending. |
| `TownCharacterBase::setFadeType` | `0x02139cec` | Starts a fade or blink on the character over a number of frames. Fade ins make the character visible and fully see through first; fade outs start from its current see through level. |
| `TownCharacterBase::isEndFade` | `0x02139d3c` | Tells whether the character's fade or blink has finished. |
| `TownCharacterBase::setChangePaletteRate` | `0x02139d50` | Starts a gradual colour tint change on the character: works out the step per frame from the current tint to the target over the given number of frames. |
| `TownCharacterBase::setChangePaletteRate` | `0x02139d90` | Starts a gradual colour tint change on the character: works out the step per frame from the current tint to the target over the given number of frames (a second copy of the same routine). |
| `TownCharacterBase::isEndPalletRate` | `0x02139dcc` | Tells whether the character's colour change has finished. |
| `TownCharacterBase::setPersonalEventLock` | `0x02139de4` | Turns on or off the character's personal event lock, which freezes it in place during an event. |
| `TownCharacterBase::setMonsterSpeak` | `0x02139dfc` | Turns on or off the flag that marks the character as speaking in a monster's way (used when it talks). |
| `TownCharacterBase::setMoveBigRock` | `0x02139e18` | Does nothing; an empty hook for the big rolling rock movement, which this base kind of town character does not use. |
| `TownCharacterBase::execMoveBigRock` | `0x02139e1c` | Does nothing; an empty hook for running the big rolling rock movement, which this base kind of town character does not use. |
| `TownCharacterBase::setMapUid` | `0x02139e20` | Does nothing; an empty hook for linking the character to a map object, which this base kind of town character does not use. |
| `TownCharacterBase::resetTalk` | `0x02139e24` | Clears the character's talking flags (it is not being spoken to, not in a conversation, not talking across a counter) and, for a character that leads another, clears its step back state. |
| `TownCharacterBase::getSpeak` | `0x02139e48` | Returns whether the character is currently in conversation. |
| `TownCharacterBase::setSpeak` | `0x02139e54` | Sets or clears the flag saying the character is in conversation. |
| `TownCharacterBase::getTalked` | `0x02139e6c` | Returns whether the player has just talked to the character. |
| `TownCharacterBase::setTalked` | `0x02139e7c` | Sets or clears the flag saying the player has talked to the character. |
| `TownCharacterBase::setCounterTalk` | `0x02139e94` | Sets or clears the flag saying the character is being talked to across a counter (such as a shop). |
| `TownCharacterBase::getCounterTalk` | `0x02139eac` | Returns whether the character is being talked to across a counter. |
| `TownCharacterBase::isRotEnd` | `0x02139ebc` | Tells whether the character has finished turning. |
| `TownCharacterBase::setSwingRound` | `0x02139ecc` | Turns on or off the flag that makes the character turn to look when something swings round it. |
| `TownCharacterBase::execMoveWait` | `0x02139ee4` | Counts the waiting time of a character in the wait movement down by one frame. |
| `TownCharacterBase::setRotFrame` | `0x02139ef0` | Starts a turn by a given angle over a number of frames, in either direction, and for one option marks the turn as already done for the end check. |
| `TownCharacterBase::isRotFrameEnd` | `0x02139f64` | Tells whether a scripted turn has finished, also counting a turn that was flagged as done at once. |
| `TownCharacterBase::setVoice` | `0x02139f90` | Sets which talking voice sound the character uses, or removes the voice if the stop value is given. |
| `TownCharacterBase::checkVoice` | `0x02139fb4` | Returns whether the character has a talking voice set. |
| `TownCharacterBase::getVoice` | `0x02139fc8` | Returns the talking voice sound chosen for the character. |
| `TownCharacterBase::setPaletteRate` | `0x02139fd0` | Does nothing; an empty hook for setting a character's palette blend (a second copy) that this base kind of town character does not use. |
| `TownCharacterBase::setPalletRate` | `0x02139fd4` | Does nothing; an empty hook for setting a single palette blend amount that this base kind of town character does not use. |
| `TownCharacterBase::unkfunc_dqv_02139fd8` | `0x02139fd8` | Makes the character follow a map object by its ID at a fixed offset, and chooses whether it turns to face its movement, copies the object's facing, or keeps its own. Seems to be used for riding along with moving scenery. |
| `TownCharacterBase::unkfunc_dqv_0213a028` | `0x0213a028` | Movement for a character following a map object: each frame it takes the object's position plus the offset, and either turns to face the way it moved or copies the object's facing. |
| `TownCharacterBase::unkfunc_dqv_0213a0cc` | `0x0213a0cc` | Marks the character as a leader of another character (the given one) or clears that mark. Seems to be for characters that walk in a line behind the player. |
| `TownCharacterBase::unkfunc_dqv_0213a0f4` | `0x0213a0f4` | Makes a leading character step back: if it had moved this frame it returns to its previous position and its move is held for a frame, otherwise it is flagged as blocked. |
| `TownCharacterBase::unkfunc_dqv_0213a12c` | `0x0213a12c` | Sets or clears a flag on a town character that, while set, makes the character ignore requests to start playing an animation. Called from a field script command. |
| `__sinit_ov001_0214f938` | `0x0214f938` | Startup code for this file's static data (compiler generated, runs once when the overlay loads); seems to set up the static objects used by the town character classes. |

### `src/ov001/town/character/TownCharacterDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCharacterDraw::TownCharacterDraw` | `0x02141540` | Builds a drawn town character (an NPC shown with a billboard sprite). The work is done by the parent class. |
| `TownCharacterDraw::~TownCharacterDraw` | `0x0214156c` | Tears down a drawn town character object; nothing extra to free here. |
| `TownCharacterDraw::setup` | `0x02141590` | Sets up an NPC in the town: reads its size from the character table, loads its picture pack by character number, then places it at its start position and facing and hooks it to the town's renderer and camera. Does nothing for an empty slot. |
| `TownCharacterDraw::execute` | `0x02141688` | Per frame update for a drawn town character; just runs the shared character update. |
| `TownCharacterDraw::cleanup` | `0x02141690` | Removes an NPC from the town: marks it unused, gives back any swapped-in picture pack and frees its sprite. |
| `TownCharacterDraw::setDir` | `0x021416c4` | Turns the character to face a direction and updates its sprite to match. |
| `TownCharacterDraw::getDir` | `0x021416d8` | Returns the direction the character is facing. |
| `TownCharacterDraw::draw` | `0x021416dc` | Drawing hook for the character; does nothing because the sprite draws itself. |
| `TownCharacterDraw::setDisplay` | `0x021416e0` | Shows or hides the character's sprite. |
| `TownCharacterDraw::isDisplay` | `0x021416f0` | Tells whether the character's sprite is currently shown. |
| `TownCharacterDraw::setShadow` | `0x02141700` | Turns the character's ground shadow on or off. |
| `TownCharacterDraw::setAnimation` | `0x02141710` | Starts or stops the character's walking animation, unless the animation lock flag is set and a start is requested. |
| `TownCharacterDraw::setNearCharacter` | `0x02141738` | Sets the flag telling the sprite that the player is near this character. |
| `TownCharacterDraw::setWriggleCharacter` | `0x02141748` | Turns on or off a wriggling motion for the character's sprite. |
| `TownCharacterDraw::setPosition` | `0x02141758` | Moves the character to a new position in the town, for both its saved data and its sprite. |
| `TownCharacterDraw::setSleepCharacter` | `0x02141774` | Puts the character to sleep or wakes it, changing its type and the sprite's sleeping look. |
| `TownCharacterDraw::changePose` | `0x02141790` | Swaps the character's picture pack for another character's (for a different pose or look): frees the old pack, loads the new one and applies it to the sprite. |
| `TownCharacterDraw::restorePose` | `0x0214180c` | Puts back the character's own original picture after a swap, freeing the temporary pack. |
| `TownCharacterDraw::setPaletteRate` | `0x0214184c` | Starts a colour tint on the character by setting red, green and blue strength values and turning on the sprite's colour animation. |
| `TownCharacterDraw::isEndPalletRate` | `0x02141878` | Checks whether a colour tint animation has finished. At its start it resets the tint to normal; once finished it turns the animation off and returns true. |
| `TownCharacterDraw::setBoxTestOff` | `0x021418c8` | Turns off or on the box test used for the character's sprite (seems to be a visibility or collision check). |
| `TownCharacterDraw::unkVirtual_50` | `0x021418d8` | Passes two values on to the sprite; purpose not identified, seems to be a sprite setting called through the character's function table. |
| `TownCharacterDraw::unkVirtual_54` | `0x021418e8` | Returns a value read from the sprite; purpose not identified, called through the character's function table. |
| `TownCharacterDraw::setColor` | `0x021418f8` | Tints the character's sprite with one colour built from red, green and blue amounts (5 bits each). |
| `TownCharacterDraw::setDrawDir` | `0x02141914` | Rotates the sprite to a given angle without changing the saved facing. |
| `TownCharacterDraw::requestReload` | `0x02141924` | Asks the sprite to reload its graphics. |
| `TownCharacterDraw::getAlpha` | `0x02141934` | Returns how see-through the sprite is. |
| `TownCharacterDraw::setAlpha` | `0x02141940` | Sets how see-through the sprite is. |

### `src/ov001/town/character/TownCharacterFuniture.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCharacterFuniture::setup` | `0x02132bc4` | Sets up a piece of furniture treated as a character: no colour fade and no transparency change. |
| `TownCharacterFuniture::setDisplay` | `0x02132bd8` | Show or hide request for furniture; ignored. |
| `TownCharacterFuniture::isDisplay` | `0x02132bdc` | Always reports that the furniture is not shown as a character sprite. |
| `TownCharacterFuniture::execute` | `0x02132be0` | Per frame update for furniture; just runs the shared character update. |
| `TownCharacterFuniture::setAnimation` | `0x02132be8` | Animation request for furniture; ignored. |
| `TownCharacterFuniture::setNearCharacter` | `0x02132bec` | Near player request for furniture; ignored. |
| `TownCharacterFuniture::cleanup` | `0x02132bf0` | Cleanup for furniture; nothing to free. |
| `TownCharacterFuniture::setPosition` | `0x02132bf4` | Moves a piece of furniture: shifts the matching map object by the same amount, then records the new position. |
| `TownCharacterFuniture::execMovePassive` | `0x02132c24` | Lets the player push a piece of furniture. When the player is walking into the object this character stands for, it moves one small step away from the player each few frames, sliding along walls and other characters. |
| `TownCharacterFuniture::setMapUid` | `0x02132d84` | Links the furniture to a map object by its ID, takes that object's position as its own and sets its collision size. |
| `TownCharacterFuniture::draw` | `0x02132dc0` | Drawing hook for furniture; does nothing because the map draws it. |

### `src/ov001/town/character/TownCharacterManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCharacterManager::TownCharacterManager` | `0x021407ec` | Builds the town character manager (the object that owns all NPCs in the town). |
| `TownCharacterManager::getSingleton` | `0x021407fc` | Returns the one shared town character manager, creating it on first use. |
| `TownCharacterManager::~TownCharacterManager` | `0x02140838` | Tears down the town character manager object. |
| `TownCharacterManager::initialize` | `0x02140848` | Starts the town's character storage and clears the area check flag. |
| `TownCharacterManager::terminate` | `0x0214085c` | Removes every NPC still in the town and shuts the character storage down. |
| `TownCharacterManager::execute` | `0x02140884` | Per frame update of all NPCs: updates the display frame, runs each NPC's update, then clears the area check and the talk state. |
| `TownCharacterManager::setup` | `0x021408b8` | Adds an NPC to the first free slot: looks up its data, picks its kind (furniture, sleeper and so on), sets it up with the town's renderer and camera, and gives it a collision box if it is a monster or model. Returns the slot number. |
| `TownCharacterManager::draw` | `0x02140a94` | Draws every NPC in the town. |
| `TownCharacterManager::requestCharacterReload` | `0x02140ab0` | Asks every NPC to reload its graphics. |
| `TownCharacterManager::setPosing` | `0x02140acc` | Gives the NPC in a slot a pose. |
| `TownCharacterManager::isCharacter` | `0x02140adc` | Tells whether a slot holds an NPC. |
| `TownCharacterManager::cleanup` | `0x02140af0` | Removes the NPC in a slot: lowers the count, returns its storage to the pool, cleans it up and empties the slot. |
| `TownCharacterManager::setPlayerDirection` | `0x02140b28` | Turns an NPC to face the player. |
| `TownCharacterManager::getPosition` | `0x02140bac` | Returns the position of the NPC in a slot. |
| `TownCharacterManager::setRotate` | `0x02140bb8` | Turns the NPC in a slot to a given direction. |
| `TownCharacterManager::setRotate` | `0x02140bcc` | Turns the NPC in a slot to a given direction; a second copy of the same function. |
| `TownCharacterManager::setTalkedArea` | `0x02140be0` | Sets whether the NPC in a slot has its talk area active, the zone where the player can speak to it. |
| `TownCharacterManager::setTalked` | `0x02140bf0` | Marks the NPC in a slot as having been talked to, or not. |
| `TownCharacterManager::isTalked` | `0x02140c00` | Tells whether the NPC in a slot has been talked to. |
| `TownCharacterManager::setShadow` | `0x02140c10` | Turns the shadow of the NPC in a slot on or off. |
| `TownCharacterManager::setAnimation` | `0x02140c24` | Starts or stops the animation of the NPC in a slot. |
| `TownCharacterManager::setWriggleCharacter` | `0x02140c38` | Turns the wriggling motion of the NPC in a slot on or off. |
| `TownCharacterManager::setNearCharacter` | `0x02140c4c` | Sets whether the player is near the NPC in a slot. |
| `TownCharacterManager::setDisplay` | `0x02140c60` | Shows or hides an NPC and keeps its collision in step: monsters and models gain or lose their extra collision box, sleepers likewise. |
| `TownCharacterManager::setAlpha` | `0x02140ccc` | Sets how see-through the NPC in a slot is. |
| `TownCharacterManager::setPosition` | `0x02140ce0` | Moves the NPC in a slot to a new position. |
| `TownCharacterManager::setSleepCharacter` | `0x02140cf4` | Puts the NPC in a slot to sleep or wakes it, adding or removing the sleeper collision as needed, and updates its sleep look. |
| `TownCharacterManager::setCollFlag` | `0x02140d64` | Turns the NPC's collision on or off, adding or removing the extra collision box for sleepers and monsters, then stores the flag. |
| `TownCharacterManager::getDirection` | `0x02140de8` | Returns the direction the NPC in a slot is facing. |
| `TownCharacterManager::resetCharaTalk` | `0x02140df8` | Tells every town character to forget that it is being talked to, used to clear conversation state across the whole town. |
| `TownCharacterManager::isCharacterInRange` | `0x02140e14` | Checks whether any visible town character stands within a given squared distance of a point, and answers yes or no. |
| `TownCharacterManager::charaToCharaColl` | `0x02140e64` | Looks for another visible, solid character close enough to bump into the given one (ignoring ones more than a step above or below), and reports the squared distance and which character it is. |
| `TownCharacterManager::characterColl` | `0x02140f2c` | Used while the player moves: marks nearby characters as able to be spoken to when the player is close, and for solid ones that are not asleep, blocks the player's step so they cannot walk through them. |
| `TownCharacterManager::searchCharacter` | `0x02141000` | Finds characters the player could talk to from a spot: those standing on a given floor polygon in front of the player, and, for long range talk, those within reach and roughly in the facing direction. Marks them as talkable and returns whether any was found. |
| `TownCharacterManager::checkTalkingNearCharacter` | `0x02141118` | Picks which nearby talkable character the player is actually addressing: the closest one roughly in front of the facing direction. A few special characters are skipped. If nothing blocks the way (such as a wall or counter), it marks that character as talked to and returns yes. |
| `TownCharacterManager::setCharaAnim` | `0x021412b0` | Switches one character's animation on and sets how many frames the animation should run. |
| `TownCharacterManager::eventLockAllChraraAnim` | `0x021412cc` | Freezes every town character's animation during an event scene, including the flat billboard characters. |
| `TownCharacterManager::getCharaIndex` | `0x021412f4` | Returns the character type (model ID) of the character in a given slot, or -1 when the slot is empty. |
| `TownCharacterManager::restoreCharacterAnim` | `0x02141308` | Turns every town character's animation back on after an event scene froze them. |
| `TownCharacterManager::setAllEventLock` | `0x02141330` | Sets or clears the event lock on all town characters at once, which stops them acting on their own while a script runs. |
| `TownCharacterManager::setCharaAlpha` | `0x02141358` | Sets the see-through level (alpha) of every town character that matches a given character type, used for fades in and out. |
| `TownCharacterManager::cleanupChara` | `0x02141380` | Removes every town character that matches a given character type from the town. |
| `TownCharacterManager::setCopyPlayerChara` | `0x021413a8` | Puts a character slot in a given place, facing a given way and wearing a given pose, and makes it visible, seemingly to stand a copy of the player on the map. Does nothing if the slot is empty. |
| `TownCharacterManager::checkIkadaTalk` | `0x021413e0` | Finds the closest visible character to a point within a short range (the name suggests talking from the raft) and marks it as talked to. Returns whether anyone was found. |
| `TownCharacterManager::checkObjectInTalk` | `0x021414c0` | For a given map object (such as a counter), finds visible characters standing in it that are also close to the player, and marks them as talkable, so the player can talk across the object. |

### `src/ov001/town/character/TownCharacterStorage.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownCharacterFuniture::TownCharacterFuniture` | `0x0213ac8c` | Constructor for a furniture character slot; it does nothing by itself. |
| `TownCharacterFuniture::~TownCharacterFuniture` | `0x0213acb4` | Destructor for a furniture character slot; it does nothing by itself. |
| `TownCharacterStorage::TownCharacterStorage` | `0x0213acc8` | Constructor for the store that holds all town characters; the work is building its arrays of character slots. |
| `TownCharacterStorage::~TownCharacterStorage` | `0x0213ad78` | Destructor for the town character store; the work is tearing down its arrays of character slots. |
| `TownCharacterStorage::initialize` | `0x0213adfc` | Resets the counts of how many characters, monsters, models, objects and furniture pieces are in use to zero. |
| `TownCharacterStorage::terminate` | `0x0213ae0c` | Shutdown hook for the character store; it does nothing. |
| `TownCharacterStorage::getContainer` | `0x0213ae10` | Hands out a free slot of the requested kind (character, monster, model, object or furniture) by finding the first one not in use, and counts it. Returns nothing if all are taken. |
| `TownCharacterStorage::restoreContainer` | `0x0213af40` | Lowers the in-use count for one kind of character slot when a slot is given back. |

### `src/ov001/town/character/TownModelDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownModelDraw::TownModelDraw` | `0x0213a5fc` | Constructor for a town character drawn as a 3D model; the work is setting up its model and sub-objects. |
| `TownModelDraw::~TownModelDraw` | `0x0213a6b0` | Destructor for a 3D model town character. |
| `TownModelDraw::setup` | `0x0213a6dc` | Sets up a 3D model character: loads its model and animations, adds special lighting for a few particular characters, starts it at its map position facing the default way and makes it visible. |
| `TownModelDraw::cleanup` | `0x0213a834` | Releases the character's 3D model when it is removed from the town. |
| `TownModelDraw::loadModel` | `0x0213a848` | Loads a character's 3D model file and then every animation file that exists for it (numbered in order, in three animation kinds) so the character can move and change looks. |
| `TownModelDraw::execute` | `0x0213a940` | Per-frame update for a 3D model character; just runs the shared character update. |
| `TownModelDraw::draw` | `0x0213a948` | Draws the 3D model character if it is currently visible. |
| `TownModelDraw::setDisplay` | `0x0213a964` | Shows or hides the 3D model character. |
| `TownModelDraw::isDisplay` | `0x0213a970` | Returns whether the 3D model character is visible. |
| `TownModelDraw::changePose` | `0x0213a97c` | Swaps a 3D model character to another model (a different pose or outfit) by unloading the old one, loading the new one at the same place and making it visible. |
| `TownModelDraw::restorePose` | `0x0213a9e0` | Puts a 3D model character back to its original model after a temporary pose change. |
| `TownModelDraw::requestReload` | `0x0213aa20` | Reloads the character's model and animations in place and resumes the animation it was playing, used when the model data must be refreshed. |
| `TownModelDraw::setScale` | `0x0213aa6c` | Sets the size of the 3D model character, the same on all three axes. |
| `TownModelDraw::setAnimation` | `0x0213aab0` | Plays or pauses the character's animation; the 'locked' value 2 is treated as paused. |
| `TownModelDraw::setPosition` | `0x0213aad0` | Moves the 3D model character to a new spot, telling the extra collision manager about the move first so blockers follow it. |
| `TownModelDraw::setRotation` | `0x0213ab0c` | Sets which way the 3D model character is turned. |
| `TownModelDraw::getPosition` | `0x0213ab1c` | Returns the 3D model character's current map position. |
| `TownModelDraw::setPaletteRate` | `0x0213ab40` | Tints the character's model colours by given red, green and blue amounts, used for lighting changes like dusk or magic effects. |
| `TownModelDraw::setPaletteRate` | `0x0213aba8` | Another build of the colour tint for the 3D model character, with the same red, green and blue effect on its textures. |
| `TownModelDraw::setMotion` | `0x0213ac08` | Starts one of the character's animations, choosing whether it repeats, and makes sure animation is running. |
| `TownModelDraw::isMotion` | `0x0213ac28` | Returns whether the character's current animation has finished playing. |
| `TownModelDraw::setDir` | `0x0213ac3c` | Turns the 3D model character to one of the direction steps and applies the turn to the model. |
| `TownModelDraw::setPalletRate` | `0x0213ac74` | Stores the base colour tint amount used for this character's palette. |
| `TownModelDraw::getDir` | `0x0213ac84` | Returns which direction step the 3D model character is facing. |
| `__sinit_ov001_0214f94c` | `0x0214f94c` | Static start-up code for this file; it seems to build the three fixed lighting direction values used for a few special model characters before the game runs. |

### `src/ov001/town/character/TownMonsterDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownMonsterDraw::TownMonsterDraw` | `0x0213a148` | Constructor for a town character drawn as an animated monster sprite; the work is setting up its drawing parts. |
| `TownMonsterDraw::~TownMonsterDraw` | `0x0213a19c` | Destructor for a monster sprite character. |
| `TownMonsterDraw::setup` | `0x0213a1d8` | Sets up a monster character: loads its texture and animation files (with a different animation source for one special monster), puts it at its map position and makes it visible. A few monsters keep their texture loaded for sharing. |
| `TownMonsterDraw::cleanup` | `0x0213a2e0` | Removes a monster character: unloads its sprite, animation and (unless it is one of the shared ones) texture, and marks the slot free. |
| `TownMonsterDraw::execute` | `0x0213a328` | Per-frame update for a monster character; just runs the shared character update. |
| `TownMonsterDraw::draw` | `0x0213a330` | Draws the monster character if visible, alternating between two cameras each frame, which seems to be how the game handles the two screens' views. |
| `TownMonsterDraw::setCamera` | `0x0213a3a4` | Selects which camera the monster sprites are drawn with. |
| `TownMonsterDraw::setDisplay` | `0x0213a3b4` | Shows or hides the monster character. |
| `TownMonsterDraw::isDisplay` | `0x0213a3c0` | Returns whether the monster character is visible. |
| `TownMonsterDraw::setNearCharacter` | `0x0213a3cc` | Switches the monster between a close-up camera mode (when the player is near) and its normal mode with default size. |
| `TownMonsterDraw::setAnimation` | `0x0213a40c` | Plays or pauses the monster's animation; the 'locked' value 2 is treated as paused. |
| `TownMonsterDraw::setPosition` | `0x0213a42c` | Moves the monster character to a new map position. |
| `TownMonsterDraw::setPaletteRate` | `0x0213a448` | Tints the monster's palette colours by given red, green and blue amounts, used for lighting changes. |
| `TownMonsterDraw::setMotion` | `0x0213a490` | Starts one of the monster's animations, choosing whether it repeats. |
| `TownMonsterDraw::isMotion` | `0x0213a4a0` | Returns whether the monster is on its first animation (index 0), which seems to mean it is idle. |
| `TownMonsterDraw::setDir` | `0x0213a4b4` | Does nothing; monsters do not turn to face a direction. |
| `TownMonsterDraw::getDir` | `0x0213a4b8` | Always returns 0; monsters have no facing direction. |
| `TownMonsterDraw::changePose` | `0x0213a4bc` | Changes the monster to another pose by resetting its sprite with the stored texture and animation data and making it visible. |
| `TownMonsterDraw::restorePose` | `0x0213a518` | Puts the monster back to its original pose after a temporary change. |
| `TownMonsterDraw::requestReload` | `0x0213a56c` | Reloads the monster's sprite data in place and resumes the animation it was playing. |
| `TownMonsterDraw::setScale` | `0x0213a5cc` | Sets the size of the monster sprite. |
| `TownMonsterDraw::setAlpha` | `0x0213a5ec` | Sets how see-through a town monster is by passing the value on to its sprite character. |

### `src/ov001/town/character/TownObjectDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownObjectDraw::TownObjectDraw` | `0x021281f0` | Builds an empty town object (a scenery character such as a chest or prop drawn as a 3D model). |
| `TownObjectDraw::~TownObjectDraw` | `0x02128280` | Tears down a town object; nothing extra to free. |
| `TownObjectDraw::setup` | `0x02128298` | Sets up a town object from its map entry: loads its 3D model, puts it at its map position, shows it facing the default way, and remembers the model number and a normal colour tint. |
| `TownObjectDraw::cleanup` | `0x02128314` | Frees the town object's 3D model when it leaves the map. |
| `TownObjectDraw::loadModel` | `0x02128324` | Loads the 3D model file for the town object's model number. |
| `TownObjectDraw::execute` | `0x02128358` | Per-frame update of a town object; it just runs the shared character update. |
| `TownObjectDraw::draw` | `0x02128360` | Draws the town object's 3D model, but only while it is switched on for display. |
| `TownObjectDraw::setDisplay` | `0x0212837c` | Shows or hides the town object. |
| `TownObjectDraw::isDisplay` | `0x02128384` | Tells whether the town object is currently shown. |
| `TownObjectDraw::changePose` | `0x0212838c` | Swaps the town object to a different model (for example an opened chest or a changed prop), reloads it at the same spot and shows it facing the default way. |
| `TownObjectDraw::restorePose` | `0x02128404` | Puts the town object back to its original model after a pose change. |
| `TownObjectDraw::requestReload` | `0x02128454` | Throws away and reloads the town object's model, keeping it at its position. |
| `TownObjectDraw::setScale` | `0x0212849c` | Resizes the town object's 3D model by one scale factor on all three axes. |
| `TownObjectDraw::setPosition` | `0x021284f8` | Moves the town object to a new position, telling the extra collision manager about the old and new spots so the blocked area follows it, then moves the model. |
| `TownObjectDraw::setRotation` | `0x0212854c` | Turns the town object's 3D model to the given rotation. |
| `TownObjectDraw::getPosition` | `0x0212856c` | Returns the town object's position on the map. |
| `TownObjectDraw::setAnimation` | `0x02128590` | Does nothing; town objects have no animation to switch. |
| `TownObjectDraw::setPaletteRate` | `0x02128594` | Tints the town object's model by separate red, green and blue amounts (used for lighting and colour changes) by adjusting the colours of its texture palette. |
| `TownObjectDraw::setPaletteRate` | `0x021285fc` | Same as the other palette tint function for the town object: tints its model by red, green and blue amounts through its texture palette. |
| `TownObjectDraw::setDir` | `0x0212865c` | Turns the town object to one of its facing directions and rotates the model to match. |
| `TownObjectDraw::setPalletRate` | `0x02128694` | Stores the base colour tint amount for the town object. |
| `TownCharacterBase::getAlpha` | `0x021286a4` | Default for characters without a see-through setting: reports no transparency value (0). |
| `TownObjectDraw::getDir` | `0x021286a8` | Returns the direction the town object currently faces. |
| `__sinit_ov001_0214ee54` | `0x0214ee54` | Compiler generated start up code for this file's static data; it runs once when the overlay loads (callers not identified). |

### `src/ov001/town/furniture/TownFurnitureControlBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlBase::TownFurnitureControlBase` | `0x02145db4` | Builds a furniture effect controller in the switched off state. |
| `TownFurnitureControlBase::~TownFurnitureControlBase` | `0x02145dc4` | Tears down a furniture effect controller; nothing to free. |
| `TownFurnitureControlBase::setup` | `0x02145dc8` | Starts a furniture effect: switches it on for a given furniture or group id and a length in frames, resets its frame counter, and marks it to be cleaned up when finished. |
| `TownFurnitureControlBase::cleanup` | `0x02145ddc` | Switches the furniture effect off. |
| `TownFurnitureControlBase::execute` | `0x02145de4` | Per-frame update of the basic furniture effect; does nothing, subclasses do the work. |
| `TownFurnitureControlBase::setFurnitureMove` | `0x02145de8` | Placeholder for starting a furniture move; does nothing in the base class. |
| `TownFurnitureControlBase::setFurnitureFade` | `0x02145dec` | Placeholder for starting a furniture fade; does nothing in the base class. |
| `TownFurnitureControlBase::setFurnitureRot` | `0x02145df0` | Placeholder for starting a furniture turn; does nothing in the base class. |
| `TownFurnitureControlBase::setGroupMove` | `0x02145df4` | Placeholder for starting a move of a whole group of furniture; does nothing in the base class. |
| `TownFurnitureControlBase::setGroupRot` | `0x02145df8` | Placeholder for starting a turn of a whole group of furniture; does nothing in the base class. |
| `TownFurnitureControlBase::setGarbageCorrect` | `0x02145dfc` | Sets whether the effect is removed automatically once it has finished. |
| `TownFurnitureControlBase::isGarbageCorrect` | `0x02145e14` | Tells whether the effect is removed automatically once finished. |

### `src/ov001/town/furniture/TownFurnitureControlFade.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlFade::TownFurnitureControlFade` | `0x02145e20` | Builds a furniture fade effect controller. |
| `TownFurnitureControlFade::~TownFurnitureControlFade` | `0x02145e34` | Tears down a furniture fade effect controller. |
| `TownFurnitureControlFade::execute` | `0x02145e40` | Each frame of a furniture fade: counts up, works out how see-through the furniture should be (fading out or fading in over the set number of frames, 0 to 31) and applies it on the town stage, switching off when done. |
| `TownFurnitureControlFade::cleanup` | `0x02145e98` | Ends the furniture fade effect through the shared cleanup. |
| `TownFurnitureControlFade::setFurnitureFade` | `0x02145ea0` | Starts a fade of one piece of furniture: remembers whether it fades out or in and its draw priority, then starts the timer. |
| `TownFurnitureControlFade::getType` | `0x02145eb0` | Returns this controller's kind number (2, the fade) so the manager can put it back in the right pool. |

### `src/ov001/town/furniture/TownFurnitureControlGroupMove.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlGroupMove::TownFurnitureControlGroupMove` | `0x0212c5ac` | Builds a furniture group move effect controller. |
| `TownFurnitureControlGroupMove::~TownFurnitureControlGroupMove` | `0x0212c5c8` | Tears down a furniture group move effect controller. |
| `TownFurnitureControlGroupMove::setGroupMove` | `0x0212c5d4` | Starts a move of a group of furniture: stores the step to add each frame and starts the timer for the group. |
| `TownFurnitureControlGroupMove::execute` | `0x0212c5f0` | Each frame of a group move: counts up and shifts the whole furniture group by the stored step on the town stage, switching off after the set number of frames. |
| `TownFurnitureControlGroupMove::cleanup` | `0x0212c620` | Ends the group move effect through the shared cleanup. |
| `TownFurnitureControlGroupMove::getType` | `0x0212c628` | Returns this controller's kind number (4, the group move) for the manager. |

### `src/ov001/town/furniture/TownFurnitureControlGroupRot.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlGroupRot::TownFurnitureControlGroupRot` | `0x0212c514` | Builds a furniture group turn effect controller. |
| `TownFurnitureControlGroupRot::~TownFurnitureControlGroupRot` | `0x0212c530` | Tears down a furniture group turn effect controller. |
| `TownFurnitureControlGroupRot::setGroupRot` | `0x0212c53c` | Starts a turn of a group of furniture: stores the rotation to add each frame and starts the timer for the group. |
| `TownFurnitureControlGroupRot::execute` | `0x0212c558` | Each frame of a group turn: counts up and rotates the whole furniture group by the stored step on the town stage, switching off after the set number of frames. |
| `TownFurnitureControlGroupRot::cleanup` | `0x0212c588` | Ends the group turn effect through the shared cleanup. |
| `TownFurnitureControlBase::isEnd` | `0x0212c590` | Tells whether a furniture effect has finished (it is switched off). |
| `TownFurnitureControlGroupRot::getType` | `0x0212c5a4` | Returns this controller's kind number (5, the group turn) for the manager. |

### `src/ov001/town/furniture/TownFurnitureControlManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlManager::TownFurnitureControlManager` | `0x02145eb8` | Builds the furniture effect manager. |
| `TownFurnitureControlManager::~TownFurnitureControlManager` | `0x02145ec4` | Tears down the furniture effect manager. |
| `TownFurnitureControlManager::getSingleton` | `0x02145ed0` | Returns the single shared furniture effect manager, creating it on first use. |
| `TownFurnitureControlManager::initialize` | `0x02145f0c` | Clears the count of running furniture effects and prepares the pool the effects are taken from. |
| `TownFurnitureControlManager::terminate` | `0x02145f20` | Cleans up every furniture effect still running (up to 24) and releases the pool. |
| `TownFurnitureControlManager::execute` | `0x02145f4c` | Each frame, runs every active furniture effect (up to 24) and removes those that have finished and are marked for automatic cleanup. |
| `TownFurnitureControlManager::isEnd` | `0x02145f9c` | Tells whether the furniture effect in the given slot has finished. |
| `TownFurnitureControlManager::setFurnitureMove` | `0x02145fb4` | Starts moving a piece of furniture to a goal spot over some frames: reads where it starts from the stage, takes a free effect slot and returns its number (0 if all 24 are used). |
| `TownFurnitureControlManager::setFurnitureFade` | `0x02146024` | Starts fading a piece of furniture in or out: takes a free effect slot, sets it up and returns its number (0 if all 24 are used). |
| `TownFurnitureControlManager::setFurnitureRot` | `0x02146080` | Starts turning a piece of furniture to a goal rotation: reads its current rotation, takes a free effect slot and returns its number (0 if all 24 are used). |
| `TownFurnitureControlManager::setGroupMove` | `0x021460ec` | Starts moving a whole group of furniture (groups 1 to 8, each a bit in a mask) by a step per frame: takes a free effect slot and returns its number (0 if all 24 are used). |
| `TownFurnitureControlManager::setGroupRot` | `0x02146194` | Starts turning a whole group of furniture (groups 1 to 8, each a bit in a mask): takes a free effect slot and returns its number (0 if all 24 are used). |
| `TownFurnitureControlManager::cleanup` | `0x0214623c` | Ends the furniture effect in a slot: cleans it up, returns it to its pool and frees the slot. |
| `TownFurnitureControlManager::setGarbageCorrect` | `0x02146274` | Sets whether the effect in a slot is removed automatically once finished. |
| `TownFurnitureControlManager::isGarbageCorrect` | `0x0214628c` | Asks the furniture control in the given slot whether its piece of furniture has been dealt with properly (garbage check); a thin pass-through. |

### `src/ov001/town/furniture/TownFurnitureControlMove.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlMove::TownFurnitureControlMove` | `0x021462a0` | Builds a furniture mover, a helper that slides a map object (a chest, a door, a prop) from one spot to another over a number of frames. |
| `TownFurnitureControlMove::~TownFurnitureControlMove` | `0x021462c4` | Tears down a furniture mover; nothing extra to release. |
| `TownFurnitureControlMove::setFurnitureMove` | `0x021462d0` | Sets up a slide for one map object: remembers the start and goal positions and how many frames it should take. |
| `TownFurnitureControlMove::execute` | `0x021462f8` | Each frame while a slide is active, moves the map object a little further along a straight line from start to goal, and switches itself off when the time is up. |
| `TownFurnitureControlMove::cleanup` | `0x02146354` | Cleans up a finished slide by running the shared furniture-control cleanup. |
| `TownFurnitureControlMove::getType` | `0x0214635c` | Reports which kind of furniture control this is (a mover), so the manager can hand the slot back to the right pool. |

### `src/ov001/town/furniture/TownFurnitureControlMove2.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlMove2::TownFurnitureControlMove2` | `0x02146364` | Builds the second kind of furniture mover, another helper that slides a map object between two spots over a number of frames. |
| `TownFurnitureControlMove2::~TownFurnitureControlMove2` | `0x02146388` | Tears down the second kind of furniture mover; nothing extra to release. |
| `TownFurnitureControlMove2::execute` | `0x02146394` | Each frame while active, moves the map object along a straight line from start to goal in equal steps, and snaps it exactly onto the goal on the last frame before switching off. |
| `TownFurnitureControlMove2::cleanup` | `0x021463fc` | Cleans up a finished slide by running the shared furniture-control cleanup. |
| `TownFurnitureControlMove2::getType` | `0x02146404` | Reports which kind of furniture control this is, so the manager can hand the slot back to the right pool. |

### `src/ov001/town/furniture/TownFurnitureControlRot.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlRot::TownFurnitureControlRot` | `0x0212df58` | Builds a furniture turner, a helper that rotates a map object over a number of frames. |
| `TownFurnitureControlRot::~TownFurnitureControlRot` | `0x0212df7c` | Tears down a furniture turner; nothing extra to release. |
| `TownFurnitureControlRot::setFurnitureRot` | `0x0212df88` | Sets up a turn for one map object: remembers the start and goal angles and how many frames it should take. |
| `TownFurnitureControlRot::execute` | `0x0212dfb0` | Each frame while a turn is active, rotates the map object a bit further from the start angle towards the goal, and switches itself off when the time is up. |
| `TownFurnitureControlRot::cleanup` | `0x0212e010` | Cleans up a finished turn by running the shared furniture-control cleanup. |
| `TownFurnitureControlRot::getType` | `0x0212e018` | Reports which kind of furniture control this is (a turner), so the manager can hand the slot back to the right pool. |

### `src/ov001/town/furniture/TownFurnitureControlStorage.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureControlStorage::TownFurnitureControlStorage` | `0x0214640c` | Builds the storage that holds all the furniture movers, fades, turners and group movers a town can have running at once. |
| `TownFurnitureControlStorage::~TownFurnitureControlStorage` | `0x021464bc` | Tears down the furniture control storage, releasing each of its pools of helpers. |
| `TownFurnitureControlStorage::initialize` | `0x02146538` | Clears the storage when a town starts: zeroes the usage counters and marks every slot (8 movers, 16 fades, 8 second-kind movers, 8 turners, 8 group movers, 8 group turners) as free. |
| `TownFurnitureControlStorage::terminate` | `0x021465c8` | Does nothing; the storage needs no shutdown work. |
| `TownFurnitureControlStorage::getContainer` | `0x021465cc` | Hands out a free helper of the requested kind (mover, fade, turner, group mover and so on) from its fixed pool and counts it as in use; returns nothing if all slots of that kind are busy. |
| `TownFurnitureControlStorage::restoreContainer` | `0x02146718` | Takes back one in-use count for the given kind of furniture helper when it is finished with. |

### `src/ov001/town/furniture/TownFurnitureEncount.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureEncount::TownFurnitureEncount` | `0x02146784` | Builds a battle-encounter piece of furniture, one that starts a fight when the player examines it. |
| `TownFurnitureEncount::~TownFurnitureEncount` | `0x02146798` | Tears down an encounter piece of furniture; nothing extra to release. |
| `TownFurnitureEncount::setupExtend` | `0x021467a4` | Remembers which monster this encounter furniture will show in its message. |
| `TownFurnitureEncount::setSecondMessage` | `0x021467a8` | Shows the second message for an encounter furniture, naming the monster that jumps out. |
| `TownFurnitureEncount::cleanup` | `0x021467c8` | Finishes an encounter furniture: after the usual cleanup it forces the battle to start and records which map object caused it, so the town can mark it afterwards if the player wins. |

### `src/ov001/town/furniture/TownFurnitureGold.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureGold::TownFurnitureGold` | `0x021467e8` | Builds a gold-giving piece of furniture (a spot where the player finds money). |
| `TownFurnitureGold::~TownFurnitureGold` | `0x021467fc` | Tears down a gold furniture; nothing extra to release. |
| `TownFurnitureGold::setSecondMessage` | `0x02146808` | Gives the gold to the party and shows the found-money message, naming the first living party member as the finder and the amount. |
| `TownFurnitureGold::startRiseup` | `0x0214687c` | Starts the rising-gold effect above the furniture when the player finds money. |
| `TownFurnitureGold::endRiseup` | `0x021468a4` | Ends the rising effect for gold furniture by running the shared version; always reports not done. |
| `TownFurnitureGold::addPartyGold` | `0x021468b0` | Adds the furniture's gold amount to the party's money. |
| `TownFurnitureGold::isRiseupEnd` | `0x021468c4` | Tells whether the rising-gold effect has finished playing. |

### `src/ov001/town/furniture/TownFurnitureItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureItem::TownFurnitureItem` | `0x021468d4` | Builds an item-giving piece of furniture (a chest, pot or spot holding an item). |
| `TownFurnitureItem::~TownFurnitureItem` | `0x021468e8` | Tears down an item furniture; nothing extra to release. |
| `TownFurnitureItem::setSecondMessage` | `0x021468f4` | Shows the messages for finding an item: the found-item line, then who received it, or that the party's bags were full, plus a special explanation the first time a small medal is found. |
| `TownFurnitureItem::startRiseup` | `0x02146a34` | Starts the rising effect above the furniture for the found item, using a special one for the small medal, and resets the sound timer. |
| `TownFurnitureItem::endRiseup` | `0x02146a7c` | Ends the rising effect for item furniture by running the shared version; always reports not done. |
| `TownFurnitureItem::addPlayerItem` | `0x02146a88` | Puts the found item into the party: a small medal goes to the medal count, otherwise it goes to the first living member with room (under 12 items), else into the shared bag. Returns who got it, or -1 for the bag. |
| `TownFurnitureItem::isRiseupEnd` | `0x02146b38` | Tells whether the rising-item effect has finished playing. |
| `TownFurnitureItem::soundStart` | `0x02146b48` | Plays the found-item jingle on the first frame (a different one for the small medal), then after a short wait clears the message and reports done. |

### `src/ov001/town/furniture/TownFurnitureManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureManager::TownFurnitureManager` | `0x02146b94` | Builds the town furniture manager, the single object that runs all examinable furniture in a town. |
| `TownFurnitureManager::~TownFurnitureManager` | `0x02146bd8` | Tears down the town furniture manager. |
| `TownFurnitureManager::getSingleton` | `0x02146c04` | Returns the one shared town furniture manager, creating it the first time. |
| `TownFurnitureManager::initialize` | `0x02146c40` | Sets up furniture for a new town map: finds this map's furniture list, applies saved flags (opened chests, opened doors, broken pots by removing or changing their objects), and resets the manager's working state. |
| `TownFurnitureManager::terminate` | `0x02146e04` | Shuts the furniture manager down when leaving the town: forgets the current furniture and shuts down the control helpers. |
| `TownFurnitureManager::execute` | `0x02146e14` | Each frame, runs the furniture helpers and the furniture being examined, and unlocks the player when it finishes or when the sparkle effect is done. |
| `TownFurnitureManager::isProcess` | `0x02146e70` | Tells whether a furniture is currently being examined. |
| `TownFurnitureManager::getFurnitureIndex` | `0x02146e80` | Looks up a furniture in this map's list by its ID and returns its index, or -1 if there is none. |
| `TownFurnitureManager::draw` | `0x02146ee8` | Each frame, steps through the phases of the floor-item sparkle: two frames of checking which hidden items are in view, then one frame that draws the sparkles. |
| `TownFurnitureManager::returnFurnitureEncount` | `0x02146f30` | After coming back from a furniture battle, marks that furniture as done if the player won, then forgets the battle. |
| `TownFurnitureManager::openDoor` | `0x02146f8c` | Marks a door as open in the saved flags. |
| `TownFurnitureManager::closeDoor` | `0x02146fcc` | Marks a door as closed again in the saved flags. |
| `TownFurnitureManager::isOpenDoor` | `0x0214700c` | Tells whether a door is marked open in the saved flags. |
| `TownFurnitureManager::setFurnFlag` | `0x02147050` | Sets or clears the saved flag that says a furniture (for example a chest) has been taken or used. |
| `TownFurnitureManager::checkObject` | `0x021470bc` | The main check when the player examines a piece of furniture: picks what it does (nothing here, a message, an item, gold, a battle, a slot machine, a menu, or a mirror talk), locks the player, sets the saved flags and starts the matching furniture handler. |
| `TownFurnitureManager::checkRevMessage` | `0x02147434` | Handles the extra message when the player examines furniture from behind, if that kind of furniture has one; returns whether it showed one. |
| `TownFurnitureManager::checkCoffer` | `0x021474bc` | Reports the state of a chest for other code: 0 not found, 1 already opened, 3 holds an item, 4 holds gold, 5 holds a monster, 2 empty. |
| `TownFurnitureManager::getCofferType` | `0x02147578` | Returns the furniture type (chest, pot and so on) of the furniture with the given ID, or 0 if not found. |
| `TownFurnitureManager::searchFloorItem` | `0x021475b0` | Counts items, money or monsters lying in this map's furniture that the player has not collected yet (ignoring special IDs of 30000 and up). |
| `TownFurnitureManager::setTwinklePoint` | `0x02147698` | Checks which hidden items are inside the view box and marks their sparkle spots to be drawn. |
| `TownFurnitureManager::drawTwinklePoint` | `0x021476ec` | Starts a sparkle effect at each marked spot, spaced out in time; if none started, it unlocks the player. |
| `TownFurnitureManager::unkfunc_dqv_02147770` | `0x02147770` | Tells whether a furniture is currently being examined (same as the other check). |
| `TownFurnitureManager::bootSlot` | `0x02147780` | Opens the slot machine menu for a slot machine furniture, using the machine kind stored in its record. |
| `TownFurnitureManager::mirrorTalk` | `0x021477d4` | Handles talking to a mirror: collects the mirror lines that fit the story stage and the party leader, picks one at random, sets the voice sounds for its text, and opens it in the message window. Unlocks the player if there is none. |
| `TownFurnitureManager::getLeaderIndex` | `0x02147bbc` | Returns a number identifying the party leader (the first living member in the walking party), used to choose character-specific mirror lines. |
| `__sinit_ov001_0214fc8c` | `0x0214fc8c` | Compiler-generated start-up code for the furniture manager's file; seems to set up its static objects before use. |

### `src/ov001/town/furniture/TownFurnitureMessage.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureMessage::TownFurnitureMessage` | `0x02147c30` | Constructor for the message-only furniture kind (an object in a town that just shows its text when checked); sets nothing itself. |
| `TownFurnitureMessage::~TownFurnitureMessage` | `0x02147c44` | Destructor of the message-only furniture kind; does nothing extra. |
| `TownFurnitureMessage::setFirstMessage` | `0x02147c50` | Queues the first text for message-only furniture (the check text, if any) and, if a second text exists, tells the town window to wait for it. |
| `TownFurnitureMessage::setSecondMessage` | `0x02147c84` | Queues the furniture's own text as a follow-on line and records it as the last message shown to the party's chatter system. |

### `src/ov001/town/furniture/TownFurnitureNothing.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureNothing::TownFurnitureNothing` | `0x02147ca0` | Constructor for the furniture kind that has nothing in it; sets nothing itself. |
| `TownFurnitureNothing::~TownFurnitureNothing` | `0x02147cb4` | Destructor of the empty furniture kind; does nothing extra. |
| `TownFurnitureNothing::setSecondMessage` | `0x02147cc0` | For furniture with nothing inside, shows its text only when the check-message flag is on. |

### `src/ov001/town/furniture/TownFurnitureObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownFurnitureObject::TownFurnitureObject` | `0x02147cd8` | Constructor for the general furniture object (chest, cupboard and similar things you search in towns); sets nothing itself. |
| `TownFurnitureObject::~TownFurnitureObject` | `0x02147ce8` | Destructor of the general furniture object; does nothing. |
| `TownFurnitureObject::setup` | `0x02147cec` | Sets a furniture object up: stores its object ID, text and shared parameters, starts at the first-message step, and turns off the open animation or the check message depending on the object's flags. |
| `TownFurnitureObject::setupExtend` | `0x02147d38` | Empty hook for subclasses to add extra setup; does nothing here. |
| `TownFurnitureObject::cleanup` | `0x02147d3c` | Empty hook for subclasses to tidy up; does nothing here. |
| `TownFurnitureObject::execute` | `0x02147d40` | Runs the furniture search each frame as a small step machine: show the message, wait for the window, open the object and let the item rise, wait for the rise to finish, then close the object and end. It also clears the animation flag once the object's animation has ended. |
| `TownFurnitureObject::setFirstMessage` | `0x02147e5c` | Queues the first messages for a furniture object (the check text, then the normal text) and, if it has a second text, tells the town window to wait for it. |
| `TownFurnitureObject::setMessage` | `0x02147ea0` | Marks the message window as needing to open, then queues the first and second messages for the furniture. |
| `TownFurnitureObject::openObject` | `0x02147eb8` | Plays the furniture's open animation and sound effect if it has one, and flags that the animation must be waited on for objects of the animated kind. |
| `TownFurnitureObject::closeObject` | `0x02147f08` | Plays the close animation and sound for the furniture, but only for objects that have one and are not the animated-while-held kind. |
| `TownFurnitureObject::startRiseup` | `0x02147f48` | Starts the item rising out of the furniture by resetting its index to none. |
| `TownFurnitureObject::endRiseup` | `0x02147f50` | Finishes the item rise: if no message was shown before, shows it now, then clears the common message window. Always returns false. |
| `TownFurnitureObject::isRiseupEnd` | `0x02147f78` | Tells the caller that the item rise is over; this base version always says yes. |
| `TownFurnitureObject::getFurnPosition` | `0x02147f7c` | Returns the spot where the item rises from this furniture, asked of the town stage by object ID and type. |
| `TownFurnitureObject::checkMsg` | `0x02147f98` | Returns the furniture's check text, or 0 when the object is the kind that shows no check text and the flag for it is off. |
| `TownFurnitureObject::addMessage` | `0x02147fc0` | Adds a text line to the town's common message window, opening the window with its message sound first if it is not open yet. It either appends the line or continues the previous one. |
| `TownFurnitureObject::isFinish` | `0x02147ffc` | Returns whether the furniture object has finished its whole sequence. |
| `TownFurnitureObject::soundStart` | `0x0214800c` | Hook for a sound to start during closing; this base version does nothing and says it is done. |

### `src/ov001/town/riseup/BillboardItemResource.cpp`

| Function | Address | What it does |
|---|---|---|
| `BillboardItemResource::BillboardItemResource` | `0x02145284` | Constructor for the store of town billboard images (item icons, gold, exclamation marks and so on). |
| `BillboardItemResource::~BillboardItemResource` | `0x021452bc` | Destructor for the billboard image store. |
| `BillboardItemResource::initialize` | `0x021452e0` | Sets the billboard image store up with room for 32 images. |
| `BillboardItemResource::terminate` | `0x021452ec` | Shuts the billboard image store down. |
| `BillboardItemResource::getResource` | `0x021452f4` | Returns the loaded billboard image for an ID, looked up in the store's slots. |
| `BillboardItemResource::loadResource` | `0x0214530c` | Loads a billboard image into a free slot: IDs below 1000 pick an item icon, and special IDs load the gold, exclamation, question mark, number or exhibit pictures. Returns the slot used. |
| `BillboardItemResource::releaseResource` | `0x021453dc` | Frees the billboard image held for an ID. |

### `src/ov001/town/riseup/DqvTownRiseup021295a4.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownRiseup021295a4::DqvTownRiseup021295a4` | `0x021295a4` | Constructor for the rising 3D effect used in towns (an effect shown over a spot on the map). |
| `DqvTownRiseup021295a4::~DqvTownRiseup021295a4` | `0x021295e0` | Destructor for the rising 3D effect. |
| `DqvTownRiseup021295a4::setup` | `0x021295f4` | Starts the rising 3D effect: sets it to show on the top screen at its position and starts playing. |
| `DqvTownRiseup021295a4::setResource` | `0x02129624` | Gives the rising 3D effect its effect data and sets it up to play. |
| `DqvTownRiseup021295a4::execute` | `0x02129634` | Per-frame update for the rising 3D effect; does nothing, the effect advances when drawn. |
| `DqvTownRiseup021295a4::draw` | `0x02129638` | Draws the rising 3D effect and turns it off once the effect has finished. |
| `DqvTownRiseup021295a4::cleanup` | `0x02129660` | Cleans up the rising 3D effect and releases its effect data. |
| `DqvTownRiseup021295a4::setPosition` | `0x02129678` | Moves the rising 3D effect to a new spot on the map. |
| `DqvTownRiseup021295a4::isFinish` | `0x02129694` | Returns whether the rising 3D effect is over, either because it ended or was switched off. |
| `DqvTownRiseup021295a4::getResorceType` | `0x021296b8` | Tells the manager this effect uses the effect data store (value 1) rather than the billboard image store. |
| `DqvTownRiseup021295a4::getType` | `0x021296c0` | Returns this effect's kind number (2), which the manager uses to pick its storage. |

### `src/ov001/town/riseup/DqvTownRiseup02129858.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvTownRiseup02129858::DqvTownRiseup02129858` | `0x02129858` | Constructor for the fading icon billboard (a 32 pixel picture shown over a map object); starts with no fade running. |
| `DqvTownRiseup02129858::~DqvTownRiseup02129858` | `0x02129890` | Destructor for the fading icon billboard. |
| `DqvTownRiseup02129858::setup` | `0x0212989c` | Sets the fading icon billboard up using the shared riseup setup. |
| `DqvTownRiseup02129858::setResource` | `0x021298a4` | Gives the fading icon its billboard image. |
| `DqvTownRiseup02129858::setStartWait` | `0x021298a8` | Starts a fade in over the given number of frames. |
| `DqvTownRiseup02129858::setEndWait` | `0x021298bc` | Starts a fade out over the given number of frames. |
| `DqvTownRiseup02129858::execute` | `0x021298d0` | Each frame moves the fade along: raises or lowers the picture's see-through level over the fade length, and switches the icon off when a fade out has finished. |
| `DqvTownRiseup02129858::draw` | `0x02129968` | Draws the icon billboard slightly in front of its spot toward the camera, scaled to keep its size, with the current fade level. |
| `DqvTownRiseup02129858::isFinish` | `0x02129ac4` | Returns whether the fade has finished. |
| `DqvTownRiseup02129858::setIcon` | `0x02129ad4` | Chooses which 32 pixel square of the picture sheet to show for an icon number (eight squares per row) and sets the picture coordinates to it. |
| `DqvTownRiseup02129858::getResorceType` | `0x02129bd4` | Tells the manager this icon uses the billboard image store (value 0). |
| `DqvTownRiseup02129858::getType` | `0x02129bdc` | Returns this icon's kind number (5), which the manager uses to pick its storage. |
| `__sinit_ov001_0214ef48` | `0x0214ef48` | Startup code for this file that builds its static data: the four corner points of the icon billboard and the vertex set made from them. Seems to be compiler generated. |

### `src/ov001/town/riseup/TownRiseupBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupBase::TownRiseupBase` | `0x02144380` | Constructor for the base of town rising pictures; starts switched off. |
| `TownRiseupBase::~TownRiseupBase` | `0x0214439c` | Destructor for the base of town rising pictures. |
| `TownRiseupBase::setup` | `0x021443a0` | Switches a rising picture on and remembers which resource slot it uses. |
| `TownRiseupBase::setType` | `0x021443a8` | Hook for choosing a variant of a rising picture; does nothing in the base. |
| `TownRiseupBase::cleanup` | `0x021443ac` | Switches a rising picture off. |
| `TownRiseupBase::execute` | `0x021443b4` | Empty per-frame update for the base rising picture. |
| `TownRiseupBase::setPosition` | `0x021443b8` | Stores the map position of a rising picture. |
| `TownRiseupBase::setCamera` | `0x021443c4` | Sets the camera that all rising pictures use for facing and distance. |
| `TownRiseupBase::getCamera` | `0x021443d0` | Returns the camera shared by all rising pictures. |
| `TownRiseupBase::calcNearPos` | `0x021443dc` | Works out a spot a short step from the picture toward the camera, and a scale that keeps it looking the same size, so the picture is not hidden inside the scenery. |
| `TownRiseupBase::setScriptData` | `0x0214447c` | Hook for giving a rising picture a scripted start, end, length and wait; does nothing in the base. |
| `TownRiseupBase::setScriptFade` | `0x02144480` | Hook for giving a rising picture a scripted fade; does nothing in the base. |
| `TownRiseupBase::setupNear` | `0x02144484` | Hook for drawing a rising picture nearer the camera; does nothing in the base. |
| `TownRiseupBase::unkVirtual_1c` | `0x02144488` | Unnamed extra hook of the rising picture; does nothing in the base. |
| `TownRiseupBase::setStartWait` | `0x0214448c` | Empty default for setting the delay before a rising effect starts; only the effect kinds that use a delay replace it. |
| `TownRiseupBase::setEndWait` | `0x02144490` | Empty default for setting the delay at the end of a rising effect; only the kinds that use it replace it. |
| `TownRiseupBase::setIcon` | `0x02144494` | Empty default for choosing which icon a rising effect shows; only the icon kind replaces it. |
| `TownRiseupBase::isFinish` | `0x02144498` | Base version of the check for whether a rising effect is done: true once the effect is switched off. Parked as assembly in the source for now. |
| `__sinit_ov001_0214fc78` | `0x0214fc78` | Start-up code for this file that builds its small file-level constant (a scale value of 2.0) before the game runs; it does nothing visible. |

### `src/ov001/town/riseup/TownRiseupIcon.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupIcon::TownRiseupIcon` | `0x021444ac` | Creates a rising icon object, in the switched-off state. |
| `TownRiseupIcon::~TownRiseupIcon` | `0x021444c0` | Destroys a rising icon object; nothing extra to clean up. |
| `TownRiseupIcon::setup` | `0x021444cc` | Sets up a floating icon (the kind that rises above a character in town): picks one of three timing and sound presets from the icon type, loads its wait times and starts in the waiting phase, fully transparent. |
| `TownRiseupIcon::setType` | `0x02144520` | Switches the icon to another of the preset timing and sound sets. |
| `TownRiseupIcon::setResource` | `0x02144530` | Gives the icon the billboard picture (a flat picture that faces the camera) it will draw. |
| `TownRiseupIcon::setPosition` | `0x02144534` | Places the icon in the town and remembers its starting height, so the rise is measured from there. |
| `TownRiseupIcon::execute` | `0x02144564` | Each frame, moves the icon through its life: wait, play a sound and rise while fading in up to a set height, hold, then fade out and switch itself off. |
| `TownRiseupIcon::draw` | `0x0214461c` | Draws the icon once its start delay is over: moves it slightly toward the camera so it is not hidden, sets its transparency and draws the billboard picture, then restores the picture's own scale. |
| `TownRiseupIcon::isFinish` | `0x021446d0` | Tells whether the icon is finished, true once it is fading out or switched off. |
| `TownRiseupIcon::setEndWait` | `0x021446e8` | Sets how many frames the icon stays at the top before fading. |
| `TownRiseupIcon::setStartWait` | `0x021446f0` | Sets how many frames the icon waits before it starts rising. |
| `TownRiseupIcon::getResorceType` | `0x021446f8` | Reports which resource pool this effect uses (the icon pool, 0). |
| `TownRiseupIcon::getType` | `0x02144700` | Reports this effect's kind number (0, the rising icon), used to give back its slot. |

### `src/ov001/town/riseup/TownRiseupManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupManager::TownRiseupManager` | `0x02144708` | Creates the manager that holds the small effects that float or play in town, such as rising icons, medals and sparkles. |
| `TownRiseupManager::~TownRiseupManager` | `0x0214472c` | Destroys the town effect manager. |
| `TownRiseupManager::getSingleton` | `0x02144754` | Returns the one shared town effect manager, creating it on first use. |
| `TownRiseupManager::initialize` | `0x02144790` | Gets the town effect manager ready: sets up its storage and picture pools, empties all 32 effect slots and points the effects at the town camera. |
| `TownRiseupManager::terminate` | `0x021447e0` | Shuts the manager down: cleans up every effect still running, then releases the storage and picture pools. |
| `TownRiseupManager::setup` | `0x02144828` | Starts a rising icon effect of the given kind at a position, in the first free of 32 slots. Returns the slot number (0 if none was free). |
| `TownRiseupManager::setupMedal` | `0x021448bc` | Starts a rising medal effect (the small medal reward animation) at a position in a free slot. Returns the slot number (0 if none was free). |
| `TownRiseupManager::setupSpriteNear` | `0x02144954` | Starts an animated sprite effect at a position, with a start delay and a flag that chooses a close-to-camera display, in a free slot. Returns the slot number. |
| `TownRiseupManager::setupSprite` | `0x02144a00` | Starts an animated sprite effect at a position, with a start delay and a display mode flag, in a free slot. Returns the slot number. |
| `TownRiseupManager::setupScript` | `0x02144aac` | Starts a picture that a script moves in a straight line from a start point to an end point over a number of frames, in a free slot. Returns the slot number. |
| `TownRiseupManager::setupSpriteMove` | `0x02144b68` | Starts an animated sprite that glides from a start point to an end point over a number of frames, after a wait, in a free slot. Returns the slot number. |
| `TownRiseupManager::setup3DEffect` | `0x02144c24` | Starts a 3D effect at a position in a free slot. Returns the slot number (0 if none was free). |
| `TownRiseupManager::setupSpriteFade` | `0x02144cb8` | Starts a sprite effect that fades in or out in place over a number of frames, depending on a flag, in a free slot. Returns the slot number. |
| `TownRiseupManager::setupIcon` | `0x02144d54` | Starts a rising icon showing the chosen icon picture at a position, in a free slot. Returns the slot number. |
| `TownRiseupManager::setStartWait` | `0x02144df8` | Changes the start delay of the effect in the given slot. |
| `TownRiseupManager::setEndWait` | `0x02144e10` | Changes the end hold time of the effect in the given slot. |
| `TownRiseupManager::setRiseupPosition` | `0x02144e28` | Moves the effect in the given slot to a new position, if the slot is in use. |
| `TownRiseupManager::cleanup` | `0x02144e68` | Frees an effect slot: gives back its storage and picture to the right pool, switches the effect off and empties the slot. |
| `TownRiseupManager::draw` | `0x02144ed0` | Draws every active effect, and frees any that have switched themselves off. |
| `TownRiseupManager::execute` | `0x02144f14` | Runs one frame of every active effect, and frees any that have switched themselves off. |
| `TownRiseupManager::isFinish` | `0x02144f58` | Tells whether the effect in a slot is finished; an empty slot counts as finished. |
| `TownRiseupManager::isUsed` | `0x02144f78` | Tells whether a slot currently holds an effect. |

### `src/ov001/town/riseup/TownRiseupMedal.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupMedal::TownRiseupMedal` | `0x02144f90` | Creates a rising medal effect object. |
| `TownRiseupMedal::~TownRiseupMedal` | `0x02144fac` | Destroys a rising medal effect object. |
| `TownRiseupMedal::setup` | `0x02144fc0` | Sets up the medal effect: loads its timing preset, starts in the waiting phase, fully transparent, and gives its sprite the display mode it needs. |
| `TownRiseupMedal::setType` | `0x0214500c` | Switches the medal to another of the preset timing sets. |
| `TownRiseupMedal::setResource` | `0x02145020` | Gives the medal its animated sprite picture. |
| `TownRiseupMedal::setPosition` | `0x02145030` | Places the medal in town and remembers its starting height, so the rise is measured from there. |
| `TownRiseupMedal::execute` | `0x02145070` | Each frame, moves the medal through its life: wait, start its sprite and a sound, rise while fading in, hold, then fade out and switch itself off. |
| `TownRiseupMedal::draw` | `0x02145184` | Draws the medal once its start delay is over: moves it slightly toward the camera, draws the animated sprite, and switches the effect off when the animation ends. |
| `TownRiseupMedal::cleanup` | `0x02145230` | Cleans up the medal effect and its sprite. |
| `TownRiseupMedal::isFinish` | `0x02145248` | Tells whether the medal effect is finished, true once it is fading out or switched off. |
| `TownRiseupMedal::setEndWait` | `0x02145264` | Sets how many frames the medal stays at the top before fading. |
| `TownRiseupMedal::setStartWait` | `0x0214526c` | Sets how many frames the medal waits before it starts rising. |
| `TownRiseupMedal::getResorceType` | `0x02145274` | Reports which resource pool this effect uses (the effect pool, 1). |
| `TownRiseupMedal::getType` | `0x0214527c` | Reports this effect's kind number (4, the medal), used to give back its slot. |

### `src/ov001/town/riseup/TownRiseupScriptMove.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupScriptMove::TownRiseupScriptMove` | `0x021453f8` | Creates a scripted-move picture effect object. |
| `TownRiseupScriptMove::~TownRiseupScriptMove` | `0x0214541c` | Destroys a scripted-move picture effect object. |
| `TownRiseupScriptMove::setup` | `0x02145428` | Sets up the scripted-move picture by switching it on. |
| `TownRiseupScriptMove::setResource` | `0x02145430` | Gives the scripted-move effect the billboard picture it will draw. |
| `TownRiseupScriptMove::execute` | `0x02145434` | Each frame, slides the picture along the line from its start to its end point, and cleans itself up when the last frame is reached. |
| `TownRiseupScriptMove::draw` | `0x02145490` | Draws the moving picture: nudges it toward the camera, draws the billboard picture at that spot, then restores the picture's own scale. |
| `TownRiseupScriptMove::isFinish` | `0x02145530` | Tells whether the scripted move is finished, true once it is switched off. |
| `TownRiseupScriptMove::setScriptData` | `0x02145540` | Stores the start point, end point and length in frames for a scripted move and restarts its frame counter. The wait argument is not used. |
| `TownRiseupScriptMove::getResorceType` | `0x02145560` | Reports which resource pool this effect uses (the icon pool, 0). |
| `TownRiseupScriptMove::getType` | `0x02145568` | Reports this effect's kind number (3, the scripted move), used to give back its slot. |

### `src/ov001/town/riseup/TownRiseupSprite.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupSprite::TownRiseupSprite` | `0x02145570` | Creates a sprite effect object. |
| `TownRiseupSprite::~TownRiseupSprite` | `0x021455b0` | Destroys a sprite effect object. |
| `TownRiseupSprite::setup` | `0x021455c4` | Sets up a sprite effect: with no start delay it starts the animation at once (with a sparkle sound for the twinkle effect), otherwise it waits first. |
| `TownRiseupSprite::setupNear` | `0x0214560c` | Chooses how the sprite is displayed: one flag value selects the close-to-camera mode, any other the normal one. |
| `TownRiseupSprite::unkVirtual_1c` | `0x0214562c` | Sets the sprite's display mode directly from the given value. |
| `TownRiseupSprite::setResource` | `0x02145638` | Gives the sprite effect its animated sprite picture. |
| `TownRiseupSprite::execute` | `0x02145648` | Each frame, moves or fades the town effect sprite depending on its phase. A moving sprite waits out its start delay, plays a sound when it begins, then slides from its start point to its end point over a set number of frames; the fade phases ramp its transparency up or down. It cleans itself up when the time is over. |
| `TownRiseupSprite::draw` | `0x021457ac` | Draws the town effect sprite and runs its start-up. After a start delay it starts the animation (with a sound for the twinkle effect) and then draws it each frame; the animation ends the effect, or loops for the moving and fading phases. |
| `TownRiseupSprite::cleanup` | `0x0214588c` | Shuts the effect sprite down: runs the shared clean-up and releases its animated sprite. |
| `TownRiseupSprite::setPosition` | `0x021458a4` | Moves the effect sprite to a new position in the town. |
| `TownRiseupSprite::isFinish` | `0x021458c0` | Tells whether the effect sprite is over, either because its animation has ended or because it has been switched off. |
| `TownRiseupSprite::setScriptData` | `0x021458e4` | Sets the sprite up to glide from one spot to another over a number of frames, after an optional wait. Used by event scripts that make an effect travel across the town. |
| `TownRiseupSprite::setScriptFade` | `0x02145964` | Sets the sprite up to fade in or fade out in place over a number of frames, starting fully clear or fully visible. Used by event scripts. |
| `TownRiseupSprite::setStartWait` | `0x021459cc` | Sets how many frames the sprite waits before it starts. |
| `TownRiseupSprite::getResorceType` | `0x021459d4` | Reports which resource group the effect sprite draws from (always 1, the same value for every sprite of this kind). The manager uses it to know which pool to give the resource back to. |
| `TownRiseupSprite::getType` | `0x021459dc` | Reports the kind number of this effect (always 1, the sprite kind). The storage uses it to give the right slot back. |

### `src/ov001/town/riseup/TownRiseupStorage.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownRiseupStorage::TownRiseupStorage` | `0x021459e4` | Builds the pool that holds the town's rising effects (icons, sprites, 3D effects, script moves and medals). The work is only the construction of those slots. |
| `TownRiseupStorage::~TownRiseupStorage` | `0x02145a80` | Tears down the pool of rising effects, destroying each kind of slot it held. |
| `TownRiseupStorage::initialize` | `0x02145af4` | Gets the effect pool ready for a town: zeroes the use counters, marks every slot (4 icons, 16 sprites, 1 3D effect, 2 script moves, 1 medal) as free, and allocates 32 more fading-cell effects on the game heap, all marked free. |
| `TownRiseupStorage::terminate` | `0x02145bcc` | Frees the heap memory of the 32 fading-cell effects when the town is left. |
| `TownRiseupStorage::getContainer` | `0x02145be4` | Hands out a free effect slot of the requested kind (0 icon, 1 sprite, 2 3D effect, 3 script move, 4 medal, 5 fading cell). It counts the request and returns the first slot not in use, or nothing when all are taken. |
| `TownRiseupStorage::restoreContainer` | `0x02145d44` | Gives a slot back after an effect ends by lowering the use counter of its kind. |
