// PC host: the window's picture (present.cpp: the Thor's gl_present.cpp,
// its frame described as the Thor's is: runtime/src/describe.cpp)
#pragma once
#include "pc_host.h"

namespace pcpresent {
struct View {  // the 16:9 view in the window (pixels, from the top left)
    float vx, vy, vw, vh;
    void fit(int w, int h);
};
void init();  // with the GL context current
// The frame's start (pc3d::frame, before gx3d draws it): the game's windows
// (windows::scan), the view (wide::update: once a frame), the frame's
// description (runtime/src/describe.cpp)
void prepare();
// The frame (both DS screens as ds2d drew them, 256x192 RGBA bytes each) in
// a window of w x h pixels, its GL context current; the caller swaps
// (null: not drawn this frame, nothing shows them)
void draw(const u32* top, const u32* bottom, int w, int h);
// The last frame again (its inputs kept) with the overlays as they are now:
// the app's screens while the game waits; the caller swaps
void redraw(int w, int h);
// Whether anything shows the DS's 2D picture this frame (after prepare()): its
// own screens, a window cut from it (DQV_NOHUD), the game's screen capture
bool needs_2d();
// The window shows the DS's own two screens this frame (the DS view, not
// the start menus' black): where a click is the DS's touch screen
bool two_screens_shown();  // the casino's games, the slime races, Bruise the Ooze: side by side
bool ds_screens_shown();

// The HD window layer (the Thor's HudView, pc/host/hud: pc_hud.h) is run
// from here: pchud::native_frame in prepare(), pchud::draw over the view
// in draw() (DQV_NOHUD=1: off, the DS's own windows drawn over the view)
}  // namespace pcpresent
