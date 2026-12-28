// A frame's description, the same on the Thor (thor/host/frame_thor.cpp)
// and the PC (pc/host/present.cpp, pc/host/hud/hud_native.cpp): what the HD
// window layer draws (HudView, a line per element) and what the presenter
// draws (gl_present's Frame). The hosts add only their own parts: the Thor
// its locks and JNI copies, the PC its window and GL bindings.
#pragma once
#include "rt.h"
#include "gl_present.h"

#include <string>
#include <vector>

namespace describe {

// The start menus (adventure logs) are shown: only menus on black, which the
// HD layer draws (top left, as in the field); the modded ROM opens them over
// the title (its logo scene going on)
bool start_menus(const windows::List& list, wide::View view);

// The HD layer's description of the frame (describe.cpp has its lines) and
// its sprite sheet (*atlas: ATLAS x ATLAS ARGB, kept until the next call).
// hud: the HD layer draws the game's windows this frame; game_info: its
// debug rows (Settings > Gameplay > Game info).
std::string hud(const windows::List& list, wide::View view, bool start, bool hud, bool game_info,
                const u32** atlas);

// What the presenter draws this frame, but the host's bindings and the 3D
// scale. Draws the message windows into `canvas` (256x384) when the HD layer
// is off; `draws` holds windows::List::MAX. Sets gx3d's per-frame switches
// (the DS's own 3D picture wanted, the intro, the world map, a screen effect).
struct Host {
    bool hud = true;          // the HD layer draws the game's windows
    bool top_map = true;      // the minimap over the view (the Thor panel's switch)
    bool bottom_map = false;  // ... and on the second display (the Thor's panel)
    bool dof = true;          // HD-2D depth of field (Settings)
};
void frame(glp::Frame& fr, const windows::List& list, wide::View view, const Host& host, u32* canvas,
           glp::WindowDraw* draws);

// A glyph of the game's own font, as the message box draws it: cell w, h,
// left, glyph width, char width, then ARGB pixels; false: no font (or a fade)
bool glyph(int code, std::vector<u32>& out);

// The place shown has a minimap (a town or the world map)
bool has_map();

// The windows' contents (window_picture: 256x384 ARGB): the tails of letters the game
// itself cuts off put back (it clears the line below in whole tiles: the "y" of the
// adventure log's "Heaven's Above Abbey")
void mend_text(u32* win);
// The party for the cards: [count, then per member: level, hp, hpMax, mp,
// mpMax, EXP to the next level], the names in names[0..3]; [0] before an
// adventure log is loaded
std::vector<s32> party(std::string* names);

}  // namespace describe
