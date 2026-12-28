// PC host: the Thor app's own screens (screens.cpp): Settings and its pages,
// Give items, Travel, Rename the hero, RetroAchievements, the monster book,
// and the short notes the Thor shows as toasts. A screen covers the game,
// which waits while one is open (as the Thor's activities make it wait).
// Drawn with the HUD's canvas into a picture the presenter lays over
// everything else.
#pragma once
#include "pc_host.h"

#include <cstdint>
#include <string>

namespace pcscreens {
bool active();         // a screen is open: the game waits
void open_settings();  // Escape / the Settings binding
void open_book();      // the monster book
void toast(const std::string& text);  // a note at the bottom for a few seconds (UTF-8)

// once a game frame: the Settings binding, the cheats' outcomes as notes
void frame(bool settings_held);

// While a screen is open, at the frame boundary: shows it until it closes
// (the window's messages, the controller, the picture each 1/60 s)
void run();

// input from the window (window.cpp)
void on_key(int vk, bool repeat);  // WM_KEYDOWN; `repeat`: held, not pressed again
void on_char(wchar_t c);      // WM_CHAR
void on_mouse(float x, float y, int what, int wheel);  // window pixels; what 0 move, 1 down, 2 up, 3 wheel

// the picture (premultiplied ARGB, top-down; see pchud::pixels): draw() makes
// it for a window of w x h; nothing to show (no screen, no note): null
bool visible();
void draw(int w, int h);
const uint32_t* pixels();
int width();
int height();

// the test channel (control.cpp): open a screen by name, play U D L R A B on it
void debug_open(const std::string& name);
void debug_nav(const std::string& letters);

// how the presenter shows a waiting frame again with the screen over it
// (set once by the presenter; false: the window closed)
void set_redraw(bool (*redraw)());
}  // namespace pcscreens
