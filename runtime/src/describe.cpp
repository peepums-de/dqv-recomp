// A frame's description for the HD window layer and the presenter (see
// describe.h), shared by the Thor and the PC.
#include "describe.h"
#include "version.h"
#include "dqv_eur.h"
#include "gx3d.h"

#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

#include <algorithm>
#include <cstdio>
#include <atomic>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace describe {
namespace {

std::atomic<bool> g_have_map{false};  // the place shown has a minimap (has_map; read by the panel's thread)

bool exists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

void make_dir(const std::string& path) {
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0770);
#endif
}

bool any_menu(const windows::List& list) {
    for (int k = 0; k < list.count; k++)
        if (list.items[k].kind == windows::MENU) return true;
    return false;
}

// Debug: files/hud.req saves the description (hud.txt), the sprite sheet and
// both engines' sprite state, and logs the BG state (not in a release)
void hud_dump(const std::string& d, const u32* atlas) {
    const std::string dir = rt_dir();
    if (kRelease || hw::frames() % 30 != 0 || !exists(dir + "/hud.req")) return;
    remove((dir + "/hud.req").c_str());
    if (FILE* f = fopen((dir + "/hud.txt").c_str(), "wb")) {
        fwrite(d.data(), 1, d.size(), f);
        fclose(f);
    }
    if (FILE* f = fopen((dir + "/hud_sprites.bin").c_str(), "wb")) {  // the sprite sheet (ARGB)
        fwrite(atlas, 4, windows::ATLAS * windows::ATLAS, f);
        fclose(f);
    }
    for (int e = 0; e < 2; e++) {
        hw::BgState b;
        hw::bg_state(e, b);
        rt_log("hud: engine %d dispcnt %08x bgcnt %04x %04x %04x %04x scroll %d,%d %d,%d ref %x,%x %x,%x rot %d %d %d %d",
               e, b.dispcnt, b.bgcnt[0], b.bgcnt[1], b.bgcnt[2], b.bgcnt[3], b.xpos[0], b.ypos[0], b.xpos[1], b.ypos[1],
               b.xref[0], b.yref[0], b.xref[1], b.yref[1], b.pa[1], b.pb[1], b.pc[1], b.pd[1]);
    }
    if (FILE* f = fopen((dir + "/hud_obj.bin").c_str(), "wb")) {  // both engines' sprite state
        for (int e = 0; e < 2; e++) {
            hw::ObjState o;
            hw::obj_state(e, o);
            u32 top = (e == 0) == hw::engine_a_top();
            fwrite(&o.dispcnt, 4, 1, f);
            fwrite(&top, 4, 1, f);
            fwrite(o.oam, 1, 1024, f);
            fwrite(o.pal, 1, 512, f);
            fwrite(o.extpal, 1, 8192, f);
            // the OBJ VRAM (main 256 KB; the sub's 128 KB, then padding)
            static u8 s_vram[256 * 1024];
            memset(s_vram, 0, sizeof(s_vram));
            memcpy(s_vram, o.vram, o.vram_mask + 1 < sizeof(s_vram) ? o.vram_mask + 1 : sizeof(s_vram));
            fwrite(s_vram, 1, sizeof(s_vram), f);
        }
        fclose(f);
    }
}

// The DS's words about its power switch and its Game Card, in the app's (English); the
// characters printed so far kept in step. The page's line breaks count as spaces.
void app_words(std::string& page, int& printed) {
    static const struct {
        const char *ds, *app;
    } kWords[] = {
        {"Do not turn the power OFF or remove the DS Game Card!", "Please wait."},
        {"Please do not turn the power OFF or remove the DS Game Card.", "Please wait."},
        {"Please turn the power OFF and reinsert the DS Game Card.", "The game will now start again."},
        {"Please turn the power OFF.", "You may now close the game."},
    };
    std::string plain = page;
    for (char& c : plain)
        if (c == windows::LINE_BREAK) c = ' ';
    for (const auto& w : kWords) {
        size_t at = plain.find(w.ds);
        if (at == std::string::npos) continue;
        size_t n = strlen(w.ds), m = strlen(w.app);
        int before = 0;  // characters, not bytes
        for (size_t i = 0; i < at; i++) before += (page[i] & 0xc0) != 0x80;
        page.replace(at, n, w.app);
        plain.replace(at, n, w.app);
        if (printed >= before + static_cast<int>(n)) printed += static_cast<int>(m) - static_cast<int>(n);
        else if (printed > before) printed = std::min(printed, before + static_cast<int>(m));
    }
}

}  // namespace

bool start_menus(const windows::List& list, wide::View view) {
    return ((view == wide::VIEW_DS && wide::start_menus()) || (view == wide::VIEW_LIVE && wide::intro())) &&
           any_menu(list);
}

std::string hud(const windows::List& list, wide::View view, bool start, bool hud, bool game_info, const u32** atlas) {
    static u32 s_atlas[windows::ATLAS * windows::ATLAS];
    *atlas = s_atlas;
    // The HD layer's description, a line per element, fields split by tabs:
    //   mode <tab> field | battle | start | book | screens
    //   message <tab> waiting for a key (0/1) <tab> characters printed <tab> page <tab> centred (0/1)
    // The page: the part of the message window's text being printed
    // (pages end at key waits), its line breaks as LINE_BREAK.
    std::string d = view == wide::VIEW_BATTLE ? "mode\tbattle\n" : start ? "mode\tstart\n"
                    : wide::book() ? "mode\tbook\n" : wide::two_screens() ? "mode\tscreens\n" : "mode\tfield\n";
    // the large map or the T'n'T board's picture shows: no party's windows over it
    if (worldmap::open() || gx3d::world_large_map || wide::large_map() || wide::board_picture()) d += "largemap\n";
    // the game ended where a DS waits to be switched off: the priest's "Please turn
    // the power OFF." (after saving, "No" to going on; English) or GameEndPart with
    // no next part (save errors); after 2.5 s to read it, the app starts again (its
    // power cycle; the save is on disk already)
    {
        bool end = false;
        for (int i = 0; i < 8; i++) end |= mem::at<u32>(dqv::g_GlobalGamePartManager + 4 * i) == dqv::g_GameEndPart;
        end = end && mem::at<s32>(dqv::g_GameEndPart + 4) != 0 && mem::at<s32>(dqv::g_GameEndPart + 0xC) == -1;
        for (int k = 0; k < list.count; k++)
            for (int i = 0; list.items[k].kind == windows::MESSAGE && i < list.items[k].nlines; i++)
                end |= strstr(list.items[k].lines[i].text, "Please turn the power OFF.") != nullptr;
        static int s_end_frames;
        s_end_frames = end ? s_end_frames + 1 : 0;
        if (s_end_frames == 1) rt_log("game end: waiting to be switched off, restarting in 2.5 s");
        if (s_end_frames >= 150) d += "restart\n";
    }
    // the screen faded to black (the main engine's brightness): the HD layer hides
    if (hw::master_brightness() == 0x8010) d += "dark\n";
    for (int k = 0; hud && k < list.count; k++) {
        const windows::Window& w = list.items[k];
        if (w.kind != windows::MESSAGE) continue;
        std::string page;
        int printed;
        bool centred;
        windows::message_page(page, printed, centred);
        app_words(page, printed);
        // a speaker named on the box's own tab: written as the others are
        if (const char* name = windows::message_name()) {
            for (const char* c = name; *c; c++) printed += (*c & 0xc0) != 0x80;
            printed += 2;
            page = std::string(name) + ": " + page;
        }
        d += "message\t";
        d += w.key_wait ? "1" : "0";
        d += "\t" + std::to_string(printed) + "\t" + page + "\t" + (centred ? "1" : "0") + "\n";
        // the town character being talked to: its sprite (the HD layer names
        // the unnamed "*" speakers by it)
        if (mem::at<u32>(dqv::TownCharMgr_guard) & 1) {
            for (u32 i = 0; i < 32; i++) {
                u32 ch = mem::at<u32>(dqv::TownCharMgr + dqv::TCM_CHARACTERS + 4 * i);
                if (!mem::in_main(ch, 0x160)) continue;
                if (mem::at<u32>(ch + dqv::TC_FLAGS) & 2) {
                    d += "talk\t" + std::to_string(mem::at<s32>(ch + dqv::TC_CHARA_INDEX)) + "\n";
                    break;
                }
            }
        }
    }
    // battle: the round's turn order (turns.cpp), "turn <tab> key <tab> p|m <tab> letter <tab> acting"
    if (hud && view == wide::VIEW_BATTLE) d += turns::rows();
    // labels: the name plates shown (battle: the enemy groups), x is their centre
    if (hud) {
        windows::Label lab[8];
        int nl = windows::labels(lab, 8);
        for (int k = 0; k < nl; k++)
            d += "label\t" + std::to_string(lab[k].x) + "\t" + std::to_string(lab[k].y) + "\t" + lab[k].text +
                 // battle: the monster's book line (name, kills, drops seen, EXP, gold, drop, met)
                 (view == wide::VIEW_BATTLE ? "\t" + party::monster_info(lab[k].text) : std::string()) + "\n";
    }
    // BG menus: panel <tab> x y w h (256x384); text <tab> x y rgb text; cursor <tab> x y
    // (the adventure log menu building its list: its pieces not shown)
    bool building = windows::load_status() == 3;
    for (int k = 0; hud && !building && k < list.count; k++) {
        const windows::Window& w = list.items[k];
        if (w.kind != windows::MENU) continue;
        // (the poker's Discard row is drawn already while the message over it is open: the DS's
        // message covers it, the HD one is elsewhere and showed both printed together)
        bool covered = false;
        for (int m = 0; wide::two_screens() && m < list.count; m++) {
            const windows::Window& o = list.items[m];
            covered |= o.kind == windows::MESSAGE && w.x < o.x + o.w && o.x < w.x + w.w && w.y < o.y + o.h && o.y < w.y + w.h;
        }
        if (covered) continue;
        d += "panel\t" + std::to_string(w.x) + "\t" + std::to_string(w.y) + "\t" + std::to_string(w.w) + "\t" +
             std::to_string(w.h) + "\n";
    }
    if (hud) {
        const windows::Text* t;
        int n = windows::texts(&t);
        for (int k = 0; k < n; k++) {
            u16 c = mem::at<u16>(dqv::BgPalettes_main + (240 + (t[k].colour & 15)) * 2);
            int rgb = static_cast<int>(argb555(c) & 0xFFFFFF);
            d += "text\t" + std::to_string(t[k].x) + "\t" + std::to_string(t[k].y) + "\t" + std::to_string(rgb) + "\t" +
                 t[k].text + "\n";
        }
        int xy[32];
        // the open menus' item lists: "items <tab> active <tab> x y w h ..." (256x384)
        static windows::ItemList lists[8];
        int nl = windows::item_lists(lists, 8);
        for (int k = 0; k < nl; k++) {
            d += "items\t" + std::to_string(lists[k].active);
            for (int i = 0; i < lists[k].count; i++)
                for (int c = 0; c < 4; c++) d += "\t" + std::to_string(lists[k].rect[i][c]);
            d += "\n";
        }
        // the battle's spell or item list: "page <tab> page <tab> pages"
        int page, pages;
        if (view == wide::VIEW_BATTLE && windows::battle_page(&page, &pages))
            d += "page\t" + std::to_string(page) + "\t" + std::to_string(pages) + "\n";
        int nc = windows::cursors(xy, 16);
        for (int k = 0; k < nc; k++)
            d += "cursor\t" + std::to_string(xy[2 * k]) + "\t" + std::to_string(xy[2 * k + 1]) + "\n";
        // sprites: x y w h (256x384) and their place in the sprite sheet
        // (the cursor arrow and menu icons, as the DS draws them)
        static windows::Sprite sp[64];
        // the title and the Big Book of Beasts (the engines take turns on the screens): the
        // menus' sprites are there on the lower screen's frames only; the others keep them
        // (and the sheet), else the book's cursor shows on every other frame
        static std::string s_sprite_rows;
        // The field's yes/no: the engines also take turns on the screens there, and
        // the game's yes/no pictures (a 32x16 and an 8x16 sprite a word) are on one
        // turn's sprites only: the other turn keeps the last ones (HudView drew its
        // own box on those frames: the two boxes flickered)
        static u32 s_new_atlas[windows::ATLAS * windows::ATLAS];
        static bool s_had_yes_no;
        bool yes_no_open = mem::at<u32>(dqv::MenuDisplays_yesNo + 4) == 1;
        // (HudView reads the sprites only with a window, a battle, the start menus or a
        // yes/no: walking, none is decoded; the world map's took 4-9 ms a frame)
        bool want_sprites = list.count > 0 || view == wide::VIEW_BATTLE || start || yes_no_open;
        int ns = !want_sprites                          ? 0
                 : (wide::intro() || wide::book() || wide::two_screens()) && hw::engine_a_top() ? -1
                 // (the field's windows alone: only the sprites by them)
                 : windows::sprites(sp, 64, s_new_atlas,
                                    view == wide::VIEW_BATTLE || start || yes_no_open ? nullptr : &list);
        bool has_yes_no = false;
        for (int k = 0; k < ns; k++)
            if (sp[k].icon == 0 && sp[k].w == 32 && sp[k].h == 16) has_yes_no = true;
        if (ns >= 0 && yes_no_open && s_had_yes_no && !has_yes_no) ns = -1;
        s_had_yes_no = yes_no_open && (has_yes_no || (ns < 0 && s_had_yes_no));
        if (ns >= 0) {
            if (ns > 0) memcpy(s_atlas, s_new_atlas, sizeof(s_atlas));
            s_sprite_rows.clear();
            for (int k = 0; k < ns; k++)
                s_sprite_rows += "sprite\t" + std::to_string(sp[k].x) + "\t" + std::to_string(sp[k].y) + "\t" +
                                 std::to_string(sp[k].w) + "\t" + std::to_string(sp[k].h) + "\t" +
                                 std::to_string(sp[k].ax) + "\t" + std::to_string(sp[k].ay) + "\t" +
                                 std::to_string(sp[k].icon) + "\t" + std::to_string(sp[k].prio) + "\n";
        }
        d += s_sprite_rows;
        if (yes_no_open)
            d += "yesno\t" + std::to_string(mem::at<s32>(dqv::MenuDisplays_yesNo + dqv::YESNO_CURSOR)) + "\n";
    }
    hud_dump(d, s_atlas);
    // the game info: its lines as debug rows; part changes logged, files/gameinfo.txt
    static bool s_info_req;  // files/gameinfo.req: the file without the overlay
    if (!kRelease && hw::frames() % 30 == 0) s_info_req = exists(rt_dir() + "/gameinfo.req");
    gameinfo::update(game_info || s_info_req, rt_dir());
    if (game_info) {
        std::string g = gameinfo::lines();
        for (size_t i = 0, j; i < g.size(); i = j + 1) {
            j = g.find('\n', i);
            if (j == std::string::npos) j = g.size();
            d += "debug\t" + g.substr(i, j - i) + "\n";
        }
    }
    return d;
}

void frame(glp::Frame& fr, const windows::List& list, wide::View view, const Host& host, u32* canvas,
           glp::WindowDraw* draws) {
    // the windows where the DS had them, when the HD layer does not draw them
    if (!host.hud) windows::render(list, canvas);
    int ndraws = 0;
    for (int k = 0; !host.hud && k < list.count; k++) {
        const windows::Window& w = list.items[k];
        glp::WindowDraw& d = draws[ndraws++];
        d.dx = w.x, d.dy = w.y, d.w = w.w, d.h = w.h;
        if (view == wide::VIEW_BATTLE && w.y < 192) {
            // battle: the party status (low on the DS top screen) at the top
            // edge as in the field, the action label band just below it
            if (w.y >= 96) d.dy = w.y - 120;
            else d.dy = w.y + 72;
        }
        if (w.kind == windows::MESSAGE) {
            d.source = glp::WindowDraw::CANVAS, d.sx = w.x, d.sy = w.y;
        } else {  // a BG menu: on its screen's window layer
            bool top = w.y < 192;
            d.source = top ? glp::WindowDraw::LAYER_TOP : glp::WindowDraw::LAYER_BOTTOM;
            d.sx = w.x, d.sy = top ? w.y : w.y - 192;
            d.h = std::min(d.h, 192 - d.sy);
        }
    }
    float mapm[16];
    // (the town and the world map only: the casino's games and the slime races keep the town's
    // code in memory too, and showed the map of the room they were entered from)
    const s32 part = wide::part();
    const bool have_map = g_have_map = (part == dqv::PART_TOWN || part == dqv::PART_FIELD) &&
                    (view == wide::VIEW_LIVE || view == wide::VIEW_STILL) && wide::map_matrix(mapm, 0.30f);
    // (not over a screen effect or a black screen: the frames between the field and a battle)
    bool black = hw::master_brightness() == 0x8010;
    // (nor over the large map's viewer: the panel keeps its last picture)
    fr.big_map = worldmap::open();
    // (nor while a menu is open: its windows and the party's need the room)
    bool minimap = have_map && host.top_map && !wide::screen_effect() && !black && !fr.big_map && !any_menu(list);
    fr.view = view;
    fr.brightness = hw::master_brightness();
    fr.a_top = hw::engine_a_top();
    fr.hd2d = host.dof;
    fr.minimap = minimap;
    fr.bottom_map = have_map && host.bottom_map;
    fr.map_dir[0] = 0.0f, fr.map_dir[1] = 1.0f;
    fr.canvas = canvas;
    fr.windows = draws;
    fr.nwindows = ndraws;
    fr.split = view == wide::VIEW_LIVE && wide::intro() && !wide::intro_single();
    fr.blank = host.hud && view == wide::VIEW_DS;
    {
        hw::ObjState a;
        hw::obj_state(0, a);
        // (the live field and battles; a still field under menus can be a bitmap BG;
        // menus and dialogues show the 3D live although the DS shows captures)
        fr.no3d = (view == wide::VIEW_LIVE || view == wide::VIEW_BATTLE) && (a.dispcnt & 0x108) != 0x108 &&
                  !wide::capture_mode();
    }
    // the DS's own 3D picture (gx3d::render_ds) only while something reads the DS's
    // picture: its views, menus (held a moment: a menu opening shows its 3D icons at
    // once), the game's screen capture (over six frames: requestScreenCapture)
    {
        static int s_hold;
        bool want = view == wide::VIEW_DS || any_menu(list) || mem::at<u32>(dqv::Display_capture) != 0;
        s_hold = want ? 30 : std::max(0, s_hold - 1);
        gx3d::ds_wanted = s_hold > 0;
    }
    // the intro (logo, credits) is flat 2D on the 3D: no depth of field or bloom
    if (wide::intro()) fr.hd2d = false;
    // the Big Book of Beasts: a flat page
    gx3d::book = wide::book();
    if (gx3d::book) fr.hd2d = false;
    // the casino's games and the slime races: both screens' pictures, as they are
    fr.two_screens = view == wide::VIEW_LIVE && wide::two_screens();
    if (fr.two_screens) fr.hd2d = false;
    // battles: no depth of field (the monsters and the party stand in the soft bands)
    fr.no_dof = view == wide::VIEW_BATTLE;
    gx3d::intro_scene = view == wide::VIEW_LIVE && wide::intro_single();
    // A new game's title (the castle over the clouds again, after the birth:
    // the town part on map ev17, TownOpeningManager's logo over it): the same
    // scene made for a 256-wide screen, so its sky, clouds and stars are
    // carried to the sides the same way (the owner, 2026-11-13: "the clouds
    // are wrong").
    if (!gx3d::intro_scene && view == wide::VIEW_LIVE && wide::field()) {
        static unsigned s_count = ~0u;
        static bool s_title;
        unsigned count = 0;
        std::string name = wide::stage(&count);
        if (count != s_count) {
            s_count = count;
            for (char& c : name) c = static_cast<char>(c >= 'A' && c <= 'Z' ? c + 32 : c);
            s_title = name.size() >= 4 && name.compare(name.size() - 4, 4, "ev17") == 0;
            rt_log("describe: stage %s%s", name.c_str(), s_title ? ": the title's castle scene" : "");
        }
        if (s_title) gx3d::intro_scene = true, fr.hd2d = false;
    }
    gx3d::world_map = view == wide::VIEW_LIVE && wide::world();
    // the large map (Y): the viewer of the whole world (worldmap.cpp) over the field, else the
    // game's own (the upper screen's frames)
    gx3d::world_large_map = gx3d::world_map && wide::large_map() && !fr.big_map;
    fr.world_map = gx3d::world_map && !wide::large_map();
    // the ship on the parchment map (g_cmnPartyInfo's shipPos_ +0x74, shipMapNo_ +0x82):
    // where GlobalMap::convertMapPos puts a world place, (x, y) / 0x19999 + (48, 16)
    // upper-screen pixels; the world map of field type 0 (the others have their own maps)
    fr.ship[0] = fr.ship[1] = -1.0f;
    if (fr.world_map && mem::at<s32>(dqv::g_Global + dqv::GLOBAL_FIELD_TYPE) == 0) {
        s16 ship_map = mem::at<s16>(dqv::g_cmnPartyInfo + dqv::PARTY_SHIP_MAP);
        if (ship_map != 0 && ship_map == mem::at<s32>(dqv::g_Global + dqv::GLOBAL_MAP_NO)) {
            float px = mem::at<s32>(dqv::g_cmnPartyInfo + dqv::PARTY_SHIP_POS) / 0x19999 + 48,
                  py = mem::at<s32>(dqv::g_cmnPartyInfo + dqv::PARTY_SHIP_POS + 4) / 0x19999 + 16;
            fr.ship[0] = px / 256.0f, fr.ship[1] = 1.0f - py / 192.0f;
        }
    }
    // the party talk mark over the leader (town.cpp), in the live field
    if (view == wide::VIEW_LIVE) fr.mark_on = town::mark(&fr.mark_px, fr.mark);
    gx3d::effect = wide::screen_effect();
    fr.capture = wide::capture_mode();
    // the explored map of the area, north up. A new area after a load: the DS
    // view, or the screen black in the field (a door, stairs), unless a battle
    // follows (the black before one) or came before (the black after one);
    // decided when the field shows again.
    static bool s_new_area = true, s_after_battle;
    if (view == wide::VIEW_BATTLE) s_after_battle = true, s_new_area = false;
    else if (view == wide::VIEW_DS || (black && !s_after_battle)) s_new_area = true;
    bool lit = !black && !wide::screen_effect();
    static int s_settle;
    if (view != wide::VIEW_LIVE) s_settle = 20;
    else if (s_settle > 0) s_settle--;
    if (lit && view == wide::VIEW_LIVE) s_after_battle = false;
    if (!have_map) return;
    memcpy(fr.map, mapm, sizeof(mapm));
    wide::map_heading(fr.map_dir);
    // (the world map has its parchment map, the large map open too)
    if (gx3d::world_map || !wide::map_world(fr.eye_to_world, fr.hero, fr.map_dir)) return;
    fr.atlas = true;
    // One picture per room, then kept: a new room (FldStage::load, or the
    // old signs above) waits for the field to show steadily (s_settle:
    // other views, the field menu, a battle leave another camera's
    // frames behind), meanwhile the game draws all of the room
    // (wide::full_room); then its saved picture (files/maps) is shown, or
    // the room is painted for 8 frames and saved. Locked until the next room.
    static unsigned s_stage_count;
    static int s_map_state, s_paint_left;  // 0 locked, 1 waiting, 2 painting
    static std::string s_map_file;
    unsigned count;
    std::string name = wide::stage(&count);
    if (count != s_stage_count || s_new_area) {
        if (count != s_stage_count) s_map_file = rt_dir() + "/maps/" + name + ".map";
        s_stage_count = count;
        s_new_area = false;
        s_map_state = 1;
    }
    bool steady = lit && s_settle == 0 && view == wide::VIEW_LIVE;
    fr.map_freeze = true;
    if (s_map_state == 1) {
        wide::full_room = 8;
        if (steady) {
            if (!s_map_file.empty() && gx3d::atlas_file_ok(s_map_file.c_str())) {
                fr.map_load = s_map_file.c_str();
                s_map_state = 0;
            } else {
                fr.map_reset = true;
                fr.map_freeze = false;
                s_map_state = 2, s_paint_left = 8;
            }
        }
    } else if (s_map_state == 2) {
        if (!steady) s_map_state = 1;  // interrupted: start again
        else if (--s_paint_left > 0) fr.map_freeze = false;
        else {
            fr.map_freeze = false;
            if (!s_map_file.empty()) {
                make_dir(rt_dir() + "/maps");
                fr.map_save = s_map_file.c_str();
            }
            s_map_state = 0;
        }
    }
    // a picture the hero stays well outside of (half a second, the field steady)
    // was painted from another scene: a warp's last frames came after the new
    // room's load (the faerie world's village). Its file goes, the room is painted anew.
    static int s_outside;
    s_outside = s_map_state == 0 && steady && !gx3d::atlas_covers(fr.hero) ? s_outside + 1 : 0;
    if (s_outside > 30) {
        rt_log("map: the hero is outside the picture: painting %s again", name.c_str());
        if (!s_map_file.empty()) remove(s_map_file.c_str());
        s_map_state = 1, s_outside = 0;
    }
    if (s_map_state == 0) wide::full_room = 0;
}

// A glyph of the game's own font (read from the font in memory, as BgText
// draws it: Latin from the sub font, the rest from the main one):
// [cell width, cell height, left, glyph width, char width, ARGB pixels...],
// coloured with the message palette (BG palette 15); false without a font.
namespace {
// NitroSystem font tables (FINF, CGLP, CWDH, CMAP; pointers relocated in memory)
int glyph_index(u32 finf, u16 c) {
    for (u32 map = mem::at<u32>(finf + 0x10), n = 0; mem::in_main(map, 12) && n < 256; map = mem::at<u32>(map + 8), n++) {
        u16 begin = mem::at<u16>(map), end = mem::at<u16>(map + 2), method = mem::at<u16>(map + 4);
        if (c < begin || c > end) continue;
        u32 info = map + 0xc;
        if (method == 0) return mem::at<u16>(info) + (c - begin);
        if (method == 1) {
            u16 i = mem::at<u16>(info + 2 * (c - begin));
            if (i != 0xffff) return i;
        } else if (method == 2) {
            u16 count = mem::at<u16>(info);
            for (u32 k = 0; k < count; k++)
                if (mem::at<u16>(info + 2 + 4 * k) == c) return mem::at<u16>(info + 4 + 4 * k);
        }
    }
    return -1;
}
}  // namespace

static bool glyph_of(int code, std::vector<u32>& out, bool small);  // small: the 10 dots fonts

bool glyph(int code, std::vector<u32>& out) { return glyph_of(code, out, false); }

bool glyph_of(int code, std::vector<u32>& out, bool small) {
    u16 c = static_cast<u16>(code);
    bool sub = (c & 0xff00) == 0 || (c & 0xff00) == 0x100 || (c & 0xff00) == 0x400 || (c & 0xff00) == 0x2400 ||
               (c & 0xff00) == 0x3200;
    if (c == 0xd7 || c == 0xf7) sub = false;
    // always the 12 dots fonts, the windows' size: the current one changes (10 in places) and the
    // glyphs are cached, so mixing them gave letters of both sizes
    u32 font = dqv::g_BgText + (small ? (sub ? dqv::BGTEXT_SUBFONT10 : dqv::BGTEXT_FONT10)
                                      : (sub ? dqv::BGTEXT_SUBFONT12 : dqv::BGTEXT_FONT12));
    if (!mem::in_main(font, 8)) return false;
    u32 finf = mem::at<u32>(font);
    if (!mem::in_main(finf, 0x14)) return false;
    u32 cglp = mem::at<u32>(finf + 8), cwdh = mem::at<u32>(finf + 0xc);
    if (!mem::in_main(cglp, 8)) return false;
    int index = glyph_index(finf, c);
    if (index < 0) index = mem::at<u16>(finf + 2);  // the font's char for the missing ones
    int cw = mem::at<u8>(cglp), ch = mem::at<u8>(cglp + 1), size = mem::at<u16>(cglp + 2), bpp = mem::at<u8>(cglp + 6);
    if (cw <= 0 || ch <= 0 || bpp <= 0 || bpp > 8) return false;
    // widths: the CWDH block holding the index, else the font's default
    int left = static_cast<s8>(mem::at<u8>(finf + 4)), gw = mem::at<u8>(finf + 5), adv = static_cast<s8>(mem::at<u8>(finf + 6));
    for (u32 wd = cwdh, n = 0; mem::in_main(wd, 8) && n < 256; wd = mem::at<u32>(wd + 4), n++) {
        int b = mem::at<u16>(wd), e = mem::at<u16>(wd + 2);
        if (index < b || index > e) continue;
        u32 t = wd + 8 + 3 * (index - b);
        left = static_cast<s8>(mem::at<u8>(t)), gw = mem::at<u8>(t + 1), adv = static_cast<s8>(mem::at<u8>(t + 2));
        break;
    }
    u32 bits = cglp + 8 + static_cast<u32>(index) * size;
    if (!mem::in_main(bits, size)) return false;
    // the message palette's colours, scaled so its brightest is full white: a screen fade
    // dims the palette, and a glyph read then would stay dark in the caller's cache
    int rgb[256][3], top = 0, levels = 1 << bpp;
    for (int v = 1; v < levels && 240 + v < 256; v++) {
        u16 col = mem::at<u16>(dqv::BgPalettes_main + (240 + v) * 2);
        rgb[v][0] = col & 31, rgb[v][1] = (col >> 5) & 31, rgb[v][2] = (col >> 10) & 31;
        for (int i = 0; i < 3; i++) top = std::max(top, rgb[v][i]);
    }
    if (top == 0) return false;  // faded to black: try again later
    out.assign(5 + cw * ch, 0);
    out[0] = cw, out[1] = ch, out[2] = static_cast<u32>(left), out[3] = gw, out[4] = static_cast<u32>(adv);
    for (int y = 0; y < ch; y++)
        for (int x = 0; x < cw; x++) {
            int bit = (y * cw + x) * bpp;
            int v = (mem::at<u8>(bits + bit / 8) >> (8 - bpp - bit % 8)) & ((1 << bpp) - 1);
            u32 argb = 0;
            if (v && 240 + v < 256)
                argb = 0xFF000000u | static_cast<u32>(rgb[v][0] * 255 / top) << 16 |
                       static_cast<u32>(rgb[v][1] * 255 / top) << 8 | static_cast<u32>(rgb[v][2] * 255 / top);
            out[5 + y * cw + x] = argb;
        }
    return true;
}

namespace {
// A letter's dots by row, in the 12 dots font or the 10 dots one
struct LetterMask {
    int w = 0, left = 0, adv = 0, first = -1, last = -1;  // its first and last row with a dot
    std::vector<u32> rows;
};
const LetterMask* letter_mask(int code, bool small) {
    static std::map<int, LetterMask> s_masks;
    const int key = code * 2 + small;
    auto it = s_masks.find(key);
    if (it != s_masks.end()) return &it->second;
    std::vector<u32> g;
    if (!glyph_of(code, g, small)) return nullptr;
    LetterMask m;
    m.w = std::min<int>(g[0], 32), m.left = static_cast<s32>(g[2]), m.adv = static_cast<s32>(g[4]);
    m.rows.assign(g[1], 0);
    for (int y = 0; y < static_cast<int>(g[1]); y++)
        for (int x = 0; x < m.w; x++)
            if (g[5 + y * g[0] + x] >> 24) {
                m.rows[y] |= 1u << x;
                if (m.first < 0) m.first = y;
                m.last = y;
            }
    return &s_masks.emplace(key, std::move(m)).first->second;
}
}  // namespace

bool has_map() { return g_have_map; }

void mend_text(u32* win) {
    const windows::Text* t;
    int n = windows::texts(&t);
    for (int k = 0; k < n; k++)
        for (bool small : {false, true}) {  // (the font it was written in: the one whose letters are there)
            int pen = t[k].x, dy = -1, whole = 0;
            for (const char* p = t[k].text; *p;) {
                int code = static_cast<unsigned char>(*p++);  // (UTF-8)
                if (code >= 0xc0) {
                    const int more = code >= 0xf0 ? 3 : code >= 0xe0 ? 2 : 1;
                    code &= 0x3f >> more;
                    for (int i = 0; i < more && (*p & 0xc0) == 0x80; i++) code = code << 6 | (*p++ & 0x3f);
                }
                if (code == ' ') {
                    pen += small ? 3 : 4;
                    continue;
                }
                const LetterMask* m = letter_mask(code, small);
                if (!m) return;
                const int x0 = pen + m->left;
                pen += m->adv;
                if (m->first < 0 || x0 < 0 || x0 + m->w > 256) continue;
                const int wide = std::min(m->w, std::max(1, m->adv - m->left));  // (the next letter's dots left out)
                const u32 all = wide >= 32 ? ~0u : (1u << wide) - 1;
                auto row = [&](int y) {
                    u32 bits = 0;
                    if (y >= 0 && y < 384)
                        for (int x = 0; x < wide; x++)
                            if (win[y * 256 + x0 + x]) bits |= 1u << x;
                    return bits;
                };
                // the letter as the window has it: how many of its rows, from its top, are there
                bool found = false;
                for (int d = dy < 0 ? 0 : dy; !found && d <= (dy < 0 ? 4 : dy); d++) {
                    const int top = t[k].y + d;
                    int y = m->first;
                    while (y <= m->last && row(top + y) == (m->rows[y] & all)) y++;
                    if (y > m->last) {
                        found = true, dy = d, whole++;
                        break;
                    }
                    // cut: its last rows missing, in a line with whole letters before it
                    if (whole < 2 || y - m->first < 4 || m->last - y > 2) continue;
                    bool blank = true;
                    for (int z = y; z <= m->last; z++) blank = blank && !row(top + z) && top + z < 384;
                    if (!blank) continue;
                    found = true;
                    u32 colour = 0;
                    for (int x = 0; x < wide; x++)
                        if (u32 c = win[(top + y - 1) * 256 + x0 + x]) colour = c;
                    for (int z = y; colour && z <= m->last; z++)
                        for (int x = 0; x < wide; x++)
                            if (m->rows[z] >> x & 1) win[(top + z) * 256 + x0 + x] = colour;
                }
                if (!found) break;  // (not this font, or no longer there)
            }
        }
}

// Party for the cards: [count, then per member: level, hp, hpMax, mp, mpMax, EXP to the next level]
// and the names. Read straight from game memory.
std::vector<s32> party(std::string* names) {
    std::vector<s32> none(1, 0);
    if (!hw::frames()) return none;
    if (!dqv::adventure_loaded()) return none;  // (placeholder data before)
    s32 out[1 + 4 * 6] = {0};
    s32 count = mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT);
    count = std::max(0, std::min(count, 4));
    int n = 0;
    for (int i = 0; i < count; i++) {
        s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        u32 m = dqv::g_Party + dqv::PARTY_MEMBERS + id * dqv::MEMBER_SIZE;
        u32 rec = mem::at<u16>(m + dqv::MEMBER_RECORD);
        if (rec > 300) continue;
        u32 r = dqv::PlayerRecords + rec * dqv::RECORD_SIZE;
        char name[9];
        for (int k = 0; k < 8; k++) {
            char c = static_cast<char>(mem::at<u8>(r + dqv::RECORD_NAME + k));
            name[k] = (c >= 32 && c < 127) ? c : 0;
        }
        name[8] = 0;
        names[n] = name;
        s32* o = out + 1 + 6 * n;
        // the member's live level (its HaveStatus level_): the record's follows later
        o[0] = mem::at<u8>(m + dqv::MEMBER_RECORD + 0x13);
        if (!o[0]) o[0] = mem::at<u8>(r + dqv::RECORD_LEVEL);
        for (int k = 0; k < 4; k++) o[1 + k] = mem::at<u16>(m + dqv::MEMBER_HP + 2 * k);
        o[5] = std::max(0, mem::at<s32>(m + dqv::MEMBER_NEXT_EXP) - mem::at<s32>(m + dqv::MEMBER_EXP));
        n++;
    }
    out[0] = n;
    return std::vector<s32>(out, out + 1 + 6 * n);
}

}  // namespace describe
