# main: The main program: src/main/object

[Back to the modules](../README.md)

### `src/main/object/BillboardCharacter.cpp`

| Function | Address | What it does |
|---|---|---|
| `BillboardCharacter::BillboardCharacter` | `0x020555d0` | Creates a billboard character (a flat picture of a person or monster that always faces the camera) with default settings: a 32 by 32 pixel size, no flags, no picture loaded yet. |
| `BillboardCharacter::setSize` | `0x02055680` | Sets the width and height, in pixels, of the character's flat picture. |
| `BillboardCharacter::setTexture` | `0x0205568c` | Takes a packed file of pictures (one per viewing direction), remembers each one, and builds the flat four-cornered shape and picture coordinates the character is drawn on, sized from its width and height. |
| `BillboardCharacter::resetTexture` | `0x02055a34` | Rebuilds the character's pictures from the file it already holds and forgets which picture was showing, so the next draw picks one again. |
| `BillboardCharacter::freeTexture` | `0x02055a60` | Releases the character's picture from the video memory used for 3D drawing. |
| `BillboardCharacter::getTexture` | `0x02055a70` | Returns the picture for one viewing direction, or nothing if the number is past the last picture. |
| `BillboardCharacter::setup` | `0x02055a88` | Loads the named picture file for this character and then sets up its textures. |
| `BillboardCharacter::setupTexture` | `0x02055ab0` | Finishes preparing a freshly loaded character: turns it on, builds its pictures, resets the walking animation, applies the standard scale and sizes and starts its ground shadow. |
| `BillboardCharacter::cleanup` | `0x02055b9c` | Tears the character down: removes it from drawing, frees its picture and shadow, and clears its flags so it is off. |
| `BillboardCharacter::draw` | `0x02055bd8` | Draws the character each frame: scales it for camera distance, turns it to face the camera, applies any palette colour fade, steps the animation, draws the shadow if on, then the body unless it is hidden. |
| `BillboardCharacter::execute` | `0x02055cd4` | Steps the character's walking animation by one frame (twice as fast when wriggling), moving to the next animation frame when its time is up and looping at the end. Does nothing while all animation is paused. |
| `BillboardCharacter::startAnimation` | `0x02055d7c` | Shows one frame of the animation by shifting the picture window sideways to that frame's slot. |
| `BillboardCharacter::setRotate` | `0x02055da8` | Sets which way the character is facing. |
| `BillboardCharacter::getDirection` | `0x02055db0` | Returns which way the character is facing. |
| `BillboardCharacter::setTextureIndex` | `0x02055db8` | Switches the character to the picture for a given viewing direction, unless it is already showing and no reload was asked for. |
| `BillboardCharacter::setCameraDirection` | `0x02055e04` | Works out which of the character's pictures to show (4 or 8 directions, or a sleeping pose) from the angle between the camera and the way the character faces, and turns the shadow to match. |
| `BillboardCharacter::setPosition` | `0x02056000` | Moves the character; if its shadow is set to stay with it, the shadow moves too. |
| `BillboardCharacter::setShadowPos` | `0x02056034` | Places the character's shadow at a given position. |
| `BillboardCharacter::setStaticShadowType` | `0x0205604c` | Sets the style of shadow used by all characters. |
| `BillboardCharacter::setShadowAlpha` | `0x0205605c` | Sets how see-through the character's shadow is. |
| `BillboardCharacter::setDisplayEnable` | `0x02056074` | Turns the character's "enabled for display" flag on or off. |
| `BillboardCharacter::setDisplay` | `0x0205608c` | Turns the character's "display" flag on or off. |
| `BillboardCharacter::isDisplay` | `0x020560a4` | Tells whether the character's display flag is on. |
| `BillboardCharacter::isDisplayEnable` | `0x020560b8` | Tells whether the character's display-enable flag is on. |
| `BillboardCharacter::setShadowStay` | `0x020560cc` | Chooses whether the shadow follows the character's position automatically. |
| `BillboardCharacter::setAnimFlag` | `0x020560e4` | Chooses the animation mode: 1 animates normally, 2 animates only while the global all-character animation is on, anything else stops it. |
| `BillboardCharacter::setNearFlag` | `0x02056138` | Turns the "near" flag on or off; its exact effect is not clear from this function. |
| `BillboardCharacter::setShadowFlag` | `0x02056150` | Turns the character's shadow drawing on or off. |
| `BillboardCharacter::setBoxTestOff` | `0x02056168` | Hides or shows the character's body while leaving other parts, such as the shadow, alone (named for a box test). |
| `BillboardCharacter::setSleepFlag` | `0x02056180` | Puts the character into or out of a sleeping pose; going to sleep jumps to the second animation frame. |
| `BillboardCharacter::setWriggleFlag` | `0x020561b8` | Turns the wriggle flag on or off, which makes the animation run at double speed. |
| `BillboardCharacter::setScaleByDistance` | `0x020561d0` | Adjusts the character's size by its distance from the camera so it keeps the same apparent size as the camera moves. |
| `BillboardCharacter::setCamera` | `0x02056264` | Sets the camera that all billboard characters face and measure distance from. |
| `BillboardCharacter::getCamera` | `0x02056274` | Returns the camera that billboard characters use. |
| `BillboardCharacter::setAllCharaAnim` | `0x02056284` | Turns the global switch on or off that lets characters set to neutral animation play their animation. |
| `BillboardCharacter::isAllAnimation` | `0x020562b4` | Tells whether the global all-character animation switch is on. |
| `BillboardCharacter::setPaletteRgbRate` | `0x020562d0` | Stores the red, green and blue rates used to tint the character's picture palette. |
| `BillboardCharacter::setPaletteAnim` | `0x020562e0` | Turns the palette tint animation on or off for the character. |
| `BillboardCharacter::reload` | `0x020562f8` | Asks the character to reload its picture at the next chance and restarts its shadow. |
| `CharacterShadow::CharacterShadow` | `0x02056324` | Creates a character shadow object with its default values. |
| `dss::Vector3` | `0x02056418` | Constructor for a three-part vector of 16-bit fixed point numbers (x, y, z positions or directions); seems to set it to a starting value. |
| `CharacterShadow::~CharacterShadow` | `0x02056454` | Destructor for a character shadow; it has nothing of its own to release. |
| `CharacterShadow::reload` | `0x0205646c` | Reloads the shared shadow data by unloading it and loading it again. |
| `CharacterShadow::load` | `0x0205647c` | Loads the shared shadow picture from the common texture file into video memory and builds eight side-facing wall shapes around a circle, used to draw the shadow as a volume. |
| `CharacterShadow::unload` | `0x0205678c` | Frees the shared shadow picture from video memory and unloads its file. |
| `CharacterShadow::setup` | `0x020567b0` | Sets a shadow up: picks its style, gives it the shared flat shape and picture, sets a faint transparency, lifts it slightly above the ground and applies the shared size. |
| `CharacterShadow::unkfunc_02049f70` | `0x02056824` | An empty function that does nothing. |
| `CharacterShadow::draw` | `0x02056828` | Draws the shadow. In the flat style it draws one picture nudged a little along its turn direction; in the other style it draws the volume shape. Does nothing if shadows are off or fully transparent. |
| `CharacterShadow::setType` | `0x02056900` | Sets the style of shadow used by all characters. |
| `CharacterShadow::isEnable` | `0x02056910` | Returns whether shadows are currently turned on. |
| `CharacterShadow::getScale` | `0x02056920` | Returns the shared size used for all shadows. |
| `CharacterShadow::setPosition` | `0x02056958` | Places the shadow at a position, set a little above that point so it does not sink into the ground. |
| `ShadowPolygon::ShadowPolygon` | `0x02056978` | Constructor for one shadow polygon (one wall of the shadow volume); 32 of them are kept in a shared array. Source not found, so details are unclear. |
| `ShadowPolygon::~ShadowPolygon` | `0x02056ac0` | Destructor for one shadow polygon. |
| `__arraydtor$1250` | `0x02056ad8` | Compiler generated helper that runs the destructor of each shadow polygon in the shared array of 32 when the program shuts down. |
| `_ZThn20_N15CharacterShadow11setPositionERKN3dss12Fix32Vector3E` | `0x02056afc` | Compiler generated stub: adjusts the object pointer by 20 bytes and passes on to the shadow's setPosition (needed for the multiple inheritance layout). |
| `_ZThn20_N18BillboardCharacter11setPositionERKN3dss12Fix32Vector3E` | `0x02056b0c` | Compiler generated stub: adjusts the object pointer by 20 bytes and passes on to the billboard character's setPosition (needed for the multiple inheritance layout). |
| `__sinit_0208c980` | `0x0208c980` | Start-up code the compiler generates for this file: it runs the constructors of the file's shared objects (such as the array of 32 shadow polygons) before the game begins. |

### `src/main/object/DSSACharacter.cpp`

| Function | Address | What it does |
|---|---|---|
| `DSSACharacter::DSSACharacter` | `0x0205234c` | Creates a DSSA character (an animated model character) with its flags cleared and its animation set to the first one. |
| `DSSACharacter::DSSACharacter` | `0x020523b0` | Second compiled copy of the DSSA character constructor: clears the flags and starts at the first animation. |
| `DSSACharacter::~DSSACharacter` | `0x02052414` | Constructor of a DSSA character (an animated 2D figure made of parts, drawn through the DS 3D hardware): clears its flags and starts it on animation 0. |
| `DSSACharacter::~DSSACharacter` | `0x02052450` | A second compiled copy of the DSSA character constructor: clears its flags and starts it on animation 0. |
| `DSSACharacter::setupData` | `0x0205248c` | Loads a character's picture data into video memory and then hands it, together with the animation data, to the texture setup. |
| `DSSACharacter::setupTexture` | `0x020524c8` | Hooks a DSSA character up to its picture and its animation file: sets up its colour palette, then for every animation slot that has data, loads it and gives it the picture and palette. The first usable animation becomes the starting one. |
| `DSSACharacter::setupTexture` | `0x02052594` | A second compiled copy of the character texture setup: attaches the picture and palette to every animation slot that has data and picks the first usable one as the starting animation. |
| `DSSACharacter::cleanup` | `0x020526bc` | Releases a DSSA character: frees its palette and picture memory, shuts down each animation slot in use and any streamed animation data, and forgets the animation file. |
| `DSSACharacter::unkfunc_dqv_02052754` | `0x02052754` | For characters whose animation is streamed from many small files: when the current piece has finished playing, loads the next file into the spare slot and switches to it, so long animations play back to back. |
| `DSSACharacter::draw` | `0x020528c0` | Per-frame work for a DSSA character: draws the current animation, advances it, feeds the streaming, moves on to the follow-up animation when one ends, and runs the fade in, fade out and blinking effects chosen through the special animation numbers. |
| `DSSACharacter::start` | `0x02052d30` | Starts an animation on the character. Some numbers (0x1f to 0x26) are not real animations but special effects such as fade in, fade out, blinking or hiding; other numbers start that animation and queue the first one to return to afterwards unless it should loop. Returns false if there is no such animation. |
| `DSSACharacter::setAlpha` | `0x02052fdc` | Sets the current animation's transparency from a 0 to 31 level, converting it to the engine's fixed point fraction. |
| `DSSACharacter::isEnable` | `0x02053040` | Tells whether an animation slot has any data in the character's animation file. |
| `DSSACharacter::getCurrentFrame` | `0x02053074` | Returns which frame the current animation is on. |
| `DSSACharacter::getMaxFrame` | `0x02053088` | Returns how many frames the current animation has. |
| `DSSACharacter::getNullPosition` | `0x0205309c` | Returns the position of a marked anchor point (a null point, such as where to attach an effect) of one animation. |
| `DSSACharacter::setCurrentFrame` | `0x020530b8` | Jumps one animation to a given frame. |
| `DSSACharacter::setScale` | `0x020530d4` | Sets the size of the character by applying the same scale to all its animation slots. |
| `DSSACharacter::setCameraType` | `0x0205311c` | Chooses how the character is placed relative to the camera, setting the same camera type on all its animation slots. |
| `DSSACharacter::pause` | `0x02053138` | Pauses or resumes all of the character's animations. |
| `__arraydtor$1108` | `0x02053168` | Compiler made helper that runs the clean-up on each object of the character's array of animation slots when the array is destroyed. |
| `__sinit_0208c8b4` | `0x0208c8b4` | Start-up code for this file: builds its static data (the streaming bookkeeping and the two streamed animation file holders) before the game runs. |

### `src/main/object/DSSAObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `DSSAParts::getPartsIndex` | `0x0205318c` | Returns which cut-out picture piece this part of the animation uses. |
| `DSSAParts::getType` | `0x02053194` | Returns the kind of part (the low four bits of its flags), for example a normal piece or a position-only marker. |
| `DSSAParts::getPosX` | `0x020531a0` | Returns the part's horizontal position in the engine's fixed point format. |
| `DSSAParts::getPosY` | `0x020531ac` | Returns the part's vertical position in the engine's fixed point format. |
| `DSSAParts::getScaleX` | `0x020531b8` | Returns the part's horizontal scale. |
| `DSSAParts::getScaleY` | `0x020531c0` | Returns the part's vertical scale. |
| `DSSAParts::getAngle` | `0x020531c8` | Returns the part's rotation angle. |
| `DSSAParts::getTrans` | `0x020531d0` | Returns the part's transparency value. |
| `DSSAParts::getPriority` | `0x020531d8` | Returns the part's draw order (priority) in fixed point format. |
| `DSSAParts::getFlipX` | `0x020531e4` | Tells whether the part is drawn mirrored left to right. |
| `DSSAParts::getFlipY` | `0x020531f8` | Tells whether the part is drawn flipped upside down. |
| `DSSAParts::getAlpha` | `0x0205320c` | Tells whether the part uses the alpha (smooth transparency) picture rather than the normal one. |
| `DSSAParts::print` | `0x02053220` | Empty debug print for a part; does nothing. |
| `DSSAData::DSSAData` | `0x02053224` | Constructor of the animation data holder: clears the table of the ten named anchor points. |
| `DSSAData::~DSSAData` | `0x02053244` | Destructor of the animation data holder; does nothing. |
| `DSSAData::setup` | `0x02053248` | Reads a DSSA animation file: records the part count and frame count, finds the per-piece info, notes where the marked anchor points are, then prepares the part lists for every frame. |
| `DSSAData::cleanup` | `0x02053314` | Clean-up for the animation data holder; nothing to release. |
| `DSSAData::setParts` | `0x02053318` | Prepares the list of parts for one frame by looking up where that frame's data starts in the file. |
| `DSSAData::setParts` | `0x02053338` | A second compiled copy of the per-frame part list setup, finding the frame's data in the file. |
| `DSSAData::getParts` | `0x02053360` | Returns one part of the current frame's part list. |
| `DSSAData::getAreaTop` | `0x0205336c` | Returns the top edge of a picture piece's area on the sheet. |
| `DSSAData::getAreaLeft` | `0x0205337c` | Returns the left edge of a picture piece's area on the sheet. |
| `DSSAData::getAreaBottom` | `0x0205338c` | Returns the bottom edge of a picture piece's area on the sheet. |
| `DSSAData::getAreaRight` | `0x0205339c` | Returns the right edge of a picture piece's area on the sheet. |
| `DSSAData::getOriginX` | `0x020533ac` | Returns the horizontal origin (pivot point) of a picture piece. |
| `DSSAData::getOriginY` | `0x020533bc` | Returns the vertical origin (pivot point) of a picture piece. |
| `DSSAData::getNullIndex` | `0x020533cc` | Returns which part is the anchor point with the given number. |
| `DSSAObject::DSSAObject` | `0x020533d8` | Constructor of a single DSSA animation: starts with no data, no palette and cleared flags. |
| `DSSAObject::~DSSAObject` | `0x0205342c` | Destructor of a single DSSA animation; the compiled copy shares the constructor's body, which clears its fields. |
| `DSSAObject::setup` | `0x0205344c` | Loads an animation file into this object: starts at frame 0, fully opaque, reads the file, and sets every part to be shown. |
| `DSSAObject::setTexture` | `0x020534cc` | Gives the animation its picture. If a colour tone is active, it also tints the picture's palette and re-sends the picture to video memory when needed. |
| `DSSAObject::setPalette` | `0x02053558` | Stores the colour palette this animation draws with. |
| `DSSAObject::cleanup` | `0x02053560` | Releases the animation's data. |
| `DSSAObject::draw` | `0x0205357c` | Draws the current frame: for each part it works out position, size, draw order, rotation, scale and transparency, picks the normal or alpha picture and palette, and sends it to the DS 3D hardware as a flat picture. |
| `DSSAObject::execute` | `0x02053884` | Advances the animation by one frame when it is not paused (every second display frame), and marks it finished when the last frame is reached. |
| `DSSAObject::start` | `0x020538ec` | Restarts the animation at a given frame and clears its paused and finished marks. |
| `DSSAObject::pause` | `0x020538fc` | Pauses or resumes this animation. |
| `DSSAObject::unkfunc_dqv_02053914` | `0x02053914` | Tells whether the animation is paused. |
| `DSSAObject::isEnd` | `0x02053928` | Tells whether the animation has reached its last frame. |
| `DSSAObject::isEnable` | `0x0205393c` | Tells whether the animation has data loaded. |
| `DSSAObject::setAlpha` | `0x02053950` | Sets how see-through a flat animated 2D picture object (a DSSA sprite) is. |
| `DSSAObject::setCurrentFrame` | `0x02053960` | Sets which frame of the animation the object shows, kept within the first and last frame. |
| `DSSAObject::getNullPosition` | `0x02053988` | Returns the position of a named anchor point (a null) in the animation, scaled to the object, with the left-right direction flipped. Other things use it to attach effects to a spot on the picture. |
| `DSSAObject::unkfunc_dqv_02053a08` | `0x02053a08` | Stores a colour tone value shared by the animated picture objects; it is applied to their palettes when they are set up. |
| `DSSAObject::unkfunc_dqv_02053a18` | `0x02053a18` | Sets the object's second scale value, used as the base size when it is drawn. |
| `DSSAObject::getDefaultScale2` | `0x02053a30` | Returns the object's second scale value. |
| `DSSAObject::setDefaultScale` | `0x02053a44` | Sets the object's default scale, its overall size multiplier. |
| `DSSAObject::getDefaultScale` | `0x02053a5c` | Returns the object's default scale. |
| `DSSAObject::isReverse` | `0x02053a70` | Tells whether the picture is drawn mirrored left to right (flag bit 4). |
| `DSSAObject::setupDraw` | `0x02053a84` | Prepares the 3D hardware to draw this animated picture: resets scale and position, binds its texture and colour palette, and works out the base size from the default scale (and the object's own scale when that mode is on). |
| `DSSAObject::setupRoot` | `0x02053b54` | Sets up the picture's root for drawing: faces it toward the camera as a flat billboard, applies the overall scale (flipped when mirrored), and moves it to the root part's position. |
| `DSSAObject::setPriority` | `0x02053c88` | Sets the shared depth shift that every 2D screen object uses when it turns its priority into a depth offset, so one call changes how far apart layered objects are drawn. |
| `DSSAObject::setupTRS` | `0x02053c98` | Sets up the 3D transform for one part of an animated picture: moves it to its place, rotates and scales it around its pivot point, and sizes the quad it will be drawn on. |
| `DSSAObject::drawParts` | `0x02053f18` | Draws one part of the animated picture as a textured rectangle, choosing the part of the image to show from its area and flipping it left to right or up and down when the part asks for it. |
| `DSSAScreenObject::setupDraw` | `0x02054200` | Prepares the 3D hardware to draw a picture object laid directly on the screen (for example a menu or flat effect): sets a flat view over the whole 256 by 192 screen, binds the texture, and uses a plain 1 to 1 size. |
| `DSSAScreenObject::setupRoot` | `0x0205431c` | Sets up the root of a screen picture: places it relative to the middle of the screen at the root part's position. |
| `DSSAScreenObject::setupTRS` | `0x020543b8` | Sets up the 3D transform for one part of a screen picture: moves it to its screen position, rotates and scales it around its pivot, and sizes the rectangle it will be drawn on. |
| `DSSAScreenObject::drawParts` | `0x02054548` | Draws one part of a screen picture as a textured rectangle, flipping the image area left to right or up and down when the part asks for it. |
| `__sinit_0208c8fc` | `0x0208c8fc` | Start-up code the compiler generates to build this file's global objects before the game runs; seems to set up the constants and shared values used by the animated picture objects. |

### `src/main/object/DSSAObjectWithCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `DSSAObjectWithCamera::DSSAObjectWithCamera` | `0x02054760` | Builds an animated picture object that can follow a camera (does no extra work of its own). |
| `DSSAObjectWithCamera::draw` | `0x02054780` | Draws the picture after nudging its position and size according to its camera mode (far, near, follow and so on) so it keeps a fixed look relative to the camera, then puts the original position and size back. |
| `DSSAObjectWithCamera::execute` | `0x020548ac` | Per-frame update; just runs the plain animated picture update. |
| `DSSAObjectWithCamera::execNormal2` | `0x020548b8` | Camera mode that moves the object one step toward the camera and shrinks its size in proportion to the distance that remains, so it looks the same size on screen. |
| `DSSAObjectWithCamera::execNormal` | `0x02054a34` | Camera mode that moves the object half the way to the camera and halves its size, which keeps it looking about the same on screen. |
| `DSSAObjectWithCamera::execFollow` | `0x02054b28` | Camera mode that keeps the object a fixed distance in front of the camera along the line it is looking, at a chosen size. |
| `DSSAObjectWithCamera::execNear` | `0x02054c14` | Camera mode that moves the object 15/16 of the way toward the camera and shrinks it to 1/16 size, so it looks the same but sits very close. |
| `DSSAObjectWithCamera::execNear2` | `0x02054d18` | Camera mode that moves the object 3/4 of the way toward the camera and shrinks it to 1/4 size, so it looks the same but sits close. |
| `DSSAObjectWithCamera::execFar` | `0x02054e1c` | Camera mode that moves the object 1/4 of the way toward the camera and shrinks it to 3/4 size, so it looks the same but sits a bit closer. |
| `__sinit_0208c930` | `0x0208c930` | Start-up code the compiler generates to build this file's global objects before the game runs; callers not identified. |

### `src/main/object/DisplayCharacter.cpp`

| Function | Address | What it does |
|---|---|---|
| `DisplayCharacter::DisplayCharacter` | `0x02056b1c` | Builds a character that is drawn as a flat standing picture split into head and body (does no extra work of its own). |
| `DisplayCharacter::~DisplayCharacter` | `0x02056b50` | Cleans up a split head and body character when it goes away (does no extra work of its own). |
| `DisplayCharacter::setTexture` | `0x02056b80` | Sets the character's picture and makes the separate head piece use the same one. |
| `DisplayCharacter::resetTexture` | `0x02056b98` | Puts the character's original picture back and makes the head piece use it too. |
| `DisplayCharacter::setup` | `0x02056bb0` | Sets up a character drawn as two flat pieces: the body is cut to the lower half and the head is a separate piece on top, each with its share of the picture. Also sets the box used to test whether it is on screen and clears the colour fade. |
| `DisplayCharacter::cleanup` | `0x02056f84` | Frees what the character used; just runs the base character cleanup. |
| `DisplayCharacter::setRender` | `0x02056f90` | Attaches the character to a draw list (render); just runs the base version. |
| `DisplayCharacter::removeRender` | `0x02056f9c` | Removes the character from its draw list; just runs the base version. |
| `DisplayCharacter::setAlpha` | `0x02056fa8` | Sets how see-through the character is, for the body and the head together, and sets its shadow to a matching lighter amount. |
| `DisplayCharacter::box_testx1` | `0x02056ffc` | Tests with the 3D hardware whether the character's box is outside the camera's view; returns true when it is not visible. |
| `DisplayCharacter::unkfunc_dqv_02057098` | `0x02057098` | Tells whether the character is behind the camera or outside the view cone, by comparing the camera direction with where the character stands. Used to skip drawing characters that cannot be seen. |
| `DisplayCharacter::draw` | `0x02057174` | Draws the character each frame. Skips it when hidden or see-through to nothing, or when it is out of view (still running its update), updates its colour fade, then draws the body and head, or the sleeping pose when asleep. |
| `DisplayCharacter::drawSleepCharacter` | `0x02057314` | Draws the character in its sleeping pose: lying down, at a position offset for the direction it faces, with body and head drawn as two flat pictures. |
| `DisplayCharacter::drawQuad` | `0x0205759c` | Draws one flat rectangle of the character, facing the camera and turned by its direction, using its texture and colour; shared by the body and head parts when sleeping. |
| `DisplayCharacter::exec` | `0x02057790` | Each frame moves the body and head a little toward the camera by set amounts (different when asleep) so they do not sink into the ground or each other, and sets the head's size to match. |
| `DisplayCharacter::setColor` | `0x02057978` | Sets the tint colour of the character, for the body and the head. |
| `DisplayCharacter::unkfunc_dqv_02057998` | `0x02057998` | Turns the check that skips drawing off-screen characters off or back on. |
| `DisplayCharacter::setSleep` | `0x020579b0` | Puts the character to sleep or wakes it, setting both of the flags that go with it. |
| `DisplayCharacter::unkfunc_dqv_020579d0` | `0x020579d0` | Tells whether a colour fade on the character is currently running. |
| `DisplayCharacter::unkfunc_dqv_020579e8` | `0x020579e8` | Starts a gradual colour fade of the character's picture to a chosen tone over a set time: the other pictures are tinted at once, and the current one keeps a before and after copy to blend between. |
| `DisplayCharacter::unkfunc_dqv_02057acc` | `0x02057acc` | Advances the character's colour fade by one step each frame, blending its palette between the start and end colours and sending it to video memory; stops when the time is up. |
| `__sinit_0208ce98` | `0x0208ce98` | Start-up code the compiler generates to build this file's global objects before the game runs; seems to set up the shared values used by the character class. |

### `src/main/object/GameMonster.cpp`

| Function | Address | What it does |
|---|---|---|
| `GameMonster::GameMonster` | `0x02057c78` | Builds a monster object with no picture data loaded yet. |
| `GameMonster::~GameMonster` | `0x02057c98` | Cleans up a monster object when it goes away. |
| `GameMonster::setup` | `0x02057ca4` | Sets up the monster with the given number: loads its animation and picture data from the shared monster data and prepares its texture. |
| `GameMonster::cleanup` | `0x02057cd8` | Frees the monster's picture and animation data and forgets it. |
| `GameMonster::setupTexture` | `0x02057cfc` | Loads only the picture (texture) for the given monster number into the shared monster data. |
| `GameMonster::cleanupTexture` | `0x02057d0c` | Frees the picture (texture) for the given monster number from the shared monster data. |
| `GameMonster::func_02057d1c` | `0x02057d1c` | Passes a call on to the shared monster data; purpose not identified. |
| `__sinit_0208d00c` | `0x0208d00c` | Start-up code the compiler generates to build this file's global objects before the game runs; callers not identified. |

### `src/main/object/GameMonsterData.cpp`

| Function | Address | What it does |
|---|---|---|
| `DataCache::DataCache` | `0x02057d2c` | Builds a small cache with four slots, marking each slot as empty and unused. |
| `LZDataObject::LZDataObject` | `0x02057d70` | Constructor of a small helper object that holds a compressed (LZ) data file; the body was not found, so its exact setup is not identified. |
| `DataCache::DataCache` | `0x02057d90` | Constructor of the file cache: marks all four cache slots as empty (index -1) with a use count of zero. |
| `DataCache::~DataCache` | `0x02057dd4` | Destructor of the file cache; the source shown is the constructor's, so it seems to just reset the four slots or do nothing. |
| `DataCache::~DataCache` | `0x02057dec` | A second copy of the file cache's destructor (a compiler-made variant); it seems to do the same job as the first. |
| `DataCache::func_02057e04` | `0x02057e04` | Empties the file cache: marks all four slots as free, then releases each slot. |
| `DataCache::setup` | `0x02057e2c` | Asks the cache for a file by number. If it is already loaded, its use count goes up; otherwise it takes a free slot (of four), records the number and loads the file. |
| `DataCache::cleanup` | `0x02057e8c` | Tells the cache a user is done with a file number. When the last user lets go, the slot is freed and the loaded data is released. |
| `DataCache::setFilePath` | `0x02057ebc` | Stores the file path pattern (up to 128 characters) the cache uses to find its files on the cartridge. |
| `DataCache::getAddr` | `0x02057ecc` | Returns the memory address of the currently selected cached file, or nothing if no slot is selected. |
| `DataCache::setup` | `0x02057ee8` | Another version of the cache's request step: reuses a slot already holding the file number (use count up), or fills a free one and loads it. |
| `DataCache::unkfunc_020566a8` | `0x02057f24` | Empty placeholder for the 'load a file into a slot' step; subclasses of the cache fill it in. |
| `DataCache::cleanup` | `0x02057f28` | Another version of the cache's release step: counts a user off a file number and frees the slot when nobody uses it any more. |
| `DataCache::unkfunc_020566d8` | `0x02057f44` | Empty placeholder for the 'free a slot' step; subclasses of the cache fill it in. |
| `TextureDataCache::unkfunc_020566a8` | `0x02057f48` | Loads a texture into a cache slot: prepares the file's texture for video memory, copies the texture description into the slot and releases the raw file data. |
| `TextureDataCache::unkfunc_020566d8` | `0x02057f84` | Frees the video memory used by the texture in a cache slot. |
| `TextureDataCache::getAddr` | `0x02057f94` | Returns the texture stored in the currently selected cache slot. |
| `DSSACharacterData::DSSACharacterData` | `0x02057fa4` | Constructor of the object that holds a monster's drawing data (texture plus animation) so it can be shown; seems to be empty apart from compiler set-up. |
| `DSSACharacterData::~DSSACharacterData` | `0x02057fd4` | Destructor of the monster drawing data object; seems to do nothing beyond the compiler's clean-up. |
| `GameMonsterData::GameMonsterData` | `0x02057ff4` | Constructor of the monster picture manager: starts with every cache slot empty. |
| `GameMonsterData::~GameMonsterData` | `0x02058058` | Destructor of the monster picture manager; it seems to reset its slots the same way as the constructor. |
| `func_02058098` | `0x02058098` | Stores the table that links each monster to the numbers of its texture file and animation file. |
| `GameMonsterData::func_020580a4` | `0x020580a4` | Resets the monster picture manager: clears its four monster slots and empties the texture and animation caches. |
| `GameMonsterData::setup` | `0x020580dc` | Loads everything needed to show a monster: its texture, its animation and the combined drawing data. Returns the drawing data, or nothing if it could not be set up. |
| `GameMonsterData::cleanup` | `0x0205810c` | Lets go of a monster's drawing data, texture and animation when it is no longer shown. |
| `GameMonsterData::setupTexture` | `0x02058128` | Loads a monster's texture file through the texture cache, using the monster file name pattern and the texture number from the link table. |
| `GameMonsterData::cleanupTexture` | `0x02058150` | Releases a monster's texture from the cache. |
| `GameMonsterData::setupAnimation` | `0x02058168` | Loads a monster's animation file through the animation cache, using the monster file name pattern and the animation number from the link table. |
| `GameMonsterData::cleanupAnimation` | `0x0205819c` | Releases a monster's animation from the cache. |
| `GameMonsterData::setupDSSACharacterData` | `0x020581bc` | Finds or builds the combined drawing data for a monster: reuses a slot already holding it (use count up), otherwise fills a free one from the loaded texture and animation. |
| `GameMonsterData::cleanupDSSACharacterData` | `0x02058250` | Counts a user off a monster's drawing data and clears the slot once nobody uses it any more. |

### `src/main/object/ModelAnimation.cpp`

| Function | Address | What it does |
|---|---|---|
| `ModelAnimation::unkfunc_02082b18` | `0x020465e0` | Starts an animation on a 3D model: keeps the animation file, makes room for it in the game heap and links it to the model so it can play. |
| `ModelAnimation::unkfunc_02082b7c` | `0x02046644` | Removes a model's animation and frees what it used. |
| `ModelAnimation::unkfunc_02082b90` | `0x02046658` | Rewinds the animation to the first frame and clears its flags; if asked, sets it to loop. |
| `ModelAnimation::unkfunc_02082bb4` | `0x0204667c` | Moves the animation forward by one frame. At the end it either jumps back to the start (looping) or marks the animation as finished. |
| `ModelAnimation::unkfunc_02082bfc` | `0x020466c4` | Returns whether the animation has finished playing. |

### `src/main/object/ModelObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `ModelObjectSimple::setup` | `0x02050784` | Sets up a simple 3D model by file name: loads the model data, prepares its resources, builds the drawable model and resets its position and scale. |
| `ModelObjectSimple::vf00` | `0x020507d4` | Resets the simple model's scale, position and colour to their defaults. |
| `ModelObjectSimple::vf04` | `0x020507e0` | Closes the simple model and releases its model data and resources. |
| `ModelObject::setup` | `0x02050800` | Sets up a 3D model (with animations) by file name; loads the model, builds it and resets its position and scale. |
| `ModelObject::setup` | `0x02050844` | Another version of the 3D model set-up: loads the model data by name, prepares its resources, builds the drawable model and resets its position and scale. |
| `ModelObject::vf00` | `0x020508a8` | Resets the model's scale, position and colour to their defaults. |
| `ModelObject::unkfunc_020587d4` | `0x020508b8` | Loads an animation by file name into one of the model's six animation slots and attaches it to the model. Slot 0 starts at full strength, the others at none. |
| `ModelObject::unkfunc_0205887c` | `0x02050954` | Attaches an animation that is already in memory to one of the model's six animation slots. |
| `ModelObject::cleanup` | `0x020509c4` | Closes the 3D model: detaches and frees all its animations, releases the model data and, if asked, the model resources. |
| `ModelObject::draw` | `0x02050a5c` | Draws the model each frame if it is playing, moves every loaded animation forward one frame unless paused, and stops playing when the chosen animation has finished. |
| `ModelObject::start` | `0x02050ad8` | Starts the model playing and rewinds every loaded animation, optionally looping. |
| `ModelObject::startAnimation` | `0x02050b28` | Picks which of the model's animations to show (full strength for it, none for the others) and starts playing, optionally looping. |
| `ModelObject::setScale` | `0x02050b94` | Sets the model's size: the default size multiplied by the given scale. |
| `ModelObject::setScale` | `0x02050c28` | Another version of setting the model's size: default size multiplied by the given scale. |
| `ModelObject::setPosition` | `0x02050c6c` | Moves the 3D model to the given position. |
| `ModelObject::setRotationIdx` | `0x02050cb0` | Turns the 3D model to the given rotation. |
| `ModelObject::pause` | `0x02050cdc` | Pauses or resumes the model's animation. |
| `__sinit_0208c71c` | `0x0208c71c` | Start-up routine run once at boot for the model object code (compiler-made static initialisation); the body was not found, so its exact job is not identified. |

### `src/main/object/ModelObjectBase.cpp`

| Function | Address | What it does |
|---|---|---|
| `ModelObjectBase::unkfunc_02085370` | `0x02048d08` | Prepares a 3D model for drawing: sets the four light directions and colours, the material colours and the lighting options, then builds a drawing object for each part of the model. |
| `ModelObjectBase::vf00` | `0x02048f4c` | Resets the model's scale to normal, its position to the origin, its colour offset to zero and its rotation to none. |
| `ModelObjectBase::vf04` | `0x02048f9c` | Empty clean-up hook for the base model; subclasses add their own. |
| `ModelObjectBase::draw` | `0x02048fa0` | Draws every part of the model on the 3D hardware with its current scale, position and rotation. |
| `ModelObjectBase::setLightColor` | `0x02049020` | Sets the colour of one of the four lights used to shade the model. |
| `ModelObjectBase::setLightVector` | `0x02049080` | Sets the direction of one of the four lights used to shade the model. |
| `ModelObjectBase::unkfunc_0208569c` | `0x02049104` | Attaches an animation to the model's drawable parts so they move with it. |
| `ModelObjectBase::unkfunc_020856ac` | `0x02049114` | Hands an animation object to the 3D model's renderer so the model plays that animation. |
| `ModelObjectBase::unkfunc_020856bc` | `0x02049124` | Sets the 3D model's size (scale) in the world. |
| `ModelObjectBase::unkfunc_020856cc` | `0x02049134` | Sets the 3D model's position in the world. |
| `ModelObjectBase::unkfunc_020856e0` | `0x02049144` | Sets the 3D model's rotation around the three axes and rebuilds its transform matrix (the block of numbers the graphics hardware uses to turn the model) from those angles. |
| `ModelObjectBase::cleanup` | `0x020491f4` | Clean-up hook for a plain 3D model; it does nothing. |

### `src/main/object/ModelObjectWithCamera.cpp`

| Function | Address | What it does |
|---|---|---|
| `ModelObjectWithCamera::ModelObjectWithCamera` | `0x02050ce4` | Builds a 3D model object that can be tied to the camera; no extra set-up is done here. |
| `ModelObjectWithCamera::draw` | `0x02050d94` | Draws a 3D model that is placed relative to the camera (such as sky or distant scenery). It first moves and shrinks the model according to its mode (far, near, near 2, normal or follow), draws it, then puts the real position and size back. |
| `ModelObjectWithCamera::execNormal` | `0x02050e88` | Camera-tied placement for the normal mode: moves the model halfway toward the camera and halves its size, so it looks nearer without changing how big it seems. |
| `ModelObjectWithCamera::execFollow` | `0x02050f60` | Camera-tied placement for the follow mode: puts the model a fixed distance in front of the camera, in the direction the camera looks, at its own relative size, so it stays in view as the camera moves. |
| `ModelObjectWithCamera::execNear` | `0x0205103c` | Camera-tied placement for the near mode: moves the model 15/16 of the way toward the camera and shrinks it to 1/16, so it looks like a very close backdrop. |
| `ModelObjectWithCamera::execNear2` | `0x02051124` | Camera-tied placement for the near 2 mode: moves the model 3/4 of the way toward the camera and shrinks it to 1/4. |
| `ModelObjectWithCamera::execFar` | `0x0205120c` | Camera-tied placement for the far mode: moves the model a quarter of the way toward the camera and shrinks it to 3/4, so it reads as a distant backdrop. |
| `__sinit_0208c734` | `0x0208c734` | Compiler-generated start-up code in the model object with camera file; seems to build its static data before the game starts. |

### `src/main/object/PaletteAnimation.cpp`

| Function | Address | What it does |
|---|---|---|
| `PaletteAnimation::PaletteAnimation` | `0x02051304` | Creates an empty palette animation (a set of colour changes played over time) with no frame data yet. |
| `PaletteAnimation::setup` | `0x02051314` | Loads a palette animation from a data block: reads its header, then points at the frames, which are either 16 colour or 256 colour sets depending on the mode. |
| `PaletteAnimation::getWait` | `0x02051344` | Returns how many ticks a given frame of the palette animation is shown for. |
| `PaletteAnimation::getColor` | `0x0205137c` | Returns the list of colours for a given frame of the palette animation. |
| `PaletteAnimation::getColorCount` | `0x020513a4` | Returns how many colours each frame holds: 16 for the small mode, 256 for the large one. |
| `PaletteAnimation::getFrameCount` | `0x020513b8` | Returns how many frames the palette animation has. |

### `src/main/object/PaletteAnimationObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `PaletteAnimationObject::unkfunc_0205b3d0` | `0x020513c0` | Restarts a palette animation on its own texture: goes back to the first frame, copies its colours and uploads them to the texture's palette in video memory. |
| `PaletteAnimationObject::unkfunc_0205b44c` | `0x02051440` | Advances a palette animation by one tick. When the current frame's wait runs out it moves to the next frame (looping to the start), and uploads the new colours to the texture's palette. |
| `PaletteAnimationObject::unkfunc_0205b514` | `0x0205150c` | Restarts a palette animation and uploads the first frame's colours to a palette location in video memory given by the caller. |
| `PaletteAnimationObject::unkfunc_0205b584` | `0x02051580` | Advances a palette animation by one tick and, when the frame's wait runs out, uploads its colours to the given video memory location and moves on to the next frame (no looping here). |
| `PaletteAnimationObject::unkfunc_0205b628` | `0x02051628` | Tells whether the palette animation has played all of its frames. |
| `PaletteAnimationObject::unkfunc_0205b648` | `0x02051648` | Clears the palette animation object's colour count and texture link. |

### `src/main/object/SpriteCharacter.cpp`

| Function | Address | What it does |
|---|---|---|
| `SpriteCharacter::SpriteCharacter` | `0x0205829c` | Builds a character sprite object (an overworld person drawn as a flat picture); nothing extra is set up here. |
| `SpriteCharacter::SpriteCharacter` | `0x020582c4` | Another compiled copy of the character sprite constructor; nothing extra is set up here. |
| `SpriteCharacter::~SpriteCharacter` | `0x020582ec` | Destructor of the character sprite (runs when one is removed); nothing extra to do. |
| `SpriteCharacter::~SpriteCharacter` | `0x02058304` | Another compiled copy of the character sprite destructor; nothing extra to do. |
| `SpriteCharacter::setup` | `0x0205831c` | Loads a character sprite's picture data by file name, then sets it up for a given frame width and height. |
| `SpriteCharacter::unkfunc_0204b25c` | `0x0205833c` | Finishes setting up a character sprite: collects the picture for each facing direction from the loaded archive, uploads the first one to video memory, resets the animation and direction, sets up the frame size and the shadow, and turns on the default flags. |
| `SpriteCharacter::cleanup` | `0x020583d0` | Frees a character sprite: releases its video memory, its loaded data and its shadow. |
| `SpriteCharacter::unkfunc_0204b33c` | `0x020583ec` | Sets the character sprite's on-screen size and picks the first animation frame from the picture, shown on the top screen. |
| `SpriteCharacter::setAlpha` | `0x02058424` | Sets the character sprite's transparency, and gives its shadow half of that value. |
| `SpriteCharacter::draw` | `0x02058440` | Draws a character sprite if it is switched on: steps its walking animation, draws the sprite, then its shadow if one is enabled. |
| `SpriteCharacter::execute` | `0x02058478` | Steps the character sprite's walking animation, if animation is on (either for this sprite or, for the standing kind, when all characters are set to animate). It cycles through the picture's frames on a 48 tick loop. |
| `SpriteCharacter::reload` | `0x0205853c` | Loads the picture for a facing direction into the sprite's video memory, unless that direction is already shown and no reload was requested. |
| `SpriteCharacter::setReload` | `0x02058568` | Marks the character sprite so that its picture is uploaded again next time. |
| `SpriteCharacter::setPosition` | `0x02058574` | Places the character sprite so that its feet (bottom centre) are at the given point, and moves its shadow there too if the stay flag is set. |
| `SpriteCharacter::setPosition` | `0x020585ac` | Another compiled copy of the character placement function: puts the sprite's feet at the given point and moves the shadow with it if the stay flag is set. |
| `SpriteCharacter::setDirection` | `0x020585ec` | Turns the character sprite to face a direction and loads that picture; sprites with four pictures use half the direction value (four way turning). |
| `SpriteCharacter::setDisplayEnable` | `0x02058618` | Shows or hides the character sprite. |
| `SpriteCharacter::isDisplayEnable` | `0x02058630` | Tells whether the character sprite is currently set to be shown. |
| `SpriteCharacter::setStayFlag` | `0x02058640` | Turns on or off the flag that makes the shadow follow the sprite's position. |
| `SpriteCharacter::setAnimFlag` | `0x02058658` | Sets the walking animation mode of a character sprite: 1 animates, 2 animates only while characters as a whole are set to animate (the standing kind), anything else stops it. |
| `SpriteCharacter::setShadowFlag` | `0x0205868c` | Turns the sprite's shadow on or off. |
| `SpriteCharacter::setAllCharaAnim` | `0x020586a4` | Turns animation on or off for all character sprites at once (a shared switch). |
| `SpriteCharacter::getAllCharaAnim` | `0x020586c4` | Returns whether the shared animation switch for all character sprites is on. |
| `SpriteCharacter::isAllCharaAnim` | `0x020586dc` | Returns true if the shared animation switch for all character sprites is on. |
| `SpriteShadow::SpriteShadow` | `0x020586f4` | Builds a sprite shadow object; nothing extra is set up here. |
| `SpriteShadow::~SpriteShadow` | `0x02058708` | Destructor of the sprite shadow; nothing to do. |
| `SpriteCharacter::unkfunc_0204b704` | `0x0205870c` | Loads the shared common texture file that holds the shadow picture and uploads it to video memory, ready for all character shadows to use. |
| `SpriteCharacter::unkfunc_0204b744` | `0x02058738` | Frees the shared shadow picture from video memory and unloads the common texture file. |
| `SpriteCharacter::unkfunc_dqv_02058754` | `0x02058754` | Uploads the shared shadow picture to video memory again if it is loaded (seems to be used after video memory was overwritten). |
| `SpriteShadow::unkfunc_0204b768` | `0x0205876c` | Sets up a shadow sprite: uses the shared shadow picture, gives it a small flat oval size, a draw depth of 4, shown on the top screen, and a fairly transparent look. |
| `SpriteShadow::unkfunc_0204b7e4` | `0x020587b4` | Clean-up hook for a sprite shadow; it does nothing. |
| `SpriteShadow::draw` | `0x020587b8` | Draws the sprite shadow, but only while the shared shadow drawing switch is on. |
| `SpriteShadow::setPosition` | `0x020587cc` | Places the shadow just under and left of the given foot point, so it sits centred below the character. |
| `__sinit_0208d02c` | `0x0208d02c` | Compiler-generated start-up code in the sprite character file; seems to build its static data before the game starts. |
