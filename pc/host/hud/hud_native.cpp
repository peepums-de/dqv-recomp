// PC host: the native side of the HD window layer, as the Thor runtime's
// runtime/src/main_android.cpp has it: the frame's description of what the
// layer draws (runtime/src/describe.cpp, shared), and the JNI functions HudView calls
// (nativeHudSprites, nativeHudWindows,
// nativeGlyph, nativePortrait, MainActivity.nativeParty, nativeRaEvents) as
// plain functions (hud_native.h). Kept close to main_android.cpp so fixes can
// be mirrored. The PC runs the game and the presenter on one thread: no locks.
#include "hud_native.h"

#include "rt.h"
#include "dqv_eur.h"
#include "achievements.h"
#include "describe.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace pchud {
namespace {

static_assert(ATLAS == windows::ATLAS, "the sprite sheet's size");

// HD window layer (HudView): on unless DQV_NOHUD (present.cpp); the
// description of what it draws, made each frame
bool g_hud = true;
bool g_game_info = false;  // the game's state shown over the game (Settings > Gameplay > Game info)
std::string g_hud_desc;
const u32* g_hud_atlas;  // its sprites (nativeSprites): describe.cpp's sheet, kept there
u32 g_hud_win[256 * 384];  // the BG menus' contents (windows::window_picture)
u32 g_hud_pic[256 * 384];  // ... and the pictures in them
FrameInfo g_info;

std::string (*g_ra_events)();
bool (*g_ra_badge)(const std::string&, std::vector<u32>&, int&, int&);

}  // namespace

void native_frame(const windows::List& list, int view_number) {
    const wide::View view = static_cast<wide::View>(view_number);
    bool start = describe::start_menus(list, view);
    bool hud = g_hud && (view != wide::VIEW_DS || start);
    const u32* atlas;
    g_hud_desc = describe::hud(list, view, start, hud, g_game_info, &atlas);
    if (hud) g_hud_atlas = atlas;
    if (hud && !windows::window_picture(g_hud_win, g_hud_pic)) {
        memset(g_hud_win, 0, sizeof(g_hud_win));
        memset(g_hud_pic, 0, sizeof(g_hud_pic));
    } else if (hud) {
        describe::mend_text(g_hud_win);
    }
    bool any_menu = false, talking = false;
    for (int k = 0; k < list.count; k++) {
        any_menu = any_menu || list.items[k].kind == windows::MENU;
        talking = talking || list.items[k].kind == windows::MESSAGE;
    }
    g_info.talking = talking;
    g_info.hud = hud;
    g_info.start = start;
    g_info.any_menu = any_menu;
    g_info.view = view;
}

const FrameInfo& frame_info() { return g_info; }

void native_set_hud(bool on) { g_hud = on; }
void native_set_game_info(bool on) { g_game_info = on; }

// The description with its frame's sprite sheet (ARGB, ATLAS x ATLAS)
std::string native_hud_sprites(uint32_t* atlas) {
    if (g_hud_atlas) memcpy(atlas, g_hud_atlas, sizeof(u32) * ATLAS * ATLAS);
    return g_hud_desc;
}

// The BG menus' contents (256x384 ARGB) into `px`, the pictures in them into `pictures`
void native_hud_windows(uint32_t* px, uint32_t* pictures) {
    memcpy(px, g_hud_win, sizeof(g_hud_win));
    memcpy(pictures, g_hud_pic, sizeof(g_hud_pic));
}

bool native_glyph(int code, std::vector<uint32_t>& out) { return describe::glyph(code, out); }

// A turn order portrait: w, h, then ARGB pixels; false: none
bool native_portrait(const std::string& key, std::vector<uint32_t>& px, int& w, int& h) {
    return turns::portrait(key, px, w, h);
}

std::vector<int32_t> native_party(std::string* names) { return describe::party(names); }

// (achievements.cpp's queue, which the Thor's nativeRaEvents empties; set_ra_source can replace it)
std::string native_ra_events() { return g_ra_events ? g_ra_events() : ra::take_events(); }

bool native_ra_badge(const std::string& url, std::vector<uint32_t>& px, int& w, int& h) {
    return g_ra_badge && g_ra_badge(url, px, w, h);
}

void set_ra_source(std::string (*events)(), bool (*badge)(const std::string&, std::vector<uint32_t>&, int&, int&)) {
    g_ra_events = events;
    g_ra_badge = badge;
}

std::string native_files_dir() { return rt_dir(); }

}  // namespace pchud
