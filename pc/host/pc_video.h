// PC host: the window, its picture and the player's input.
#pragma once
#include "pc_host.h"

#include <string>

namespace pcvideo {
bool init();
void shot_window(const std::wstring& path);  // the next picture shown, to a .bmp
// a frame: the presentation (present.cpp) from the DS's two screens (256x192 each,
// RGBA bytes); false: the window was closed
bool present(const u32* top, const u32* bottom);
bool pump();  // the window's messages (a frame not shown); false: closed
// the touch screen: true while held, x 0-255, y 0-191
bool touch(int& x, int& y);
void* window();  // the game's window (an HWND: the owner of the file dialogs)
}  // namespace pcvideo

namespace pc2d {
// the 2D engines' picture from their registers, VRAM, palettes and OAM (RGBA bytes)
void render(u32* top, u32* bottom);
// the presenter's 2D layers of the frame rendered last (RGBA8UI, 512x384:
// LAYERS_W texels a line, the top screen's 192 lines then the bottom's): per
// pixel the front 2D pixel (red, green, blue, its BLDCNT layer bits; 0x80 a
// semi-transparent sprite, 0xC0 a bitmap one), then at x + 256 how much of
// it the DS's blending keeps (0-16) and its state (0 shown, 1 the 3D in
// front, 2 the display mode shows no layers, 3 the engine is off)
constexpr int LAYERS_W = 512, LAYERS_H = 384;
const u32* layers();
}
