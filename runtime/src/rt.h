// The runtime shared by the Windows and Thor builds of DQV (both compile the
// game from source): the DS addresses, the 2D and 3D state the presenters
// read, and the modules' hooks (pc/host/hooks_pc.cpp calls them).
#pragma once
#include <atomic>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int64_t s64;
typedef int32_t s32;

// ------------------------------------------------------------------ memory
namespace mem {
constexpr u32 MAIN = 0x02000000, MAIN_SIZE = 0x400000;
// `size` bytes at a, a pointer read from the game, inside main RAM (written so that a
// pointer near 0xffffffff does not wrap around and pass)
inline bool in_main(u32 a, u32 size = 4) { return a >= MAIN && size <= MAIN_SIZE && a - MAIN <= MAIN_SIZE - size; }
constexpr u32 DTCM = 0x027E0000, DTCM_SIZE = 0x4000;

template <class T> inline T& at(u32 addr) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(addr)); }
inline u8* ptr(u32 addr) { return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr)); }
void flush_code(u32 start, u32 end);  // nothing to do natively (pc/host/runtime_glue.cpp)
}  // namespace mem

// ---------------------------------------------------------------- hardware
// The DS's registers, palettes, OAM and VRAM as the game left them (pc/host)
namespace hw {
u64 frames();
int read_audio(s16* stereo, int frames, int queued);  // queued: frames the output holds, not played yet
void pxi_to_arm9(u32 word);  // a word from the ARM7 (tag in bits 0-4, data from bit 6), with its interrupt
void bind_output();  // the compositor's inputs: the finished frame's texture
void bind_3d();      // the 3D picture alone (no 2D layers)
void bind_2d();      // the 2D layers and their flags (RGBA8UI)
bool engine_a_top();  // the frame shown had the main engine (3D) on the top screen
struct Gx3dState {  // 3D registers as latched for the frame rendered
    u32 dispcnt, alpharef, clear1, clear2;
    u16 toon[32];
};
// Native 3D: the registers, and texture VRAM (512 KB) and texture palette
// VRAM (128 KB) copied as mapped now
void gx3d_state(Gx3dState& st, u8* tex, u8* pal);
u16 master_brightness();  // main engine's MASTER_BRIGHT
u16 master_brightness_sub();  // the sub engine's
struct ObjState {  // an engine's sprites as rendered last (engine 0: main, 1: sub)
    u32 dispcnt;
    const u8* vram;  // OBJ VRAM, flat (main 256 KB, sub 128 KB)
    u32 vram_mask;
    const u16* pal;     // standard OBJ palette (256 colours)
    const u16* extpal;  // extended OBJ palettes (16 x 256)
    const u16* oam;     // 128 entries of 4 halfwords
};
void obj_state(int engine, ObjState& s);
struct BgState {  // an engine's backgrounds as rendered last (engine 0: main, 1: sub)
    u32 dispcnt;
    u16 bgcnt[4], xpos[4], ypos[4];
    s32 xref[2], yref[2];       // BG2, BG3 affine origin (20.8)
    s16 pa[2], pb[2], pc[2], pd[2];
    const u8* vram;  // BG VRAM, flat (main 512 KB, sub 128 KB)
    u32 vram_mask;
    const u16* pal;     // standard BG palette (256 colours)
    const u8* extpal;   // extended BG palettes (4 slots x 16 x 256 colours)
};
void bg_state(int engine, BgState& s);
}  // namespace hw

// A hooked function's registers: r0-r12, lr, then the pc it returns to
struct HookFrame {
    u32 r[13];
    u32 lr;
    u32 pc;
};

// ------------------------------------------------------------------ hooks
namespace hooks {
u32 stub_alloc(u32 bytes);  // zeroed memory that is never freed (0: full)
void attach_overlays();  // once per frame: hooks into an overlay's code, while it is in
}  // namespace hooks

// ------------------------------------------------------------ widescreen
// wide.cpp: the field drawn every frame with one 16:9 camera
namespace wide {
extern u32 original;  // the hooked applyG3d's own code
constexpr float ZOOM_MIN = 0.6f, ZOOM_MAX = 2.2f;  // field of view factor (> 1: out)
void zoom_by(float axis);  // once per frame: stick -1 (in) .. 1 (out)
void set_zoom(float zoom);  // the app's starting zoom
extern std::atomic<int> tilt;  // degrees added to the field camera's pitch
bool field();  // the field's two-screen 3D display is running
bool capture_mode();  // the display plugin is CAPTURE (menus, dialogues)
extern std::atomic<int> force_battle;  // debug: an encounter table row to fight next frame in the field (files/battle.txt), -1: none
extern std::atomic<int> force_field;   // debug: a field type to go to (files/field.txt, 0: the world map), -1: none
bool intro();  // the intro's two-screen 3D (shown as two wide halves)
bool two_screens();  // the casino's games, the slime races, Bruise the Ooze: both DS screens' 3D, side by side
bool book();  // the Big Book of Beasts: its page is the lower screen's frames, shown at the DS's 4:3
s32 part();  // the game's part number now (dqv::Part: town, battle, world map...)
bool world();  // the field is the world map (ov005): its 3D field is the lower screen's
bool large_map();  // ... and its large map (Y) is open or opening (FieldImageMap phases 5 to 8)
bool start_menus();  // after the intro, before the game: the opening's overlay still loaded
bool intro_single();  // its two cameras are one (the modded build draws it as one picture)
bool map_matrix(float* m, float radius);  // the minimap's view (eye -> clip, column-major); false: none
void map_heading(float* dir);  // the hero's facing on the minimap: unit vector, x right, y up
// The field's eye space to world space (column-major 4x4), the camera's
// target (the hero, world) and the hero's facing with north up (x right, y
// up); false: no field camera
bool map_world(float* eye_to_world, float* target, float* dir);
enum View { VIEW_DS, VIEW_LIVE, VIEW_STILL, VIEW_BATTLE };  // DS; wide; wide, still (menu, dialogue); battle
View update();  // once per frame (patches the game to match)
u64 apply_g3d(HookFrame* f);
u64 display_frame(HookFrame* f);  // getDisplayFrame
// The town's 2D pictures of one DS screen (the T'n'T board's die and pictures, the
// tombola): while they are drawn (hooks_pc.cpp) every frame is the lower screen's
enum { LOWER_NONE, LOWER_BOARD, LOWER_OTHER };
extern int lower_draw;
bool board_picture();  // the board's die or a picture of it was drawn just now (at the DS picture's top left)
extern u32 perspective_original;  // the SDK's perspective setup, as hooked
u64 perspective(HookFrame* f);    // widens the battle cameras
bool battle();                    // a battle is on (its overlay, one-camera display)
// Debug: callers (return addresses) told every frame is a lower-screen one
extern u32 effect_draw_original;
// The area map's whole room: while set (frames left), FLDObject::draw's view
// tests (isMapObjInView, isMapObjInTownView, boxTestMapObj) pass every map object, so the
// frame holds the whole room for the map to paint
extern int full_room;
// The room the field loaded last (FldStage::load): its folder and name for
// the saved area map, and a count of loads
std::string stage(unsigned* count);
extern u32 stage_load_original;
u64 stage_load(HookFrame* f);
extern volatile bool field_on;  // the wide field is shown: every map object in view
extern u32 map_view_original, town_view_original, box_view_original;
u64 map_view(HookFrame* f);
extern u32 prop_view_original;
u64 prop_view(HookFrame* f);  // the field props' view test: all in view in the wide field
u64 town_view(HookFrame* f);
u64 box_view(HookFrame* f);
extern u32 chara_cone_original, chara_box_original;
u64 chara_cone(HookFrame* f);  // DisplayCharacter's view cone and box test: none culled in the wide field
u64 chara_box(HookFrame* f);
u64 effect_draw(HookFrame* f);  // ScreenEffectManager::draw: where the manager is
// The world map zoomed out: how much more of it shows (1: the DS's scale,
// the right stick on the world map), and its ground and symbols drawn
// for the whole wide view (FieldData::drawBlock, drawSymbol)
constexpr float WORLD_ZOOM_MAX = 2.0f;
float world_zoom();
extern float view_aspect;  // the wide view's width / height (gx3d sets it)
extern u32 world_block_original, world_symbols_original;
extern u32 world_field_data;  // the world map's FieldData (drawBlock's this), 0 before it draws
u64 world_block(HookFrame* f);
u64 world_symbols(HookFrame* f);
bool screen_effect();           // a screen effect runs (it draws from a capture of the 3D)
// A world point in the wide view (fractions from its top left); false: behind the camera
bool project(const float* world, float* out);
}  // namespace wide

// --------------------------------------------------------------- windows
// windows.cpp: the game's open windows, from its own structures
namespace windows {
enum Kind { MESSAGE, MENU };
struct Line {
    int x, y;        // DS pixels, both screens stacked (256x384)
    u32 obj;         // the game's text line object (glyphs at +0x3c0)
    char text[128];  // UTF-8 with the game's control codes
};
struct Window {
    Kind kind;
    int x, y, w, h;  // DS pixels, both screens stacked
    int nlines;      // message: the lines shown
    Line lines[4];
    bool key_arrow;  // message: the blinking arrow asking for a key is shown
    bool key_wait;   // message: waiting for a key (arrow on, blinking or not)
};
struct List {
    static constexpr int MAX = 16;
    int count = 0;
    Window items[MAX];
    void push(const Window& w);
};
void scan(List& out);  // once per frame; logs the list when it changes
constexpr int CANVAS_W = 256, CANVAS_H = 384;
// Draws the windows made here (message boxes) into canvas (RGBA, premultiplied)
void render(const List& list, u32* canvas);
// The page of the message window's text being printed, its line breaks as LINE_BREAK
constexpr char LINE_BREAK = 1;
void message_page(std::string& out, int& printed, bool& centred);  // the page printing, characters printed
const char* message_name();  // the speaker on the box's own name tab, or null
// Texts drawn into the BG menus (hook on drawBgTextWrapped), kept while
// their cells in the window map are filled
struct Text {
    int x, y;    // DS pixels, both screens stacked
    int colour;  // palette 15 index
    char text[96];
};
extern u32 bgtext_original;
u64 bgtext(HookFrame* f);
extern u32 bgclear_original;
u64 bgclear(HookFrame* f);  // fillCharBufferRect: forgets the texts it clears
int texts(const Text** out);  // the texts shown (pruned each call)
int cursors(int* xy, int max);  // menu cursors (x, y pairs, 256x384)
// The open menus' item lists (menu::MenuItem, src/main/menu/MenuBase.hpp): per
// list its selected item and the items' rectangles (256x384: the lower screen
// from 192), from MenuManager's open menus
struct ItemList {
    u32 menu;        // the menu object (menu::MenuBase)
    int active;      // the selected item (its index)
    int count;
    int rect[16][4];  // x, y, w, h
};
int item_lists(ItemList* out, int max);
// The battle's spell or item list (2x3 a page) while it is open: its page and
// page count; false when neither is open
bool battle_page(int* page, int* pages);
// The adventure log menu's state (MaterielMenu_LOAD::status_: 0 the modes,
// 3 building the log list, 4 the list), -1 when it is not open
int load_status();
// The BG menus' contents as the game renders them into its window character
// buffer (texts, numbers, gauges, its icon characters; not the borders or
// backs): 256x384 ARGB, 0 transparent; the pictures in the windows (BG3: the
// field menu's icons, the item menu's party) apart in `pictures`, so the HD
// layer can move them off a text they run into. Returns false without menus.
bool window_picture(u32* out, u32* pictures);
// The sprites shown (both engines), decoded as the DS draws them into an
// ATLAS x ATLAS sheet (ARGB, 0: transparent), largest 64x64; for the HD
// layer's cursor arrow and menu icons
constexpr int ATLAS = 256;
struct Sprite {
    int x, y, w, h;  // DS pixels, both screens stacked (256x384)
    int ax, ay;      // in the atlas
    int icon;        // 1: drawn with the 3D engine (a menu icon), 0: a sprite, 2: a see-through one (a shade)
    int prio;        // its priority (0 front .. 3 back; icons 0)
};
// near: only sprites within 16 px of one of these windows are decoded (the
// field's menus and messages: the world map's own sprites, the party and map
// symbols, are left; decoding them all took ~135 ms a frame); null: all
int sprites(Sprite* out, int max, u32* atlas, const List* near = nullptr);
struct Label {
    int x, y;  // the line's position (256x384), x its left
    char text[64];
};
int labels(Label* out, int max);  // text lines shown outside the message box (name plates)
}  // namespace windows

// ------------------------------------------------------------------ sound
// sound.cpp: sound effects for the app (haptics), the app's volume scales
namespace sound {
extern std::atomic<int> music_percent, effects_percent, fast_music_percent;  // 0-100
extern std::atomic<bool> fast;  // fast-forward: the music at fast_music_percent
extern bool log_effects;        // each effect in the log (files/selog.txt)
extern u32 play_se_original, update_original;
u64 play_se(HookFrame* f);
u64 set_volume(HookFrame* f);
u64 apply_volume(HookFrame* f);
u64 update(HookFrame* f);
int effects(u16* out, int max);  // the effects started since the last call
}  // namespace sound

// snd_native.cpp: the native sound driver
namespace snd {
extern u32 pxi_send_original;
void init(const std::string& dir);
u64 pxi_send(HookFrame* f);            // PXI_SendWordByFifo
void frame(float* out, int frames);    // adds `frames` stereo frames of sound to out
// A mixed value (sample units) as a sample: a soft knee above 3/4 of full
// scale instead of clipping, then within +-32767
float soft_limit(float x);
void run_alarms();                     // the alarms that came due, in the game
}  // namespace snd

// -------------------------------------------------------------- files
namespace files {
bool read_rom(const std::string& path, std::vector<u8>& out);  // a file of dqv.nds by its path
}  // namespace files

// The game's state as its debug page shows it (gameinfo.cpp)
namespace gameinfo {
std::string lines();  // part, map, exit, walk counter, position, world and play time
void update(bool on, const std::string& dir);  // once a frame: logs part changes; on: files/gameinfo.txt
}  // namespace gameinfo

// town.cpp: the town's camera turn, run button, travel and party talk mark
namespace town {
extern std::atomic<bool> free_turn, smooth_turn, mark_on;  // Settings
extern std::atomic<int> run_percent;  // the run's speed, percent of walking
extern std::atomic<bool> run_held;    // the run button (or its switch) is on
extern bool run_debug;                // files/keys.txt bit 0x10000
extern u32 camera_rot_original, normal_move_original, billboard_original;
u64 camera_rot(HookFrame* f);         // TownPlayerManager::setCameraRot
u64 normal_move(HookFrame* f);        // TownActionCalculate::normalMove
u64 billboard_execute(HookFrame* f);  // BillboardCharacter::execute
extern u32 world_move_original;
u64 world_move(HookFrame* f);         // the world map's DqvFieldAction::move (ov005)
bool running();
void update();  // game thread, once a frame (ScreenEffectManager::draw)
// Travel: "destination\tname\tvisited" lines (the Zoom list), and a trip to take once free
std::string places();
// The Zoom destinations of this world (game thread): name, visited, the world
// map symbol Zoom lands at (VehiclesData's record +8)
struct WorldPlace {
    std::string name;
    bool visited;
    int symbol;
};
std::vector<WorldPlace> world_places();
void travel(int dest);
void warp(int map, int exit);
void script_cmds(const std::vector<std::vector<s32>>& cmds);  // testing: script commands, each its number then its parameters (CommandFunction)
void slot_cmd(int type);  // testing: a slot machine (1-4: 1 token, 5-8: 10, 9: 100)
void minigame_cmd(int p0, int p1);  // testing: the script command that starts the casino's games (0, 1) and the board game (5)
void start_part(u32 fn);      // testing: calls a DqvGlobal part-start function  // testing: into a map by its number
// The party talk mark: its 32x32 RGBA picture and its place in the wide view
// (fractions: x, y of the top left, w, h); false: none now
bool mark(const u32** px, float* rect);
}  // namespace town

// worldmap.cpp: the world map's large map (Y) as a viewer of the whole world:
// the game's own map picture (data/FIELD/large), panned with the D-pad and
// zoomed with the right stick or L/R, the hero and the Zoom towns on it
namespace worldmap {
void update();             // game thread, once a frame (ScreenEffectManager::draw)
bool zoom_by(float axis);  // the right stick (-1 in .. 1 out); false: the viewer is not open
struct Label {
    float x, y;  // the town (map texels)
    int w, h;    // the picture (RGBA, premultiplied)
    std::vector<u32> px;
};
struct View {
    float alpha;           // the large map's fade (0-1)
    unsigned gen;          // the pictures' version
    std::vector<u32> px;   // the world, SIZE x SIZE RGBA (row 0 north); only when gen is new
    std::vector<u32> point;  // the hero's mark, 32x32 RGBA, premultiplied; only when gen is new
    std::vector<Label> labels;  // only when gen is new
    float cx, cy, h;       // the view's middle and height (map texels)
    float hero[2];         // map texels
};
constexpr int SIZE = 1024;
// The presenter: the view now, the pictures too when its version is not
// `have`; false: the viewer is not open
bool view(View& out, unsigned have);
bool open();  // the viewer is open (the large map on the main world)
}  // namespace worldmap

// turns.cpp: the battle's turn order bar (the round's own order, BattleRound)
namespace turns {
extern std::atomic<bool> on;  // Settings
void update();      // game thread, once a frame (the frame's end; reads game memory only)
void note_icons();  // ScreenEffectManager::draw (not run in battles): the members' sprite numbers
// The HD layer's rows: "turn <tab> key <tab> p|m <tab> letter <tab> acting (0/1)", in order
std::string rows();
// A portrait (ARGB colour ints, w x h); false: none for that key
bool portrait(const std::string& key, std::vector<u32>& px, int& w, int& h);
}  // namespace turns

// The party's equipment for the panel (party.cpp)
namespace party {
void update();                     // game thread, once a frame (ScreenEffectManager::draw)
std::string equipment(int member); // "type	name	cursed" lines of the member shown n-th
std::string bestiary();            // "entry	name	kills	drops	exp	gold	drop	met" lines
std::string monster_info(const std::string& label);  // the line of a battle name plate's monster
extern bool always_drops;          // Settings
extern int equip_sort;
extern u32 item_index_original;
u64 item_index(HookFrame* f);      // BattleResult::getItemIndex
// Cheats: done on the game thread once the hero is free in the field
std::string items();               // "number\tname" lines (filled a few a frame)
void give(int item, int count);    // into the bag
void fight_again(int entry);       // a battle with this book entry's monster
std::string take_result();         // the last cheat's outcome ("" none)
void post_result(const std::string& r);  // a cheat's outcome for the app
std::string extras();              // status, next actions, walking effects, item previews (party.cpp)
extern u32 preview_original[3];
template <int N> u64 preview(HookFrame* f);  // HaveStatusInfo::getChange* (0 STR, 1 ATK, 2 DEF)
// The app's Settings opened from inside the game (the modded ROM's
// MOD_OPEN_SETTINGS): the game's own three settings first
void request_settings();           // MOD_OPEN_SETTINGS (game thread)
std::string take_settings();       // the request, once: the game's words "speed\tbgm\tse\tfast\tslow\tlow\thigh"; "" none
int game_option(int which, int value);  // 0 battle message speed, 1 BGM, 2 SE (0-4); value -1 reads
void settings_frame();             // game thread, once a frame
}  // namespace party

// --------------------------------------------------------------- play
// enhance.cpp: encounter rate, EXP and gold (the app's settings)
namespace play {
extern std::atomic<int> encounters;  // 0 off, 1 half, 2 normal, 3 double
extern std::atomic<int> exp_mult, gold_mult;
extern std::atomic<bool> heal_on_level;  // a level up in a battle refills HP and MP
extern u32 encount_exec_original;
u64 encount_exec(HookFrame* f);  // encount::Encount::exec
void update();                   // once a frame
// Cheats (the app's Cheats page): kept up once a frame on the game thread
// (living members' HP, MP kept full; gold 999,999; monsters in battle at 1 HP;
// casino tokens 9,999,999; every escape, item drop and recruit roll succeeds)
constexpr int CHEAT_INF_HP = 1, CHEAT_INF_MP = 2, CHEAT_INF_GOLD = 4, CHEAT_WEAK = 8, CHEAT_INF_TOKENS = 16,
              CHEAT_FLEE = 32, CHEAT_DROPS = 64, CHEAT_JOIN = 128,
              // (the builds from source only: tests in the game's code, PC_CheatOn)
              CHEAT_FIRST = 256, CHEAT_WALLS = 512;
extern std::atomic<bool> always_flee, always_drop, always_join, always_first, through_walls;
void set_cheats(int flags);               // CHEAT_* bits
constexpr int CHEAT_HEAL = 1, CHEAT_NEXT_LEVEL = 2;
// the world time set to a time of day (morning, day, evening, night)
constexpr int CHEAT_MORNING = 3, CHEAT_DAY = 4, CHEAT_EVENING = 5, CHEAT_NIGHT = 6;
void action(int what);                    // once, on the game thread
void rename(const std::string& name);     // the hero (8 characters at most)
std::string hero_name();                  // "" before an adventure log is loaded
}  // namespace play

// --------------------------------------------------------------- text
// enhance.cpp: the message text's speed (the app's setting)
namespace text {
constexpr int INSTANT = 8;
extern std::atomic<int> speed;  // print steps a frame (1: the game's own); INSTANT: a line a frame
extern u32 print_original;
u64 print(HookFrame* f);  // MessageWindow::statePrint
}  // namespace text

// A retail vtable address (as objects hold it, the table + 8) as the game's
// objects hold it here: the native vtables (pc/host/callgame_pc.cpp)
u32 pc_vtable(u32 retail);
inline u32 game_vtable(u32 retail) { return pc_vtable(retail); }

// --------------------------------------------------------------- logging
void rt_log(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
std::string rt_dir();  // the app's files folder (test harness: its output folder)
[[noreturn]] void rt_fatal(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

// ------------------------------------------------------- calls into the game
extern "C" u32 dq_call_game(u32 pc, u32 sp, const u32* args);  // runs game code, returns r0 (pc/host/callgame_pc.cpp)
bool set_cores(u32 mask);  // the calling thread's cores (bit n: core n); false when refused (main_android.cpp)
namespace os {
u64 resume(u32 pc, bool service);  // a hook's return value
u32 game_sp();                     // scratch stack for calls into game code
}
// A call into the game's code (its ARM or Thumb function at fn) on the game's
// stack, r0-r3 its arguments; returns r0. game_call_thumb: a Thumb function.
inline u32 game_call(u32 fn, u32 a0 = 0, u32 a1 = 0, u32 a2 = 0, u32 a3 = 0) {
    u32 args[4] = {a0, a1, a2, a3};
    return dq_call_game(fn, os::game_sp(), args);
}
inline u32 game_call_thumb(u32 fn, u32 a0 = 0, u32 a1 = 0, u32 a2 = 0, u32 a3 = 0) {
    return game_call(fn | 1, a0, a1, a2, a3);
}
// The BGR555 colour c as ARGB (alpha a, not premultiplied)
inline u32 argb555(u16 c, u32 a = 255) {
    return a << 24 | ((c & 31) * 255 / 31) << 16 | ((c >> 5 & 31) * 255 / 31) << 8 | (c >> 10 & 31) * 255 / 31;
}

