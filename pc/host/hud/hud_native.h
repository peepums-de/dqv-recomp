// PC host: what the HD window layer reads from the game, as the Thor app's
// JNI functions in runtime/src/main_android.cpp give it to HudView.java
// (nativeHudSprites, nativeHudWindows,
// nativeGlyph, nativePortrait, MainActivity.nativeParty, nativeRaEvents),
// as plain C++ (hud_native.cpp). Everything runs on the game's thread: the
// description is made at the frame's end (native_frame) and HudView's port
// (hud_view.cpp, pchud::draw) reads it right after.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace windows {
struct List;
}

namespace pchud {
constexpr int ATLAS = 256;  // the sprite sheet's size (windows::ATLAS)

// ---- the frame (runtime/src/describe.cpp, the HD layer's part)
// Once per frame after windows::scan(list) and wide::update() (its view:
// wide::View): the description, the sprite sheet and the window picture.
void native_frame(const windows::List& list, int view);
// What the presenter needs of the frame: the HD layer is on (it draws the
// game's windows: the DS's own are not drawn), the start menus (the DS view
// blanked, the HUD's menus on black), a BG menu is open, the view
struct FrameInfo {
    bool hud = false, start = false, any_menu = false, talking = false;
    int view = 0;
};
const FrameInfo& frame_info();

// ---- the settings the app sets
void native_set_hud(bool on);        // the HD layer on (default) or off (DQV_NOHUD: the DS's own windows)
void native_set_game_info(bool on);  // MainActivity.nativeSetGameInfo: the game info rows

// ---- what HudView calls
std::string native_hud_sprites(uint32_t* atlas);   // the description (UTF-8, see hud_native.cpp) and its sprite sheet (ARGB, ATLAS x ATLAS)
void native_hud_windows(uint32_t* px, uint32_t* pictures);  // the BG menus' contents, the pictures in them (256x384 ARGB)
// A glyph of the game's font: cell w h, left, glyph width, char width, then
// ARGB pixels; false: no font yet
bool native_glyph(int code, std::vector<uint32_t>& out);
// A turn order portrait (the game's own sprites): ARGB, w x h; false: none
bool native_portrait(const std::string& key, std::vector<uint32_t>& px, int& w, int& h);
// MainActivity.nativeParty: [count, then per member: level, hp, hpMax, mp,
// mpMax, EXP to the next level], the names in names[0..3]
std::vector<int32_t> native_party(std::string* names);
// RetroAchievements (achievements.cpp's nativeRaEvents): the HUD's events
// since the last call, a line each ("" none: ra::take_events unless
// set_ra_source gives another source); a badge picture (ARGB) by its URL
// (false while it loads, or with no source: set_ra_source's badge loader).
std::string native_ra_events();
bool native_ra_badge(const std::string& url, std::vector<uint32_t>& px, int& w, int& h);
void set_ra_source(std::string (*events)(), bool (*badge)(const std::string& url, std::vector<uint32_t>& px, int& w, int& h));
// The app's files folder (speakers.txt, speakers_debug.txt; rt_dir())
std::string native_files_dir();
}  // namespace pchud
