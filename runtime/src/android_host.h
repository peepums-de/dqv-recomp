// The Thor app's state (main_android.cpp: what the Java side set through
// JNI) for the native build's frame code (thor/host/frame_thor.cpp).
#pragma once
#include "rt.h"

#include <string>

namespace ahost {
const std::string& dir();  // the app's files folder
int speed_now();           // frames run per frame shown: 4 fast-forward, the battle speed in a battle, else 1
bool fast();               // fast-forward on
float zoom_axis();         // the right stick's zoom, -1 in .. 1 out
bool dof();                // the HD-2D depth of field
bool top_map();            // the minimap on the top display
bool game_info();          // the game's state over the game
u32 keys();                // this frame's DS buttons (pad, the debug files, queued presses); once a frame
bool touch(int& x, int& y);  // the touch screen: held, x 0-255, y 0-191
// the HD layer's description for HudView: its text, sprite sheet, and the BG menus' pictures
void publish_hud(std::string& desc, const u32* atlas, bool hud);
void debug_files();        // the files folder's debug files (once a second)
void pause_wait();         // while the app is not in front: waits (RetroAchievements kept alive)
[[noreturn]] void stop(const char* why);  // the game cannot start: the app says why and ends
void pin_game_thread();    // the calling thread on the big cores
}  // namespace ahost

// thor/host/host_thor.cpp: the game thread's body (never returns)
namespace thor {
[[noreturn]] void run(const std::string& dir);
}
