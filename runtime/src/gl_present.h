// The presenter (gl_present.cpp): on the Thor its OpenGL ES context and the two
// displays; on the PC (DQ5_PC_HOST) the window's context, set up by pc/host.
#pragma once
#include <cstdint>
struct ANativeWindow;

namespace glp {
bool init();  // on the game thread, before the first frame is drawn
#ifdef DQ5_PC_HOST
void set_output(int w, int h);  // the PC host: the window's size (its context current, the default framebuffer)
#else
void set_window(int which, ANativeWindow* w);  // any thread; nullptr: gone
#endif
// A window to draw over the wide view: from the canvas (windows drawn by
// the runtime) or a DS screen's window layer (cut from the game's 2D), to a
// rectangle of the stacked DS screens (256x384) scaled to the view.
struct WindowDraw {
    enum Source { CANVAS, LAYER_TOP, LAYER_BOTTOM } source;
    int sx, sy, w, h;  // in the source (DS pixels)
    int dx, dy;        // in the 256x384 space
};

struct Frame {
    int view = 0;   // wide::View: 1-3: display 0 shows the 3D render (2: as last seen), 16:9
    int scale = 1;  // of the 3D render
    unsigned short brightness = 0;  // MASTER_BRIGHT, applied to the wide view
    bool a_top = false;  // the main engine (3D, windows) was on the top screen
    bool hd2d = false;   // HD-2D post effects on the native 3D (depth of field, bloom, vignette)
    bool minimap = false;     // a minimap of the field (top right), from map[]
    bool bottom_map = false;  // the minimap on the bottom display (the Thor's panel)
    float map[16];
    float map_dir[2] = {0, 1};  // the hero's facing on the minimap (x right, y up)
    const unsigned* canvas = nullptr;  // 256x384 RGBA, premultiplied (windows::render)
    const WindowDraw* windows = nullptr;
    int nwindows = 0;
    void (*bind_output)() = nullptr;
    void (*bind_3d)() = nullptr;
    void (*bind_2d)() = nullptr;
    bool two_screens = false;  // the casino's games, the slime races: the two screens' 3D side by side (gx3d::render_two)
    bool split = false;  // the intro: the two screens' 3D stacked (gx3d::render_split)
    bool no_dof = false;  // HD-2D without its depth of field (battles: bloom and vignette only)
    bool blank = false;  // the start menus: black (the HD layer draws their menus)
    bool no3d = false;   // the DS shows no 3D now (the main engine's BG0 off: a scene loading)
    bool capture = false;  // the game's CAPTURE display (menus, dialogues): its main BG2 is a picture of the field
    // the explored map instead (wide::map_world): eye to world, the hero, a new area
    bool world_map = false;  // the world map: the minimap is its parchment map (gx3d::render_upper)
    bool big_map = false;    // the large map's viewer (worldmap.cpp) over the view; no minimap refresh
    float ship[2] = {-1, -1};  // the ship on the upper screen (u, v up), -1: none
    bool atlas = false;
    float eye_to_world[16];
    float hero[3];
    bool map_reset = false;
    bool map_freeze = false;  // the screen black: the map shown, not painted
    const char* map_load = nullptr;  // a saved area map to show (before painting)
    const char* map_save = nullptr;  // where to save the area map (after painting)
    // the party talk mark (town.cpp): 32x32 RGBA, its place in the wide view
    // (fractions: x, y of the top left, w, h), drawn over the 3D
    bool mark_on = false;
    const unsigned* mark_px = nullptr;
    float mark[4];
};
void present(const Frame& fr);
// Debug (files/prof.txt): the last present's parts, in ns: the field's 3D
// drawn (render), its HD-2D pass, the rest (windows, minimap, both
// displays' composition), the buffer swaps (waiting for the display queue)
struct PresentTimes {
    uint64_t render, hd2d, rest, swap;
};
extern PresentTimes g_times;
// display 0's 16:9 view (pixels) at the last present of a view; 0 before the first
extern int g_view_w, g_view_h;
bool read_output(const Frame& fr, unsigned char* out);
}
