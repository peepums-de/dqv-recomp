# main: The main program: src/main/dss

[Back to the modules](../README.md)

### `src/main/dss/ArchiveFile.cpp`

| Function | Address | What it does |
|---|---|---|
| `getArchiveFileCount` | `0x0204c860` | Returns how many files are packed in a file archive, read from its header. |
| `getArchiveFileSize` | `0x0204c868` | Returns the size of one file inside a file archive, by its number. |
| `getArchiveFile` | `0x0204c878` | Returns a pointer to one file inside a file archive, by its number, by adding the file's offset to the start of the archive's data section. |

### `src/main/dss/ArrayErrorLog.cpp`

| Function | Address | What it does |
|---|---|---|
| `setArrayErrorEnabled` | `0x0204c0b4` | Turns the array error reporting on or off. |
| `addArrayError` | `0x0204c0c4` | Records one array index error (the bad index, the array size and the code address that made it) in a list of 16, and counts it even when the list is full. |
| `getArrayError` | `0x0204c11c` | Returns one of the recorded array index errors by its number. |
| `getArrayErrorCount` | `0x0204c130` | Returns how many array index errors have been recorded so far. |
| `reportArrayError` | `0x0204c140` | Called when the game's safe arrays are indexed out of range: if reporting is on, records the error together with the address of the code that called it and builds a message text (which is not shown in this build). |

### `src/main/dss/BgCharBuffer.cpp`

| Function | Address | What it does |
|---|---|---|
| `initCharBuffer` | `0x0204e558` | Sets up a character buffer (a block of 8 by 8 pixel tiles in memory) with its location and size. |
| `getCharBufferTile` | `0x0204e564` | Returns where one tile sits in a character buffer, by its column and row. |
| `fillCharBuffer` | `0x0204e574` | Fills a whole character buffer with one repeating pattern, for example to clear it. |
| `fillCharBufferRect` | `0x0204e58c` | Fills a rectangle of tiles in a character buffer with one pattern, trimming the rectangle to fit inside the buffer. |
| `setCharBufferPixel` | `0x0204e5ec` | Sets one pixel of a character buffer to a colour, picking the right tile and the spot inside it. |
| `drawCharBufferSystemTile` | `0x0204e60c` | Draws one tile of the built-in system picture set onto a character buffer, keeping what is already underneath where the tile is see-through, and optionally flipped upside down. |

### `src/main/dss/BgScreenBuffer.cpp`

| Function | Address | What it does |
|---|---|---|
| `initScreenBuffer` | `0x0204e83c` | Sets up a screen buffer (a grid of tile map entries for a background layer) with its location and size. |
| `initScreenBufferWithPitch` | `0x0204e848` | Sets up a screen buffer with its location, size and the row length in memory, which can be wider than the visible grid. |
| `getScreenBufferCell` | `0x0204e858` | Returns where one cell of a screen buffer sits, by its column and row. |
| `fillScreenBuffer` | `0x0204e868` | Fills the whole screen buffer with one tile map entry, using a single fast fill when the rows are packed together, else row by row. |
| `fillScreenBufferRect` | `0x0204e8b0` | Fills a rectangle of the screen buffer with one tile map entry. |
| `fillScreenBufferTiles` | `0x0204e90c` | Fills a rectangle of the screen buffer with one tile number and a colour palette number. |
| `fillScreenBufferTilesFlipped` | `0x0204e92c` | Fills a rectangle of the screen buffer with one tile number, a colour palette number, and optional sideways and upside down flips. |
| `setScreenBufferCell` | `0x0204e958` | Sets one cell of the screen buffer to a tile map entry. |
| `mapCharBufferToScreen` | `0x0204e964` | Points a rectangle of the screen buffer at the matching tiles of a character buffer in order (for text windows), or blanks it when no palette is given. The rectangle is trimmed to fit. |
| `drawScreenBufferText` | `0x0204ea5c` | Writes a line of plain text straight into the screen buffer, one letter per cell, stopping at the right edge (used for simple debug text). |
| `clearScreenBuffer` | `0x0204ea94` | Clears the whole screen buffer to empty cells in a given palette (the default one when none is given). |
| `clearScreenBufferRect` | `0x0204eaac` | Clears a rectangle of the screen buffer to empty cells in a given palette (the default one when none is given). |
| `fillWindowBackRect` | `0x0204ead4` | Fills a rectangle with the plain window background tile, with no border. |
| `drawWindowBack` | `0x0204eb00` | Draws the background of a window into the screen buffer: a filled middle with rounded corner pieces and top, bottom, left and right edge pieces (flipped copies for the opposite sides). |
| `drawWindowBorder` | `0x0204ec48` | Draws a frame around a window in the screen buffer using the border tiles: four corner pieces and the edge pieces along each side, with no fill. |
| `drawScreenBufferHLine` | `0x0204ed5c` | Draws a horizontal line of tiles into the screen buffer, with left and right end pieces and a middle; one of four line styles is chosen by the type, or a plain tile otherwise. |
| `setTilePixel` | `0x0204ee0c` | Sets one pixel of an 8 by 8 tile (4 bits per pixel) to a colour. |
| `flipTileHorizontal` | `0x0204ee28` | Mirrors a tile left to right, either in place or copying from another tile, by reversing the order of the eight pixels in each row. |
| `drawTileTransparent` | `0x0204ee90` | Draws one 8 by 8 tile on top of another, copying only the pixels that are not see-through (colour 0), so text and icons can be layered. |
| `drawTileTransparentVFlip` | `0x0204eed8` | Same as the see-through tile drawing, but flips the tile upside down as it goes. |

### `src/main/dss/BgText.cpp`

| Function | Address | What it does |
|---|---|---|
| `initBgText` | `0x0204df4c` | Resets the background text system: no text entries, no fonts loaded yet, and the default text mode. |
| `loadBgFont12` | `0x0204df60` | Loads the size 12 font data for the top and bottom screens into the background text system. |
| `loadBgFont10` | `0x0204df84` | Loads the size 10 (smaller) font data for the top and bottom screens into the background text system. |
| `drawBgText` | `0x0204dfa8` | Draws a line of text onto a character buffer at a position with a colour, without wrapping it. Returns what the wrapping version returns. |
| `drawBgTextWrapped` | `0x0204dfbc` | Draws a piece of text onto a background tile buffer, character by character, handling tabs, line breaks and optional wrapping marks (up to 256 characters). It also records each character's width and code and the total width and height of the text, so menus can measure or lay out text afterwards. |
| `drawBgChar` | `0x0204e1a0` | Draws or measures one character of background text. It first swaps full-width digits and a few symbols for the matching glyphs of the current mode, picks the main or the Latin sub-font depending on the character code, gives spaces a fixed narrow width, and returns how many pixels wide the character is. |
| `setBgTextFontSize` | `0x0204e478` | Chooses the text size (12 or 10 pixels): points the text engine at the matching main and sub-fonts and stores the line height for that size. |
| `getBgTextLineHeight` | `0x0204e4c8` | Returns the line height in pixels for a text size (12 gives 12, 10 gives 10, anything else 0). |
| `getBgTextCharWidths` | `0x0204e4dc` | Copies out the pixel width of each character of the last text drawn. Returns the number copied, or -1 if the caller's buffer is too small. |
| `getBgTextCharCodes` | `0x0204e50c` | Copies out the character codes of the last text drawn. Returns the number of bytes copied, or -1 if the caller's buffer is too small. |
| `getBgTextWidth` | `0x0204e540` | Returns the width in pixels of the longest line of the last text drawn. |
| `setBgTextMode` | `0x0204e54c` | Sets which glyph set the text engine uses for full-width digits and a few symbols (mode 1 or 2). |
| `__sinit_0208c650` | `0x0208c650` | Start-up code the compiler generates for this file's global objects; it seems to run the constructors of the text engine's fonts before the game begins. Body not found in the source. |

### `src/main/dss/BuildDate.cpp`

| Function | Address | What it does |
|---|---|---|
| `BuildDate::BuildDate` | `0x02052118` | Constructor of the build date record: fills in the build date and time strings of this version of the game. |

### `src/main/dss/Camera.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::Camera::Camera` | `0x020466d8` | Constructor of the 3D camera: sets the default lens (field of view, aspect ratio, near and far limits), the default viewing distance and its square. |
| `dss::Camera::Camera` | `0x02046784` | Second compiled copy of the camera constructor (same code): sets the default lens settings and viewing distance. |
| `dss::Camera::setup` | `0x02046830` | Resets the camera to its default view: looking at the origin, with the default angles, the default distance and the up direction pointing up. |
| `dss::Camera::calcPosition` | `0x0204688c` | Works out where the camera sits: it takes the viewing distance, turns it by the camera's two angles, places the camera that far from its target, and stores the direction it looks in. |
| `dss::Camera::calcViewDir` | `0x02046934` | Works out the direction from the camera to its target and stores it as a unit length vector. |
| `dss::Camera::applyCamera` | `0x02046958` | Hands the camera to the 3D hardware: calls update if allowed, recomputes the position, then builds the lens (projection) matrix and the look-at matrix from the camera's position, up direction and target, and stores them in the global 3D state. |
| `dss::Camera::update` | `0x020469ec` | Empty per-frame update for the camera; does nothing here (other camera types can fill it in). |
| `dss::Camera::setPosition` | `0x020469f0` | Sets the camera's position. |
| `dss::Camera::getPosition` | `0x020469fc` | Returns the camera's position. |
| `dss::Camera::setTarget` | `0x02046a00` | Sets the point the camera looks at. |
| `dss::Camera::getTarget` | `0x02046a0c` | Returns the point the camera looks at. |
| `dss::Camera::setAngle` | `0x02046a10` | Sets the camera's three rotation angles. |
| `dss::Camera::getAngle` | `0x02046a24` | Returns the camera's rotation angles. |
| `dss::Camera::setDistance` | `0x02046a28` | Sets how far the camera sits from its target and keeps the squared distance up to date. |
| `dss::Camera::getDistance` | `0x02046a50` | Returns the camera's distance from its target. |
| `dss::Camera::getDistanceSq` | `0x02046a54` | Returns the squared distance of the camera from its target. |
| `dss::Camera::getDirection` | `0x02046a58` | Returns the direction the camera looks in. |
| `dss::Camera::setFOV` | `0x02046a5c` | Sets the camera's field of view directly from its sine and cosine values. |
| `dss::Camera::setFOV2` | `0x02046a64` | Sets the field of view from a simple number (0 to 78, kept in steps of 2) by looking up the matching sine and cosine pair in a table. |
| `dss::Camera::getFOV2` | `0x02046a94` | Returns the field of view number, in the same 0 to 78 scale that setFOV2 takes. |
| `dss::Camera::setScaleW` | `0x02046a9c` | Sets the camera's W scale value, used when the lens matrix is built. |
| `dss::Camera::setNear` | `0x02046aa8` | Sets the camera's near clipping distance (things closer than this are not drawn). |
| `dss::Camera::setFar` | `0x02046aac` | Sets the camera's far clipping distance (things farther than this are not drawn). |

### `src/main/dss/CharacterPalette.cpp`

| Function | Address | What it does |
|---|---|---|
| `CharacterPalette::CharacterPalette` | `0x0204a3d8` | Constructor of a character palette: starts empty, with no size, no video memory block and not enabled. |
| `CharacterPalette::~CharacterPalette` | `0x0204a3f0` | Destructor of a character palette; does nothing. |
| `CharacterPalette::unkfunc_02086ccc` | `0x0204a3f4` | Loads a palette from a texture: copies its colours, reserves a block of palette video memory, sends the colours there and remembers the texture's format. Name not yet known (unkfunc). |
| `CharacterPalette::unkfunc_02086d4c` | `0x0204a474` | Gives back the palette's block of video memory if it has one. Name not yet known (unkfunc). |
| `CharacterPalette::unkfunc_02086d78` | `0x0204a4a0` | Sends the palette's colours to its block of video memory. Name not yet known (unkfunc). |
| `CharacterPalette::unkfunc_02086dac` | `0x0204a4d4` | If the palette is enabled, writes its video memory address to a 3D hardware register so the next model drawn uses it. Name not yet known (unkfunc). |

### `src/main/dss/CsvData.cpp`

| Function | Address | What it does |
|---|---|---|
| `CsvRow::unkfunc_020571c4` | `0x020521e0` | Clears a table row of the loaded spreadsheet text file: marks all 8 columns as empty. Name not yet known (unkfunc). |
| `CsvRow::unkfunc_020571e4` | `0x020521f0` | Stores where one column of a spreadsheet row starts in the text. Name not yet known (unkfunc). |
| `CsvRow::unkfunc_020571f0` | `0x020521f8` | Returns where one column of a spreadsheet row starts in the text. Name not yet known (unkfunc). |
| `CsvData::CsvData` | `0x02052200` | Constructor of the spreadsheet (CSV) reader: starts with no text loaded. |
| `CsvData::~CsvData` | `0x02052214` | Destructor of the spreadsheet (CSV) reader; seems to only clean up its file member. |
| `CsvData::unkfunc_02057234` | `0x02052224` | Loads a CSV text file and remembers its text and size. Name not yet known (unkfunc). |
| `CsvData::unkfunc_0205726c` | `0x02052248` | Loads a CSV file and splits it into rows and columns in place: commas and line ends become string ends, and each cell's start is noted in a row table that is then shrunk to the rows actually used. Name not yet known (unkfunc). |
| `CsvData::unkfunc_02057368` | `0x02052314` | Returns the text of one spreadsheet cell by row and column, or nothing if the row or the cell does not exist. Name not yet known (unkfunc). |

### `src/main/dss/Display.cpp`

| Function | Address | What it does |
|---|---|---|
| `DssDisplay::init` | `0x0204c95c` | Sets up the display system: initialises the two sprite lists (one per screen), removes any display plugin, sets the backdrop colour, the screen capture offset and the default blend strengths. |
| `getCaptureOffset` | `0x0204c9ac` | Returns the current screen capture offset (x and y). |
| `setCaptureOffset` | `0x0204c9bc` | Sets the screen capture offset (x and y). |
| `resetCaptureOffset` | `0x0204c9c8` | Puts the screen capture offset back to its default of -4, -4. |
| `changeDisplayPlugin` | `0x0204c9d8` | Switches the display to another plugin (the code that runs a screen layout). It resets the frame counter and blending, starts the new plugin and clears the two sprite memory areas and sprite lists. |
| `clearOamBuffers` | `0x0204ca54` | Empties the sprite lists of both screens. |
| `updateDisplay` | `0x0204ca6c` | The display's per-frame update. It sends the text layer's picture to video memory, swaps the display plugin when one has been requested, lets the plugin update, sets the backdrop colour, queues the palettes and sprites for transfer, and sets the two window areas (rectangles that limit what is drawn) for each screen. |
| `requestDisplayPlugin` | `0x0204cc9c` | Asks for another display plugin; it takes over at the next suitable frame. |
| `isDisplayTextReady` | `0x0204cca8` | Tells whether the display text layer is ready to be sent to video memory (it has text and no plugin change is pending). |
| `getDisplayFrame` | `0x0204ccd0` | Returns how many frames the current display plugin has run. |
| `setBackdropColor` | `0x0204ccdc` | Sets the backdrop colour (the colour shown where nothing is drawn). |
| `unkfunc_02081274` | `0x0204cce8` | Stores a 16 bit colour value in an as yet unnamed display field. Purpose not identified (unkfunc). |
| `setDisplayBlendMode` | `0x0204ccf4` | Sets the blend effect between layers on both screens: none, a darkening of the lower screen, or one of two see-through blends of layers, using the stored blend strengths. |
| `getBgPaletteBuffer` | `0x0204cd8c` | Returns the colour palette buffer for one of the eight background layers: layers 0 to 3 share the first (top screen) buffer, layers 4 to 7 the second (bottom screen) one. |
| `getObjPaletteBuffer` | `0x0204cdf0` | Returns the sprite palette buffer for the top screen (0) or the bottom screen (1). |
| `getOamBuffer` | `0x0204ce18` | Returns the sprite list (OAM buffer) for the top screen (0) or the bottom screen (1). |
| `getOamBufferAtY` | `0x0204ce40` | Given a row on the combined 384 line picture of both screens, returns the sprite list of the screen that row lands on, or nothing if no display mode is active or the row is not shown this frame. In the alternating 3D mode only one screen's half is shown on each frame. |
| `getTextBgAtY` | `0x0204ced8` | Given a row on the combined two-screen picture, returns which text background layer is used for that row, or -1 if there is none. It follows the current display mode: normal, swapped screens, or the alternating 3D mode that shows one half per frame. |
| `unkfunc_02081608` | `0x0204cf7c` | Same lookup as the text layer one, but returns the layer used for the back (backdrop) text picture at a given row of the two-screen picture, or -1 if none. The menu background code uses it to pick where to copy its back picture. |
| `setDisplayTextBgs` | `0x0204d020` | Stores how the system text layers are arranged: the display mode, which layers serve each screen, the two back layers, and whether the small icon is enabled. |
| `unkfunc_0208170c` | `0x0204d03c` | Returns whether the text layer's small icon is enabled; the menu background reads it. |
| `getDebugScreenBuffer` | `0x0204d048` | Returns the screen buffer used by the debug text console. |
| `setDisplayTextCounter` | `0x0204d050` | Passes a counter to the current display mode, which uses it to hide or show the system text for a couple of frames; does nothing if no mode is active. |
| `setWindow0Enable` | `0x0204d068` | Turns the first hardware window (a screen rectangle that limits what is drawn) on or off. |
| `setWindow1Enable` | `0x0204d074` | Turns the second hardware window (a screen rectangle that limits what is drawn) on or off. |
| `setWindow0` | `0x0204d080` | Sets the first hardware window: which layers it affects and its position and size. |
| `setWindow1` | `0x0204d098` | Sets the second hardware window: which layers it affects and its position and size. |
| `getDisplayPluginType` | `0x0204d0b8` | Returns the type number of the current display mode, or 0 if none is active. |
| `requestScreenCapture` | `0x0204d0cc` | Starts a screen capture (grabbing the current picture into memory, used for blur and transition effects). It resets the capture progress and sets the alternating 3D mode to blur with full strength. |
| `updateScreenCapture` | `0x0204d0f4` | Each frame while a capture is running, copies one more 32 KB piece of the captured picture out of video memory, over six steps, and then marks the capture as finished. |
| `isScreenCaptureDone` | `0x0204d1f4` | Returns whether the screen capture has copied all six pieces. |
| `__sinit_0208c600` | `0x0208c600` | Start-up initializer, run before the game begins, that seems to set up the global display object; the source body was not found, so this is a reading from its position in the display unit. |

### `src/main/dss/DisplayPlugin.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::DisplayPlugin::drawCaptureObjs` | `0x0204d208` | Lays out a 4 by 3 grid of 64 pixel sprites covering a whole screen and points them at the captured picture, so the captured image can be shown through sprites. |
| `dss::DisplayPlugin::setupDisplayText` | `0x0204d284` | Sets up the system text for a display mode: loads the text characters, and the palettes if asked, records the layer choices, and sets a two frame counter before the text shows. |
| `dss::DisplayPlugin::updateDisplayText` | `0x0204d2c8` | Counts the display text delay down by one frame until it reaches zero. |
| `dss::DisplayPlugin::setDisplayText` | `0x0204d2d4` | Sets the display text delay counter. |
| `dss::DisplayPlugin_CAPTURE::initialize` | `0x0204d2d8` | Prepares the capture display mode: marks its type as 1 and sets up the text layers with no delay. |
| `dss::DisplayPlugin_CAPTURE::finalize` | `0x0204d300` | Does nothing when the capture display mode is closed. |
| `dss::DisplayPlugin_CAPTURE::update` | `0x0204d304` | Each frame, configures the screens for the capture display mode: which memory banks hold what, which layers and sprites are visible, their priorities, the blend and window settings, and a small rotation and scaling matrix centred on the screen. The captured picture is shown through sprites on the lower screen. |
| `dss::DisplayPlugin_DOUBLE3D::initialize` | `0x0204d50c` | Prepares the double 3D display mode (the 3D scene is drawn alternately on the two screens): marks its type as 3, sets up the text layers, and resets the blur amounts. |
| `dss::DisplayPlugin_DOUBLE3D::finalize` | `0x0204d53c` | Does nothing when the double 3D display mode is closed. |
| `dss::DisplayPlugin_DOUBLE3D::update` | `0x0204d540` | Each frame, configures the screens for the double 3D mode. Even and odd frames swap which screen shows the 3D picture and where the capture is stored, the layers and priorities are set, and the blur blend is applied so the two halves can be mixed. |
| `dss::DisplayPlugin_DOUBLE3D::ReqBlurMode` | `0x0204d7a4` | Sets whether the double 3D mode uses its blur effect. |
| `dss::DisplayPlugin_DOUBLE3D::SetBlur` | `0x0204d7a8` | Sets the two blend strengths used for the blur effect of the double 3D mode. |
| `dss::DisplayPlugin_SINGLE3D::initialize` | `0x0204d7b0` | Prepares the single 3D display mode (one screen shows the 3D scene): marks its type as 2 and sets up the text layers. |
| `dss::DisplayPlugin_SINGLE3D::finalize` | `0x0204d7d0` | Does nothing when the single 3D display mode is closed. |
| `dss::DisplayPlugin_SINGLE3D::update` | `0x0204d7d4` | Each frame, configures the screens for the single 3D display mode: 3D scene on the top screen, ordinary layers on the bottom screen, layer priorities, windows and blend, and a small rotation and scaling matrix centred on the screen. |
| `dss::DisplayPlugin_STOP::initialize` | `0x0204d9a8` | Prepares the stopped display mode (nothing is drawn): marks its type as 0 and sets up the text layers. |
| `dss::DisplayPlugin_STOP::finalize` | `0x0204d9cc` | Does nothing when the stopped display mode is closed. |
| `dss::DisplayPlugin_STOP::update` | `0x0204d9d0` | Does nothing each frame in the stopped display mode. |
| `dss::DisplayPlugin_TEXTONLY::initialize` | `0x0204d9d4` | Prepares the text-only display mode: marks its type as 4 and sets up the text layers. |
| `dss::DisplayPlugin_TEXTONLY::finalize` | `0x0204d9f8` | Does nothing when the text-only display mode is closed. |
| `dss::DisplayPlugin_TEXTONLY::update` | `0x0204d9fc` | Each frame, configures the screens for the text-only display mode: plain 2D layers on both screens with the bottom screen showing a bitmap picture, plus layer priorities, windows and blend. |
| `__sinit_0208c610` | `0x0208c610` | Start-up initializer, run before the game begins, that seems to build the global display mode objects (capture, double 3D, single 3D, stop, text-only); the source body was not found, so this is a reading from the size and unit. |

### `src/main/dss/DssCore.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_0207e7e0` | `0x0204afd8` | Empty function; the main application start-up calls it, purpose unknown. |
| `unkfunc_0207e7e4` | `0x0204afdc` | Empty function; purpose unknown. |
| `getTick` | `0x0204afe0` | Returns the system's current tick count (a running timer). |
| `debugPrintfStub` | `0x0204afe8` | Debug print that does nothing in the shipped game. |
| `DssDebugConsole::unkfunc_0207e800` | `0x0204aff0` | Empty function in the debug console; purpose unknown. |
| `DssDebugConsole::setup` | `0x0204aff4` | Prepares the debug console by clearing it. |
| `DssDebugConsole::clear` | `0x0204affc` | Clears the whole debug console screen. |
| `DssDebugConsole::clearRect` | `0x0204b00c` | Clears a rectangle of the debug console screen. |
| `DssDebugConsole::drawText` | `0x0204b034` | Draws a text string at a position on the debug console screen. |
| `DssDebugConsole::printf` | `0x0204b04c` | Formats a message (printf style, up to 64 characters) and draws it at a position on the debug console screen. |
| `dssVBlankIntr` | `0x0204b080` | The vertical blank interrupt handler (runs once per screen refresh): sets a flag in shared memory so the system knows the refresh happened. |
| `initSystem` | `0x0204b09c` | Starts up the console's basic systems when the game launches: optionally the extra memory arena, the operating system parts, the touch screen, the graphics hardware, the interrupt for the screen refresh, and threads. Both screens are left off until the game draws. |
| `clearVram` | `0x0204b15c` | Clears all video memory, the sprite lists and the colour palettes so the game starts from a blank screen. |
| `dss::File::setup` | `0x0204b1cc` | Sets up the file reader: loads the game's file table and resets the read offset and size. |
| `dss::File::loadTable` | `0x0204b1e8` | Loads the game's file table (the list of files stored on the cartridge) into memory in the application heap. |
| `dss::File::read` | `0x0204b21c` | Reads a file from the cartridge into a buffer using one of two read routines, and clears the read offset afterwards. Returns the size read. |
| `dss::File::readRange` | `0x0204b250` | Reads part of a file: sets the starting offset and size, then reads. Returns the size read. |
| `dss::File::unkfunc_0207eaf8` | `0x0204b26c` | Reads a whole file into a buffer and makes sure the data is written out of the processor's cache. Returns the size read. |
| `dss::File::unkfunc_0207eb10` | `0x0204b284` | Reads a whole file into a buffer and makes sure the data is written out of the processor's cache; it does the same as its neighbour, so the difference is not clear. Returns the size read. |
| `dss::File::load` | `0x0204b29c` | Loads a whole game file from the cartridge into memory: asks for its size, reserves a block of the game's main memory (from the end of the pool if the flag is set, else from the start), reads the file in and returns the block. |
| `dss::File::loadLZ` | `0x0204b310` | Loads a compressed (LZ) game file and returns the unpacked data in a new memory block; the work is done by the LZ reader. |
| `dss::File::getSize` | `0x0204b32c` | Returns a game file's size in bytes, or 0 if it is not on the cartridge. |
| `dss::File::isExist` | `0x0204b348` | Tells whether a file exists on the cartridge, by checking that its size is not 0. |
| `roundDown` | `0x0204b360` | Rounds a number down to a multiple of a power of two (for example to a memory alignment). |
| `dss::File::readFile` | `0x0204b370` | Reads a file from the cartridge into a given buffer. It can start at an offset and read only a set number of bytes (set beforehand), and it returns how many bytes were read, or 0 on failure. |
| `dss::File::readLZ` | `0x0204b418` | Reads a compressed (LZ) file from the cartridge and unpacks it: reads the header to learn the unpacked size, reserves that much memory, then feeds the file through the unpacker in 5 KB pieces. Returns the unpacked data. |
| `dss::File::getFileSize` | `0x0204b4c8` | Looks a file up on the cartridge and returns its length in bytes, or 0 if it is not found. |
| `unkfunc_0207ecf4` | `0x0204b50c` | Part of start-up graphics reset (called by the application setup after the video memory is cleared): runs three graphics reset helpers and then clears two groups of selection bits in the main screen's display control register. |
| `setMainBrightness` | `0x0204b53c` | Sets the top (main) screen's overall brightness, used for fades to and from black or white. |
| `setSubBrightness` | `0x0204b554` | Sets the bottom (sub) screen's overall brightness, used for fades to and from black or white. |
| `__sinit_0208c5dc` | `0x0208c5dc` | Start-up code, run once before the game begins, that builds the global debug console object (g_DebugConsole) in this file. |

### `src/main/dss/DssFix.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::Fix32::Fix32` | `0x0204ef24` | Fixed-point number (the DS has no decimals; this holds a value in a whole number): the empty constructor, which sets it to 0. |
| `dss::Fix32::Fix32` | `0x0204ef30` | Fixed-point number: constructor from an already scaled raw value, which stores it unchanged. |
| `dss::Fix32::Fix32` | `0x0204ef38` | Fixed-point number: constructor from a whole number, which shifts it up to the fixed-point scale (so 3 becomes 3.0). |
| `dss::Fix32::Fix32` | `0x0204ef44` | Fixed-point number: constructor from a decimal (float) value, which multiplies it by 4096 to get the stored value. |
| `dss::Fix32::Fix32` | `0x0204ef6c` | Fixed-point number: copy constructor, which copies the value from another one. |
| `dss::Fix32` | `0x0204ef78` | Fixed-point number: assigns a whole number, scaling it up to fixed point. |
| `dss::Fix32` | `0x0204ef84` | Fixed-point number: assigns an already scaled raw value as is. |
| `dss::Fix32` | `0x0204ef8c` | Fixed-point number: assigns a decimal (float) value, scaled by 4096. |
| `dss::Fix32` | `0x0204efb0` | Fixed-point number: assigns the value of another fixed-point number. |
| `dss::Fix32` | `0x0204efbc` | Fixed-point number: adds a plain integer amount to the stored value and returns the sum as a new number (seems to add to the raw value, not to the scaled whole number). |
| `dss::Fix32` | `0x0204efe0` | Fixed-point number: addition of two fixed-point numbers, returning the sum as a new one. |
| `dss::Fix32` | `0x0204f008` | Fixed-point number: adds a plain integer amount to this number in place. |
| `dss::Fix32` | `0x0204f018` | Fixed-point number: adds another fixed-point number to this one in place. |
| `dss::Fix32` | `0x0204f02c` | Fixed-point number: subtraction of two fixed-point numbers, returning the difference as a new one. |
| `dss::Fix32` | `0x0204f054` | Fixed-point number: subtracts another fixed-point number from this one in place. |
| `dss::Fix32` | `0x0204f068` | Fixed-point number: multiplies by a whole number (scaled up first), rounding the result, and returns it as a new number. |
| `dss::Fix32` | `0x0204f0a0` | Fixed-point number: multiplication of two fixed-point numbers with rounding, returned as a new number. |
| `dss::Fix32` | `0x0204f0d8` | Fixed-point number: multiplies this one by a whole number in place, with rounding. |
| `dss::Fix32` | `0x0204f0fc` | Fixed-point number: multiplies this one by another fixed-point number in place, with rounding. |
| `dss::Fix32` | `0x0204f120` | Fixed-point number: divides by a whole number (using the DS's hardware divider) and returns the result as a new number. |
| `dss::Fix32` | `0x0204f148` | Fixed-point number: division of two fixed-point numbers, returned as a new one. |
| `dss::Fix32` | `0x0204f170` | Fixed-point number: divides this one by a whole number in place. |
| `dss::Fix32` | `0x0204f18c` | Fixed-point number: divides this one by another fixed-point number in place. |
| `dss::Fix32` | `0x0204f1a8` | Fixed-point number: tests whether two numbers are equal. |
| `dss::Fix32` | `0x0204f1c0` | Fixed-point number: tests whether two numbers are different. |
| `dss::Fix32` | `0x0204f1d8` | Fixed-point number: tests whether this one is greater than another. |
| `dss::Fix32` | `0x0204f1f0` | Fixed-point number: tests whether this one is greater than or equal to another. |
| `dss::Fix32` | `0x0204f208` | Fixed-point number: tests whether this one is smaller than another. |
| `dss::Fix32` | `0x0204f220` | Fixed-point number: tests whether this one is smaller than or equal to another. |
| `dss::Fix32::sqrt` | `0x0204f238` | Fixed-point number: returns its square root as a new number, using the DS's hardware square root. |
| `dss::Fix32::getfloat` | `0x0204f258` | Fixed-point number: converts it to an ordinary decimal (float) by dividing the stored value by 4096. |
| `dss::Fix16::Fix16` | `0x0204f274` | Small (16 bit) fixed-point number: constructor from a whole number, scaled up to fixed point. |
| `dss::Fix16::Fix16` | `0x0204f284` | Small (16 bit) fixed-point number: copy constructor. |
| `dss::Fix16` | `0x0204f290` | Small (16 bit) fixed-point number: assigns a whole number, scaled up to fixed point. |
| `dss::Fix16` | `0x0204f29c` | Small (16 bit) fixed-point number: assigns a decimal (float) value, scaled by 4096. |
| `dss::Fix16` | `0x0204f2c0` | Small (16 bit) fixed-point number: assigns the value of another small fixed-point number. |
| `dss::Fix16` | `0x0204f2cc` | Small (16 bit) fixed-point number: assigns the value of a normal (32 bit) fixed-point number, cutting it down to 16 bits. |
| `dss::Fix16` | `0x0204f2d8` | Small (16 bit) fixed-point number: multiplies by a whole number with rounding and returns the result as a new number. |
| `dss::Fix16` | `0x0204f304` | Small (16 bit) fixed-point number: divides by a whole number and returns the result as a new number. |

### `src/main/dss/DssMath.cpp`

| Function | Address | What it does |
|---|---|---|
| `packRgba` | `0x0204f3bc` | Packs four colour or transparency values (red, green, blue, alpha) into one number, one byte each. |
| `degreeToAngle` | `0x0204f3d0` | Converts an angle in degrees into the 16 bit angle format the DS uses for rotations (a full circle spans the whole 16 bit range). |
| `__sinit_0208c67c` | `0x0208c67c` | Start-up code, run once before the game begins, that sets up the constant fixed-point values in this file (pi, half pi, 90, 180 and 360 degrees, 8 and 16). |

### `src/main/dss/DssUtils.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::sprintf` | `0x02050478` | The game's own printf-style text formatter: builds a text string from a format and extra values into a buffer. |
| `dss::strlen` | `0x020504a0` | Returns the length of a text string, using the SDK's string routine. |
| `dss::strcpy` | `0x020504ac` | Copies a text string into another buffer, using the SDK's string routine. |
| `dss::strcat` | `0x020504b8` | Appends one text string to the end of another, using the SDK's string routine. |
| `dss::strcmp` | `0x020504c4` | Compares two text strings and returns whether they are equal or which comes first, using the SDK's string routine. |
| `dss::strncmp` | `0x020504d0` | Compares the first n characters of two text strings, using the SDK's string routine. |
| `dss::strchr` | `0x020504dc` | Finds the first occurrence of a character in a text string; the engine's own wrapper around the standard library call. |
| `dss::memset` | `0x020504e8` | Fills a block of memory with a value using the DS's memory fill routine, and returns the block's address. |
| `dss::memcpy` | `0x02050500` | Copies a block of memory byte by byte using the DS's memory copy routine, and returns the destination address. |
| `dss::tolower` | `0x0205051c` | Turns an upper case letter A to Z into lower case; any other character is returned unchanged. |
| `dss::sprintf_s` | `0x02050530` | Writes formatted text into a buffer of known size. If the text does not fit, it leaves an empty string and returns -1, so a long line cannot overflow the buffer. |
| `dss::strcpy_s` | `0x02050588` | Safe string copy: copies text into a buffer of known size and ends it with a zero. Returns -1 if an argument is missing or the text is too long to fit, 0 on success. |
| `dss::strcat_s` | `0x02050600` | Safe string append: adds text to the end of a string held in a buffer of known size. Returns -1 and cuts the string if an argument is missing or the result would not fit, 0 on success. |

### `src/main/dss/DssVector.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::Fix32Vector3::Fix32Vector3` | `0x0204f55c` | Creates a 3D vector (three fixed point numbers x, y, z) with all three set to zero. |
| `dss::Fix32Vector3::Fix32Vector3` | `0x0204f58c` | Creates a 3D vector from three whole numbers, which become its x, y and z values. |
| `dss::Fix32Vector3::Fix32Vector3` | `0x0204f5e0` | Creates a 3D vector from three decimal (floating point) numbers, which are converted to the engine's fixed point format for x, y and z. |
| `dss::Fix32Vector3::set` | `0x0204f634` | Sets all three parts (x, y, z) of a 3D vector from three fixed point numbers. |
| `dss::Fix32Vector3::set` | `0x0204f664` | Sets all three parts of a 3D vector from three raw fixed point values; a tiny setter. |
| `dss::Fix32Vector3::set` | `0x0204f66c` | Sets all three parts of a 3D vector from three decimal numbers, converting them to the engine's fixed point format. |
| `dss::Fix32Vector3::setFix32` | `0x0204f69c` | Sets all three parts of a 3D vector directly from raw fixed point integers, with no conversion. |
| `dss::Fix32Vector3` | `0x0204f6cc` | Copies one 3D vector into another (the assignment operator). |
| `dss::Fix32Vector3` | `0x0204f6f8` | Adds two 3D vectors and returns the sum as a new vector. |
| `dss::Fix32Vector3` | `0x0204f76c` | Adds another 3D vector into this one, in place (the += operator). |
| `dss::Fix32Vector3` | `0x0204f798` | Subtracts one 3D vector from another and returns the difference as a new vector. |
| `dss::Fix32Vector3` | `0x0204f80c` | Subtracts another 3D vector from this one, in place (the -= operator). |
| `dss::Fix32Vector3` | `0x0204f838` | Multiplies a 3D vector by a fixed point number and returns the scaled vector as a new one. |
| `dss::Fix32Vector3` | `0x0204f8ac` | Multiplies a 3D vector by a whole number and returns the scaled vector as a new one. |
| `dss::Fix32Vector3` | `0x0204f920` | Multiplies this 3D vector by a fixed point number, in place. |
| `dss::Fix32Vector3` | `0x0204f94c` | Multiplies this 3D vector by a whole number, in place. |
| `dss::Fix32Vector3` | `0x0204f978` | Divides a 3D vector by a fixed point number and returns the result as a new vector. |
| `dss::Fix32Vector3` | `0x0204f9ec` | Divides a 3D vector by a whole number and returns the result as a new vector. |
| `dss::Fix32Vector3` | `0x0204fa60` | Divides this 3D vector by a whole number, in place. |
| `dss::Fix32Vector3` | `0x0204fa8c` | Tells whether two 3D vectors are equal (all three parts match). |
| `dss::Fix32Vector3` | `0x0204fad8` | Tells whether two 3D vectors differ (any of the three parts does not match). |
| `dss::Fix32Vector3` | `0x0204fb24` | Dot product of two 3D vectors: multiplies the matching parts and adds them up, giving one number that says how closely the two point the same way. |
| `dss::Fix32Vector3` | `0x0204fba0` | Cross product of two 3D vectors: returns a new vector at right angles to both, used for working out directions and facing in 3D. |
| `dss::Fix32Vector3::length` | `0x0204fc74` | Returns the length of this 3D vector, using the DS's square root routine. |
| `dss::Fix32Vector3::lengthsq` | `0x0204fc94` | Returns the squared length of this 3D vector (x times x plus y times y plus z times z), a cheaper way to compare distances because it needs no square root. |
| `dss::Fix32Vector3::length` | `0x0204fcf4` | Returns the distance between this 3D point and another one. |
| `dss::Fix32Vector3::lengthsq` | `0x0204fd1c` | Returns the squared distance between this 3D point and another one, a cheaper form that needs no square root. |
| `dss::Fix32Vector3::normalize` | `0x0204fd98` | Scales this 3D vector to length 1 so it only keeps its direction; a vector that is all zeros is left alone. |

### `src/main/dss/DualCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::DualCameraBase::DualCameraBase` | `0x02051bd4` | Sets up the pair of 3D cameras: both start at the same spot, looking down at a tilt, with the same distance and field of view. The second camera is the one used on odd frames. |
| `dss::DualCameraBase::updateCameraNo` | `0x02051c88` | Picks which of the two cameras is in use from whether the current display frame is odd or even, so they alternate frame by frame. |
| `dss::DualCameraBase::update` | `0x02051ca4` | Empty per-frame update for the camera pair; subclasses can fill it in. |
| `dss::DualCameraBase::calcPosition` | `0x02051ca8` | Works out the camera positions for this frame by picking the camera in use and then calculating the first camera's position from its angle and distance. |
| `dss::DualCameraBase::applyCamera` | `0x02051cbc` | Does a full camera refresh for this frame: update, work out the positions, then hand the result to the 3D hardware. |
| `dss::DualCameraBase::applyG3d` | `0x02051cd8` | Sends the camera in use to the DS 3D hardware: builds the perspective (how far things shrink with distance) and the look-at view from the camera's position, target and up direction. |
| `dss::DualCameraBase::setTarget` | `0x02051ddc` | Sets the point that one of the two cameras looks at (camera 0 or camera 1). |
| `dss::DualCamera::DualCamera` | `0x02051df4` | Creates the camera pair used for the 3D scene: the target starts at the origin, the vertical offset between the two cameras is zero, and the camera follows its target. |
| `dss::DualCamera::update` | `0x02051e70` | Empty per-frame update for this camera pair; nothing to do here. |
| `dss::DualCamera::calcPosition` | `0x02051e74` | Works out where both cameras sit this frame. The main camera either follows its target or looks along its direction; the second camera is a copy of it moved along the tilted up direction by the offset and aimed with an extra turn, so the two cameras show one continuous view. |
| `__sinit_0208c7e8` | `0x0208c7e8` | Start-up code that builds the file's constant camera numbers (fixed point values like 0.0625, 150 and 4) before the game runs. |

### `src/main/dss/Fog.cpp`

| Function | Address | What it does |
|---|---|---|
| `initFog` | `0x02046ab0` | Sets up the 3D fog at start: fog is turned off, and a fog strength table of 8 steps (getting stronger with distance) is loaded into the 3D hardware along with a fog color. |
| `setFogOffset` | `0x02046b28` | Stores the fog start distance for one of the two cameras (screens). |
| `setFogRate` | `0x02046b34` | Rebuilds the fog strength table for one of the two cameras from a rate: the higher the rate, the more quickly the fog thickens with distance (8 steps, capped at 127; the last step gets full strength). |
| `setFogColor` | `0x02046ba8` | Sets the fog color from red, green and blue values, packing them into the 3D hardware's fog color register. |
| `setFogEnable` | `0x02046bc4` | Turns the fog on or off and re-applies the basic fog settings to the 3D hardware. |
| `updateFog` | `0x02046be0` | Each frame, when fog is on, loads the fog distance and strength table of the camera whose turn it is (alternating by frame) into the 3D hardware. |
| `__sinit_0208c488` | `0x0208c488` | Start-up code for the fog file's static data; seems to set up the small fog value array before the game runs. |

### `src/main/dss/FollowCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `UnkCamera::UnkCamera` | `0x02051ffc` | Creates a free-look camera: it starts 10 units out on one axis with the up direction pointing straight up, no tilt, and a distance of 16. |
| `UnkCamera::update` | `0x02052058` | Empty per-frame update for this camera; nothing to do here. |
| `UnkCamera::calcPosition` | `0x0205205c` | Works out where this camera looks: turns a forward direction by the camera's tilt and turn angles, sets the up direction from its roll angle, and places the target that distance in front of the camera. |
| `__sinit_0208c830` | `0x0208c830` | Start-up code that builds this file's constant camera numbers and its one static camera before the game runs. |

### `src/main/dss/Font.cpp`

| Function | Address | What it does |
|---|---|---|
| `DssFont::DssFont` | `0x0204dea4` | Creates an empty font holder with no font loaded and a height of zero. |
| `DssFont::load` | `0x0204deac` | Loads a font from data in memory and remembers its height; it also sets the percent sign as the stand-in glyph for characters the font lacks, when the font has one. |
| `DssFont::drawChar` | `0x0204ded0` | Draws one character at a position in a color, or when there is no drawing surface only measures it and returns its width. A handful of special symbols are always drawn in color 7, whatever color was asked for. |

### `src/main/dss/GameRegion.cpp`

| Function | Address | What it does |
|---|---|---|
| `GameRegion::GameRegion` | `0x020464c4` | Builds the game region object: marks the region as 3 (the European release) and picks the matching game code name and ID. |
| `unkfunc_dqv_020464e8` | `0x020464e8` | Returns which region the game is set to (1 Japan, 2 USA, 3 Europe, judging by the setup function). |
| `GameRegion::setup` | `0x020464f8` | Fills in the four letter game code name and the game ID number that go with the current region (Japan, USA or Europe), or blanks them for an unknown region. |
| `GameRegion::getGGID` | `0x020465a0` | Returns the game ID number for the current region. |
| `__sinit_0208c448` | `0x0208c448` | Compiler generated start-up code that seems to build the global game region object before the game starts. |

### `src/main/dss/HeapLog.cpp`

| Function | Address | What it does |
|---|---|---|
| `HeapLog::unkfunc_02089214` | `0x0204c654` | Clears the heap log (a debug list of 256 memory blocks currently handed out) and switches logging on. |
| `HeapLog::unkfunc_02089250` | `0x0204c690` | Records a new memory block (address, size and who asked for it) in the first free slot of the heap log; if the log is full it builds the report text. |
| `HeapLog::unkfunc_020892cc` | `0x0204c710` | Removes a memory block from the heap log when it is freed, by finding the slot with that address; if none is found it builds the report text. |
| `HeapLog::unkfunc_0208934c` | `0x0204c794` | Builds a text report listing every memory block still in use (address, size, caller) and returns it, for finding memory leaks. |
| `HeapLog::unkfunc_020893e0` | `0x0204c828` | Marks every block currently in the heap log as old (state 1 becomes 2), so later reports show only blocks handed out since this call. |

### `src/main/dss/Matrix43.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::Matrix43::Matrix43` | `0x0204f414` | Creates a 4x3 matrix (used to place and turn 3D models) set to its starting value. |
| `dss::Matrix43::unkfunc_0208860c` | `0x0204f428` | Resets a 4x3 matrix to its starting value. |
| `dss::Matrix43` | `0x0204f434` | Creates a 4x3 matrix set to its starting value (another construction path). |
| `dss::Matrix43` | `0x0204f464` | Creates a 4x3 matrix set to its starting value (another construction path). |
| `dss::Matrix43` | `0x0204f48c` | Creates a 4x3 matrix set to its starting value (another construction path). |
| `dss::Matrix43::unkfunc_02088698` | `0x0204f4b4` | Sets the matrix to a rotation around one axis by the given angle, using the sine and cosine of the angle. |
| `dss::Matrix43::unkfunc_020886d0` | `0x0204f4ec` | Sets the matrix to a rotation around a second axis by the given angle, using the sine and cosine of the angle. |
| `dss::Matrix43::unkfunc_02088708` | `0x0204f524` | Sets the matrix to a rotation around a third axis by the given angle, using the sine and cosine of the angle. |

### `src/main/dss/MessageFind.cpp`

| Function | Address | What it does |
|---|---|---|
| `findMessage` | `0x0204c89c` | Looks up a text message by its ID in a loaded message file and returns where its text is, or nothing if the ID is outside the file or missing. It also remembers the last message found. |

### `src/main/dss/ModelResource.cpp`

| Function | Address | What it does |
|---|---|---|
| `ModelResource::ModelResource` | `0x02046c2c` | Creates an empty 3D model holder with no model file and no model yet. |
| `ModelResource::setup` | `0x02046c3c` | Gives the holder its model file and prepares it for drawing. |
| `ModelResource::cleanup` | `0x02046c48` | Frees the model's textures when the holder is no longer needed. |
| `ModelResource::reloadTexture` | `0x02046c54` | Throws away the model's textures and loads them again. |
| `ModelResource::setModelFile` | `0x02046c6c` | Stores the model file, loads its textures into video memory (unless told to skip this once), finds its models and applies a setting to each one so it can be drawn. |
| `ModelResource::unloadTexture` | `0x02046dbc` | Frees the model's textures and palettes from video memory. |
| `ModelResource::loadTexture` | `0x02046dc8` | Reserves video memory for the model's textures and palettes, uploads them, and links them to the model so it draws with its textures. |
| `ModelResource::releaseTexture` | `0x02046e98` | Unlinks the model's textures and gives its texture and palette video memory back. |
| `ModelResource::getModelFile` | `0x02046f30` | Returns the model file the holder was given. |
| `ModelResource::getModel` | `0x02046f38` | Returns the model found in the file. |
| `getLastModelTexture` | `0x02046f40` | Returns the texture set most recently loaded for any model. |

### `src/main/dss/OverlaySlot.cpp`

| Function | Address | What it does |
|---|---|---|
| `OverlaySlot::OverlaySlot` | `0x0204b56c` | Creates an overlay slot (a place to swap a block of game code in and out of memory) marked as empty. |
| `OverlaySlot::~OverlaySlot` | `0x0204b57c` | Overlay slot destructor; the compiled body is empty, so it does nothing. |
| `OverlaySlot::unkfunc_0208753c` | `0x0204b580` | Unloads whatever overlay the slot holds, then loads the requested overlay (a block of game code, such as a battle or menu mode) and remembers its ID. |
| `OverlaySlot::unkfunc_02087564` | `0x0204b5a8` | Unloads the overlay held by the slot, if any, and marks the slot empty. |
| `loadOverlay` | `0x0204b5d4` | Loads the overlay with the given ID into memory. |
| `unloadOverlay` | `0x0204b5e8` | Unloads the overlay with the given ID from memory. |

### `src/main/dss/Pad.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_0204b5fc` | `0x0204b5fc` | If the flag is set, turns on a bit (0x8000) in a global that is later compared to a fixed value; seems to be part of a button combination check. |
| `unkfunc_dqv_0204b61c` | `0x0204b61c` | Returns whether that same global equals one exact value; the pad reader uses it to ignore all buttons when it is true. Purpose seems to be a lockout or reset check. |
| `dss::Pad::init` | `0x0204b640` | Sets up the button reader: clears the record and playback state and the L button mask. |
| `dss::Pad::readKeys` | `0x0204b660` | Reads the buttons once per frame: cancels up+down and left+right pressed together, handles recording or replaying a button sequence (debug), works out newly pressed, released and auto repeating buttons, and finds the 8-way direction held. |
| `dss::Pad::update` | `0x0204baec` | Per frame button update: reads the buttons and, when the L mask option is on, hides the L/R bits from the game; while L is held it waits until L is let go or the reset combination is held. |
| `dss::Pad::pad` | `0x0204bbd8` | Returns the buttons currently held, after the mask. |
| `dss::Pad::padDir` | `0x0204bbe8` | Returns the held direction as a number 0 to 7 (up, up-right, right and so on clockwise). |
| `dss::Pad::edge` | `0x0204bbf0` | Returns the buttons newly pressed this frame, after the mask. |
| `dss::Pad::repeat` | `0x0204bc00` | Returns the buttons that count as pressed this frame including auto repeat while held, after the mask. |
| `dss::Pad::isResetComboHeld` | `0x0204bc10` | Returns whether exactly L, R, Select and Start are held, the soft reset combination. |
| `dss::Pad::setMaskL` | `0x0204bc24` | Turns the L button mask option on or off, which sets which button bits the game is allowed to see. |
| `dss::Pad::startRecord` | `0x0204bc44` | Empty function; starting a button recording does nothing in this version. |
| `dss::Pad::stopRecord` | `0x0204bc48` | Stops recording button presses: clears the on-screen debug label and returns to normal mode. |
| `dss::Pad::loadPlayBlock` | `0x0204bc78` | Loads the next block of recorded button presses from a file for replaying (a debug or demo feature), and stops the replay when the file runs out. Returns the bytes read. |
| `dss::Pad::startPlay` | `0x0204bd50` | Starts replaying recorded button presses from the beginning after a 60 frame wait; the given keys stay under live control. |
| `dss::Pad::startPlay` | `0x0204bd74` | Starts replaying recorded button presses from the beginning after a 60 frame wait; the given keys stay under live control (second copy of the same code). |
| `dss::Pad::restartPlay` | `0x0204bd98` | Restarts the replay from the beginning and counts one more loop. |
| `dss::Pad::getPlayKeys` | `0x0204bdb8` | Returns the next recorded button state for the replay; at the end marker it loads the next file block or loops back to the start. |
| `dss::Pad::recordKeys` | `0x0204be10` | Adds the button state of this frame to the record buffer and places the end marker after it. |
| `dss::Pad::stopPlay` | `0x0204be48` | Stops replaying button presses: clears the two debug labels and returns to normal mode. |
| `dss::Pad::clearRecord` | `0x0204be8c` | Empties the record buffer by setting its length to zero. |
| `dss::Pad::addRecordKeys` | `0x0204be98` | Appends the given button state to the record buffer several times (one entry per frame) and places the end marker. |
| `dss::Pad::addRecordPresses` | `0x0204bef0` | Appends scripted button presses to the record buffer: each press is the button held for 10 frames, then released for 10 frames, repeated the given number of times. |
| `__sinit_0208c5ec` | `0x0208c5ec` | Compiler generated start-up code that seems to build the global button reader object before the game starts. |

### `src/main/dss/PaletteEffect.cpp`

| Function | Address | What it does |
|---|---|---|
| `setPaletteEffectTexture` | `0x020491f8` | Remembers which model texture the palette effects should work on (stored in a global). |
| `setPaletteRgbRate` | `0x02049208` | Stores a red/green/blue multiplier (and a slot number) that tints colours, used by the field stage's colour setting. |
| `applyModelPaletteRgbRate` | `0x02049228` | Tints a 3D model's colour palette: copies the palette to a scratch buffer, multiplies each colour channel by the given red/green/blue rates, and uploads the result to video memory so the model changes colour on screen (used for lighting changes on the field and in towns). |
| `applyPaletteRgbRate` | `0x020492a0` | Multiplies every colour in a palette by separate red, green and blue rates and keeps each channel within the 0 to 31 range the DS screen can show. |
| `dss::clamp` | `0x0204949c` | Generic helper that keeps a value between a lower and an upper limit (used on fixed point numbers when changing palette colours). Source body not shown in the unit as a separate function. |
| `dss::max` | `0x020494fc` | Generic helper that returns the larger of two values (used on fixed point numbers in the palette code). |
| `dss::min` | `0x02049530` | Generic helper that returns the smaller of two values (used on fixed point numbers in the palette code). |
| `blendPaletteToColor` | `0x02049564` | Fades every colour in a palette toward one target colour by a blend amount (0 means unchanged, 1 means fully the target), keeping the channels in the valid range. Used for fade-to-colour effects on models. |
| `applyPaletteTone` | `0x02049868` | Recolours a palette with a colour tone: converts each colour to brightness plus tint and back, with one tint setting for a sepia look and another for a different muted tone. Used on character and model textures. |
| `clampFloat` | `0x02049a88` | Keeps a decimal number between a lower and an upper limit. |
| `maxFloat` | `0x02049aa0` | Returns the larger of two decimal numbers. |
| `minFloat` | `0x02049abc` | Returns the smaller of two decimal numbers. |
| `applyTexturePaletteRgbRate` | `0x02049ad8` | Tints a texture's palette (for example a character or monster sprite) by red/green/blue rates: copies its palette to a scratch buffer, applies the rates and uploads the result to video memory. |
| `blendModelPaletteToColor` | `0x02049b5c` | Fades a 3D model's palette toward a given colour by a blend amount and uploads the result to video memory, so the whole model shifts toward that colour on screen. |
| `applyModelPaletteSepia` | `0x02049c30` | Turns a 3D model's texture palette to sepia (an old brown photo look), then sends it to video memory and runs the pending transfers right away. |
| `applyPaletteSepia` | `0x02049c90` | Changes every colour in a model's palette to a sepia tone by rebuilding it from its brightness plus a fixed brown tint. |
| `__sinit_0208c590` | `0x0208c590` | Start-up routine for this file's global variables; seems to set up the palette tint rate (1, 1, 1 meaning no change) before the game runs. |

### `src/main/dss/Random.cpp`

| Function | Address | What it does |
|---|---|---|
| `dssrand::unkfunc_02080cec` | `0x0204f328` | Seeds the game's random number generator from the console's hardware entropy data, and sets the constants of its formula. Called once at start-up. |
| `dssrand::rand` | `0x0204f384` | Returns a random number below the given limit (or a full 16 bit random number when the limit is 0), stepping the game's random number generator each time. |

### `src/main/dss/RandomTable.cpp`

| Function | Address | What it does |
|---|---|---|
| `unkfunc_dqv_020506ac` | `0x020506ac` | Picks a random index using weights: each index gets as many entries as its weight in a table, then one entry is chosen at random. Used by the sugoroku (board game) code for weighted choices. |

### `src/main/dss/Render.cpp`

| Function | Address | What it does |
|---|---|---|
| `Render::Render` | `0x02048848` | Constructor for the object that draws a whole scene; clears one internal field. |
| `Render::Render` | `0x02048854` | Second copy of the same constructor for the object that draws a whole scene; clears one internal field. |
| `Render::setupRender` | `0x02048860` | Empties the draw lists: no camera, and no scenes, objects or animations registered. |
| `Render::cleanupRender` | `0x020488b4` | Clears the draw lists when the renderer is shut down: no camera, scenes, objects or animations remain. |
| `Render::drawAll` | `0x02048908` | Draws one full frame: resets the transform, draws the background gradient and the 2D sprites, applies the camera, draws the 3D scenes and objects, shades the lower screen if needed and updates animations. It also records how long each step took. |
| `Render::addScene` | `0x02048a7c` | Adds a scene to the first free slot of the draw list (up to 32 scenes). |
| `Render::removeScene` | `0x02048aa4` | Removes a scene from the draw list. |
| `Render::applyCamera` | `0x02048ad0` | Applies the current camera, if there is one, so the next 3D drawing is seen from its point of view. |
| `Render::drawScenes` | `0x02048ae8` | Draws every registered 3D scene in turn. |
| `Render::addObject` | `0x02048b24` | Adds an object to the first free slot of the draw list (up to 64 objects). |
| `Render::removeObject` | `0x02048b4c` | Removes an object from the draw list. |
| `Render::drawObjects` | `0x02048b80` | Draws every registered object in turn. |
| `Render::unkfunc_02085254` | `0x02048bb8` | Draws a second list of 32 items, but only when a camera is set; the purpose of that list is not identified. |
| `Render::updateAnimations` | `0x02048bfc` | Updates every registered animation once (up to 128 of them), advancing it for this frame. |
| `Render::addSprite` | `0x02048c2c` | Adds a 2D sprite to the first free slot of the sprite list (up to 128). |
| `Render::removeSprite` | `0x02048c54` | Removes a sprite from the sprite list. |
| `Render::drawSprites` | `0x02048c88` | Switches to flat 2D drawing and draws every registered sprite in turn. |
| `RenderScene::attachRender` | `0x02048cc4` | Attaches this scene to a renderer so it gets drawn each frame. |
| `RenderScene::detachRender` | `0x02048ce0` | Takes this scene off its renderer, if it has one, so it is no longer drawn. |

### `src/main/dss/RenderObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `Position::Position` | `0x02046f50` | Constructor for a position holder: sets its scale to 1 on all three axes (no stretching). |
| `Position::~Position` | `0x02046fac` | Destructor of the position holder; does nothing. |
| `Position::getPosition` | `0x02046fb0` | Returns the object's position (x, y, z). |
| `Position::getScale` | `0x02046fb8` | Returns the object's scale (how much it is stretched on each axis). |
| `RenderObject::RenderObject` | `0x02046fc0` | Constructor for a drawable object: polygon ID 0, fully opaque (31) and switched on. |
| `RenderObject::setPolygonAttr` | `0x02046fe8` | Sets the DS graphics hardware's drawing options for this object, including its polygon ID and its see-through level. |
| `RenderObject::setShadowMaskAttr` | `0x02047010` | Sets the drawing options for the mask half of a shadow (the part that marks where the shadow will fall). |
| `RenderObject::setShadowVolumeAttr` | `0x02047028` | Sets the drawing options for the volume half of a shadow (the part that darkens the marked area). |
| `RenderObject::setPolygonID` | `0x02047040` | Sets the object's polygon ID, a number the graphics hardware uses to tell objects apart. |
| `RenderObject::setAlpha` | `0x02047048` | Sets how see-through the object is (31 is solid). |
| `RenderObject::setRender` | `0x02047050` | Attaches the object to a renderer and adds it to that renderer's list so it gets drawn. |
| `RenderObject::removeRender` | `0x0204706c` | Removes the object from its renderer, if it has one, so it stops being drawn. |
| `RenderObject::getRender` | `0x02047094` | Returns the renderer this object is attached to. |
| `PolygonObject::setVertex` | `0x0204709c` | Copies the four corner points of a flat shape into the object. |
| `PolygonObject::setTexCoord` | `0x02047138` | Copies the four texture coordinates (which part of the picture is shown at each corner) into the object. |
| `PolygonObject::draw` | `0x020471a4` | Draws the object by drawing its flat textured shape. |
| `PolygonObject::drawPolygon` | `0x020471b0` | Draws a flat four cornered shape at the object's position, turned and scaled, with its texture (or no texture) and white colour. Skipped when the object is switched off or fully see-through. |
| `ShadowPolygon::draw` | `0x0204732c` | Draws a flat shadow shape at the object's position, turned and scaled, without a texture, in either the mask or the volume mode depending on a global setting. Skipped when the object is switched off. |
| `ShadowPolygon::drawVolume` | `0x0204748c` | Draws a shadow made of eight four cornered faces twice, first as the mask and then as the volume, so the hardware darkens the area they cover. Skipped when the object is switched off. |
| `ShadowPolygon::setVolumeVertex` | `0x02047670` | Stores the four corners of one face of the shadow volume at the given index. |
| `Billboard::Billboard` | `0x02047718` | Constructor for a billboard (a flat picture that always faces the camera): sets its scale to 1 and its colour to white along with its other starting values. |
| `Position::setScale` | `0x02047884` | Sets the same scale on all three axes of a drawable object's position block. |
| `Billboard::Billboard` | `0x020478b4` | Builds a billboard (a flat picture that is always turned to face the camera): scale 1 and plain white as the colour. |
| `Billboard::setVertex` | `0x02047a20` | Stores the four corner points of a billboard's rectangle. |
| `Billboard::getVertex` | `0x02047a8c` | Returns the billboard's stored corner points. |
| `Billboard::setTexCoord` | `0x02047a94` | Stores which part of the texture (the picture) a billboard shows, as four corner coordinates. |
| `Billboard::getTexCoord` | `0x02047b00` | Returns the billboard's stored texture coordinates. |
| `Billboard::setTexCoordOffset` | `0x02047b08` | Sets an offset that is added to the billboard's texture coordinates, used to slide or animate the picture across it. |
| `Billboard::updateDrawVertex` | `0x02047b2c` | Prepares the corners a billboard will actually draw this frame: copies the rectangle and adds the texture offset to each of the four texture coordinates. |
| `Billboard::setColor` | `0x02047c10` | Sets the colour a billboard is tinted with. |
| `Billboard::draw` | `0x02047c18` | Draws a billboard unless it is fully transparent: moves to its position, turns it to face the camera, scales it, picks its texture (or none) and sends one four-cornered quad to the 3D hardware. |
| `loadBillboardMatrix` | `0x02047d38` | Sets up the 3D matrix so the next shape faces the camera. It reads back the current combined matrix from the 3D hardware and re-sends it with only the position part kept, which removes the rotation. |
| `Sprite2D::Sprite2D` | `0x02047db0` | Builds a flat 2D picture object drawn through the 3D hardware: size, texture area, depth and rotation start at zero, and the tint at plain white. |
| `Sprite2D::Sprite2D` | `0x02047e1c` | Second compiled copy of the 2D picture object's constructor: size, texture area, depth and rotation start at zero, and the tint at plain white. |
| `Sprite2D::setPosition2D` | `0x02047e88` | Places a 2D picture on the screen at the given pixel position. |
| `Sprite2D::setPosition2D` | `0x02047e9c` | Second compiled copy of the 2D picture position setter: places the picture at the given pixel position. |
| `Sprite2D::setSize` | `0x02047ec0` | Sets the width and height of a 2D picture in pixels. |
| `Sprite2D::setUV` | `0x02047ecc` | Sets which rectangle of the texture a 2D picture shows. |
| `Sprite2D::draw` | `0x02047ee4` | Draws a 2D picture as a flat rectangle through the 3D hardware, only if it is enabled, not fully transparent and meant for the screen being drawn this frame (top or bottom). It positions, rotates around its centre, scales, picks the texture and sends the four corners. |
| `setupOrtho2D` | `0x0204813c` | Sets the 3D hardware up for flat 2D drawing: a view covering the whole 256 by 192 screen with no perspective and a fixed camera looking straight at it. |
| `setupOrtho2DFine` | `0x020481fc` | Variant of the flat 2D drawing setup with a finer depth scale and its own fixed camera, apparently for objects that need smaller depth steps. |
| `setupOrtho2DBackground` | `0x020482b8` | Variant of the flat 2D drawing setup with a different depth scale and camera, seems to be for backgrounds drawn behind everything else. |
| `drawBackgroundGradient` | `0x02048370` | Draws a full-screen background rectangle whose four corners can each have a different colour, so it fades smoothly. It uses one set of corner colours for one screen and another set for the other screen, and does nothing unless the gradient is switched on. |
| `setBackgroundColor` | `0x020485cc` | Sets a single flat background colour for both screens by giving every gradient corner the same colour, and switches the background on. |
| `setBackgroundGradient` | `0x02048640` | Sets the colour of each of the eight gradient corners (four per screen) from eight colour triples and switches the background on. |
| `setBackgroundGradientEnable` | `0x02048728` | Turns the gradient background on or off. |
| `drawSubScreenShade` | `0x02048738` | Darkens the lower screen with a full-screen black translucent rectangle, when that shade is switched on. It is skipped when the other screen is being drawn. |
| `Sprite2D::setColor` | `0x020487e0` | Sets the tint of a 2D picture from red, green and blue amounts of 0 to 31. |
| `Sprite2D::setColor` | `0x020487f0` | Second compiled copy of the 2D picture tint setter: packs red, green and blue amounts into one colour. |
| `Position::setRotationIdx` | `0x020487f8` | Stores the three rotation angles of an object's position block. |
| `Position::setRotation` | `0x02048814` | Stores the three rotation values of an object's position block. |
| `Position::setScale` | `0x02048824` | Second compiled copy of the scale setter: sets the same scale on all three axes of an object's position block. |
| `Position::setPosition` | `0x02048834` | Stores the position (x, y, z) of an object's position block. |
| `RenderObject::draw` | `0x02048844` | The empty default draw for a drawable object; kinds of objects that can be drawn replace it with their own. |
| `__sinit_0208c4a4` | `0x0208c4a4` | Start-up code that runs once before the game and sets up the file's global objects (the gradient corner colours and similar data); the exact contents are not identified. |

### `src/main/dss/ScreenPosition.cpp`

| Function | Address | What it does |
|---|---|---|
| `setWorldPosition` | `0x02052150` | Records a point in the 3D world in one of 64 slots, so its place on the screen can be worked out later. |
| `getScreenPosition` | `0x02052164` | Returns where a tracked world point landed on the screen, from the set belonging to the current screen buffer. |
| `updateScreenPositions` | `0x02052180` | Each frame, converts all 64 recorded 3D world points into screen positions, and marks a point as (-1, -1) when it cannot be shown. Used to attach 2D things such as marks or text to objects in the 3D world. |
| `dss::Vector2` | `0x020521d8` | Builds a pair of screen coordinates (x, y); only a trivial constructor. |
| `__sinit_0208c880` | `0x0208c880` | Start-up code that runs once before the game and sets up the global data of the screen position file. |

### `src/main/dss/SleepControl.cpp`

| Function | Address | What it does |
|---|---|---|
| `initSleep` | `0x0204bf48` | Turns sleep handling on and registers the two functions the system calls before and after the console goes to sleep. |
| `updateSleep` | `0x0204bfa4` | Each frame, handles sleeping: when the lid is closed it asks the system for sleep mode, and it carries out a pending request to switch the screens' power off or back on. |
| `setSleepEnabled` | `0x0204c08c` | Turns the sleep on lid close feature on or off. |
| `isSleepEnabled` | `0x0204c09c` | Returns whether the sleep on lid close feature is on. |
| `onPreSleep` | `0x0204c0ac` | Called by the system just before sleeping; does nothing. |
| `onPostSleep` | `0x0204c0b0` | Called by the system just after waking; does nothing. |

### `src/main/dss/SystemText.cpp`

| Function | Address | What it does |
|---|---|---|
| `initSystemText` | `0x0204e654` | Receives the five data blocks of the built-in system text font (character pictures and palettes) and flips the pictures of a block of 160 characters so they face the other way. |
| `getSystemTextData` | `0x0204e698` | Returns one of the system text font's data blocks by number. |
| `getSystemTextPalette` | `0x0204e6a4` | Returns one of the system text font's colour palette blocks by number. |
| `loadSystemTextChars` | `0x0204e6b0` | Loads the system text font's character pictures into screen memory for the chosen screens, with an extra copy for sub-screen use when the type asks for it. |
| `loadSystemTextPalettes` | `0x0204e74c` | Loads the system text font's colours into the background and sprite colour tables of the chosen screens, using a plain white-on-clear colour set when a palette is missing. |

### `src/main/dss/TextConvert.cpp`

| Function | Address | What it does |
|---|---|---|
| `initSjisTables` | `0x0204acc4` | Gives the text converter the two lookup tables it needs to translate between Unicode and Shift-JIS (the older Japanese text code) and clears the work buffer. |
| `convertUtf16ToUtf8` | `0x0204ace4` | Converts text from 16-bit characters to the 8-bit UTF-8 form; returns 0 if it meets an invalid character, 1 on success. |
| `unicodeToSjis` | `0x0204ad44` | Looks up the Shift-JIS code for one Unicode character: plain characters pass unchanged and anything not in the tables becomes a question mark. |
| `convertUtf8ToSjis` | `0x0204adb8` | Converts UTF-8 text to Shift-JIS into a buffer, stopping with failure if it would not fit or a character is invalid. |
| `convertSjisToUtf8` | `0x0204ae2c` | Converts Shift-JIS text to UTF-8 by looking each two-byte character up in the tables. |
| `translateChar` | `0x0204aeb4` | Swaps one character for its replacement using a pair of lists; unlisted characters stay as they are. |
| `translateText` | `0x0204aed0` | Copies UTF-8 text while replacing each character that appears in a pair of lists; returns 0 on an invalid character. |
| `translateTextPrefix` | `0x0204af38` | Like the text replacement above, but only the first few characters (the given count) are replaced and the rest are copied as they are. |
| `convertUtf8ToSjisWork` | `0x0204afa8` | Converts UTF-8 text to Shift-JIS into the shared work buffer and turns line breaks into a vertical bar character, returning the buffer. |

### `src/main/dss/TextureBillboard.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextureBillboard::unkfunc_02058680` | `0x0205071c` | Sets up a billboard that uses a texture: stores the texture, prepares it in video memory, and sets the billboard's corners and texture coordinates. Its original name is not known. |
| `TextureBillboard::unkfunc_020586c4` | `0x02050760` | Releases the video memory held by a billboard's texture (the flat picture that always faces the camera) by passing the request on to its texture object. |
| `TextureBillboard::unkfunc_020586d4` | `0x02050770` | Copies another texture's picture and colour data into the video memory of this billboard's texture, for swapping the image shown. |

### `src/main/dss/TextureObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextureObject::TextureObject` | `0x02049e94` | Constructor of a texture object (a 3D picture and its colours); it does nothing. |
| `TextureObject::~TextureObject` | `0x02049e98` | Destructor of a texture object; it does nothing. |
| `TextureObject::setupVram` | `0x02049e9c` | Gets a texture ready for drawing, once only: fixes its internal offsets, reserves room for it in the DS video memory and copies the picture and colours in. The flag picks the copy mode. |
| `TextureObject::relocate` | `0x02049ef0` | Turns the offsets stored in a loaded texture file into real memory addresses and rounds the picture and colour sizes up to what video memory allocates. Textures with a second colour set (the two see-through types) get the same treatment for it. |
| `alignSize` | `0x02049f7c` | Rounds a size up to the next multiple of a given power of two. |
| `TextureObject::freeVram` | `0x02049f90` | Gives a texture's picture and colour space back to video memory, if it was loaded, and marks it as no longer in video memory. |
| `TextureObject::allocVram` | `0x0204a004` | Reserves video memory for a texture's picture and colours (and the extra colour set for the see-through types) and remembers the addresses it got. |
| `TextureObject::transferToVram` | `0x0204a090` | Copies a texture's picture and colour data from main memory into the video memory slots reserved for it, including the extra colour set for the see-through types. |
| `TextureObject::transferFrom` | `0x0204a114` | Fills this texture's video memory from another texture object: from the other's own data if it is already in video memory, otherwise from the data stored inside the other file. |
| `TextureObject::getTexAddr` | `0x0204a1bc` | Returns where the texture's picture sits in video memory. |
| `TextureObject::getTexData` | `0x0204a1c4` | Returns where the texture's picture data sits in main memory. |
| `TextureObject::getPlttAddr` | `0x0204a1cc` | Returns where the texture's colour palette sits in video memory. |
| `TextureObject::getPlttData` | `0x0204a1d4` | Returns where the texture's colour palette data sits in main memory. |
| `TextureObject::getPlttSize` | `0x0204a1dc` | Returns the size of the texture's colour palette. |
| `TextureObject::setTexImageParam` | `0x0204a1e4` | Tells the 3D hardware to use this texture for the next shapes, with colour 0 of the palette treated as see-through. |
| `TextureObject::setTexImageParamNoTransparent` | `0x0204a21c` | Tells the 3D hardware to use this texture for the next shapes, with every palette colour drawn solid (no see-through colour). |
| `disableTexture` | `0x0204a250` | Turns texturing off for the next 3D shapes by writing a blank texture setting to the 3D hardware. |
| `TextureObject::setTexPlttBase` | `0x0204a264` | Tells the 3D hardware where this texture's palette is in video memory, using the unit the hardware expects (which depends on the picture format). |
| `TextureObject::setSubTexImageParam` | `0x0204a290` | For the two see-through texture types, tells the 3D hardware to use this texture with the matching alpha format (fine fade steps or coarse ones). |
| `TextureObject::setSubTexPlttBase` | `0x0204a300` | For the two see-through texture types, tells the 3D hardware where the extra palette is in video memory. |
| `TextureObject::getWidth` | `0x0204a340` | Returns the texture's width in pixels, decoded from the hardware's size code (8 up to 1024). |
| `TextureObject::getHeight` | `0x0204a38c` | Returns the texture's height in pixels, decoded from the hardware's size code (8 up to 1024). |

### `src/main/dss/TexturedSprite.cpp`

| Function | Address | What it does |
|---|---|---|
| `MenuSprite::MenuSprite` | `0x020519f4` | Constructor of a menu sprite (a picture drawn in a menu); it starts with no texture. |
| `MenuSprite::~MenuSprite` | `0x02051a10` | Destructor of a menu sprite; it just clears the texture link. |
| `MenuSprite::freeVram` | `0x02051a20` | Releases the video memory used by the menu sprite's picture. |
| `MenuSprite::transferToVram` | `0x02051a2c` | Copies the menu sprite's picture into video memory. |
| `MenuSprite::allocVram` | `0x02051a38` | Reserves video memory for the menu sprite's picture. |
| `MenuSprite::getTextureData` | `0x02051a44` | Returns the address of the menu sprite's picture data. |
| `MenuSprite::loadFile` | `0x02051a50` | Loads a picture file for the menu sprite by name and then sets the sprite up to show it. |
| `MenuSprite::setupTexture` | `0x02051a68` | Takes the loaded picture, puts it into video memory, and sets the sprite to the top left corner at the picture's full size, showing the whole picture. |
| `MenuSprite::unload` | `0x02051ac4` | Unloads the menu sprite: frees its video memory, discards the loaded file and forgets the texture. |
| `MenuSprite::attachRender` | `0x02051adc` | Adds the menu sprite to a renderer's list so it gets drawn with that renderer. |
| `MenuSprite::detachRender` | `0x02051af0` | Removes the menu sprite from the renderer it was attached to. |
| `MenuSprite::isLoaded` | `0x02051b04` | Tells whether a picture is currently loaded in the menu sprite. |
| `MenuSprite::setPosition` | `0x02051b14` | Moves the menu sprite to a position on screen. |
| `MenuSprite::setSize` | `0x02051b20` | Sets the width and height the menu sprite is drawn at. |
| `MenuSprite::setTexCoords` | `0x02051b2c` | Picks which part of the picture the sprite shows, as two corners in the picture. |
| `MenuSprite::setPosition` | `0x02051b40` | Moves the menu sprite to a position on screen (a second copy of the same setter). |
| `MenuSprite::draw` | `0x02051b68` | Draws the menu sprite. |
| `MenuSprite::setEnabled` | `0x02051b74` | Turns the menu sprite's drawing on or off. |
| `MenuSprite::setMainScreen` | `0x02051b78` | Makes the menu sprite show on the main screen only. |
| `MenuSprite::setSubScreen` | `0x02051b80` | Makes the menu sprite show on the sub screen (the touch screen) only. |
| `MenuSprite::setBothScreens` | `0x02051b88` | Makes the menu sprite show on both screens. |
| `MenuSprite::setAlpha` | `0x02051b90` | Sets how see-through the menu sprite is. |
| `MenuSprite::setPolygonID` | `0x02051ba0` | Sets the menu sprite's polygon ID, the number the 3D hardware uses to tell shapes apart for effects like outlines. |
| `MenuSprite::setDepth` | `0x02051bb0` | Sets the menu sprite's depth, which decides what it is drawn in front of. |
| `MenuSprite::setRotation` | `0x02051bb4` | Sets the menu sprite's rotation. |
| `MenuSprite::setColor` | `0x02051bbc` | Tints the menu sprite with a red, green and blue colour. |
| `MenuSprite::setColor` | `0x02051bc8` | Tints the menu sprite with a red, green and blue colour (a second copy of the same setter). |

### `src/main/dss/UnkMemory.cpp`

| Function | Address | What it does |
|---|---|---|
| `setCompressedData` | `0x0204c1ac` | Remembers where a block of compressed data is, ready for the unpack step. |
| `uncompressData` | `0x0204c1bc` | Unpacks the remembered compressed data into a destination, choosing the method (LZ, Huffman or run length) from the type nibble in its first byte, then flushes the data cache so the hardware sees the result. |
| `getUncompressedSize` | `0x0204c214` | Returns the unpacked size of a compressed block, read from its header (the remembered block if none is given). |
| `isCompressed` | `0x0204c230` | Tells whether a block of data starts with a compressed data header (one of four known types). |
| `uncompressAlloc` | `0x0204c278` | Allocates memory from the application heap for the unpacked size of a compressed block, unpacks into it and returns it. |
| `initHeap` | `0x0204c2b0` | Sets up the game's memory heaps at start-up: carves three regions out of the DS's memory arenas (program/system, system and application), sizes them depending on the mode, creates the allocators, records sizes and free space, and warns in the debug log if the program is too big. |
| `roundUp` | `0x0204c49c` | Rounds a value up to the next multiple of a power of two. |
| `freeSystemHeap` | `0x0204c4b0` | Frees a block from the system heap and records who freed it in the heap log (for debugging memory use). |
| `allocAppHeap` | `0x0204c504` | Allocates a block from the application heap with a given size and alignment, and records the request and who made it in the heap log. |
| `freeAppHeap` | `0x0204c568` | Gives a block of memory back to the game's main working heap and writes a note about it (tagged APP, with who asked) to the heap log used for debugging. |
| `dssAlloc` | `0x0204c5bc` | Asks the game's main working heap for a block of memory of the given size and alignment; just forwards to the heap allocator. |
| `dssFree` | `0x0204c5c8` | Frees a block of memory in the game's main working heap; just forwards to the heap free routine. |
| `getHeap0FreeSize` | `0x0204c5d4` | Returns how many bytes are still free in the first of the game's three memory heaps. |
| `getSystemHeapFreeSize` | `0x0204c5e4` | Returns how many bytes are still free in the second (system) memory heap. |
| `getAppHeapFreeSize` | `0x0204c5f4` | Returns how many bytes are still free in the third (application) memory heap, the one the game's own data is loaded into. |
| `getAppHeapTotalFreeSize` | `0x0204c604` | Returns the free space of the application heap, apparently the same figure as the previous getter. |
| `getHeap0` | `0x0204c614` | Returns a pointer to the first heap's handle inside the heap object. |
| `getSystemHeap` | `0x0204c618` | Returns a pointer to the system heap's handle inside the heap object. |
| `getAppHeap` | `0x0204c620` | Returns a pointer to the application heap's handle inside the heap object. |
| `markHeapBlocks` | `0x0204c628` | Asks the heap log to mark the memory blocks currently in use, a debugging aid for spotting leaks. |
| `freeSystemMemory` | `0x0204c63c` | Frees a block of memory from the system heap of the game's global heap object. |

### `src/main/dss/Utf8Iterator.cpp`

| Function | Address | What it does |
|---|---|---|
| `TextIterator::TextIterator` | `0x0204a7e4` | Sets up an empty text walker (a helper that steps through a string character by character): no text, position zero, nothing counted yet. |
| `TextIterator::setText` | `0x0204a800` | Points the text walker at a string and rewinds it to the start, forgetting any earlier character count or length. |
| `TextIterator::setBuffer` | `0x0204a814` | Points the text walker at a writable buffer of a given size and rewinds it, so characters can be added to it later. |
| `TextIterator::initBuffer` | `0x0204a828` | Same as setting a buffer, and also empties it by writing the end-of-text marker at the start. |
| `TextIterator::getCount` | `0x0204a848` | Returns how many characters the text holds, counting them only the first time and remembering the answer. |
| `TextIterator::getLength` | `0x0204a864` | Returns the text's length in bytes, working it out only the first time and remembering the answer. |
| `TextIterator::truncate` | `0x0204a880` | Cuts the text short at a given position by writing the end marker there, and forgets the saved count and length. |
| `Utf16Iterator::Utf16Iterator` | `0x0204a88c` | Sets up a text walker for 16 bit text (two bytes per character). |
| `Utf16Iterator::getChar` | `0x0204a8a4` | Reads the 16 bit character at the walker's current position. |
| `Utf16Iterator::putChar` | `0x0204a8b8` | Adds one character to the end of the 16 bit text, followed by a new end marker, unless the buffer has no room left. Returns whether it fit. |
| `Utf16Iterator::nextChar` | `0x0204a900` | Moves the 16 bit text walker forward by one character; returns 0 if it was already at the end of the text. |
| `Utf16Iterator::prevChar` | `0x0204a91c` | Moves the 16 bit text walker back by one character; returns 0 if it was already at the start. |
| `Utf16Iterator::countChars` | `0x0204a930` | Counts the characters in the 16 bit text by walking from the start to the end, then puts the position back where it was. |
| `Utf16Iterator::getByteLength` | `0x0204a964` | Returns the size in bytes of the 16 bit text (twice the character count), or 0 when there is no text. |
| `Utf8Iterator::Utf8Iterator` | `0x0204a978` | Sets up a text walker for UTF-8 text (a format where characters take one to three bytes). |
| `Utf8Iterator::getChar` | `0x0204a990` | Reads the UTF-8 character at the walker's current position and turns it into a single 16 bit character code. |
| `Utf8Iterator::putChar` | `0x0204a9a0` | Adds one character to the end of the UTF-8 text, encoding it as one to three bytes, unless the buffer is nearly full. Returns whether it fit. |
| `Utf8Iterator::nextChar` | `0x0204a9ec` | Moves the UTF-8 text walker past the current character, however many bytes it takes; returns 0 at the end of the text or on a broken character. |
| `Utf8Iterator::prevChar` | `0x0204aa18` | Moves the UTF-8 text walker back to the start of the previous character by stepping back over the continuation bytes; returns 0 if already at the start. |
| `Utf8Iterator::countChars` | `0x0204aa4c` | Counts the characters in the UTF-8 text by walking from the start to the end, then restores the position. |
| `Utf8Iterator::getByteLength` | `0x0204aa84` | Returns the size in bytes of the UTF-8 text by scanning for the end marker, or 0 when there is no text. |
| `Utf8Iterator::isLeadByte` | `0x0204aaa4` | Tells whether a byte starts a new UTF-8 character rather than continuing one. |
| `Utf8Iterator::getCharSize` | `0x0204aab8` | Looks at the first byte of a UTF-8 character and returns how many bytes it takes (1 to 3), 0 for the end marker, or -1 if it is not valid. |
| `Utf8Iterator::decodeChar` | `0x0204aae8` | Decodes a UTF-8 character of one to three bytes into a single 16 bit character code; returns 0 for the end marker and 0xffff for an invalid one. |
| `Utf8Iterator::encodeChar` | `0x0204ab60` | Writes a 16 bit character code into a buffer as one to three UTF-8 bytes plus an end marker, and returns how many bytes the character took. |
| `readNextWord` | `0x0204abcc` | Reads the next word out of a piece of text into a UTF-8 buffer: skips leading separators, then copies characters until a space, line break or punctuation mark. Returns whether any word was found; the bad word list code uses it to read its entries. |

### `src/main/dss/VramManager.cpp`

| Function | Address | What it does |
|---|---|---|
| `VramTransferManager::VramTransferManager` | `0x0204a50c` | Sets up the video memory transfer manager with its counters cleared and transfers set to happen during the screen's refresh gap. |
| `VramTransferManager::~VramTransferManager` | `0x0204a524` | The manager's clean-up routine, which does nothing. |
| `VramTransferManager::initTransferQueue` | `0x0204a528` | Prepares the queue that holds up to 128 pending copies into video memory. |
| `VramTransferManager::initVramManagers` | `0x0204a53c` | Sets up the allocators for texture memory and palette memory of the given sizes. When the texture area is 256 KB it also allocates and frees two 128 KB blocks, seemingly to fix how the space is laid out. |
| `VramTransferManager::unkfunc_02086278` | `0x0204a5f0` | An empty function that does nothing. |
| `VramTransferManager::allocTexVram` | `0x0204a5f4` | Reserves a block of texture memory in video memory and returns a handle to it. |
| `VramTransferManager::freeTexVram` | `0x0204a618` | Releases a block of texture memory, given its handle. |
| `VramTransferManager::getTexVramAddr` | `0x0204a634` | Works out the address in video memory of a texture block from its handle. |
| `VramTransferManager::getTexVramSize` | `0x0204a640` | Works out the size in bytes of a texture block from its handle. |
| `VramTransferManager::allocPlttVram` | `0x0204a658` | Reserves a block of palette (colour table) memory in video memory, adds its size to the used total, and returns a handle. |
| `VramTransferManager::freePlttVram` | `0x0204a690` | Releases a block of palette memory, given its handle, and takes its size off the used total. |
| `VramTransferManager::getPlttVramAddr` | `0x0204a6cc` | Works out the address in video memory of a palette block from its handle. |
| `VramTransferManager::getPlttVramSize` | `0x0204a6d8` | Works out the size in bytes of a palette block from its handle. |
| `VramTransferManager::transferToVram` | `0x0204a6f0` | Copies graphics data into video memory. In the normal mode it queues the copy for the screen's refresh gap (and runs it at once if asked). Otherwise it copies in chunks of at most 32 KB, waiting for the right moment before each one. |
| `VramTransferManager::doTransfers` | `0x0204a7cc` | Runs all the queued video memory copies and clears a pending flag. |
| `__sinit_0208c5b0` | `0x0208c5b0` | Start-up code that builds the game's single video memory transfer manager object before the game runs. |

### `src/main/dss/VramRequest.cpp`

| Function | Address | What it does |
|---|---|---|
| `OamBuffer::init` | `0x0204db88` | An empty set-up function for the sprite list buffer; it does nothing. |
| `OamBuffer::clear` | `0x0204db8c` | Empties the sprite list buffer for a new frame: fills the entries with a blank value, remembers how many were used last frame, and resets the count to zero. |
| `OamBuffer::requestTransfer` | `0x0204dbb0` | Asks for the sprite list to be copied into video memory. |
| `OamBuffer::allocEntry` | `0x0204dbc4` | Hands out the next free sprite entry in the buffer and counts it as used. |
| `PaletteBuffer::requestTransfer` | `0x0204dbd4` | Asks for the colour palette buffer to be copied into video memory. |
| `PaletteBuffer::setColor` | `0x0204dbe8` | Stores one colour into the palette buffer, chosen by palette number and the colour's place in that palette of 16. |
| `PaletteBuffer::loadColors` | `0x0204dbf4` | Copies a block of palette colours into one slot of the palette buffer (16 colours per slot), starting at the given colour. |
| `VramRequestQueue::init` | `0x0204dc0c` | Empties the queue of pending video memory copy requests (128 slots) and resets its counters. |
| `flushVramRequests` | `0x0204dc28` | Carries out every pending video memory copy request in one go, then records how many bytes were copied and how many screen lines that took (read from the display's line counter), seemingly for performance checking. |
| `requestCompressedVramCopy` | `0x0204dc6c` | Queues a copy of compressed data into video memory: unpacks it into a temporary buffer first and hands that buffer to the request so it is freed after the copy. Frees it and gives up if the queue is full. |
| `requestVramCopy` | `0x0204dca8` | Queues a copy of data into a video memory area (palette, tile, tile map or sprite memory, chosen by type) by taking the first free request slot. Returns the request, or nothing if all 128 slots are busy. |
| `VramRequestQueue::getDestination` | `0x0204dcec` | Turns a video memory kind number into the address where the copy should go: the background tiles and tile maps for each layer on either screen, palettes, and sprite memory. Returns nothing for an unknown kind. |
| `VramRequestQueue::executeRequest` | `0x0204dde4` | Performs one queued copy into video memory, frees the temporary buffer if the request owned one, marks the slot free and returns the number of bytes copied. |
| `getBgCharVramType` | `0x0204de14` | Gives the video memory kind for the tile pictures (character data) of a background layer: layers 0 to 3 on one screen and 4 to 7 on the other. Returns -1 for anything else. |
| `getBgScreenVramType` | `0x0204de5c` | Gives the video memory kind for the tile map (screen data) of a background layer: layers 0 to 3 on one screen and 4 to 7 on the other. Returns -1 for anything else. |
| `__sinit_0208c640` | `0x0208c640` | Start-up code the compiler generated for this file's global objects; it builds the video request queue before the game runs. |

### `src/main/dss/arrayToIndex.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::arrayToIndex` | `0x02012948` | Weighted pick: treats the array as weights, adds them up as running totals, and returns which entry the given value falls into (entries with weight 0 are skipped). Likely used with a random number. |

### `src/main/dss/arrayToMinIndex.cpp`

| Function | Address | What it does |
|---|---|---|
| `dss::arrayToMinIndex` | `0x020129e8` | Returns the position of the smallest value in an array (values of 10000 or more are ignored), or -1 if none qualifies. |
