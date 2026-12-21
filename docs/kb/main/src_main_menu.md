# main: The main program: src/main/menu

[Back to the modules](../README.md)

### `src/main/menu/CommonMenu_YESNO.cpp`

| Function | Address | What it does |
|---|---|---|
| `CommonMenu_YESNO::menuSetup` | `0x0201adac` | Sets up the shared YES/NO window: makes it a touch menu with a cancel pad, shows the window with its own YES and NO texts at the usual spot, puts the cursor on YES, plays the menu sound and lets cancel close it. |
| `CommonMenu_YESNO::menuExecute` | `0x0201ae04` | Registers the YES/NO choices (two items in two columns) with the menu item list. |
| `CommonMenu_YESNO::menuDraw` | `0x0201ae1c` | Draws the YES/NO window and the cursor on the active choice. |
| `CommonMenu_YESNO::menuUpdate` | `0x0201ae30` | Each frame, waits four frames after opening, then reads input: moving changes the cursor, YES ends the menu as accepted, NO or cancel ends it as cancelled (and a forced cancel can also close the town menu behind it). |
| `CommonMenu_YESNO::setYesNo` | `0x0201aee0` | Moves the YES/NO cursor to the given choice. |
| `CommonMenu_YESNO::setPosition` | `0x0201aeec` | Moves the YES/NO window to the given position on the screen. |
| `CommonMenu_YESNO::setSuperCancel` | `0x0201aefc` | Sets whether pressing cancel also closes the menus behind the YES/NO window. |

### `src/main/menu/CursorMoveGridLoop.cpp`

| Function | Address | What it does |
|---|---|---|
| `CursorMoveBase::setupBase` | `0x0201af04` | Resets a cursor mover (used for paged lists and grids) to empty: no columns, no rows, no entries, first page. |
| `CursorMoveBase::setXY` | `0x0201af10` | Sets how many columns and rows fit on one page of the list. |
| `CursorMoveBase::setMaxCount` | `0x0201af18` | Sets the total number of entries in the list. |
| `CursorMoveBase::getPageNo` | `0x0201af1c` | Returns the page number currently shown. |
| `CursorMoveBase::setPageNo` | `0x0201af24` | Sets the page number currently shown. |
| `CursorMoveBase::getPageMaxCount` | `0x0201af28` | Works out how many pages the list needs from the entry count and the page size. |
| `CursorMoveBase::pageNext` | `0x0201af44` | Turns to the next page (wrapping to the first after the last) and returns a cursor position that is still valid on the new page. |
| `CursorMoveBase::pageBack` | `0x0201af7c` | Turns to the previous page (wrapping to the last from the first) and returns a cursor position that is still valid on the new page. |
| `CursorMoveBase::getIndex` | `0x0201afac` | Converts a cursor position on the current page into a position in the whole list. |
| `CursorMoveBase::getMaxCountInPage` | `0x0201afc4` | Returns how many entries one full page holds (columns times rows). |
| `CursorMoveBase::getCountInPage` | `0x0201afd0` | Returns how many entries are on the current page; the last page may hold fewer than a full page. |
| `CursorMoveGridLoop::inputRight` | `0x0201b004` | Handles pressing right on a wrapping grid menu: turns to the next page and returns the cursor position, kept in the same row and clamped if the new page is shorter. |
| `CursorMoveGridLoop::inputLeft` | `0x0201b048` | Handles pressing left on a wrapping grid menu: goes back a page and returns the cursor position at the end of the same row, clamped if the page is shorter. |
| `CursorMoveGridLoop::inputDown` | `0x0201b084` | Handles pressing down on a wrapping grid menu past the last row: returns the cursor to the top row of the same column. |
| `CursorMoveGridLoop::inputUp` | `0x0201b0a4` | Handles pressing up on a wrapping grid menu past the first row: returns the cursor to the bottom row of the same column, stepping up one row if that spot is empty. |
| `CursorMoveGridLoop::setup` | `0x0201b0e4` | Sets up a wrapping grid mover with the page size (columns and rows) and the number of entries. |

### `src/main/menu/DqvMenuText.cpp`

| Function | Address | What it does |
|---|---|---|
| `func_0201c364` | `0x0201c364` | Returns the text ID for one of five menu labels, picked by number; seems to be the names of item categories. |
| `getStatName` | `0x0201c38c` | Returns the text ID for the name of a stat (such as attack or defence) given its number, or 0 when the number has no name. |
| `getMemberStat` | `0x0201c3fc` | Returns one number about a party member for the menus: attack, defence, strength, agility, protection, wisdom, luck, current or maximum HP and MP, level or experience, depending on the stat asked. It reads from the live party or from a stored member record, and can return the boosted value. |
| `func_0201c5f4` | `0x0201c5f4` | Returns the text ID for one of twenty menu labels, picked by number; the purpose of the list was not identified. |
| `getItemTypeName` | `0x0201c618` | Returns the text ID for the kind of an item (for example the equipment slot or a usable item type), found from the item's type number. |
| `getItemEffectName` | `0x0201c680` | Returns the text ID that describes what an item does; when the item has no text of its own it falls back to the name of the stat it changes. |
| `getMemberClassName` | `0x0201c6e4` | Returns the text ID for a party member's class or title shown in the menus. Story progress flags change the title for the hero and a few other characters, and recruited monsters use their own name. |
| `getMemberStateName` | `0x0201c808` | Returns the text ID for a party member's condition (such as fainted, asleep, poisoned or other ailments), checked in order, with a shifted version for members of a special kind. |

### `src/main/menu/DqvMessageQueueMenu.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvMessageQueueMenu::menuSetup` | `0x02044330` | Clears the debug message ID list when the message queue menu opens. |
| `DqvMessageQueueMenu::menuExecute` | `0x02044340` | Empty; this menu has nothing to set up each time it runs. |
| `DqvMessageQueueMenu::menuDraw` | `0x02044344` | Empty; this menu draws nothing. |
| `DqvMessageQueueMenu::menuUpdate` | `0x02044348` | Each frame, moves on to the next queued message. |
| `DqvMessageQueueMenu::nextMessage` | `0x02044350` | When no message is showing, takes the next waiting message ID out of an eight slot queue and starts it; when the queue is empty the menu ends. |

### `src/main/menu/HoppingNumberDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `HoppingDigit::clear` | `0x020658c8` | Marks a hopping digit as unused. |
| `HoppingDigit::start` | `0x020658d0` | Starts one hopping digit at a position with the number to show and a delay before it starts to hop. |
| `HoppingDigit::update` | `0x020658ec` | Each frame, advances a digit's hop and sets its height from a fixed bounce table; the digit becomes free again at the end of the table. |
| `HoppingDigit::draw` | `0x02065920` | Draws one digit as an 8 by 8 sprite from the number picked for it, if it has started hopping. |
| `HoppingDigit::isFree` | `0x020659bc` | Tells whether this hopping digit is unused. |
| `HoppingNumberDisplay::HoppingNumberDisplay` | `0x020659d0` | Constructor for the hopping number display; nothing to do here. |
| `HoppingNumberDisplay::setup` | `0x020659e4` | Sets up the hopping number display with its ID, as a type 2 display, and clears all 40 digit slots. |
| `HoppingNumberDisplay::update` | `0x02065a04` | Each frame, advances every one of the 40 digits, which are drawn on the lower screen. |
| `HoppingNumberDisplay::execute` | `0x02065a20` | Empty; this display has no extra per frame work. |
| `HoppingNumberDisplay::draw` | `0x02065a24` | Turns the display on and, if it can be drawn, draws all 40 digits on the lower screen. |
| `HoppingNumberDisplay::getFreeDigit` | `0x02065a58` | Finds an unused digit slot among the 40 and returns it, or nothing when all are busy. |
| `HoppingNumberDisplay::startNumber` | `0x02065a84` | Shows a number as a row of hopping digits centred on a point (such as a damage or healing amount), each digit starting a little later than the one before it. |

### `src/main/menu/MaterielMenuDrawExtra.cpp`

| Function | Address | What it does |
|---|---|---|
| `drawFightStadiumLayout` | `0x02029fa4` | Draws the Fight Stadium (monster arena) screen frame, in the taller or shorter version depending on the flag. |
| `drawFightStadiumPanels` | `0x02029fc8` | Draws the Fight Stadium hand graphic, with the betting version or the plain one depending on the flag. |
| `drawMessageColumnSmall` | `0x02029fec` | Draws a list of small message lines one under another, 14 pixels apart, starting at the given position. |
| `drawFightStadiumEntry` | `0x0202a034` | Draws one monster's row in the Fight Stadium entry list: its name, its odds as a number with a decimal point and the finishing order. Does nothing for an empty entry. |
| `drawFightStadiumCursor` | `0x0202a0b4` | Draws the cursor next to the chosen Fight Stadium entry row. |
| `drawFightStadiumBetDigits` | `0x0202a0d0` | Draws the number of coins bet in the Fight Stadium, adding a leading blank digit when the flag is set and the amount is one digit. |
| `drawCenteredMessage` | `0x0202a138` | Draws a message centred in the given box, placing it halfway down the box height. |
| `drawJournalSlot` | `0x0202a164` | Draws one save slot row on the adventure log screen: slot number, hero's name, chapter, level, town and play time as hours and minutes, or an empty slot text when no name is stored. The flag picks the highlighted look. |
| `unkfunc_dqv_0202a274` | `0x0202a274` | Draws one quick save slot in the save/load list: the hero's name, the chapter marker (left out when there is no chapter), the level, and the play time split into hours and minutes. |
| `drawNameEditCharTable` | `0x0202a330` | Draws the grid of letters the player picks from on the name entry screen, six rows of eleven keys. The grid sits lower when the longer message entry layout is used. |
| `drawNameEditField` | `0x0202a374` | Draws the row of boxes for the name being typed: the letters entered so far, blank placeholders for the unfilled spots, and a blinking cursor under the current spot. The row is centred for the allowed name length. |
| `drawNameEditCommentField` | `0x0202a428` | Draws the longer free text entry (three lines of fifteen characters): the letters typed so far, placeholders for the rest, and the cursor at the current spot. |

### `src/main/menu/MaterielMenuOverlay.cpp`

| Function | Address | What it does |
|---|---|---|
| `loadMaterielMenuOverlay` | `0x02018d64` | Loads the overlay (a chunk of code and data swapped in on demand) for the chosen materiel menu, such as the casino or other town menus. Each menu number maps to its own overlay, and 0 loads nothing. |
| `unkfunc_dqv_02018e6c` | `0x02018e6c` | Loads one of three overlays (18, 19 or 20) into a second overlay slot, chosen by the number passed in. Which feature each belongs to is not identified. |
| `unkfunc_dqv_02018eac` | `0x02018eac` | Frees or unloads whatever overlay the second overlay slot currently holds. |
| `__sinit_0208b3e8` | `0x0208b3e8` | Start-up code the compiler generates; it seems to set up the two overlay slot objects in this file before the game runs. |

### `src/main/menu/MaterielMenu_NameEdit.cpp`

| Function | Address | What it does |
|---|---|---|
| `MaterielMenu_NameEdit::menuSetup` | `0x0202a4bc` | Sets the name entry menu up when it opens: clears its state, readies the touch pad with a cancel button and the on-screen keyboard, stores the game's language, and picks the longest name allowed (4 or 8 letters, depending on a game setting). |
| `MaterielMenu_NameEdit::setTownNameMode` | `0x0202a514` | Switches the name entry to town name mode, with a limit of 9 characters. |
| `MaterielMenu_NameEdit::setMessageMode` | `0x0202a528` | Switches the name entry to free message mode, with a limit of 45 characters. |
| `MaterielMenu_NameEdit::menuExecute` | `0x0202a53c` | Each frame, runs the on-screen keyboard's touch layout while the menu is open, using the longer message version in message mode. |
| `MaterielMenu_NameEdit::menuDraw` | `0x0202a564` | Draws the name entry screen: the letters typed so far, the prompt frame (large for messages, small for names), and the key grid, which is rebuilt only after something changed. Draws nothing while closed or while a town message is open. |
| `MaterielMenu_NameEdit::buildKeyLabels` | `0x0202a610` | Builds the labels for all 66 keys of the on-screen keyboard: letter keys get their text, and special keys (such as delete or confirm) keep their code. |
| `MaterielMenu_NameEdit::getPromptMessage` | `0x0202a670` | Returns the prompt text number for the current kind of entry: character name, town name or message. |
| `MaterielMenu_NameEdit::drawMessageInput` | `0x0202a69c` | Draws the message entry screen's top part: the typed text, its frame and the centred prompt above it. |
| `MaterielMenu_NameEdit::drawNameInput` | `0x0202a6e0` | Draws the name entry's top part: the typed name boxes with a cursor that blinks on a 30 frame cycle, the frame and the centred prompt. |
| `MaterielMenu_NameEdit::menuUpdate` | `0x0202a75c` | The name entry's update step each frame: closes when finished, moves from the start state to editing, and handles input while editing unless a town message is showing. |
| `MaterielMenu_NameEdit::unkfunc_dqv_0202a7a0` | `0x0202a7a0` | Handles input on the name entry keyboard. A press adds a letter or runs a special key, cancel deletes the last letter (or leaves the screen when empty), and direction moves turn into cursor moves on the key grid. A shoulder button jumps the cursor to the confirm key once something is typed. |
| `MaterielMenu_NameEdit::appendChar` | `0x0202a8a4` | Adds one letter to the end of the name being typed, up to the maximum. When the name becomes full, the cursor jumps to the confirm key. |
| `MaterielMenu_NameEdit::unkfunc_dqv_0202a8e4` | `0x0202a8e4` | Replaces the last typed letter with another (for example changing a letter to its small or accented form). If the name is full, the cursor jumps to the confirm key. |
| `MaterielMenu_NameEdit::deleteLastChar` | `0x0202a92c` | Removes the last typed letter from the name, if there is one. |
| `MaterielMenu_NameEdit::validateName` | `0x0202a954` | Checks the typed name before accepting it. All spaces clears it and returns no; a name caught by the bad word filter, or too wide to display for a character name, ends the entry as rejected; otherwise it returns yes when something is typed. |
| `MaterielMenu_NameEdit::onSpecialKey` | `0x0202a9fc` | Handles the keyboard's special keys: delete removes the last letter, confirm accepts the name if it passes the check, and two others change the last letter into a related form (seems to be the dakuten/small letter keys). |
| `MaterielMenu_NameEdit::finishNameEdit` | `0x0202aaa0` | Ends the name entry with a result (accepted, cancelled or rejected): tells the keyboard it is done, closes the menu and stores the result for the caller. |
| `MaterielMenu_NameEdit::clearName` | `0x0202aabc` | Empties the name being typed: fills every one of the 45 slots with a blank space and sets its length to zero. |
| `MaterielMenu_NameEdit::getNameUTF8` | `0x0202aaf4` | Turns the typed letters into one text string in the form the game stores, converting a few special circled symbols to the game's own icon characters. Returns the finished string. |
| `MaterielMenu_NameEdit::buildNameLabels` | `0x0202abc8` | Builds one text label per typed letter so the name boxes can be drawn. |
| `MaterielMenu_NameEdit::unpackCharCode` | `0x0202ac10` | Splits a packed letter code (up to four bytes) into its separate bytes in a text buffer and returns how many bytes it wrote. |
| `MaterielMenu_NameEdit::unkfunc_dqv_0202ac30` | `0x0202ac30` | Fills the name entry with an existing text, such as a name being edited: it reads the string letter by letter, handling multi byte letters, adds each, and resets the keyboard to its first page. |
| `MaterielMenu_NameEdit::unkfunc_dqv_0202ac90` | `0x0202ac90` | Adds one letter code to the end of the typed name and looks up which key on the keyboard it belongs to. |
| `MaterielMenu_NameEdit::unkfunc_dqv_0202acc0` | `0x0202acc0` | Returns the longest name allowed: 4 letters when a game setting (checked by another function, likely the language) is 1, otherwise 8. |

### `src/main/menu/MaterielMenu_SlotEnter.cpp`

| Function | Address | What it does |
|---|---|---|
| `MaterielMenu_SlotEnter::menuSetup` | `0x02029eb4` | Sets the slot machine entry menu up when it opens: turns it on and remembers the chosen machine. |
| `MaterielMenu_SlotEnter::setSlotType` | `0x02029ec4` | Sets which slot machine (and so which coin rate) the player is entering. |
| `MaterielMenu_SlotEnter::menuUpdate` | `0x02029ed0` | Each frame, just runs the entry step. |
| `MaterielMenu_SlotEnter::enableUpdate` | `0x02029ed8` | Runs the slot machine entry. It first asks, in a yes/no message, whether to play at the coin rate. On yes it closes the menus, locks the player's movement and starts the minigame with the chosen machine; on no it just closes. |
| `MaterielMenu_SlotEnter::unkfunc_dqv_02029f78` | `0x02029f78` | Returns how many coins one play of the chosen slot machine costs: 1, 10 or 100 depending on the machine number (machine 0 is 100). |
| `MaterielMenu_SlotEnter::menuDraw` | `0x02029f9c` | Empty (4 bytes, seems to do nothing): this menu draws nothing of its own. |
| `MaterielMenu_SlotEnter::menuExecute` | `0x02029fa0` | Empty (4 bytes, seems to do nothing): this menu has no input layout of its own. |

### `src/main/menu/MenuAPI.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuAPI::openMenuByIndex` | `0x020199cc` | Opens a menu by name from a table. It looks up the stored menu index, matches the name against a few known menus (town menu, message, yes/no, a poker bet screen and a test menu) and opens the match. |
| `MenuAPI::changeMenuModeNormal` | `0x02019a6c` | Closes all menus and asks the menu manager to switch to the normal menu display mode. |
| `MenuAPI::changeMenuModeExtra` | `0x02019a7c` | Closes all menus and asks the menu manager to switch to the extra menu display mode. |
| `MenuAPI::isMenuModeNormal` | `0x02019a8c` | Tells whether the menu display mode is the normal one. |
| `MenuAPI::isMenuModeExtra` | `0x02019a98` | Tells whether the menu display mode is the extra one. |
| `MenuAPI::setMenuEnable` | `0x02019aa4` | Turns the menus on or off through the menu manager. |
| `MenuAPI::openMenu` | `0x02019aac` | Closes all menus, remembers the given one as the current top menu and opens it. |
| `MenuAPI::closeMenu` | `0x02019ac4` | Closes the current top menu and forgets it. |
| `MenuAPI::isFinishMenu` | `0x02019adc` | Tells whether the current top menu is finished: true when there is none, or it ended with OK or cancel. |
| `MenuAPI::clearMenuAll` | `0x02019b04` | Closes every open menu and forgets the current top menu. |
| `MenuAPI::openTownMenu` | `0x02019b18` | Opens the town menu: a menu chosen by name if one was set, otherwise the normal town menu. |
| `MenuAPI::isTownMenuRoot` | `0x02019b38` | Tells whether the current top menu is the town menu. |
| `MenuAPI::openBattleMenu` | `0x02019b54` | Opens the battle command menu: readies the battle monster mask and the battle menu logic, then opens the menu. |
| `MenuAPI::openBattleMenuOv018` | `0x02019b74` | Opens the battle command menu used by overlay 18 after setting up its own helper object. |
| `MenuAPI::setBattleBackDrop` | `0x02019b8c` | Sets the background colour behind the battle screen. |
| `MenuAPI::openBattleStadiumAbort` | `0x02019b94` | Opens the stadium abort menu (the choice to give up a stadium battle) and sets it up. |
| `MenuAPI::closeBattleStadiumAbort` | `0x02019ba8` | Closes the stadium abort menu. |
| `MenuAPI::openMessage` | `0x02019bb8` | Opens the message window in talking style and adds a message to it, with a count value for the text. |
| `MenuAPI::openCommonMessage` | `0x02019bdc` | Opens the common message window in talking style, ready for text to be added. |
| `MenuAPI::addCommonMessage` | `0x02019bf0` | Adds a message to the common message window. |
| `MenuAPI::waitCommonMessage` | `0x02019c00` | Makes the common message window wait for a button press before going on. |
| `MenuAPI::clearCommonMessage` | `0x02019c10` | Clears the shared message window's wait-for-button state so the text moves on. |
| `MenuAPI::isWaitMessage` | `0x02019c20` | Tells whether the shared message window is currently waiting for the player to press a button. |
| `MenuAPI::isMessageWaitTrigger` | `0x02019c30` | Tells whether the message being shown has reached a point where it waits for the player's button press. |
| `MenuAPI::clearMessageWaitTriggerSE` | `0x02019c40` | Clears the message's wait for a button press and lets the text carry on, with the usual sound effect. |
| `MenuAPI::clearMessageWaitTriggerNOSE` | `0x02019c50` | Clears the message's wait for a button press and lets the text carry on, without playing the sound effect. |
| `MenuAPI::openEncountMessage` | `0x02019c60` | Opens the message window in its monster encounter form, and, outside the fight stadium, also opens the battle message history list in its encounter mode. |
| `MenuAPI::openBattleMessage` | `0x02019c90` | Opens the message window in its battle form. Outside the fight stadium it also opens the battle message history list (in battle mode) and reopens the stadium abort menu if that was already open. |
| `MenuAPI::addMessage` | `0x02019cd8` | Adds a message to the shared message window, which waits for a button press after it. |
| `MenuAPI::addMessageSerial` | `0x02019ce8` | Adds a message to the shared message window as part of a serial run of messages (seems to be one shown straight after another). |
| `MenuAPI::catMessage` | `0x02019cf8` | Appends a message to the shared message window without making it wait for a button press. |
| `MenuAPI::shakeMessage` | `0x02019d08` | Makes the message window shake once, restarting its shake counter. |
| `MenuAPI::setMessageCursor` | `0x02019d2c` | Turns the message window's little arrow cursors (shown between and at the end of messages) on or off together. |
| `MenuAPI::openMessageWindowMenu` | `0x02019d48` | Opens the shared message window in its form used while a menu is on screen. |
| `MenuAPI::isFinishMessageWindow` | `0x02019d58` | Tells whether the shared message window has been closed by the player, either by confirming or by cancelling. |
| `MenuAPI::isFinishMessage` | `0x02019d74` | Tells whether the message currently in the window has finished being shown. |
| `MenuAPI::isEndMessage` | `0x02019d84` | Tells whether the message window has reached the end of everything queued for it. |
| `MenuAPI::suspendMessageKeyInput` | `0x02019d94` | Turns on or off the message window ignoring the player's button input. |

### `src/main/menu/MenuArrowDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuArrowDisplay::MenuArrowDisplay` | `0x020647e4` | Creates the menu arrow display object (the little arrows that show a list can scroll); does nothing else. |
| `MenuArrowDisplay::setup` | `0x020647f8` | Sets up the arrow display with its ID, empties its list of arrows, restarts the blink and bobbing animation and sets its type. |
| `MenuArrowDisplay::update` | `0x0206481c` | Each frame, forgets the arrows added last frame and advances the arrow animation, so menus must re-add their arrows every frame. |
| `MenuArrowDisplay::execute` | `0x0206482c` | Empty placeholder for the execute step; the arrow display does nothing there. |
| `MenuArrowDisplay::draw` | `0x02064830` | Draws every arrow added this frame as a sprite on the lower screen, choosing the picture and flip for each kind (up, down, left, right, a bobbing one and others). Arrows marked to blink are hidden off screen during half of each blink cycle. |
| `MenuArrowDisplay::getAnimCharName` | `0x02064950` | Gives the sprite picture number for the current step of the bobbing arrow animation. |
| `MenuArrowDisplay::updateAnim` | `0x02064968` | Advances the bobbing arrow animation: waits the set number of frames on each step, then moves to the next step and wraps back to the start at the end of the list. |
| `MenuArrowDisplay::addArrow` | `0x020649b4` | Adds one arrow to be drawn this frame, with its position, kind and blink flag, and switches the display on. |
| `MenuArrowDisplay::resetBlink` | `0x020649f0` | Restarts the arrow blink so the arrows show fully again. |

### `src/main/menu/MenuBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `menu::MenuBase::MenuBase` | `0x02067c00` | Creates a menu and sets it up in its starting state. |
| `menu::MenuBase::menuBaseSetup` | `0x02067c14` | Puts a menu into its starting state: frame counter at zero, redraw wanted, active, no exit code yet, runs its own setup and unlocks it. |
| `menu::MenuBase::menuSetup` | `0x02067c34` | Empty setup step that each menu type overrides with its own startup work. |
| `menu::MenuBase::menuBaseExecute` | `0x02067c38` | The menu's per frame execute step: applies any requested lock change, then runs the menu type's own execute step. |
| `menu::MenuBase::menuExecute` | `0x02067c4c` | Empty execute step that each menu type overrides. |
| `menu::MenuBase::menuBaseDraw` | `0x02067c50` | Draws the menu through its own draw step and then clears the redraw request. |
| `menu::MenuBase::menuDraw` | `0x02067c60` | Empty draw step that each menu type overrides to draw itself. |
| `menu::MenuBase::menuBaseUpdate` | `0x02067c64` | The menu's per frame update step: unless the menu is locked, runs its own update and counts one more frame. |
| `menu::MenuBase::menuUpdate` | `0x02067c7c` | Empty update step that each menu type overrides. |
| `menu::MenuBase::open` | `0x02067c80` | Opens the menu by adding it to the menu manager's list of menus that run. |
| `menu::MenuBase::close` | `0x02067c88` | Closes the menu by removing it from the menu manager, then runs the menu type's own close step. |
| `menu::MenuBase::isOpen` | `0x02067c9c` | Tells whether this menu is currently open in the menu manager. |

### `src/main/menu/MenuBg.cpp`

| Function | Address | What it does |
|---|---|---|
| `initMenuBg` | `0x02063414` | Sets up the menu background layers: the colour backdrop, the window frame layer and the icon layer. |
| `updateMenuBg` | `0x0206343c` | Empty per frame update for the menu background. |
| `executeMenuBg` | `0x02063440` | Each frame, advances the menu backdrop's colour fade. |
| `transferMenuBg` | `0x02063450` | Copies the menu background onto the screen layers, one half of the screen each frame. It sends the window frame tiles to video memory, merges the window's tile map into the text layer where it is free, sends the backdrop tile map and updates the icons. It runs for two frames after a request. |
| `requestMenuBgTransfer` | `0x02063568` | Asks for the menu background to be sent to the screen over the next two frames. |
| `MenuBackBg::init` | `0x02063574` | Sets up the menu backdrop with an empty tile map and a fade that is already finished, switched off. |
| `MenuBackBg::getScreenBuffer` | `0x020635a8` | Gives the backdrop's tile map. |
| `MenuBackBg::startFade` | `0x020635ac` | Starts the backdrop fading to a target colour over a number of frames, and switches the fade on. |
| `MenuBackBg::update` | `0x020635d4` | Moves the backdrop colour a step toward its target (or jumps to it when the time is up), writes the colour into the background palette and refills the backdrop's tile map areas with that colour. |
| `MenuWindowBg::init` | `0x020636e0` | Sets up the menu window frame layer with empty tile and tile map buffers. |
| `MenuWindowBg::getCharBuffer` | `0x02063708` | Gives the window frame layer's tile picture buffer. |
| `MenuWindowBg::getScreenBuffer` | `0x0206370c` | Gives the window frame layer's tile map buffer. |
| `MenuIconSlot::init` | `0x02063710` | Sets up one icon slot with its position in video memory, no icon loaded and an idle state. |
| `MenuIconSlot::setKey` | `0x02063720` | Records which icon this slot holds. |
| `MenuIconSlot::getKey` | `0x02063724` | Gives which icon this slot holds. |
| `MenuIconSlot::setState` | `0x02063728` | Sets the slot's state. |
| `MenuIconSlot::getState` | `0x0206372c` | Gives the slot's state. |
| `MenuIconSlot::getOffset` | `0x02063730` | Gives where this slot sits in the icon picture area. |
| `MenuIconRequest::set` | `0x02063734` | Records a request to draw a menu icon at a position and size, with its type and index, and marks it active. |
| `MenuIconBg::MenuIconBg` | `0x02063754` | Creates the menu icon layer in its switched off state. |
| `MenuIconBg::init` | `0x0206375c` | Sets up the menu icon layer. When it is enabled, it empties its tile map, prepares 28 icon slots spaced along the picture area, loads the icon colours and clears the request count. |
| `MenuIconBg::loadPalettes` | `0x020637ac` | Loads the colours the menu icons use into the background palette: one set for item icons and one for character icons. |
| `MenuIconBg::clearScreen` | `0x020637f8` | Wipes the icon layer of the menu background so no icons remain on screen. |
| `MenuIconBg::loadIcon` | `0x02063804` | Gets an icon ready for a menu and returns its slot number. It reuses the slot if the icon is already loaded or cached, otherwise it takes a free or oldest cached slot and queues the picture to be copied into video memory. Returns -1 when no slot is available. |
| `MenuIconBg::findSlot` | `0x020638ac` | Looks for the slot that already holds the icon with the given key and marks it as in use this frame. Returns -1 if it is not loaded. |
| `MenuIconBg::findSameIconSlot` | `0x020638e8` | Looks for a slot holding the same picture as the key (same icon type and same number within the 1000 block, ignoring the rest of the ID) and marks it in use. Returns -1 if none. |
| `MenuIconBg::findFreeSlot` | `0x02063960` | Finds the first icon slot that is completely unused and returns its number, or -1 if all 28 are taken. |
| `MenuIconBg::findCachedSlot` | `0x02063988` | Finds the slot that holds the given icon from an earlier frame (cached but not in use) so it can be reused without copying again. Returns -1 if none. |
| `MenuIconBg::findReusableSlot` | `0x020639bc` | Picks which cached icon slot to throw out when space is needed: the cached one with the highest age-like value (seems to be how long it has been unused). Returns -1 if no slot is cached. |
| `MenuIconBg::drawIcon` | `0x020639f8` | Draws one menu icon onto the icon layer at a position and size (in pixels): loads it into a slot, then fills the tile map with its tiles. Does nothing for an invalid icon, when icons are off, or when the spot is above the layer. |
| `MenuIconBg::requestIcon` | `0x02063aac` | Queues an icon to be drawn later this frame, remembering its position, size, type and number. |
| `MenuIconBg::drawRequests` | `0x02063ae4` | Draws all queued icons. Three icon types go first (so they get slots before the rest), then every remaining request, clearing each as it is drawn. |
| `MenuIconBg::drawRequestsOfType` | `0x02063b50` | Draws only the queued icon requests of one icon type, and marks each as done. |
| `MenuIconBg::flush` | `0x02063ba4` | Finishes the icon layer for the frame: draws the queued icons, on the first frame sends the whole tile map to video memory, turns icons used this frame into cached ones, and empties the request queue. |
| `__sinit_0208d128` | `0x0208d128` | Start-up code of the menu background file that builds its global menu background object before the game begins; the details were not identified. |

### `src/main/menu/MenuBgDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `setupMenuBgDraw` | `0x02061bd8` | Gets the menu's drawing layers ready: remembers the window, back and icon layers, and if drawing is enabled, clears them to blank tiles, empties the icon layer and resets the menu's moving parts. |
| `setMenuDrawOffset` | `0x02061c5c` | Sets the origin that the following menu parts are drawn relative to. |
| `fillMenuBackRect` | `0x02061c68` | Fills a rectangle on the menu's back layer with a colour palette. Positions and sizes are given in pixels and turned into 8 pixel tiles. |
| `drawMenuWindowBack` | `0x02061cb0` | Draws the plain background of a menu window (the area behind text) at a pixel position and size, if menu drawing is on. |
| `drawMenuWindowBorder` | `0x02061cf8` | Draws the border of a menu window at a pixel position and size on the window layer, if menu drawing is on. |
| `drawMenuObjFrame` | `0x02061d40` | Adds a window frame made of sprites to the menu. The flag chooses a rounded see-through frame or a normal one. |
| `drawMenuItemFrame` | `0x02061d84` | Adds a sprite frame around a menu item. The flag chooses between two frame styles, and the priority sets what draws on top. |
| `drawMenuIcon` | `0x02061db8` | Asks for an icon to be drawn in the menu at a pixel position, but only when icon drawing is available. |
| `drawMenuSystemTiles` | `0x02061df8` | Paints a rectangle of the menu with a built-in window tile (such as a frame piece), repeated over the area with a chosen palette and flip. |
| `drawMenuText` | `0x02061e98` | Draws a piece of menu text in a box. It turns a message ID or a raw string into text, lays it out (wrapping or splitting long lines if needed), aligns it left, centre or right, and draws it on the window layer. Returns where the text ends on the x axis. |
| `drawMenuNumber` | `0x02062244` | Draws a number in a menu box by turning it into text with the game's wide digits and drawing it like other menu text. |
| `drawMenuHpGauge` | `0x020622d8` | Draws a bar gauge in a menu (such as an HP bar) from a percentage. The bar is 48 pixels long, drawn with the end caps and filled tiles, and changes colour when low (under 25 percent). |
| `setNamePlateText` | `0x020623f8` | Sets the text shown in one of the menu's small name plates, inside its frame. Returns the result of the framed text setup. |
| `showNamePlate` | `0x0206241c` | Shows a name plate at a position with a draw priority, picking one of two colour palettes from the flag. |
| `showHoppingNumber` | `0x02062460` | Starts a bouncing number effect at a position (for example a number that pops up), with a delay before it begins. |
| `setMenuPaletteColor` | `0x02062480` | Changes one colour of menu palette 15 to a given red, green and blue value. |

### `src/main/menu/MenuCommonDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `drawMenuFrame` | `0x0201b0f8` | Draws a standard menu frame at a position and size, with an optional dividing line at the given height when it is above 0. |
| `drawMenuFrameLine` | `0x0201b128` | Draws a horizontal dividing line inside a menu frame at a given position and width. |
| `drawPartyStatusWindows` | `0x0201b158` | Draws the status windows for the whole party in a row, one 64 pixel wide frame per member, then restores the earlier party access mode. |
| `getHpTextColorIndex` | `0x0201b1a4` | Returns which text colour a party member's numbers should use: 2 for one status state, 1 for another (seems to be dead or badly hurt), 0 for normal. |
| `drawMoneyWindow` | `0x0201b1cc` | Draws the money window: gold by default, or casino coins or another currency by kind. It shows 0 in certain story states, and at -1,-1 uses the standard spot. |
| `drawCharaStatusWindow` | `0x0201b2a8` | Draws a party member's status window: name, HP, MP, attack, defence and level (or status condition name if any), with colour by health, in one of two layouts. |
| `drawFaceIcon` | `0x0201b3c8` | Draws a face icon at a position. |
| `drawMemberFace` | `0x0201b3e4` | Draws a party member's face at a position, with special faces for a few special cases, and little status labels (such as for dead or poisoned states) beside it. |
| `drawMemberPage` | `0x0201b4d4` | Draws the main page of a member's status screen: name, class, HP, MP, level, face and frame. It works for a normal party member or for a stored member from the wagon or tavern (the special value 999). |
| `drawMemberStats` | `0x0201b6b4` | Draws a member's list of stats (strength, agility and the rest, plus attack and defence), one per row, in a frame. Works for party members and for stored members (999). |
| `drawStatusEquipment` | `0x0201b7dc` | Draws the equipment page of the status screen: worn items, extra items, and for the full page also experience and gold in side frames. Adjusts the layout when there are many items. |
| `drawStatusSpellList` | `0x0201ba48` | Draws the spell and ability list of a member in two columns, for either battle or town use, under a title and in a frame. It restores the earlier action mode afterwards. |
| `drawPartyMoney` | `0x0201bbb4` | Draws the party summary page: casino coins, gold and other currency, plus play time as hours and minutes, in a frame with a divider. |
| `drawPartyHpMpSummary` | `0x0201bcc8` | Draws the HP and MP summary for the whole party, four members per row, with extra rows when the party is bigger than four, each in frames. |
| `drawPartyAttackDefence` | `0x0201be24` | Draws the attack, defence and level summary for the whole party, four per row, with extra rows for larger parties, each in frames. |
| `drawMemberItems` | `0x0201bfbc` | Draws a member's carried items in two columns, marking the equipped ones, inside a frame. |
| `drawMemberAbilities` | `0x0201c084` | Draws a member's list of abilities in three columns inside a frame. Works for party members and stored members (999). |
| `drawPartyMemberWindow` | `0x0201c188` | Draws one party member's small status box (name, HP, MP, level or condition) at a slot position in the party row. |
| `drawMemberHpMpSummary` | `0x0201c218` | Draws one member's HP and MP numbers with their maximums at a position. |
| `drawMemberAttackDefenceSummary` | `0x0201c29c` | Draws one member's attack and defence numbers with their labels at a position. |
| `drawMemberLevelSummary` | `0x0201c300` | Draws one member's level, or their status condition name if they have one, at a column position. |

### `src/main/menu/MenuDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuDisplay::MenuDisplay` | `0x020646b4` | Constructor of a menu display part (a small thing the menu draws): sets it to the empty state. |
| `MenuDisplay::reset` | `0x020646c8` | Resets a menu display part: turns it off and clears its key. |
| `MenuDisplay::updateMove` | `0x020646dc` | Moves a menu display part one step toward its target position during a slide; it lands exactly on the target when the move count runs out. |
| `MenuDisplay::isDrawable` | `0x02064730` | Tells whether the menu display part can be drawn now: it must be enabled and have the screen it needs (top, bottom or both) available. |
| `MenuDisplay::setType` | `0x0206477c` | Sets which screen the menu display part belongs to (none, top, bottom or both). |
| `MenuDisplay::setEnable` | `0x02064780` | Turns the menu display part on or off. |
| `MenuDisplay::setPosition` | `0x0206478c` | Sets the position of the menu display part. |
| `MenuDisplay::setSize` | `0x02064794` | Sets the size of the menu display part. |
| `MenuDisplay::setKey` | `0x0206479c` | Sets the key (an ID tag) of the menu display part. |
| `MenuDisplay::isKey` | `0x020647a0` | Returns 1 if the menu display part has the given key, otherwise 0. |

### `src/main/menu/MenuDisplayManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `setupMenuDisplays` | `0x02063c00` | Sets up the menu's on-screen pieces when the menu system starts: the message window, yes/no window, frames, face picture, icons, sprite, four text boxes, window frames, cursor arrow and hopping numbers, each given its starting id or tile slot. |
| `disableMenuDisplays` | `0x02063cdc` | Switches off every menu piece (message, yes/no, frames, face, icons, text boxes, arrow and so on) so nothing is drawn until a menu asks for it again. |
| `updateMenuDisplays` | `0x02063d94` | Each frame, runs the update step of every menu piece against the top and bottom screen sprite lists. |
| `executeMenuDisplays` | `0x02063e98` | Each frame, runs the logic step of every menu piece (message, yes/no, face, icons, text boxes, frames, arrow, hopping numbers) against the top and bottom screen sprite lists. |
| `drawMenuDisplays` | `0x02063f9c` | Draws every menu piece onto the two screens' sprite lists in a fixed order, then moves them toward their target spots and switches them all off, so a piece only shows if a menu asked for it again this frame. |
| `moveMenuDisplays` | `0x020640b8` | Moves every menu piece one step toward the spot it was told to slide to. |
| `resetMenuDisplays` | `0x02064154` | Hides and clears most menu pieces (face, icons, sprite, frames, text boxes, window frames, arrow, hopping numbers); the message and yes/no windows are left alone. |
| `__sinit_0208d138` | `0x0208d138` | Start-up code that builds the global menu pieces object before the game runs; compiler generated. |

### `src/main/menu/MenuDummyDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuDummyDisplay::MenuDummyDisplay` | `0x020647b0` | Constructor for the empty placeholder menu piece; does nothing. |
| `MenuDummyDisplay::setup` | `0x020647c4` | Gives the placeholder menu piece its id, hides it and marks it as drawn on the top screen. |
| `MenuDummyDisplay::update` | `0x020647d8` | Update step of the placeholder piece; does nothing. |
| `MenuDummyDisplay::execute` | `0x020647dc` | Logic step of the placeholder piece; does nothing. |
| `MenuDummyDisplay::draw` | `0x020647e0` | Draw step of the placeholder piece; does nothing. |

### `src/main/menu/MenuFaceDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuFaceDisplay::MenuFaceDisplay` | `0x020649fc` | Constructor for the face picture menu piece; does nothing by itself. |
| `MenuFaceDisplay::setup` | `0x02064a10` | Prepares the face picture piece with its id, as a full face, hidden, and marked as drawn on the bottom screen. |
| `MenuFaceDisplay::update` | `0x02064a28` | Update step of the face picture; does nothing. |
| `MenuFaceDisplay::execute` | `0x02064a2c` | Logic step of the face picture; does nothing. |
| `MenuFaceDisplay::draw` | `0x02064a30` | Draws the face picture on the bottom screen from small sprite pieces: either the whole portrait (four pieces), one 16 by 16 piece, or the looping loading animation, depending on its mode. Does nothing when the piece sits on the top screen. |
| `MenuFaceDisplay::drawPart` | `0x02064bc8` | Draws one 16 by 16 piece of the face picture at an offset, picking which piece of the portrait's tile data to use; used by the loading animation. |
| `MenuFaceDisplay::setPriority` | `0x02064c60` | Sets the face picture's drawing priority (which sprites it covers). |
| `MenuFaceDisplay::loadFace` | `0x02064c64` | Loads a character portrait by number into the face picture and sets it to show the whole face; one special portrait number is swapped for portrait 8. |
| `MenuFaceDisplay::loadLoadingAnim` | `0x02064c80` | Loads the loading animation icon into the face picture piece and sets it to play that animation. |
| `MenuFaceDisplay::loadIcon` | `0x02064c94` | Copies an icon's picture data and colours into video memory for the face picture, unless that icon is already loaded; an index of minus one just hides the piece. |

### `src/main/menu/MenuFrameDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuFrameDisplay::MenuFrameDisplay` | `0x020641dc` | Constructor for the frame piece (used for window borders): starts with no queued frames and is marked as drawn on the bottom screen. |
| `MenuFrameDisplay::setup` | `0x02064204` | Gives the frame piece its id and empties its queue of frames. |
| `MenuFrameDisplay::update` | `0x02064214` | Each frame, empties the queue of frames so menus have to add them again. |
| `MenuFrameDisplay::execute` | `0x02064220` | Logic step of the frame piece; does nothing. |
| `MenuFrameDisplay::draw` | `0x02064224` | Turns the frame piece on and, if it may be drawn, draws every frame queued this frame, then empties the queue. |
| `MenuFrameDisplay::addFrame` | `0x02064270` | Queues a plain window frame at a position and size, with a see-through look. |
| `MenuFrameDisplay::addRoundedFrame` | `0x02064290` | Queues a window frame with rounded corners at a position and size, with a see-through look. |
| `MenuFrameDisplay::addOpaqueFrame` | `0x020642b0` | Queues a plain window frame at a position and size that is solid (not see-through). |
| `MenuFrameRequest::draw` | `0x020642d0` | Draws one queued frame tile as a sprite on the top or bottom screen, depending on whether its position is in the first or second 192 pixel screen. |

### `src/main/menu/MenuFrameQueue.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuFrameDisplay::addFrameSprites` | `0x0206434c` | Picks the biggest sprite size that fits the requested frame and queues it, so a window frame is built from as few big sprites as possible. Uses a default colour set when none is given. |
| `MenuFrameDisplay::addFrameCells` | `0x0206454c` | Splits a frame into a grid of sprites of the chosen size and queues each one, using corner pictures (flipped as needed) for rounded frames and the edge picture elsewhere. Overlapping edge cells are shifted back so the frame fits exactly. |

### `src/main/menu/MenuIconData.cpp`

| Function | Address | What it does |
|---|---|---|
| `loadMenuIconFiles` | `0x02063250` | Loads the menu icon files at start-up: command icons, item icons, character icons, face portraits, and the wireless and loading icons; item icons start as the normal set. |
| `setItemIconType` | `0x020632ec` | Switches which item icon file is in memory (the normal one or the alternate set) and reloads its colours, only when the choice actually changes. |
| `getMenuIconData` | `0x0206333c` | Returns the picture data of one icon, given its kind (item, character, command, face, wireless, loading) and number; asking for the item kinds first switches to the right item icon set. Index 9999 asks for the set's colours. |
| `MsgPackCache::~MsgPackCache` | `0x02063404` | Destructor of the icon data cache object; compiler generated, nothing is cleaned up by hand. |
| `__sinit_0208d05c` | `0x0208d05c` | Start-up code that builds the global icon data caches before the game runs; compiler generated. |

### `src/main/menu/MenuIconDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuIconDisplay::MenuIconDisplay` | `0x02064d20` | Constructor for the icon piece (four character face icons); does nothing by itself. |
| `MenuIconDisplay::setup` | `0x02064d34` | Prepares the icon piece with its id, hides it, marks it as drawn on the top screen, and clears all four icon slots (position and which face). |
| `MenuIconDisplay::update` | `0x02064d5c` | Update step of the icon piece; does nothing. |
| `MenuIconDisplay::execute` | `0x02064d60` | Logic step of the icon piece; does nothing. |
| `MenuIconDisplay::draw` | `0x02064d64` | Draws each of the four face icons that were switched on this frame, then switches them all off so they must be asked for again next frame. |
| `MenuIconDisplay::drawIcon` | `0x02064ddc` | Draws one face icon on the screen as six sprite pieces of different sizes, using the tile area set aside for that icon slot. |
| `MenuIconDisplay::loadIcon` | `0x02064ed8` | Loads a character face into one of the four icon slots: sets its start position, sends its picture tiles to video memory piece by piece, and loads the face colours. A face number of minus one clears the slot, and one special face is swapped for face 8. |
| `MenuIconDisplay::setIconPosition` | `0x02065060` | Sets where one of the four face icons will be drawn. |
| `MenuIconDisplay::setIconVisible` | `0x0206506c` | Turns one of the four face icons on or off for drawing. |
| `MenuIconDisplay::transferIconTiles` | `0x02065074` | Queues a copy of a block of icon picture tiles into the right spot in video memory. |

### `src/main/menu/MenuInstances.cpp`

| Function | Address | What it does |
|---|---|---|
| `menu::MenuBase::menuClose` | `0x0201a874` | Base menu close step; an empty placeholder that does nothing. |
| `CommonMenu_APITEST::menuUpdate` | `0x0201a878` | Update step of the test menu; empty placeholder that does nothing. |
| `CommonMenu_APITEST::menuDraw` | `0x0201a87c` | Draw step of the test menu; empty placeholder that does nothing. |
| `CommonMenu_APITEST::menuExecute` | `0x0201a880` | Execute step of the test menu; empty placeholder that does nothing. |
| `CommonMenu_APITEST::menuSetup` | `0x0201a884` | Setup step of the test menu; empty placeholder that does nothing. |
| `__sinit_0208b4a0` | `0x0208b4a0` | Start-up code that builds the global menu objects (test menu, yes/no menu, town message menu, message queue menu) before the game runs; compiler generated. |

### `src/main/menu/MenuItem.cpp`

| Function | Address | What it does |
|---|---|---|
| `setMenuItemPosition` | `0x02067ca4` | Sets the position of one menu item. |
| `menu::MenuItem::setup` | `0x02067cac` | Prepares a menu item list: no items yet, nothing chosen, default settings, and the touch, pad (cursor) and cancel options set from the kind of menu it is (touch only, touch and pad, with or without cancel). |
| `menu::MenuItem::drawActive` | `0x02067d14` | Works out where the cursor arrow goes for the currently chosen item (above, below, left or right of it depending on the cursor kind) and queues the arrow, when the menu can be used with the pad. |
| `menu::MenuItem::setMenuItem` | `0x02067e0c` | Hands the menu item list its table of items, its size and how many there are. |
| `menu::MenuItem::setBaseXY` | `0x02067e20` | Sets the screen offset that all items in this list are placed relative to. |
| `menu::MenuItem::execInput` | `0x02067e28` | The per frame input step of a menu's list of choices. It reads the buttons (or touch) to work out what the player did, remembers the previous result, resets the blinking cursor arrow when the cursor moved, and plays the confirm sound when a choice is newly picked. Returns the result. |
| `menu::MenuItem::unkfunc_02051b60` | `0x02067f0c` | When the list is touch driven, draws a highlight frame on the touch screen around the chosen item and, in a rotating pattern, around every fourth one so the touchable items seem to flash. |
| `menu::MenuItem::unkfunc_02051be0` | `0x02067f8c` | Empty placeholder check that always answers no; its purpose was not identified. |
| `menu::MenuItem::unkfunc_02051be4` | `0x02067f90` | Empty placeholder check that always answers no; its purpose was not identified. |
| `menu::MenuItem::check11_PAD_DirectButton` | `0x02067f94` | If direct buttons are enabled for this menu, turns a press of A, B, X or Y into its own result code, so the menu can react to a face button without moving the cursor. Returns whether one was pressed. |
| `menu::MenuItem::check20_PAD_CancelButton` | `0x02068008` | If cancelling is allowed, turns a press of B into a cancel result and a press of Y into a stronger "cancel all" result. Returns whether one was pressed. |
| `menu::MenuItem::check30_PAD_Noactive` | `0x0206804c` | Handles the case where no item is chosen yet: any directional or button press puts the cursor on the first item. When an item is already chosen, it just works out the cursor's column and row for the move checks that follow. |
| `menu::MenuItem::check40_PAD_OkButton` | `0x02068090` | Checks for A or X on the chosen item and, if that item can be confirmed, sets the OK result. Returns whether the press was used. |
| `menu::MenuItem::check50_PAD_UP` | `0x020680ec` | Moves the cursor up in a grid of items (older style). It steps up one row, wraps to the previous column at the top, skips empty cells, and reports a plain "up" result when it runs past the edge so the caller can react. |
| `menu::MenuItem::check60_PAD_DOWN` | `0x02068178` | Moves the cursor down in a grid of items (older style). It steps down one row, wraps to the next column at the bottom, skips empty cells, and reports a plain "down" result at the edge. |
| `menu::MenuItem::check70_PAD_LEFT` | `0x02068208` | Moves the cursor one item to the left (older style). At the first item, or in a one column list, it reports a "left" result instead so the caller can switch page or tab. |
| `menu::MenuItem::check80_PAD_RIGHT` | `0x0206827c` | Moves the cursor one item to the right (older style). At the last item, or in a one column list, it reports a "right" result instead so the caller can switch page or tab. |
| `menu::MenuItem::check50_NEW_PAD_UP` | `0x020682f0` | Moves the cursor up one row in a grid of items (newer style). Above the top row it reports an "up" result, though with edge looping on it only does so on a fresh press. |
| `menu::MenuItem::check60_NEW_PAD_DOWN` | `0x02068374` | Moves the cursor down one row in a grid of items (newer style). Past the last row or last item it reports a "down" result, though with edge looping on it only does so on a fresh press. |
| `menu::MenuItem::check70_NEW_PAD_LEFT` | `0x02068404` | Moves the cursor one item to the left (newer style). At the left column it reports a "left" result instead of wrapping. |
| `menu::MenuItem::check80_NEW_PAD_RIGHT` | `0x0206846c` | Moves the cursor one item to the right (newer style). At the right column or the last item it reports a "right" result instead of wrapping. |

### `src/main/menu/MenuManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuManager::setup` | `0x020684dc` | Sets up the menu manager at start-up: prepares its two menu sets (normal and extra), picks the normal one, and turns menus on with a redraw requested. |
| `MenuManager::setMenuDisplay` | `0x02068510` | Switches the menu screens to a display mode (off, normal or extra). The normal and off modes use the double 3D screen layout, while the extra mode shows a captured picture of the screen behind; it also clears all open menus and the debug text. |
| `MenuManager::requestMenuMode` | `0x02068584` | Asks for a different menu display mode. If it differs from the current one, it records the request and starts by switching to the off mode, so the real change happens a few frames later in the main update. |
| `MenuManager::isMenuMode` | `0x020685a0` | Returns whether the menu display is currently in the given mode. |
| `MenuManager::isRequesting` | `0x020685b4` | Returns whether a change of menu display mode has been requested but has not finished yet. |
| `MenuManager::execute` | `0x020685cc` | The menu manager's main update, run every frame. It applies a pending on/off change, carries out a requested display mode change after a short delay, runs the open menus, redraws them onto the menu background when something changed, and records how long drawing and updating took. |
| `MenuManager::addMenu` | `0x02068690` | Opens a menu: adds it to the current menu set and marks it active. |
| `MenuManager::deleteMenu` | `0x020686a8` | Closes one menu by removing it from the current menu set. |
| `MenuManager::clearMenuAll` | `0x020686bc` | Closes every open menu in the current menu set. |
| `MenuManager::isOpenMenu` | `0x020686cc` | Returns whether the given menu is currently open in the current menu set. |
| `MenuManager::getUpdateTime` | `0x020686e0` | Returns a stored value that other menu code reads to know whether it should update this frame (used for the touch highlight); seems to be an update timing flag. |
| `MenuManager::setMenuEnable` | `0x020686ec` | Turns the whole menu layer on or off on the next update, and asks for a redraw. |
| `MenuManager::isExtraMenu` | `0x020686fc` | Returns whether the extra menu set (the one used for the captured screen mode) is the current one. |

### `src/main/menu/MenuMsgSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `initMenuMsgSystem` | `0x02061bd0` | Starts the menu text system by calling the general message system start-up. |

### `src/main/menu/MenuPartsDraw.cpp`

| Function | Address | What it does |
|---|---|---|
| `wrapMenuText` | `0x020627f8` | Breaks a piece of text into lines for a menu window. It measures each character, breaks at spaces and hyphens when the line is too wide, handles the special codes for line breaks and page breaks, and adds a page marker after the maximum number of lines. The result goes into the output buffer. |
| `drawMenuPartsPlain` | `0x0206297c` | Draws a list of menu parts at the default position and colour. |
| `drawMenuPartsAt` | `0x02062990` | Draws a list of menu parts shifted by the given x and y position. |
| `drawMenuPartsColored` | `0x020629a4` | Draws a list of menu parts at the default position using the given text colour. |
| `drawMenuParts` | `0x020629b4` | Draws every part in a menu layout list, one after another, until the end marker. It first resets the running text position that some parts use to follow the previous text. |
| `drawMenuPartAt` | `0x020629f0` | Draws a single menu part shifted by the given x and y position. |
| `drawMenuPart` | `0x02062a04` | Draws one piece of a menu layout, chosen by its type: window backgrounds and borders, tiled background pieces, face pictures, icons, texts (left, centred or right aligned, in two sizes), numbers, the HP gauge, object frames, scroll arrows, lines and filled boxes. Values to show are looked up from the caller's parameter list. |
| `MenuPartsEntry::getValue` | `0x02063218` | Looks up the value this menu part should show from the caller's parameter list, using the part's own index; returns -1 if there is no list. |
| `MenuPartsEntry::getPalette` | `0x0206322c` | Returns the palette number packed in the menu part's attribute bits. |
| `MenuPartsEntry::getTextColor` | `0x02063238` | Returns the text colour number packed in the menu part's attribute bits. |
| `MenuPartsEntry::getIconSlot` | `0x02063244` | Returns the icon slot number packed in the low bits of the menu part's attribute. |

### `src/main/menu/MenuSpriteDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuSpriteDisplay::MenuSpriteDisplay` | `0x02065af0` | Constructor for a menu sprite display; it does nothing extra here. |
| `MenuSpriteDisplay::setup` | `0x02065b04` | Sets up a menu sprite display with its id, clears it and gives it the sprite type used on the touch screen. |
| `MenuSpriteDisplay::update` | `0x02065b18` | Each frame, forgets the sprites added last frame by resetting the count to zero. |
| `MenuSpriteDisplay::execute` | `0x02065b20` | Empty step; the sprite display has nothing to do here each frame. |
| `MenuSpriteDisplay::draw` | `0x02065b24` | Draws the collected menu sprites on the touch screen (the lower one) as 32 by 32 pixel sprites at their saved positions, when the display is allowed to draw. |

### `src/main/menu/MenuSubManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuSubManager::setup` | `0x02068718` | Prepares a menu set by emptying all eight menu slots and marking it as needing a redraw. |
| `MenuSubManager::execute` | `0x02068730` | Runs the update step of each open menu in the set, and marks the set for a redraw if any menu asks for one. |
| `MenuSubManager::draw` | `0x02068758` | Draws each open menu in the set at the given offset. |
| `MenuSubManager::update` | `0x02068780` | Finishes the frame for the menu set: lets each open menu do its after-draw step, then makes the list of menus added or closed this frame the current list, marking a redraw if it changed. |
| `MenuSubManager::addMenu` | `0x020687b8` | Adds a menu to the first free of the eight slots (unless it is already there) and runs its set-up. |
| `MenuSubManager::deleteMenu` | `0x020687e8` | Closes a menu in the set by calling its close step and freeing its slot. |
| `MenuSubManager::clearMenuAll` | `0x0206880c` | Closes every menu in the set, frees all slots and marks a redraw. |
| `MenuSubManager::isOpenMenu` | `0x02068834` | Returns whether the given menu is in the set. |
| `MenuSubManager::getMenuIndex` | `0x0206884c` | Finds which of the eight slots holds the given menu (or the first empty slot when given zero); returns -1 if none. |

### `src/main/menu/MenuSystem.cpp`

| Function | Address | What it does |
|---|---|---|
| `loadMenuSystemFiles` | `0x020624a8` | Loads the menu system's icon files. |
| `initMenuSystem` | `0x020624b0` | Starts the menu system: sets up the menu text and then the menu manager. |
| `startMenuSystem` | `0x020624bc` | Begins the menu system's life in a mode: sets up the menu displays (face, icon, arrow) and the menu background. |
| `endMenuSystem` | `0x020624c8` | Empty; nothing needs to be cleaned up when the menu system ends. |
| `updateMenuSystem` | `0x020624cc` | Each frame, updates the menu displays and the menu background. |
| `executeMenuSystem` | `0x020624d8` | Runs one frame of the menu system: the menu manager handles input and state, then the on-screen menu pieces (text, frames, cursors) and the menu background are updated. |
| `drawMenuSystem` | `0x020624e8` | Draws the menu system for the frame: the menu pieces are drawn and the menu background is sent to the screen. |

### `src/main/menu/MenuTemplate_Common.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuTemplate_Common::COMMON_ITEM_ICON32_2x3` | `0x0201c8e8` | Lays out a menu list of item slots as a grid of 2 columns by 3 rows, each with a fixed position and size on the touch screen, and sets which slot starts highlighted. |
| `MenuTemplate_Common::COMMON_ITEM_ICON32_5x1` | `0x0201c904` | Lays out a menu list of item slots as a single row of 5 (using a ready made table of positions) and sets which slot starts highlighted. |

### `src/main/menu/MenuTextDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuTextDisplay::MenuTextDisplay` | `0x02066bf0` | Constructor for a menu text line; does nothing by itself, setup does the work. |
| `MenuTextDisplay::setup` | `0x02066c04` | Prepares a menu text line: remembers its sprite tile slot, creates an empty 32 by 2 tile picture buffer for the text, starts hidden, translucent and with no text. |
| `MenuTextDisplay::update` | `0x02066c44` | Per frame update for a menu text line; does nothing. |
| `MenuTextDisplay::execute` | `0x02066c48` | Per frame logic for a menu text line; does nothing. |
| `MenuTextDisplay::draw` | `0x02066c4c` | Draws a menu text line on the lower screen as a row of sprites showing only the part of the text revealed so far, with a mask over the unrevealed end. If a frame was asked for, also draws a bordered box with a translucent backing around the text. |
| `MenuTextDisplay::drawHiddenMask` | `0x02066ef4` | Covers the not yet revealed end of a text line with small see-through or opaque blocks, choosing the block size from the width left to hide. |
| `MenuTextDisplay::setText` | `0x02066fe4` | Sets a menu text line to a new text: optionally centres it on the 240 pixel wide screen, draws it into the picture buffer, records how wide each character is, and queues the picture to be copied to video memory. Nothing is shown at first; the optional clear fills a strip behind it. |
| `MenuTextDisplay::setFramedText` | `0x020670f4` | Sets up a text line with a border box around it, sized to the text, and returns the total width the framed box takes. The flag picks which of two palettes (colour sets) the frame uses. |
| `MenuTextDisplay::setVisibleCount` | `0x02067180` | Reveals the first N characters of the text (all of them when given -1) and works out how many pixels wide that is, for text that appears gradually. |
| `MenuTextDisplay::setVisibleWidth` | `0x020671c8` | Sets directly how many pixels of the text line are shown. |
| `MenuTextDisplay::getVisibleCount` | `0x020671d0` | Returns how many characters of the text are currently revealed. |
| `MenuTextDisplay::getCharCount` | `0x020671d8` | Returns how many characters the text line has in total. |
| `MenuTextDisplay::getTextWidth` | `0x020671e0` | Returns the pixel width of the whole text line. |
| `MenuTextDisplay::clearScrolledLines` | `0x020671e8` | Wipes the top rows of the text line's picture buffer, as many pixel rows as scrolled off, then queues the buffer to be copied to video memory again; used when message text scrolls up. |
| `MenuTextDisplay::setTranslucent` | `0x02067268` | Turns the text line's translucent drawing on or off. |
| `MenuTextDisplay::drawFrameSprite32` | `0x02067270` | Draws one 32 by 16 pixel sprite piece of a text frame at a position. |
| `MenuTextDisplay::drawFrameSprite16` | `0x020672ac` | Draws one 16 by 16 pixel sprite piece of a text frame at a position. |
| `MenuTextDisplay::drawFrameSprite8x16` | `0x020672e8` | Draws one 8 by 16 pixel sprite piece of a text frame at a position, used to fill the middle of short frames. |
| `MenuTextDisplay::keepText` | `0x02067324` | Keeps a copy of the line's text inside the object. |

### `src/main/menu/MenuUpdateAssist.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuUpdate_Assist::isPageFlipOne` | `0x0201c920` | Menu helper for lists with several pages: reads input and, if the player pressed the page change buttons, moves to the next page and reports a page flip; otherwise reports nothing. |
| `MenuUpdate_Assist::isCancel` | `0x0201c94c` | Menu helper that reads input and reports whether the player cancelled (back out). On the town menu's top level, a cancel also closes all menus. |
| `MenuUpdate_Assist::menuSelect` | `0x0201c990` | Menu helper that reads input and turns it into a simple answer: confirmed, a page or other special press, cancelled, or a move up, down, left or right (which also moves the highlighted choice through the cursor logic). |

### `src/main/menu/MenuWindowFrame.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuWindowFrame::MenuWindowFrame` | `0x02065098` | Constructor for a menu window frame; does nothing by itself, setup does the work. |
| `MenuWindowFrame::setup` | `0x020650ac` | Prepares a menu window frame: no blinking cursor, no arrow (parked off screen) and no extra mark yet. |
| `MenuWindowFrame::update` | `0x020650cc` | Per frame update for a window frame; does nothing. |
| `MenuWindowFrame::execute` | `0x020650d0` | Per frame logic for a window frame; does nothing. |
| `MenuWindowFrame::draw` | `0x020650d4` | Draws a menu window frame on the lower screen: the blinking down arrow at the bottom (shown when the window waits for a button), a pointing arrow, a small extra mark, the translucent or solid background, and the border. If the window has a name tab, the border includes a notch for it. |
| `MenuWindowFrame::setNameWidth` | `0x0206529c` | Sets the width of the window's name tab, capped at 224 pixels. |
| `MenuWindowFrame::setCursor` | `0x020652a8` | Turns the window's blinking prompt arrow on or off; turning it on restarts the blink. |
| `MenuWindowFrame::setArrow` | `0x020652bc` | Sets where the window's pointing arrow is drawn and whether it is shown. |
| `MenuWindowFrame::setFrameType` | `0x020652c4` | Sets the window's background style (translucent or solid). |
| `MenuWindowFrame::drawBorder` | `0x020652c8` | Draws the plain border of a window: four corner pieces and the four edges between them. |
| `MenuWindowFrame::drawBorderWithTab` | `0x0206539c` | Draws a window border that has a name tab sticking up at the top left: the raised tab, its edges, the other corners and the remaining edges. |
| `MenuWindowFrame::drawTopEdge` | `0x020654d0` | Draws the top edge of a window border across a given length, using the largest pieces that fit and overlapping the last piece so it ends exactly. |
| `MenuWindowFrame::drawBottomEdge` | `0x020655b0` | Draws the bottom edge of a window border across a given length, using the largest pieces that fit and overlapping the last piece so it ends exactly. |
| `MenuWindowFrame::drawLeftEdge` | `0x020656ac` | Draws the left edge of a window border down a given length, using the largest pieces that fit and overlapping the last piece so it ends exactly. |
| `MenuWindowFrame::drawRightEdge` | `0x0206578c` | Draws the right edge of a window border down a given length, using the largest pieces that fit and overlapping the last piece so it ends exactly. |
| `MenuWindowFrame::drawSprite` | `0x02065888` | Draws one square border sprite (8, 16 or 32 pixels wide) at a position for a window frame. |

### `src/main/menu/MenuYesNoDisplay.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuYesNoDisplay::MenuYesNoDisplay` | `0x02067338` | Constructor for the yes/no choice box; does nothing by itself, setup does the work. |
| `MenuYesNoDisplay::setup` | `0x0206734c` | Prepares the yes/no choice box: creates picture buffers for the two answers, puts the cursor on the first, and places the box at the lower right of the touch screen at 64 by 56 pixels. |
| `MenuYesNoDisplay::update` | `0x020673a4` | Per frame update for the yes/no box; does nothing. |
| `MenuYesNoDisplay::execute` | `0x020673a8` | Per frame logic for the yes/no box; does nothing. |
| `MenuYesNoDisplay::draw` | `0x020673ac` | Draws the yes/no choice box: its window frame with the pointing arrow beside the chosen answer, the two answer texts stacked, and copies fresh text to video memory when it changed. Also sets a screen window effect behind the box when a display plugin is active. |
| `MenuYesNoDisplay::unkfunc_02052a24` | `0x0206756c` | An empty leftover function in the yes/no box; does nothing. |
| `MenuYesNoDisplay::setTexts` | `0x02067570` | Sets the two answer labels of the yes/no box from two message numbers, draws them into the picture buffers and marks them to be copied to video memory. |
| `MenuYesNoDisplay::setCursor` | `0x020675ec` | Sets which of the two answers the yes/no box has highlighted. |

### `src/main/menu/MessageWindow.cpp`

| Function | Address | What it does |
|---|---|---|
| `MessageWindow::MessageWindow` | `0x02065b70` | Constructor for the message window: no window type chosen yet, cursor off, and the text sound speed set to 25. |
| `MessageWindow::setup` | `0x02065ba0` | Prepares the message window: not open, with no shake pending, no key wait and no print delay. |
| `MessageWindow::update` | `0x02065c00` | Each frame, plays the message window's shake effect (a short list of x and y offsets, repeated as asked) or keeps the offsets at zero when not shaking. |
| `MessageWindow::execute` | `0x02065c84` | Per frame logic for the message window; runs the window's current state step. |
| `MessageWindow::draw` | `0x02065c8c` | Draws the message window: positions its frame (a full screen frame when it has no margin), the name plate if there is a speaker name, and each line of text with the shake offset; also sets a screen window effect when a display plugin is active. |
| `MessageWindow::setName` | `0x02065e0c` | Sets the speaker name shown on the message window's name plate by copying it into the window. |
| `MessageWindow::setText` | `0x02065e30` | Replaces the message window's text with a new text (clears it, then adds the new one). |
| `MessageWindow::appendText` | `0x02065e40` | Adds text to the message window's buffer and wraps it: it measures each character, breaks lines at spaces or hyphens when a line gets too wide, honours line break codes, and inserts a wait for the next page when the window's lines are full. |
| `MessageWindow::setWindowType` | `0x02065fe0` | Chooses the message window's style by type (looked up in a table of styles giving size, lines and font). Outside Japanese, two of the types are swapped for their alternatives. |
| `MessageWindow::startWindow` | `0x02066028` | Opens the message window: works out line height, the speaker name plate and the window size from the chosen style, places the frame, resets scrolling, shaking, print speed and sound, and starts the text from the beginning. |
| `MessageWindow::updateNameFrame` | `0x020661cc` | Sets up the message window's frame: line count, line height, the speaker's name plate (only when the window style has a name spot and fewer than four lines), and the window's size and position from its style settings. |
| `MessageWindow::executeState` | `0x02066288` | Each frame, runs the step for the message window's current state: idle, start the next line, print characters, scroll, wait for a key press, wait for the game to carry on, or finish. |
| `MessageWindow::stateIdle` | `0x020662dc` | The idle state of the message window; does nothing. |
| `MessageWindow::stateNextLine` | `0x020662e0` | Takes the next piece of the message text. Handles end of text and the special markers (wait for a key press, wait for the game script, change the typing sound, switch to the next speaker name), then copies one line into a free text line, with optional centring, and moves on to printing it. If no line is free, it scrolls instead. |
| `MessageWindow::statePrint` | `0x0206653c` | Types out the newest line one step at a time, with a pause between steps (longer after a pause mark) and a typing sound now and then. Once the whole line is shown and the short wait is over, it goes back to fetch the next line. |
| `MessageWindow::stateScroll` | `0x0206662c` | Scrolls the message upward by one line height. When the scroll is complete, the top line is released and the window goes back to fetching the next line. |
| `MessageWindow::stateWaitKey` | `0x0206668c` | Waits for the player to advance the message. It scrolls first if the lines are in the way, ends the message at the end of the text, or on a key press clears the arrow and moves to the next line, playing the confirm sound when asked. |
| `MessageWindow::stateWaitProg` | `0x02066788` | Waits after a script asked the message to hold; continues to the next line once the script clears its wait flag. |
| `MessageWindow::stateFinish` | `0x020667ac` | Final state of a finished message: shows or hides the 'more' arrow depending on the settings, and when the player confirms, marks the message as ended and plays the confirm sound if wanted. |
| `MessageWindow::initLines` | `0x02066834` | Empties the message window's list of lines in use and sets up the list of free text lines it can draw into. |
| `MessageWindow::allocLine` | `0x02066864` | Takes a free text line from the pool and puts it in the next empty slot of the lines being shown; returns it, or nothing when none is free. |
| `MessageWindow::getFirstLine` | `0x020668ac` | Returns the top (oldest) line shown in the message window. |
| `MessageWindow::getLastLine` | `0x020668b0` | Returns the bottom (newest) line shown in the message window, or nothing if there are none. |
| `MessageWindow::releaseFirstLine` | `0x020668d4` | Removes the top line after a scroll: shifts the other lines up one place and gives the freed text line back to the pool. |
| `MessageWindow::isEndChar` | `0x02066918` | Tells whether a character marks the end of the message text (a zero). |
| `MessageWindow::isNewlineChar` | `0x02066924` | Tells whether a character is a line break (carriage return or newline). |
| `MessageWindow::isControlCode` | `0x02066938` | Tells whether a character is one of the message window's control markers (wait for key, wait for script and similar), as opposed to normal text. |
| `MessageWindow::skipNewlines` | `0x02066968` | Skips over any line break characters at the current spot in the text. |
| `MessageWindow::openWindow` | `0x020669a0` | Opens a message window in one go: picks the window style, sets the speaker's name and the text, and starts it. |
| `MessageWindow::addText` | `0x020669c4` | Adds more text to the end of the message and points the reader at the new text. |
| `MessageWindow::addWaitKey` | `0x020669e0` | Adds a 'wait for a key press' marker to the message text. |
| `MessageWindow::addWaitProg` | `0x020669f0` | Adds a 'wait until the game script lets it continue' marker to the message text. |
| `MessageWindow::addControlCode` | `0x02066a00` | Appends one of the special control markers (such as wait for key or wait for script) to the message text, written as its text form; unknown codes are ignored. |
| `MessageWindow::clearNames` | `0x02066a7c` | Clears the list of speaker names kept for the message (up to 32). |
| `MessageWindow::addName` | `0x02066aa4` | Adds a speaker name to the list of names the message can switch between, if the list is not full. |
| `MessageWindow::nextName` | `0x02066ad0` | Moves to the next speaker name in the list and, if it differs from the current one, updates the name plate and redraws the window frame. |
| `MessageWindow::getCurrentName` | `0x02066b1c` | Returns the current speaker name from the list, or nothing if none is selected or the index is past the end. |
| `MessageWindow::restart` | `0x02066b48` | Restarts the message window: back to the start-of-line state, forgets the waiting line, empties the text, and sets the typing sound on or off by the window style. |
| `MessageWindow::isWaitTrigger` | `0x02066b74` | Tells whether the message is waiting for a key press. |
| `MessageWindow::isFinish` | `0x02066b88` | Tells whether the message has reached its finishing state. |
| `MessageWindow::isEnd` | `0x02066b9c` | Tells whether the message is completely over. |
| `MessageWindow::isWaitProg` | `0x02066bb0` | Tells whether the message is holding for the game script to continue. |
| `MessageWindow::clearWaitTriggerSE` | `0x02066bc4` | Lets a waiting message go on, and asks it to play the confirm sound. |
| `MessageWindow::clearWaitTriggerNoSE` | `0x02066bd4` | Lets a waiting message go on, without playing the confirm sound. |
| `MessageWindow::setWaitProg` | `0x02066be8` | Sets the flag that holds the message until the game script clears it. |

### `src/main/menu/NameEditKeyboard.cpp`

| Function | Address | What it does |
|---|---|---|
| `NameEditKeyboard::init` | `0x0202acd4` | Sets up the name entry keyboard: cursor at the first key, first page, and loads the key layout tables for the language (Japanese kana, or the Latin letters), also choosing the blank space character to match. |
| `NameEditKeyboard::unkfunc_dqv_0202ad28` | `0x0202ad28` | Frees the key layout tables that the name entry keyboard loaded, for the language in use. |
| `NameEditKeyboard::pressKey` | `0x0202ad54` | Handles pressing the highlighted key on the name entry keyboard: returns the letter for a normal key, switches page for the page key, and a special 'nothing' value for other keys. |
| `NameEditKeyboard::getCurrentChar` | `0x0202ad80` | Returns the character code of the key the cursor is on, from the current page and language. |
| `NameEditKeyboard::getCharCode` | `0x0202ae3c` | Returns the character code of the key at a given position on the current page. |
| `NameEditKeyboard::getCharId` | `0x0202aef0` | Returns the ID number of the character at a given position on the current page. |
| `NameEditKeyboard::getCharCount` | `0x0202afa4` | Returns how many characters the current keyboard page has. |
| `NameEditKeyboard::getCodeById` | `0x0202afdc` | Looks up a character ID on the current page and returns its character code, or -1 if it is not there. |
| `NameEditKeyboard::getIndexById` | `0x0202b010` | Looks up a character ID on the current page and returns its position, or -1 if it is not there. |
| `NameEditKeyboard::unkfunc_dqv_0202b040` | `0x0202b040` | Finds the position of a character code on the current page, trying the other page if not found there (and leaving it switched); returns -1 if neither has it. |
| `NameEditKeyboard::isTextKey` | `0x0202b098` | Tells whether a key places a letter in the name: normal characters, the space, and two other text-like key types. |
| `NameEditKeyboard::getMarkedId` | `0x0202b0d4` | Shifts a character ID to its marked version (the +100 or +200 variants) depending on the keyboard's current mark mode; seems to be for the kana sound marks. |
| `NameEditKeyboard::unkfunc_dqv_0202b0f4` | `0x0202b0f4` | For the Japanese keyboard, finds the code of the marked variant of the character at a position (looking on the other page if needed), or -1 if it has none or the keyboard is not Japanese. |
| `NameEditKeyboard::getUnmarkedId` | `0x0202b15c` | Returns the plain version of a character's ID at a position, undoing the mark offset; returns -1 when the character does not fit the current mark mode. |
| `NameEditKeyboard::unkfunc_dqv_0202b1c4` | `0x0202b1c4` | For the Japanese keyboard, returns the position of the marked variant of the character at a given position; -1 otherwise. |
| `NameEditKeyboard::togglePage` | `0x0202b1ec` | Switches the keyboard between its two pages and returns the 'nothing' value. |
| `NameEditKeyboard::moveUp` | `0x0202b200` | Moves the keyboard cursor up. |
| `NameEditKeyboard::moveDown` | `0x0202b20c` | Moves the keyboard cursor down. |
| `NameEditKeyboard::moveLeft` | `0x0202b218` | Moves the keyboard cursor left. |
| `NameEditKeyboard::moveRight` | `0x0202b224` | Moves the keyboard cursor right. |
| `NameEditKeyboard::moveCursor` | `0x0202b230` | Moves the keyboard cursor in a direction by finding the key that is its neighbour that way, and returns that key's code. |
| `NameEditKeyboard::getKeyId` | `0x0202b260` | Returns the ID of the key at a given position in the keyboard's layout table for the current page. |
| `NameEditKeyboard::getKeyUp` | `0x0202b314` | Returns which key lies above the given key, from the current page's layout table. |
| `NameEditKeyboard::getKeyDown` | `0x0202b3c8` | Returns which key lies below the given key, from the current page's layout table. |
| `NameEditKeyboard::getKeyLeft` | `0x0202b47c` | Returns which key lies to the left of the given key, from the current page's layout table. |
| `NameEditKeyboard::getKeyRight` | `0x0202b530` | On the name entry screen, tells which on-screen key lies to the right of a given key. It looks in the key layout for the current page (Japanese kana pages or the Latin letters and symbols pages). |
| `NameEditKeyboard::getKeyKind` | `0x0202b5e4` | On the name entry screen, returns what kind of key a given key is (a letter, a space, delete, confirm and so on), read from the key layout of the current language and page. |
| `NameEditKeyboard::getKeyCode` | `0x0202b698` | On the name entry screen, returns the code of a given key, read from the key layout of the current language and page. |
| `NameEditKeyboard::unkfunc_dqv_0202b74c` | `0x0202b74c` | Returns what the key under the name entry cursor does; a shortcut for looking up the action of the current cursor position. |
| `NameEditKeyboard::getKeyAction` | `0x0202b758` | Turns a key's kind into the action the name entry screen should take when it is pressed (type a character, delete, confirm, change page and so on); anything unknown becomes a default action. |
| `NameEditKeyboard::isNeighbourKey` | `0x0202b798` | Checks whether a given key is the direct neighbour of the cursor key in a given direction (up, down, left or right), used to steer the cursor and touch presses on the name entry keyboard. |
| `NameEditKeyboard::setCursorToKey` | `0x0202b82c` | Moves the name entry cursor onto the key that has a given key code; returns 0 if no key matches. |
| `NameEditKeyboard::getKeyChar` | `0x0202b850` | Finds the key with a given key code and returns the character it types; returns 0 if there is none. |
| `NameEditKeyboard::getKeyType` | `0x0202b880` | Finds the key with a given key code and returns the action it triggers; returns the default action if there is none. |

### `src/main/menu/TownMenu_MESSAGE.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownMenu_MESSAGE::menuSetup` | `0x0201a888` | Sets up the town message window when it is created: prepares its Yes/No touch choice, clears the waiting flags, puts the Yes/No box at its usual place on the screen, and clears the debug list of shown message IDs. |
| `TownMenu_MESSAGE::menuExecute` | `0x0201a8c4` | Each frame, keeps the Yes/No choice loaded while it is not in use. While the window is told to stay open, it also shows the small loading animation in the bottom right corner. |
| `TownMenu_MESSAGE::menuDraw` | `0x0201a918` | Draws the message window. For one window type it first draws a full screen menu frame behind it, and it counts down the short timer that keeps the window open after a no-close request. |
| `TownMenu_MESSAGE::menuUpdate` | `0x0201a988` | The message window's main update. It watches for a button press, lets the player advance the text, and when a question is asked it opens the Yes/No box once the text has finished. It reports done or cancelled when the message ends or the question is answered. |
| `TownMenu_MESSAGE::openMessageForTALK` | `0x0201ab40` | Opens the message window in the style used when talking to a person in town. |
| `TownMenu_MESSAGE::openMessageForMENU` | `0x0201ab4c` | Opens the message window in the style used for messages inside menus. |
| `TownMenu_MESSAGE::openMessageForENCOUNT` | `0x0201ab58` | Opens the message window in the style used for random encounter messages. |
| `TownMenu_MESSAGE::openMessageForBATTLE` | `0x0201ab64` | Opens the message window in the style used for battle messages. |
| `TownMenu_MESSAGE::openMessageForSCREEN` | `0x0201ab70` | Opens the message window in the full screen style. |
| `TownMenu_MESSAGE::openMessage` | `0x0201ab7c` | Opens the message window of a given style. It works out which language the game is set to, prepares the message queue for that language, opens the window and remembers the style. |
| `TownMenu_MESSAGE::addMessageNOWAIT` | `0x0201abc4` | Adds a message to the window by its ID without waiting for a button press after it, and records the ID for the debug display. |
| `TownMenu_MESSAGE::addMessage` | `0x0201abdc` | Adds a message to the window by its ID, followed by a wait for the player to press a button. A very large ID is treated as a pointer to plain text instead. Also records the ID for the debug display. |
| `TownMenu_MESSAGE::addMessage` | `0x0201ac08` | Another entry point that adds a message to the window and then waits for a button press; same behaviour as the other addMessage versions. |
| `TownMenu_MESSAGE::addMessage` | `0x0201ac1c` | Another entry point that adds a message to the window and then waits for a button press; same behaviour as the other addMessage versions. |
| `TownMenu_MESSAGE::addMessageCount` | `0x0201ac3c` | Adds several messages in a row, with consecutive IDs starting from a given one, each followed by a wait for a button press. |
| `TownMenu_MESSAGE::addMessageSerial` | `0x0201ac5c` | Adds a run of consecutively numbered messages in one go and lists the ones added in the debug display. |
| `TownMenu_MESSAGE::addMessage` | `0x0201ac84` | Another entry point that adds a message to the window and then waits for a button press; same behaviour as the other addMessage versions. |
| `TownMenu_MESSAGE::setYesNo` | `0x0201aca4` | Makes the message window ask a Yes/No question after its text, with the cursor starting on Yes. |
| `TownMenu_MESSAGE::setYesNo` | `0x0201acb0` | Makes the message window ask a Yes/No question after its text, with the cursor starting on Yes; a second copy of the same setter. |
| `TownMenu_MESSAGE::setYesNoSuperCancel` | `0x0201acb8` | Sets whether pressing cancel on the Yes/No question counts as answering No right away. |
| `TownMenu_MESSAGE::restartMessage` | `0x0201acbc` | Restarts the message window so it can show a new set of messages: clears the waiting flags, puts the Yes/No box back at its default place, restarts the text drawing and empties the message count and the debug list. |
| `TownMenu_MESSAGE::addMessageWAITKEY` | `0x0201acf4` | Adds a pause to the message text that waits for a button press. |
| `TownMenu_MESSAGE::isMessageWAITPROG` | `0x0201acfc` | Tells whether the message text is stopped at a pause that the game's own code (not the player) is meant to release. |
| `TownMenu_MESSAGE::clearMessageWAITPROG` | `0x0201ad0c` | Releases the pause that the game's own code was holding the message text at, so the text carries on. |
| `TownMenu_MESSAGE::setMessageCursor` | `0x0201ad20` | Turns the blinking arrow that shows the player to press a button on or off, both between pages of text and at the end. |
| `TownMenu_MESSAGE::setMessageIntervalCursor` | `0x0201ad38` | Turns the blinking button arrow on or off for the pauses between pages of text. |
| `TownMenu_MESSAGE::setMessageLastCursor` | `0x0201ad4c` | Turns the blinking button arrow on or off for the end of the whole message. |
| `TownMenu_MESSAGE::SetNoClose` | `0x0201ad5c` | Switches the keep the window open mode on or off. When on, it starts the loading animation in the bottom right corner and arms a short timer that stops the window from closing; when off it hides the animation and lets the window close again. |

### `src/main/menu/TownShopMenu.cpp`

| Function | Address | What it does |
|---|---|---|
| `TownShopMenu::TownShopMenu` | `0x0201da54` | Constructor of the town shop menu; it does nothing of its own. |
| `TownShopMenu::~TownShopMenu` | `0x0201da68` | Destructor of the town shop menu; it does nothing of its own. |
| `TownShopMenu::menuSetup` | `0x0201da6c` | Sets up the shop menu by picking the first shop that is available. |
| `TownShopMenu::menuExecute` | `0x0201da78` | The shop menu's per frame execute step; empty. |
| `TownShopMenu::menuDraw` | `0x0201da7c` | Draws the currently selected shop, if there is one, by calling a function in a map overlay (not yet named). |
| `TownShopMenu::menuUpdate` | `0x0201da90` | The shop menu's per frame update step; empty. |
| `TownShopMenu::selectShopFrom` | `0x0201da94` | Finds the first shop at or after a given number that is open to the player. Some shops are skipped depending on the map and on story flags (for example before an event has happened). It stores the choice and asks for a redraw, or marks that no shop is available. |
| `TownShopMenu::selectNextShop` | `0x0201dc3c` | Moves on to the next available shop after the current one; returns 1 if there is one and 0 if not. |

### `src/main/menu/UiMsg.cpp`

| Function | Address | What it does |
|---|---|---|
| `ui_MsgSystemInit` | `0x020624f4` | Starts the message system: points it at the shared message window and sets the default talking sound. |
| `ui_MsgSetup` | `0x0206250c` | Prepares the message system for a new conversation: stores the window style and language, sets the talking sound, and empties the list of queued messages. |
| `ui_MsgAdd` | `0x02062540` | Queues one message by its ID; a short wrapper that hands it on. |
| `ui_MsgAddSerial` | `0x02062548` | Queues a message and every message that follows it with the next IDs, as long as they exist, with a button press wait after each. Skips ones already queued and returns how many were added. |
| `ui_MsgAdd` | `0x02062590` | Queues one message by its ID; a second copy of the short wrapper that hands it on. |
| `ui_MsgAddWaitTrigger` | `0x02062624` | Adds a wait for a button press to the message text, opening the window first if nothing has been shown yet. |
| `ui_MsgAddWait` | `0x02062638` | Adds a pause to the message text that the game's own code releases, opening the window first if nothing has been shown yet. |
| `ui_MsgDrawYesNo` | `0x0206264c` | Makes the Yes/No choice box visible. |
| `ui_MsgSetYesNoCursor` | `0x0206265c` | Sets which of Yes or No the cursor is on in the Yes/No box. |
| `ui_MsgAddId` | `0x0206266c` | Loads one message by its ID and adds it to the window's text. It remembers the ID, fetches the text and the speaker's name, picks the talking sound, and opens the window if this is the first message. |
| `ui_MsgOpenIfFirst` | `0x02062720` | Opens the message window if it has not been opened yet for this conversation. |
| `ui_MsgIsQueued` | `0x02062748` | Tells whether a message ID is already in the queue of messages being shown. |
| `ui_MsgSndSet` | `0x02062778` | Sets the talking sound to use for all the messages in the queue, and the default sound; used when a message has no special voice. |
| `ui_MsgSndSet` | `0x020627a8` | Sets the talking sound to use for all the messages in the queue, and the default sound; a second copy of the same function. |
| `ui_MsgSndGet` | `0x020627d8` | Gives the talking sound for the next message: the next one in the list if it has been set, otherwise the default sound. |
