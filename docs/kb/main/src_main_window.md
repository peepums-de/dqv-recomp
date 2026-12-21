# main: The main program: src/main/window

[Back to the modules](../README.md)

### `src/main/window/GlobalMap.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::GlobalMap::GlobalMap` | `0x020194c8` | Constructor of the world map screen object; it does nothing of its own. |
| `window::GlobalMap::~GlobalMap` | `0x020194e4` | Destructor of the world map screen object; it does nothing of its own. |
| `window::GlobalMap::cleanup` | `0x020194f8` | Frees the world map's picture and its veil (fog) picture. |
| `window::GlobalMap::setup` | `0x0201950c` | Sets up the world map screen: loads the map picture and the veil picture for the touch screen, sets their layer and depth, hides them for now, and prepares the small marker sprite. |
| `window::GlobalMap::draw` | `0x020195dc` | Draws the world map: the map with its veil, then the markers on it. |
| `window::GlobalMap::drawVeilMap` | `0x020195f0` | Draws the world map. First the four border strips around the 16 by 16 grid of squares, then each square of the grid with or without the veil. |
| `window::GlobalMap::veilDraw` | `0x02019704` | Draws one square of the world map's 16 by 16 grid: the fog square on top if the area is still hidden, and the map picture underneath. |
| `window::GlobalMap::load` | `0x020197d0` | Waits, then loads the world map and veil pictures into video memory. |
| `window::GlobalMap::clear` | `0x020197f8` | Frees the world map and veil pictures from video memory. |
| `window::GlobalMap::convertMapPos` | `0x0201980c` | Converts a position in the game world into a position on the world map picture, by scaling it down and adding the map's offset on the screen. |
| `window::GlobalMap::setAlpha` | `0x02019838` | Sets the transparency of the map, the veil and the marker together, for fading the map in and out. |
| `window::GlobalMap::playerMapPosition` | `0x0201985c` | Empty function meant for showing the player's position on the world map. |

### `src/main/window/ImageMap.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::ImageMap::ImageMap` | `0x02019860` | Constructor of the image map object; it does nothing of its own. |
| `window::ImageMap::~ImageMap` | `0x0201986c` | Destructor of the image map object; it does nothing of its own. |
| `window::ImageMap::cleanup` | `0x02019870` | Empty cleanup function of the image map object. |
| `window::ImageMap::closeBlack` | `0x02019874` | Does nothing. The map image's "close to black" fade is empty in this base version. |
| `window::ImageMap::openBlack` | `0x02019878` | Does nothing. The map image's "open from black" fade is empty in this base version. |
| `window::ImageMap::isEnable` | `0x0201987c` | Always says the map image is enabled. |

### `src/main/window/InputControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::InputControl::InputControl` | `0x02018ebc` | Constructor for the field input controller (blocks player control during menus and maps); it has nothing to set up. |
| `window::InputControl::~InputControl` | `0x02018ec8` | Destructor for the field input controller; it has nothing to clean up. |
| `window::InputControl::playerLock` | `0x02018ecc` | Locks or unlocks the player's walking control, in whichever part of the game is running (town or field), so the hero stands still while a menu or map is open. |
| `window::InputControl::isPlayerLock` | `0x02018f04` | Tells whether the player's walking control is currently locked, asking the town or field player manager for the current part of the game; reports locked if neither applies. |
| `window::InputControl::setupIcon` | `0x02018f3c` | Empty hook for setting up the on-screen icons after a window closes; the base version does nothing. |

### `src/main/window/MapControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::MapControl::setup` | `0x02037d28` | Prepares the map viewer: freezes the town or field characters' animations, locks the player, and starts a short delay before the map opens. |
| `window::MapControl::execute` | `0x02037d68` | Each frame, runs the map viewer through its steps: wait two frames, open the map, wait for it to finish opening, let the player look, and on closing restart the character animations and unlock the player. It also closes a map message window when the player confirms or cancels it. |
| `window::MapControl::registImageMap` | `0x02037e10` | Remembers which map image this controller should show. |
| `window::MapControl::openMap` | `0x02037e14` | Opens the map image and tells the on-screen UI to switch to its map mode. |
| `window::MapControl::closeMap` | `0x02037e2c` | Closes the map image, switches the on-screen UI back, restores the icons and starts waiting for the closing to finish. |
| `window::MapControl::closeMapMessage` | `0x02037e50` | After a message over the map closes, puts the on-screen UI back into its map mode. |
| `window::MapControl::isClosed` | `0x02037e60` | Tells whether the map viewer has fully closed. |
| `window::MapControl::getPhase` | `0x02037e70` | Returns the id that marks this controller as the map viewer, so the window system can tell which control is active. |
| `window::MapControl::~MapControl` | `0x02037e78` | Destructor for the map viewer controller; nothing to clean up. |
| `__sinit_0208bf4c` | `0x0208bf4c` | Start-up code the compiler generates to build a global object in this file (seems to be the map controller); it runs once before the game starts. |

### `src/main/window/MenuControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::MenuControl::MenuControl` | `0x02018f40` | Constructor for the main menu controller (the field menu with magic, items and so on). |
| `window::MenuControl::~MenuControl` | `0x02018f54` | Destructor for the main menu controller. |
| `window::MenuControl::unkfunc_dqv_02018f60` | `0x02018f60` | Small wrapper that just runs the menu controller's setup. |
| `window::MenuControl::setup` | `0x02018f6c` | Prepares the field menu to open: pauses the town or field world and freezes the characters' animations, locks the player, and begins the opening sequence. |
| `window::MenuControl::execute` | `0x02018fcc` | Each frame, runs the field menu's open and close sequence: clears old menus, switches the menu system into its extra mode, opens the menu, waits until the player is done, switches back, then unpauses the world and unlocks the player (reopening if another menu was requested). |
| `window::MenuControl::openMenu` | `0x020190a0` | Opens the town menu and jumps straight to the screen that was asked for: magic, items, the item's target character, or the party talk list. Otherwise plays a menu sound, and in the field part starts the field menu music. |
| `window::MenuControl::getPhase` | `0x0201916c` | Returns the id that marks this controller as the field menu. |
| `__sinit_0208b420` | `0x0208b420` | Start-up code the compiler generates to build a global object in this file (seems to be the menu controller); it runs once before the game starts. |

### `src/main/window/MessageControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::MessageControl::MessageControl` | `0x02019174` | Constructor for the message controller; it starts in the closed state. |
| `window::MessageControl::unkfunc_dqv_0201918c` | `0x0201918c` | Small wrapper that just runs the message controller's setup. |
| `window::MessageControl::setup` | `0x02019198` | Prepares for a message window: freezes the characters' animations (remembering the old setting in the field) and enters the message state. |
| `window::MessageControl::execute` | `0x020191d8` | Each frame, waits for the message menu to finish, then switches the menu system back to normal, restores the icons and the characters' animations, and marks the controller closed. |
| `window::MessageControl::openMessage` | `0x02019234` | Opens a message window showing the given message and passing on the count. |
| `window::MessageControl::openCommonMessage` | `0x02019240` | Opens the shared common message window. |
| `window::MessageControl::addCommonMessage` | `0x02019248` | Adds a message to the common message window. |
| `window::MessageControl::waitCommonMessage` | `0x02019254` | Waits for the common message window to finish showing its text. |
| `window::MessageControl::clearCommonMessage` | `0x0201925c` | Clears the common message window. |
| `window::MessageControl::addMessageSerial` | `0x02019264` | Adds a message to the message window so it appears after the ones already queued. |
| `window::MessageControl::getPhase` | `0x02019270` | Returns the id that marks this controller as the message window. |
| `window::MessageControl::~MessageControl` | `0x02019278` | Destructor for the message controller; it resets the state to closed. |
| `__sinit_0208b440` | `0x0208b440` | Start-up code the compiler generates to build a global object in this file (seems to be the message controller); it runs once before the game starts. |

### `src/main/window/NormalControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::NormalControl::setup` | `0x0201928c` | Sets the normal walking control to its ordinary state. |
| `window::NormalControl::execute` | `0x02019294` | Each frame of normal play: does nothing during a part change; while the player is locked it just clears their input; otherwise it checks the camera buttons and moves the player. |
| `window::NormalControl::executePlayer` | `0x020192e0` | Passes the control pad direction to the player in the town or field, when a direction button is held, so the hero walks. |
| `window::NormalControl::checkCamera` | `0x02019354` | In towns, turns the shoulder buttons into camera controls: both reset the view to north, one rotates it one way, the other the other way, and none lets it settle back. |
| `window::NormalControl::getPhase` | `0x020194ac` | Returns the id that marks this controller as normal play. |
| `window::NormalControl::~NormalControl` | `0x020194b4` | Destructor for the normal walking controller. |
| `__sinit_0208b460` | `0x0208b460` | Start-up code the compiler generates to build a global object in this file (seems to be the normal controller); it runs once before the game starts. |

### `src/main/window/ShopMenuControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::ShopMenuControl::setup` | `0x02036a78` | Prepares a shop window to open: pauses the town or field world, freezes the characters' animations, locks the player, and starts the opening sequence. |
| `window::ShopMenuControl::execute` | `0x02036ad4` | Each frame, runs the shop window's sequence: clear old menus, switch the menu system to its extra mode, open the shop window of the requested type, wait for the player to finish, then switch back, unpause the world and unlock the player. |
| `window::ShopMenuControl::getPhase` | `0x02036ba0` | Returns the id that marks this controller as the shop menu. |
| `window::ShopMenuControl::~ShopMenuControl` | `0x02036ba8` | Destructor for the shop menu controller. |
| `__sinit_0208bf1c` | `0x0208bf1c` | Start-up code the compiler generates to build a global object in this file (seems to be the shop menu controller); it runs once before the game starts. |

### `src/main/window/ShoplistControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::ShoplistControl::ShoplistControl` | `0x02037e8c` | Constructor for the shop list controller (the map that lists the towns' shops); clears its flag. |
| `window::ShoplistControl::setup` | `0x02037ea4` | Prepares the shop list: freezes the characters' animations, opens the list, and locks the player. |
| `window::ShoplistControl::execute` | `0x02037ee8` | Each frame, runs the shop list: waits for it to open, then lets the player step to the next shop with one button or close with the confirm or cancel buttons. After closing it unlocks the player, and it also closes a message window when answered. |
| `window::ShoplistControl::openList` | `0x02038000` | Opens the shop list screen by selecting the first shop that can be shown and opening the map image, fading in from black if it was opened from the map. |
| `window::ShoplistControl::closeList` | `0x02038050` | Closes the map image and the shop list, restores the icons and starts waiting for the closing to finish. |
| `window::ShoplistControl::selectNextShop` | `0x02038078` | Moves the selection to the next shop and says whether there was one. |
| `window::ShoplistControl::closeListMessage` | `0x02038088` | Empty hook for when a message over the shop list closes; does nothing in this base version. |
| `window::ShoplistControl::registShopList` | `0x0203808c` | Remembers which map image the shop list should draw on. |
| `window::ShoplistControl::getPhase` | `0x02038090` | Returns the id that marks this controller as the shop list. |
| `window::ShoplistControl::~ShoplistControl` | `0x02038098` | Destructor of the shop list control; the body is empty, so only the compiler's member clean-up runs. |
| `__sinit_0208bf7c` | `0x0208bf7c` | Compiler-generated start-up code in the shop list control's file; seems to build its static data before the game starts. |

### `src/main/window/WorldMapBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `window::WorldMapBase::WorldMapBase` | `0x02019884` | Constructor of the world map base class used by the map windows; the source body is empty, so any setup comes from the members' own constructors. |
| `window::WorldMapBase::~WorldMapBase` | `0x020198a4` | Destructor of the world map base class; the body is empty, so only the compiler's member clean-up runs. |
| `window::WorldMapBase::drawSymbols` | `0x020198b8` | Draws the blinking location markers on the world map for the given world: each marker that belongs to that world and has been unlocked is placed at its map position and drawn with a colour that pulses, using a counter that wraps around. |
