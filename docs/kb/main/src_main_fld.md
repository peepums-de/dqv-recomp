# main: The main program: src/main/fld

[Back to the modules](../README.md)

### `src/main/fld/Coll.cpp`

| Function | Address | What it does |
|---|---|---|
| `coll_init` | `0x020587d8` | Prepares a collision map (the walls and floors the player can bump into) after it is loaded: converts the stored offsets into real memory pointers, allocates a small block for extra moving shapes, and clears every polygon's flags. Does nothing the second time it is called on the same map. |
| `coll_GetPoly` | `0x020588d4` | Copies one collision polygon out of the map by its number, looking in either the fixed list or the extra list for shapes added at run time. Returns 0 if the number is out of range. |
| `coll_GetCrossPoint3D` | `0x020589ec` | Works out the point straight above or below a position that lies on a sloped collision polygon's plane, and returns how far apart they are in height. If the polygon is exactly vertical it returns a huge value to mean no hit. |
| `coll_CheckPolyPointOne` | `0x02058a74` | Checks whether a position (seen from above, ignoring height) lies inside a collision triangle or four-sided polygon, by testing which side of each edge the point falls on. |
| `coll_CheckPolyPoint` | `0x02058dc4` | Checks whether a position is over a collision polygon, trying the point itself and then three nearby points slightly shifted, so a character standing right on an edge still counts as on the floor. |
| `coll_CheckLinePoint` | `0x02058ea4` | Checks whether a circle (a character's body) touches a wall segment, seen from above. Finds the nearest point on the wall, and rejects the hit if the character is on the wrong side of the wall or too far away. Fills in the touching point. |
| `coll_PreSearchWallPoly` | `0x02059270` | Prepares the list of walls near the player: marks, in a work table, every collision polygon whose box overlaps the area between two corner points. Used so later wall checks only look at close walls. |
| `coll_CheckWallNo` | `0x02059408` | Looks for a wall that a round character at a given position bumps into, starting from a given polygon number so it can be called again for the next hit. Refreshes the nearby-wall list when the character leaves the last searched area, and checks fixed walls first, then the moving extra ones. Returns the wall's number and touching point, or -1. |
| `coll_GetCollLinePosL` | `0x02059664` | Binary search in a sorted list of collision edges: finds the first entry that is not smaller than a value (used to find where an area starts). Returns -1 if none. |
| `coll_GetCollLinePosG` | `0x0205970c` | Mirror of the previous search: binary search in a sorted list of collision edges for the position where entries stop being larger than a value (used to find where an area ends). Returns -1 if none. |
| `coll_PreSearchFloorPoly` | `0x020597b4` | Prepares the list of floor polygons that lie above or below a single position: marks in a work table every polygon whose box covers that spot in both directions. |
| `coll_SearchFloorPoly` | `0x0205993c` | Finds the floor under a position. Among the nearby floor polygons that contain the spot, picks the closest one and returns its number and the height of the ground there, plus a given height offset. Returns -1 if there is no floor. |
| `coll_GetNextMove` | `0x02059b08` | Works out where a character ends up after moving from an old position to a new one when walls are in the way. Repeats wall checks, picks the closest wall touched, and pushes the character back out along it so they slide along walls instead of walking through. Returns the wall's number, or -1. |
| `coll_GetObjId` | `0x02059d04` | Returns the map object number attached to a collision polygon (which object or building it belongs to), or -1 for a bad number. |
| `coll_GetSurface` | `0x02059d68` | Returns the surface type id of a collision polygon (what kind of ground or wall it is), or -1 for a bad number. |
| `coll_EraseObjId` | `0x02059dcc` | Switches off every collision polygon belonging to one map object (for example a door that opens or a barrier that goes away), so the player can walk through it. |
| `coll_ResetObjId` | `0x02059e68` | Switches collision back on for every polygon belonging to one map object, undoing the previous function. |
| `coll_unkfunc_dqv_02059f04` | `0x02059f04` | Switches off every collision polygon with a given surface type id (ignores ids 0 and -1). Seems to be used to open up whole kinds of blocked ground at once. |
| `coll_unkfunc_dqv_02059fa4` | `0x02059fa4` | Switches collision back on for every polygon with a given surface type id (ignores ids 0 and -1), undoing the previous function. |
| `coll_GetPolyNoBySurface` | `0x0205a044` | Finds the first collision polygon with a given surface type id, starting from a given number, searching the fixed list and then the extra list. Returns its number or -1. |
| `coll_GetPolyNoByMapObj` | `0x0205a0f0` | Finds the first collision polygon that belongs to a given map object, starting from a given number, searching the fixed list and then the extra list. Returns its number or -1. |
| `get_xz_len` | `0x0205a198` | Returns the flat (ground plane) distance between two 3D points, ignoring height. |
| `coll_MovePolyPos` | `0x0205a1e8` | Replaces a collision polygon's position with new corner points: recomputes its bounding box (and for wall-like shapes uses its longest edge as the wall line), then its slope direction. Used for collision shapes that move, such as objects that slide or rotate. |
| `coll_AddPolyPos` | `0x0205a624` | Moves a collision polygon by an offset: adds the offset to each of its corners and then updates the polygon with the new corners. |
| `coll_PreSearchPoly` | `0x0205a6ec` | Prepares the list of collision polygons that a straight line could touch: marks in a work table every polygon whose box overlaps the box around the line, in all three directions (left-right, front-back and up-down). |
| `coll_TriangleIntersect` | `0x0205a934` | Tests whether a ray (a point and a direction) hits one triangle of a collision polygon, and if so gives how far along the ray the hit is and where on the triangle. Used for line-of-sight style checks. Returns 1 for a hit, 0 for a miss. |
| `coll_CrossCheck` | `0x0205ab48` | Shoots a ray from a position in a direction up to a given length and returns the first collision polygon it hits, with the distance. Searches fixed polygons that pass the pre-filter and then the extra moving ones. Returns -1 and a huge distance if nothing is hit. |
| `coll_SearchFloorPoly2` | `0x0205ae68` | Looks for a floor under a position by checking each floor polygon's box, then whether the point is over the polygon and within a given distance below. Returns the first matching polygon and the ground point, or -1. |
| `collCheckA` | `0x0205afa4` | Checks whether a point (ignoring height) lies inside the flat box spanned by two corner points. Returns 1 if inside, 0 if not. |
| `coll_AddCollPoly2` | `0x0205b018` | Adds or replaces a moving collision shape in the map's extra list (room for up to 64), allocating the list first if needed. Then works out the shape's bounding box and slope so it can be collided with. Returns a result code for allocation failure or too many shapes. The listing was cut short, so the last part is not described here. |

### `src/main/fld/Coll2.cpp`

| Function | Address | What it does |
|---|---|---|
| `_line_hit_Z` | `0x0205b6c0` | Helper for box-wall checks: tests whether a vertical line crossing at a point meets a wall segment within a given length. Returns 1 or 0. |
| `_line_hit_X` | `0x0205b790` | Helper for box-wall checks: tests whether a horizontal line crossing at a point meets a wall segment within a given length. Returns 1 or 0. |
| `_check_box` | `0x0205b864` | Checks whether a square around a position touches a wall segment, and says how: a code for which end of the wall is inside the square or which side of the square the wall crosses, or 0 for no touch. |
| `coll_CheckLineBox` | `0x0205b97c` | Checks whether a square-shaped character at a position touches a wall segment seen from above. Rejects walls at the wrong height or facing away, and returns the closest point on the wall plus which part of the wall was touched (an end or the middle). |
| `coll_CheckBoxWallNo` | `0x0205bc54` | Same job as the round-character wall check, but for a square-shaped character: finds the next wall the square at a position bumps into, checking fixed walls first and then the moving extra ones. Returns the wall's number or -1. |
| `_get_slope_A` | `0x0205be8c` | Sorts a wall's direction into one of 16 compass-like slots, from the wall's line and which way its front faces. Used to decide which push-back directions a wall blocks. |
| `_get_slope_B` | `0x0205bf80` | Sorts the direction from one position to another into one of 16 compass-like bit flags (a bit for each direction). |
| `_check_fix` | `0x0205c06c` | Decides whether a wall should be ignored for a given movement, by comparing the wall's facing slot with the direction the character is moving in. Returns a flag-style value (nonzero means it still counts). |
| `get_coll_poly` | `0x0205c108` | Returns a pointer to a collision polygon by its number, looking in the fixed list or, for higher numbers, the extra list. |
| `coll_FixBoxPos` | `0x0205c138` | Pushes the player (or another walker) back out of a wall in the field's collision data. It works out which side of the wall segment the walker is on and slides it along the wall so it ends up just outside, with a small margin. |
| `coll_GetNextMoveBox` | `0x0205c4c0` | Collision check for walking on the field map: tests the walker's circle at its new position against the walls, and if it hits any, repeatedly pushes it out (up to two passes). Returns the number of the wall hit last, or -1 for none, and gives back the corrected position. |

### `src/main/fld/DqvParticle.cpp`

| Function | Address | What it does |
|---|---|---|
| `DqvParticle::DqvParticle` | `0x02044d14` | Constructor of a single drifting particle (like a falling snowflake, leaf or sparkle). It does nothing itself; the real setup is done later. |
| `DqvParticle::~DqvParticle` | `0x02044d48` | Destructor of a single drifting particle. It does nothing. |
| `unkfunc_dqv_02044d60` | `0x02044d60` | Sets the width of the box of space around the camera in which weather particles live, and the left and right limits (half each side). |
| `unkfunc_dqv_02044d94` | `0x02044d94` | Sets the height of the particle box around the camera; most of it lies below the camera's target (seven eighths), so snow and leaves have room to fall. |
| `unkfunc_dqv_02044dd4` | `0x02044dd4` | Sets the depth of the particle box around the camera, with half of it in front and half behind. |
| `unkfunc_dqv_02044e08` | `0x02044e08` | Loads the picture files for a kind of weather particle (snow, fireworks style sparkles, stars, leaves with three pictures, or a final glitter) and sets how many animation frames each has. Then it uploads the pictures to the video memory. |
| `unkfunc_dqv_02044fb0` | `0x02044fb0` | Frees the particle pictures from video memory and releases their loaded files. |
| `DqvParticle::setup` | `0x0204500c` | Prepares one particle: builds the eight picture cut-outs of a 128 by 16 strip, picks one of the available pictures at random when there are several, and starts it invisible and fading in. |
| `DqvParticle::resetAnim` | `0x020451f8` | Restarts a particle's animation, starting on a random frame so the particles do not all flicker in step. |
| `DqvParticle::move` | `0x02045230` | Moves one particle by its speed for this frame, then steps its picture animation and its fade. |
| `DqvParticle::animate` | `0x02045278` | Flips the particle to its next animation picture once enough frames have passed, looping back to the first. |
| `DqvParticle::fade` | `0x020452f4` | Handles the particle's fade: it fades in until fully visible, fades out when it has left the box, then waits to be re-placed; a separate state fades it out for good so it can be removed. |
| `DqvParticle::wrap` | `0x020453b8` | Keeps the particle inside the box around the camera's target. A particle that drifts out of the box is jumped to the other side so the weather seems endless; one that is still fading is instead set to fade out. |
| `DqvParticle::isVisible` | `0x0204556c` | Tells whether a particle is in front of the camera, by comparing its direction from the camera with the view direction. Returns 1 if it should be drawn, 0 if not. |
| `DqvParticle::terminate` | `0x020455ec` | Shuts down a particle. It does nothing. |
| `DqvUnk02045638::DqvUnk02045638` | `0x020455f0` | Constructor of the particle system manager: starts as not running and not paused. |
| `DqvUnk02045638::~DqvUnk02045638` | `0x02045634` | Destructor of the particle system manager. It does nothing. |
| `unkfunc_dqv_02045638` | `0x02045638` | Returns the one shared particle system manager, creating it the first time it is asked for. |
| `DqvUnk02045638::unkfunc_dqv_0204568c` | `0x0204568c` | Picks which camera the particles follow (the town camera in the town part of the game, otherwise the field camera) and works out how wide the view cone is, so particles outside it can be skipped. |
| `DqvUnk02045638::unkfunc_dqv_02045710` | `0x02045710` | Chooses the look of each weather type: how large the particles are, how many, which way and how fast they drift, and how tall a box they fill. The five types seem to be falling snow, a slanting one, rising sparkles, leaves and a wide glitter. |
| `DqvUnk02045638::unkfunc_dqv_020459c0` | `0x020459c0` | Starts a weather effect: loads its pictures and settings, then makes 196 particles and gives each a random start position, size and speed. |
| `DqvUnk02045638::unkfunc_dqv_02045a8c` | `0x02045a8c` | Gives one particle a fresh random position inside the box, a random size and speed within the weather type's range, and restarts its animation. |
| `DqvUnk02045638::unkfunc_dqv_02045c00` | `0x02045c00` | Stops the weather effect: shuts down all 196 particles, frees their memory and the pictures, and marks the system as not running. |
| `DqvUnk02045638::unkfunc_dqv_02045c4c` | `0x02045c4c` | Stops the weather effect only if it is running. |
| `DqvUnk02045638::unkfunc_dqv_02045c64` | `0x02045c64` | Each frame, moves every active particle (unless the system is paused) and lowers the active count by the number of particles that have finished fading out. |
| `DqvUnk02045638::unkfunc_dqv_02045ce0` | `0x02045ce0` | Draws the weather particles for the current frame's screen: first keeps them in the box, then draws only those in front of the camera, giving each its own polygon ID so they blend correctly. |
| `DqvUnk02045638::unkfunc_dqv_02045dfc` | `0x02045dfc` | Changes how many particles are active: fewer makes the extra ones fade out, more makes the added ones fade in. |
| `__arraydtor$3318` | `0x02045e84` | Compiler generated code that cleans up the array of eight picture cut-outs when the program ends; it does nothing for the game itself. |
| `BillboardTexCoord::BillboardTexCoord` | `0x02045ea8` | Constructor of a picture cut-out (the four corner positions of the part of a texture used by a billboard sprite); callers not checked in detail. |
| `__sinit_0208c1c4` | `0x0208c1c4` | Start-up code that sets the starting values of this file's globals: the size and limits of the particle box, the viewing angle limit and the eight picture cut-outs. |

### `src/main/fld/FLDObject.cpp`

| Function | Address | What it does |
|---|---|---|
| `fld::lerpColor` | `0x0205c6cc` | Blends two 15 bit colours by a given amount (red, green and blue each), used to fade between two lighting or model colours. |
| `fld::FLDObject::FLDObject` | `0x0205c770` | Constructor of the field object that holds a loaded map scene; it clears its flags and resets everything. |
| `fld::FLDObject::~FLDObject` | `0x0205c78c` | Destructor of the field map scene object; it clears its flags and resets everything. |
| `fld::FLDObject::init` | `0x0205c7a0` | Resets the field map scene object to empty: forgets all its loaded data, puts both screens' cameras at a default spot, and sets the default scale and distance limits. |
| `fld::FLDObject::SetCameraNo` | `0x0205c8a0` | Selects one of the map's camera animations for a screen and starts it from the beginning. If the number is invalid or empty, it falls back to the default camera. |
| `fld::FLDObject::Setup` | `0x0205c9dc` | Sets up a field map from its model and data file. It walks the file's list of chunks and records where each part is (objects, models, animations, lights, events, sequences), makes each map object ready to draw, sorts them, sets up the lights' materials, and prepares the walls of the collision data. Returns 0 on failure after cleaning up. |
| `fld::compareObjPriority` | `0x0205d3d0` | Compares two map objects by their draw priority; used to sort the objects. |
| `fld::FLDObject::sortMapObjOrder` | `0x0205d3e0` | Sorts the map's objects by priority into the order they are drawn. |
| `fld::calcMapObjRender` | `0x0205d4a0` | Works out an object's final place on the map: takes its position, scale and turn, builds the rotation and scale for the drawing, and finds its centre and size so it can be tested against the camera. An optional offset moves it. |
| `fld::updateFldAnim` | `0x0205d7ec` | Runs one step of an animation: finds the two neighbouring key frames for the current time, works out how far between them, hands them to a function that applies them, then advances the time and loops or stops at the end. |
| `fld::applyCameraKey` | `0x0205d9a4` | Applies a camera animation step: blends the camera's position, look at point and up direction between two key frames. |
| `fld::FLDObject::SetCameraPos` | `0x0205db34` | Sets where the camera sits for one of the two screens. |
| `fld::FLDObject::SetCameraCent` | `0x0205db54` | Sets the point the camera looks at for one of the two screens. |
| `fld::FLDObject::SetCameraUp` | `0x0205db74` | Sets the camera's up direction for one of the two screens. |
| `fld::FLDObject::updateCameraAnim` | `0x0205db94` | Steps the chosen camera animation for a screen, if there is one running. |
| `fld::applyObjKey` | `0x0205dbe8` | Applies an animation step to a map object: blends its position, turn and size between two key frames and recalculates how it is drawn. |
| `fld::applyObjKeyRotOffset` | `0x0205decc` | Like the object animation step, but the animated position only moves the object's drawing as an offset rotated with it, so the object keeps its own place on the map. |
| `fld::FLDObject::updateMapObjAnim` | `0x0205e1bc` | Steps the animation of one map object, picking the normal or the offset kind depending on the animation, and skipping objects that are switched off. |
| `fld::FLDObject::updateMapObjAnims` | `0x0205e294` | Steps the animations of all objects on the map. |
| `fld::storeSeqKeys` | `0x0205e2dc` | Remembers the two key frames and the blend amount for an object's sequence without applying them. |
| `fld::applySeqKey` | `0x0205e2fc` | Applies one step of an object's sequence animation: stores the key frames and moves, turns and scales the object between them. |
| `fld::applyShapeMorph` | `0x0205e5f8` | Morphs an object's 3D shape between two stored shapes: for each part of the model it blends the corner positions, picture coordinates or colours, depending on what the shapes differ in. Does nothing if the blend has not changed. |
| `fld::morphTexCoord` | `0x0205e824` | Blends only the picture coordinates in a model's drawing commands between two shapes. |
| `fld::morphPosition` | `0x0205e8e4` | Blends only the corner positions in a model's drawing commands between two shapes. |
| `fld::morphTexCoordPosition` | `0x0205e9bc` | Blends both the picture coordinates and the corner positions in a model's drawing commands between two shapes. |
| `fld::morphAll` | `0x0205eafc` | Blends everything that can differ (colours, picture coordinates and positions) in a model's drawing commands between two shapes. |
| `fld::FLDObject::updateMapObjSeq` | `0x0205ec7c` | Runs an object's sequence animation for this frame: loads the sequence's saved timing, makes the last key match the first (or the one before) for looping, steps it, and saves the timing back. |
| `fld::FLDObject::applyMapObjShapeMorph` | `0x0205ee84` | Applies the shape morph of a map object using the key frames stored for it, if it has a sequence. |
| `fld::FLDObject::updatePlttAnims` | `0x0205eed0` | Steps the colour animations of a field map's 3D objects (water shimmer, glowing things and the like): copies the current frame's colours into each animated palette, holds back ones tied to an event that is not running, then advances every animation's timer and frame, looping at the end. |
| `fld::FLDObject::copyPlttAnimFrame` | `0x0205f05c` | Copies one frame of a palette animation (16 or 256 colours) into the map's live palette, in the second copy of the palette when the map is in its brightness-adjusted mode. |
| `fld::FLDObject::applyRgbRateToPlttAnims` | `0x0205f0d0` | Applies the map's current red/green/blue tint to every frame of the palette animations once, so animated colours match the tinted map. Skips ones whose name starts with "tz_" and ones already done. |
| `fld::applyLightKey` | `0x0205f1dc` | Sets one lamp or light effect on map objects for the current animation moment: blends the colour values of two key frames (or uses one as is) and writes them, with the see-through level, into every material the light is attached to. |
| `fld::FLDObject::updateLightAnims` | `0x0205f398` | Runs every light animation on the map, skipping those that belong to an event unless that event is the one currently playing. |
| `fld::FLDObject::calc` | `0x0205f404` | The per-frame update for the field map's 3D objects: flips a two-frame beat that decides how fast animations run, updates the camera, object and palette animations and the lights, then re-tints and re-sends the palette to video memory when needed. |
| `fld::isMapObjInView` | `0x0205f504` | Decides whether a map object is close enough and inside the camera's left and right view edges to be worth drawing. Returns yes or no. |
| `fld::boxTestMapObj` | `0x0205f604` | Asks the DS's 3D hardware whether an object's bounding box would be visible at its position, rotation and scale, and waits for the answer. Used instead of the distance check on some maps. |
| `fld::skipSbcBillboard` | `0x0205f73c` | A stand in for one 3D model drawing step (the billboard step) that does nothing but skip over its data, so billboard parts are not drawn during the map object pass. |
| `fld::calcMapObjFadeAlpha` | `0x0205f760` | Works out how see-through a map object should be from its distance to the camera, so objects fade out as the camera comes close. Returns a level from 0 (invisible) to 31 (solid). |
| `fld::setMdlMatAlpha` | `0x0205f7fc` | Sets the see-through level of every material in a 3D model, scaled from each material's own base level. |
| `fld::FLDObject::draw` | `0x0205f85c` | Draws the field map's 3D objects each frame. Sets up the camera and the left/right view planes, goes through all objects running their animation and deciding which are visible (by distance, hardware box test or the town view), then draws the solid ones first and the see-through ones last. |
| `fld::FLDObject::Final` | `0x02060120` | Shuts the field map's 3D objects down: frees each object's drawing data, light material lists, collision extras, the texture copy and the alpha tables, then clears the in-use flag and resets the object. |
| `fld::FLDObject::SetMapObjAlpha` | `0x02060278` | Sets the see-through level (0 to 31) of one map object by number, and can mark it so it is drawn with the see-through ones. Ignores bad numbers. |
| `fld::FLDObject::SetMapObjOnOff` | `0x020602e0` | Shows or hides one map object by number (a flag that skips it when drawing). |
| `fld::FLDObject::SetMapObjPosFX32` | `0x02060344` | Moves one map object to a given position and marks it as needing its drawing data recalculated. |
| `fld::FLDObject::setMapObjRotFX32` | `0x02060384` | Sets one map object's rotation (angles kept in 16 bits) and marks it as needing its drawing data recalculated. |
| `fld::FLDObject::AddMapObjPosFX32` | `0x020603f4` | Moves one map object by an offset from its current position and marks it for recalculation. |
| `fld::FLDObject::AddMapObjRotFX32` | `0x02060428` | Turns one map object by an amount added to its current rotation (angles kept in 16 bits) and marks it for recalculation. |
| `fld::FLDObject::SetMapUidAlpha` | `0x02060490` | Sets the see-through level on every map object that shares a given unique ID (a group of parts that act together). |
| `fld::FLDObject::SetMapUidOnOff` | `0x0206050c` | Shows or hides every map object that shares a given unique ID. |
| `fld::FLDObject::SetMapUidPosFX32` | `0x02060580` | Moves every map object that shares a given unique ID to a given position. |
| `fld::FLDObject::setMapUidRotFX32` | `0x020605f4` | Sets the rotation of every map object that shares a given unique ID. |
| `fld::FLDObject::AddMapUidPosFX32` | `0x02060668` | Moves every map object that shares a given unique ID by an offset. |
| `fld::FLDObject::CollGetPolyNoByMapUid` | `0x020606dc` | Searches the map's collision polygons (walls and floors, including extra ones added later) from a starting number for one tagged with a given unique ID. Returns its number or -1 if none. |
| `fld::FLDObject::CollEraseMapUid` | `0x0206075c` | Turns off the collision of every polygon tagged with a given unique ID, so the player can walk through (for example a door or gate that has opened). |
| `fld::FLDObject::CollResetMapUid` | `0x020607e8` | Turns the collision back on for every polygon tagged with a given unique ID, undoing the erase. |
| `fld::FLDObject::CollAddPolyPosByMapUid` | `0x02060874` | Moves the collision polygons tagged with a given unique ID by an offset, so the solid parts follow an object that moves. |
| `fld::FLDObject::CollAddPolyPosByMapObj` | `0x020608d0` | Moves the collision polygons belonging to a given map object by an offset, so the solid parts follow it. |
| `fld::FLDObject::setEventAnimation` | `0x0206092c` | Switches the map to an event's animation set (cutscene style changes to objects, lights and palettes). Event 0 restores the normal objects; another number shows that event's objects, hides the ones they replace, and restarts the event's animations. |
| `fld::FLDObject::setMapObjIndex` | `0x02060bf4` | Records which object slot a map object currently uses (or -1 for none), in both the map table and the object's drawing data. |
| `fld::FLDObject::SetCommonAnimation` | `0x02060c30` | Switches a map object to one of its shared animations (like a door or chest opening, 0 meaning the normal look): swaps its 3D model if needed and copies in the animation and movement script settings. Returns whether it worked. |
| `fld::FLDObject::GetCommonAnimationNum` | `0x02060f1c` | Returns how many shared animations a map object has, or 0 if it has none. |
| `fld::FLDObject::IsCommonAnimationEnd` | `0x02060f98` | Tells whether a map object's shared animation has finished playing. Returns yes when there is no animation or it is no longer looping. |
| `fld::FLDObject::resetMapObjAnim` | `0x0206106c` | Rewinds a map object's movement script and animation to the start so they play again from the beginning. |
| `fld::FLDObject::GetMapObjPtr` | `0x02061140` | Looks up a map object by number and returns it, or nothing if the number is out of range or the object is not in use. |
| `fld::FLDObject::GetMapObjUid` | `0x02061188` | Returns the unique ID of a map object, or 0 if there is none. |
| `fld::FLDObject::GetMapObjRotFX32` | `0x020611a0` | Returns a pointer to a map object's rotation, or nothing if there is no such object. |
| `fld::FLDObject::getMapObjAnimFrame` | `0x020611b8` | Returns which frame of its animation a map object is on, or 0 if it has no animation. |
| `fld::FLDObject::getMapObjAnimFrameMax` | `0x02061224` | Returns the last frame number of a map object's animation, so callers can tell when it ends, or 0 if it has none. |
| `fld::FLDObject::GetCommonAnimationNo` | `0x020612ac` | Returns which shared animation a map object is currently showing, or -1 if there is no such object. |
| `fld::FLDObject::GetMapObjCommonId` | `0x020612c4` | Returns a map object's shared animation group ID, or -1 if there is no such object. |
| `fld::FLDObject::SetSepia` | `0x020612dc` | Turns on the flag that switches the map's colour handling to the sepia (brown tone) look. |
| `fld::FLDObject::SetRGBRate` | `0x020612ec` | Sets the red, green and blue tint for the whole map (used for fades and mood lighting). Either keeps updating it every frame, or applies it once straight away to the palettes and palette animations. |
| `fld::FLDObject::createPlttTexCopy` | `0x02061358` | Makes a working copy of the map's 3D texture palette, with two copies of the colours inside (one to tint from, one to show), then registers the animated palettes in it. Returns the copy. |
| `fld::FLDObject::applyRgbRate` | `0x02061520` | Multiplies each colour in a list by the map's red, green and blue tint, capping each channel at its maximum, and writes the result. |
| `fld::FLDObject::applyRgbRateToPltt` | `0x020615c0` | Re-tints every palette of the map's 3D textures from its untinted copy using the current tint, skipping the ones named with "tz_" and any unusually large one. |
| `fld::FLDObject::transferPltt` | `0x020616f4` | Sends the map's texture palette to the DS video memory so the tint shows on screen, then clears the pending flag. |
| `fld::FLDObject::setScale` | `0x0206175c` | Stores the size multiplier (x, y and z) that the field map's 3D objects are drawn with. |
| `fld::FLDObject::allocWork` | `0x0206176c` | A simple memory handout for the map objects: returns the next free spot in the map's work area (rounded to 4 bytes) and moves the pointer on. |
| `fld::FLDObject::freeWork` | `0x02061794` | Does nothing. Memory from the map's work area is never given back one piece at a time. |
| `fld::FLDObject::setVertexColor` | `0x02061798` | Overwrites the vertex colour in every drawing list of the map's 3D models with one given colour, then flushes the cache so the graphics hardware sees it. |
| `fld::FLDObject::isMapObjInTownView` | `0x02061950` | Decides whether a map object is inside the area shown in the town camera view: a square box test around the camera's target, then the left and right view edges. Returns yes or no. |
| `fld::FLDObject::GetMapObjAlpha` | `0x02061a4c` | Returns the current see-through level of a map object, or 0 for a bad number. |

### `src/main/fld/FldCollision.cpp`

| Function | Address | What it does |
|---|---|---|
| `FldCollision::FldCollision` | `0x02068a14` | Sets up the field collision helper: no polygon found yet, and no filter. |
| `FldCollision::~FldCollision` | `0x02068a54` | The destructor of the field collision helper. It has nothing to clean up. |
| `func_02068a58` | `0x02068a58` | Returns the stored timing value from the last collision check (how many ticks it took). |
| `FldCollision::setExitPosition` | `0x02068a68` | Finds the collision polygon for an exit (like a door or stairs) and works out where the player should stand: in front of it for a wall type exit, or on its centre for a floor type. Returns whether one was found. |
| `FldCollision::compute` | `0x02068c28` | Moves the player or an object through the map's collision: finds the floor under the new position, pushes the position out of walls, and works out the floor height change. Returns the corrected position, or the input when collision is off. |
| `FldCollision::computeCollFloor` | `0x02068e18` | Looks for the floor polygon under a position and remembers it, and if the floor has no surface type yet and none is recorded, notes it as the first surface. |
| `FldCollision::searchClear` | `0x02068e74` | Clears the collision system's record of what the character is standing on or touching (the 22 ground types, the touched object and a related value) before a new check. |
| `FldCollision::computeCollWall` | `0x02068ea0` | Moves a character from its old position to a new one against the walls of the field map. It finds the wall polygons near the new spot, and if the character would push into any, nudges it out along the wall (up to a few tries, otherwise it stays at the old position). It also remembers which wall or object was hit. |
| `FldCollision::checkSignPoly` | `0x02069334` | Looks at one wall polygon the character is touching and records what it is: an interactive object the character is facing (for talking or checking), or a ground type such as water or a special floor. Always returns true so the caller counts it as a hit. |
| `FldCollision::characterColl` | `0x02069708` | A simpler movement check for a character: optionally slides it along walls to a new position, and optionally drops it onto the floor below. Returns the wall polygon number that was hit, or -1. |
| `FldCollision::getSearchObjectId` | `0x02069870` | Returns the id of the map object (door, chest, sign and similar) the last collision search found. |
| `FldCollision::getSearchPolyNo` | `0x02069878` | Returns the polygon number of the map object the last collision search found. |
| `FldCollision::boxCompute` | `0x02069880` | Checks a box-shaped mover going from one position to the next: finds the wall it hits, which object and ground type that wall has, then finds the floor under the final position and records its ground type. Returns the wall polygon number. |
| `FldCollision::checkCrossPolygon` | `0x02069a0c` | Tells whether a straight line between two points passes through one given collision polygon (a triangle, or a second triangle if the polygon is a four sided one). Disabled polygons never count. |
| `FldCollision::getSurfaceByType` | `0x02069b08` | Returns the stored ground type of the given kind, or -1 if the last check found none. |
| `FldCollision::checkCrossNum` | `0x02069b14` | Counts how many collision polygons a line between two points passes through, optionally skipping the floor ones. |
| `FldCollision::checkCrossNumCheckUnder` | `0x02069bfc` | Like the line crossing counter, but only counts polygons that are in front of the start of the line (it ignores crossings with a negative distance), so it looks in one direction only. |
| `FldCollision::checkCrossNumEraseSurface` | `0x02069cf0` | Counts the polygons crossed by a line between two points that are in front of the start and are not of the given ground type, optionally skipping floor polygons, and remembers the last one found. |
| `FldCollision::getObjectPos` | `0x02069e24` | Finds the middle position of a map object by averaging the centres of its collision polygons (up to four). Returns false if the object has no polygons. |
| `FldCollision::searchFloorSurface` | `0x0206a110` | Looks at the floor polygons under a position and records the ground type of each (skipping types that are switched off), plus the unique id of the floor polygon, so the game knows what the character is standing on. |
| `FldCollision::isAnimObject` | `0x0206a21c` | Asks the current stage whether a map object counts as an animated one (such as a door that opens). Returns false when the stage has no such list. |
| `FldCollision::setEraseSurface` | `0x0206a24c` | Switches a ground type on or off in a small list of ground types that are to be ignored in collision checks (for example a barrier that has been removed). |
| `FldCollision::resetEraseSurface` | `0x0206a2c4` | Empties the list of ignored ground types. |
| `FldCollision::isEraseSurfaceId` | `0x0206a2d0` | Tells whether a ground type is in the list of ignored ground types. |
| `FldCollision::wallPolyCheck` | `0x0206a308` | Goes through a range of collision polygons and picks the ones that are walls near the character's new position. It collects them for the wall push-out step and, for those the character actually runs into, records what they are and counts the hit. |
| `FldCollision::getFrontPoly` | `0x0206a4a8` | Finds the polygon of a map object that faces the given polygon (their directions are almost exactly opposite), for example the other side of a door. Returns -1 if none. |
| `FldCollision::func_0206a57c` | `0x0206a57c` | Tells whether a ground type is in the list of ground types that were ignored during the last wall check. |

### `src/main/fld/FldStage.cpp`

| Function | Address | What it does |
|---|---|---|
| `FldStage::FldStage` | `0x0206a5b4` | Sets up a new field stage (the 3D map of a town, dungeon or field): clears its flags, turns collision on and drawing of collision off, sets the scale to 1 and has no render yet. |
| `FldStage::~FldStage` | `0x0206a640` | Marked as the field stage's destructor, but the body shown here is a copy of the constructor, so the function seems to be mislabeled or mis-decompiled. |
| `FldStage::setRender` | `0x0206a670` | Stores the render object the stage will draw with. |
| `FldStage::terminate` | `0x0206a674` | Empty: nothing needs to be done when the stage shuts down. |
| `FldStage::setup` | `0x0206a678` | Sets the stage up for use by running the main setup step. |
| `FldStage::unkfunc_dqv_0206a684` | `0x0206a684` | The stage's main setup. Attaches the renderer, hands the loaded model, textures and collision data to the field engine, applies the sepia look if it was asked for, sets the colour tint, and sets the background colour from the map's own value. |
| `FldStage::cleanup` | `0x0206a754` | Tears the stage down: resets the background colour to black, detaches the renderer, shuts down the field engine and frees the model, texture, collision, animation and archive data. |
| `FldStage::setPath` | `0x0206a79c` | Stores the folder path the stage will load its map files from. |
| `FldStage::isExist` | `0x0206a7b4` | Tells whether a map file of the given name exists in the stage's folder. |
| `FldStage::load` | `0x0206a7f0` | Loads a map file from the stage's folder and splits it into its parts: the textures, the collision data (if present) and the 3D model. Turns collision on when the collision data exists. |
| `FldStage::unkfunc_dqv_0206a898` | `0x0206a898` | Seems to move the model's texture block to follow the model data and shrink the loaded data block to match, then patch the model's header so it points to that texture block. |
| `FldStage::unkfunc_dqv_0206a8e8` | `0x0206a8e8` | Turns the request for the sepia (old photo) colour look on or off. |
| `FldStage::unkfunc_dqv_0206a900` | `0x0206a900` | If the sepia look was requested, applies it to the model's palette and the field engine, sets the vertex colour to white, and clears the request. |
| `FldStage::draw` | `0x0206a934` | Draws the field stage each frame: updates the field engine, then draws the map unless collision drawing is on, and records how many ticks the drawing took. |
| `FldStage::execAnime` | `0x0206a984` | Advances the map's animated textures (water and similar). |
| `FldStage::getDrawTick` | `0x0206a990` | Returns how many ticks the last draw of the stage took. |
| `resetGlbMatrix` | `0x0206a99c` | Resets the global drawing transform to normal: scale 1, no rotation, no offset, so the next thing drawn is not affected by the last one. |
| `FldStage::getCameraLimitR` | `0x0206a9f0` | Returns the right hand limit the camera may move to on this map. |
| `FldStage::getCameraLimitL` | `0x0206a9fc` | Returns the left hand limit the camera may move to on this map. |
| `FldStage::eraseObject` | `0x0206aa08` | Removes a group of map objects (by their shared id) from collision and switches them on or off for drawing. |
| `FldStage::setMapUidOnOff` | `0x0206aa24` | Switches a group of map objects (by their shared id) on or off. |
| `FldStage::eventAnim` | `0x0206aa30` | Starts a map event animation. With frame 0 it starts it at once; otherwise it starts it only when the given object's animation has reached its last frame. Returns 1 when it started, 0 when still waiting. |
| `FldStage::repop` | `0x0206aa70` | Resets every map object in a group: turns it off, resets its animation to the start and restores its collision, so it can appear again. |
| `FldStage::commonAnim` | `0x0206aabc` | Sets a map object's shared animation to the given frame. |
| `FldStage::animLocation` | `0x0206aac8` | Moves map object animations to a given frame, either for one object or for every object in a group, depending on the flag. |
| `FldStage::setAnimLocation` | `0x0206ab04` | Puts one map object's animation at the given frame. If the previous animation finished it first resets it; frame 0 switches the object on in its normal state, and a frame past the end or the same frame does nothing. |
| `FldStage::setAlpha` | `0x0206ab78` | Sets how see through a map object is. |
| `FldStage::setFldColl` | `0x0206ab84` | Links a collision helper to this stage by giving it the stage's collision flag, field engine and collision data. |
| `FldStage::collGetPolygonPos` | `0x0206ab98` | Finds the middle of a collision polygon by averaging its corners (three or four). Returns false if the polygon does not exist. |
| `FldStage::addGroupPos` | `0x0206ac34` | Moves every map object whose flags match the given mask by the same amount. |
| `FldStage::addGroupRot` | `0x0206ac74` | Turns every map object whose flags match the given mask by the same amount. |
| `FldStage::collCrossCheckPoly` | `0x0206acb4` | Finds the nearest collision polygon along a line between two points, ignoring ones with a ground type unless told to include all. Returns its number and the distance. |
| `FldStage::collGetPoly` | `0x0206ad8c` | Fetches the data of one collision polygon by number. |
| `FldStage::setPosByObjectID` | `0x0206ad9c` | Sets the position of a map object by its id. |
| `FldStage::getFx32Vector3` | `0x0206ada8` | Converts a plain fixed point vector into the engine's vector class. |
| `FldStage::getVecFx32` | `0x0206adc0` | Converts the engine's vector class into a plain fixed point vector. |
| `FldStage::getObjectIn` | `0x0206ade4` | Tells whether a position lies inside the footprint (left to right and front to back) covered by all the polygons of a map object. False if the object has no polygons. |
| `FldStage::getObjWallPolyNo` | `0x0206aec4` | Returns the polygon number of one wall of a map object, counting from its first polygon, or -1 if that wall does not belong to the object. |
| `FldStage::getObjectRotIdxY` | `0x0206af00` | Returns the turn (rotation around the vertical axis) of a map object. |
| `FldStage::getUidPos` | `0x0206af10` | Finds the middle point of all the field map objects that share one ID (the average of their positions), so scripts and the camera can aim at a group of objects as one place. |
| `FldStage::GetMapUidObj` | `0x0206af98` | Builds the list of field map objects that carry a given ID (up to 128, the rest of the list is filled with -1) and counts them. The other lookups by ID on the field map use this list. |
| `FldStage::IsCommonAnimationEnd` | `0x0206b00c` | Asks every field map object with the given ID whether its current animation has finished, and answers yes only when all of them are done. |
| `fldBoxTest` | `0x0206b048` | Tests whether a 3D box, placed with a position, rotation and scale, would be visible on screen by asking the DS 3D hardware (a box test). Used to skip drawing things that are off screen. |
| `FldStage::addBoxCollistion` | `0x0206b108` | Adds an invisible box made of four walls to the field's collision data, turned to face a given direction, so the player and NPCs cannot walk through it. Hands back a new ID for the box, or an error if the collision data has no room. |
| `FldStage::addMovePosByObjNo` | `0x0206b53c` | Moves the collision shapes that belong to one field map object by a given amount, so its blocking area follows the object when it moves. |
| `FldStage::getCrossPolygonOtherSurface` | `0x0206b568` | Shoots a line between two points through the field's collision data and finds the nearest surface it crosses, skipping surfaces of the listed types and hits from behind. Returns how many hits it saw and which polygon was closest and how far away. |

### `src/main/fld/MapLink.cpp`

| Function | Address | What it does |
|---|---|---|
| `func_02061a8c` | `0x02061a8c` | Reads the map link file (the table that says where each map exit leads) by walking its chunks, and keeps pointers to the names part and the index part. Stops the program if it meets an unknown chunk. |
| `func_02061b08` | `0x02061b08` | Looks up a map in the map link index (a binary search) and finds the exit with the given exit number, returning the linked map it leads to and remembering the destination exit. Returns 0 when there is no match. |
