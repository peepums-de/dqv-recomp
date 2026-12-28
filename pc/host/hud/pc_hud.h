// PC host: the HD window layer (the Thor app's HudView, hud_view.cpp) for
// the presenter. Each frame, on the game's thread:
//   1. windows::scan(list), view = wide::update()        (the frame's owner)
//   2. pchud::native_frame(list, view)                   (hud_native.cpp)
//   3. pchud::draw(w, h)    w x h: the 16:9 view's size in window pixels
//   4. lay pchud::pixels() over the view: premultiplied ARGB words
//      (0xAARRGGBB; bytes B G R A), w x h, rows top-down, stride w * 4
//      (GL: GL_BGRA / GL_UNSIGNED_BYTE, blend GL_ONE, GL_ONE_MINUS_SRC_ALPHA)
#pragma once
#include <cstdint>
#include <vector>

#include "canvas.h"
#include "hud_native.h"

namespace pchud {
void draw(int w, int h);       // HudView.onDraw for a view of w x h pixels
const uint32_t* pixels();      // the picture drawn (null before the first draw)
int width();
int height();
std::vector<Rect>& dirty();    // the parts of pixels() drawn since they were last uploaded (the presenter empties it)
bool blank();                  // nothing in the picture: no need to lay it over the view

// What MainActivity sets on HudView (Settings) and reads back
extern volatile int message_text_size;   // Settings > Gameplay > Message text: 0, 1, 2
extern volatile bool show_battle_party;  // Settings > Gameplay: the party seen from behind in battles
extern volatile int battle_speed;        // 1 normal .. 4 ultra-fast (L/R in battles change it)
extern volatile bool battle_now;         // the description's mode is battle (L/R: the battle speed)
// The game asked for a power cycle ("restart" row: RestartActivity on the
// Thor): true once; the host restarts the game
bool take_restart();
}  // namespace pchud
