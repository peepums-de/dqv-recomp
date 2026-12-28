// PC host: the window, its picture and the player's input.
#pragma once
#include "pc_host.h"

#include <string>
#include <vector>

namespace pcvideo {
bool init();  // after the settings are loaded

// ---- how the game is shown (Settings > Display; settings.ini [video])
enum Mode { WINDOWED, BORDERLESS, EXCLUSIVE };
struct Size {
    int w, h;
    bool operator==(const Size& o) const { return w == o.w && h == o.h; }
};
struct Display {
    int mode = WINDOWED;
    Size window = {0, 0};  // the picture in a window (0: chosen for the screen)
    Size full = {0, 0};    // the screen's resolution in exclusive full screen (0: the desktop's)
    bool maximized = false;
    bool vsync = false;
    std::wstring screen;   // Windows's name of the screen ("": the main one)
    bool operator==(const Display& o) const {
        return mode == o.mode && window == o.window && full == o.full && maximized == o.maximized && vsync == o.vsync &&
               screen == o.screen;
    }
};
const Display& display();             // as it is now
bool set_display(const Display& d);   // shown at once, not saved; false: the screen cannot (nothing changed)
void keep_display();                  // saved
std::vector<std::wstring> screen_names();  // the screens connected, the main one first
std::vector<Size> sizes(int mode, const std::wstring& screen);  // what a mode offers there, smallest first
Size desktop_size(const std::wstring& screen);
// frames are left out (fast-forward, battle speed): no waiting for the screen
void hurry(bool on);

void shot_window(const std::wstring& path);  // the next picture shown, to a .bmp
// a frame: the presentation (present.cpp) from the DS's two screens (256x192 each,
// RGBA bytes); false: the window was closed
bool present(const u32* top, const u32* bottom);
void close();  // as the window's close button: the game ends at the next look at the messages
bool pump();  // the window's messages (a frame not shown); false: closed
// the touch screen: true while held, x 0-255, y 0-191
bool touch(int& x, int& y);
bool in_front();  // the player is in this window (else: no controller, the screen may sleep)
void test_front(int f);  // the test channel: 1 or 0 as said, -1 as it is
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
