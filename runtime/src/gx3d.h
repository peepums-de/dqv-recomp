// Native 3D (gx3d.cpp): the game's geometry commands, run through our own
// geometry engine and drawn with OpenGL ES at the display's resolution.
#pragma once
#include "rt.h"

#include <array>
#include <cstdio>
#include <string>
#include <vector>

namespace gx3d {
extern const u8 GEO_PARAMS[256];  // each geometry command's parameter words (gx3d.cpp)
extern const int VEC_3X3[9];      // the vector matrix's readable 3x3 in its 4x4
extern bool debug_log;
// The castle scene of the intro as one 16:9 picture: its stars, clouds and
// sky extended to the sides and the bottom (set before render)
extern bool intro_scene;
// The Big Book of Beasts: the lower screen's frames, at the DS's 4:3 in the middle
extern bool book;
extern bool world_map;  // the world map: the lower screen's frames are the field (the upper's a flat map)
extern bool world_large_map;  // ... and its large map (Y) is open: the upper screen's frames are shown
// A screen effect runs (the battle intro): it draws the game's 256x192 capture
// of the 3D picture; drawn here from the last HD frame before it instead, and
// a frame without 3D meanwhile keeps the last picture (set before render)
extern bool effect;
// HD water (Settings > Camera): the game's water drawn with waves, sun, shore
// and foam in the HD picture; reflect: the world mirrored in it
extern bool water_on, water_reflect;
// HD-2D lighting (the field's HD picture only; "the lighting" in gx3d.cpp): a
// sun with shadows cast by the scene and the characters, flames as warm
// lights, dust in the air. The game's own colours are what is lit: nothing
// is changed in the DS's picture or in the game.
extern bool hd_lighting;
// How much the lit picture blooms (0: the usual; 1: night, its lights glowing):
// set by the lighting each frame, read by the compositor's bloom (gl_present.cpp)
extern float glow;
extern int water_debug;  // debug (files/waterdebug.txt): 1 shore distance, 2 normals, 3 reflection
void command(u32 cmd, const u32* params, u32 count);
extern FILE* dump_file;
extern int dump_frames;  // how many frames the dump takes ("NAME N" in files/gxdump.txt)
// debug: a path prefix (files/gxids.txt): the next HD frame is also drawn with
// each batch in a colour of its own, written as PREFIX.rgba (GL rows), the
// batch list PREFIX.txt and the batches' textures PREFIX_tex.bin; then cleared
extern std::string ids_dump;
bool dumping();  // debug: the dump is on (lines may be added: raw writes)
u32 geo_stat();         // GXSTAT's stack levels (bits 8-13) and stack error (15)
extern bool ds_wanted;  // the DS's picture is read this frame (its views, menus, the DS layout): render_ds draws
void render_ds(unsigned fbo, int w, int h);  // the DS's own 3D picture (RGBA, DS line 0 in row 0) into fbo
u32 geo_counts();       // RAM_COUNT (0x04000604): polygons (low half) and vertices (high) since the last swap
void geo_ack();         // a GXSTAT write with bit 15: the error cleared, projection and texture stacks reset
const s32* geo_clip();  // the clip matrix (projection x position)
const s32* geo_vec();   // the vector matrix
bool ready();      // a frame has been captured
unsigned swaps();  // frames captured so far
unsigned batches();  // in the last frame
// Draws the last captured frame into a w x h colour texture (its own
// framebuffer), with a GL context current. Returns the texture; its rows
// go up (GL order).
unsigned render(int w, int h);
// The intro: the last upper-screen frame in the top half, the last
// lower-screen frame in the bottom half.
unsigned render_split(int w, int h);
// The casino's games and the slime races: the last upper-screen frame at the left, the last
// lower-screen frame at the right, each at the DS's 4:3 and half the view wide, their top a
// twentieth of the view down (a message box fits under them); the HD layer puts each screen's
// windows over its picture (HudView: layoutScreens, the same places)
unsigned render_two(int w, int h);
// The world map's parchment map (the upper screen's last frame) into a w x h
// picture, 0 if the upper screen draws nothing (see gx3d.cpp)
// rect: the parchment's part of it {u0, v_top, u1, v_bottom}
unsigned render_upper(int w, int h, float* rect);
// The explored map of the area: each frame's world (big batches: not the
// characters, whose sprites would leave trails) painted from above into a
// picture that stays, north up. eye_to_world from wide::map_world; reset: a
// new area. Gives the picture, the part to show (rect: u0 v_north u1 v_south,
// texture coordinates) and the hero's place in that part (0-1, x right, y
// down).
struct MapView {
    unsigned tex = 0;
    float rect[4];
    float hero[2];
    float aspect;  // of the part, width / height
};
// freeze: show it without painting (the screen black: the frame may be another scene's)
bool render_atlas(const float* eye_to_world, const float* hero, bool reset, bool freeze, MapView& out);
// The area map to and from a file (its place in the world, the explored pixels)
bool atlas_save(const char* path);
bool atlas_load(const char* path);
bool atlas_file_ok(const char* path);  // a saved map of this version (no GL)
// The hero (world x, y, z) in the area map's painted part, with a margin: a
// picture painted from another scene (a warp's last frames) is not
bool atlas_covers(const float* hero);
// The last frame's flat textured quads (2D, as the menus' icons are drawn
// with the 3D engine): their place on the 3D's screen (DS pixels) and
// pixels (ARGB, 0: transparent)
struct Icon {
    int x, y, w, h;
    std::vector<u32> argb;
};
// near: x y w h rectangles on the 3D's screen; only quads overlapping one are
// taken (the world map draws its ~500 tiles as such quads: decoding them all took
// ~135 ms a frame while a message was open); null: all
void icons(std::vector<Icon>& out, const std::vector<std::array<int, 4>>* near = nullptr);
}  // namespace gx3d
