// Town field features from the decompiled town overlay (src/ov001/town):
//  - the camera's L/R turn (TownPlayerManager::setCameraRot) eased in and
//    out, and free of the map's turning limits;
//  - a run button: the walk's step (TownActionWalk::execute's normalMove),
//    the party trail's step length and the party's walk cycle
//    (BillboardCharacter::execute) all scaled by the same factor;
//  - travel: the Zoom spell's own destinations (the Zoom menu's list in
//    ov019, its flags and DqvStageFlags' destination), taken as the menu
//    takes one (CommonPartyInfo's menu result 1) once the hero is free;
//  - the party talk mark: the game's party talk chooser (PartyTalk, main
//    0x02016BA4) run on a copy of its object at a quiet moment; when it
//    finds lines not said yet, the game's own "!" (data/RISE/exclamation.tex)
//    is drawn over the leader.
#include "rt.h"
#include "dqv_eur.h"
#include "version.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace town {

std::atomic<bool> free_turn{false}, smooth_turn{true}, mark_on{true};
std::atomic<int> run_percent{175};
std::atomic<bool> run_held{false};
bool run_debug;  // files/keys.txt bit 0x10000 (tests)
u32 camera_rot_original, normal_move_original, billboard_original;

namespace {

u32 thumb(u32 fn) { return fn | 1; }

// TownPlayerManager (include/ov000/town/TownPlayerManager.hpp; its singleton)
constexpr u32 TPM = 0x02153bf0;
constexpr u32 TPM_PARTY_DRAW = 0xa4, PARTY_MEMBER_SIZE = 0x2ac;  // TownPartyDraw: 8 DisplayCharacters first
constexpr u32 TPM_ACTION_TYPE = 0x26c8;  // player_.actionType_ (TOWN_PLAYER_ACTION_TYPE)
constexpr u32 TPM_WALK = 0x2730;         // player_.walkAction_ (TownActionWalk)
constexpr u32 WALK_MOVE_FLAG = 0x48;     // moveFlag_: the walk moved this frame
constexpr u32 TPM_CAMERA_ROT = 0x3e98, TPM_PREV_CAMERA_ROT = 0x3e9c;
enum { ROT_NONE = 0, ROT_TO_R = 1, ROT_TO_L = 2 };
enum { ACTION_WALK = 0, ACTION_ROPE = 1 };
constexpr u32 TownActionWalk_forget = 0x02133cf8;  // unkfunc_dqv_02133cf8: forgets what was searched
// TownCamera (include/ov000/town/TownCamera.hpp; its singleton): camera0's angle
// (dss::Camera m_angle +4), the map's limits (degrees, Fix32; 0 none, -1 no turning)
constexpr u32 TCAM = 0x02157b24, TCAM_ANGLE = 0x04 + 0x04, TCAM_LIMIT_L = 0x10c, TCAM_LIMIT_R = 0x110,
              TCAM_FLAG_L = 0x114, TCAM_FLAG_R = 0x118;
constexpr u32 Camera_setAngle = 0x02046a10;  // dss::Camera::setAngle(const Vector3short&)
constexpr s32 LIMIT_NONE = -4096;            // Fix32(-1L)
// g_cmnPartyInfo (include/main/cmn/CommonPartyInfo.hpp)
constexpr u32 PARTY_INFO = 0x020a1444, PI_POSITION = 0x60, PI_DIR = 0x6c, PI_MENU_ACTION = 0xa0, PI_UNK_11C = 0x11c;
constexpr u32 PlayerManager_locked = 0x020a141c;  // cmn::PlayerManager::locked_
// the party base's trail (include/main/cmn/DqvPartyActionBase.hpp): the longest step it records
constexpr u32 PartyTrail_stepLength = 0x020d77c8;
// TownActionWalk::execute's normalMove call returns here (ov001)
constexpr u32 Walk_NormalMove_Return = 0x0213395f;

bool town_overlay() {
    return mem::at<u32>(dqv::FieldCamera_Update) == dqv::FIELD_CAMERA_CODE0 &&
           mem::at<u32>(dqv::FieldCamera_Update + 8) == dqv::FIELD_CAMERA_CODE2;
}
bool world_overlay() {
    return mem::at<u32>(dqv::WorldSystem_Execute) == dqv::WORLD_CODE0 &&
           mem::at<u32>(dqv::WorldSystem_Execute + 4) == dqv::WORLD_CODE1;
}

// ---------------------------------------------------------------- camera
// The turn's speed (16-bit angle a frame, + left): the game's is 0x100 while
// L or R is held; eased, it grows to that over a few frames and runs out
// after the button is let go.
constexpr int TURN_STEP = 0x100, TURN_ACCEL = 0x30;
int g_turn;

int degree_to_angle(s32 deg) { return static_cast<u16>(static_cast<s64>(deg) * 2 / 45); }  // degreeToAngle

}  // namespace

// TownPlayerManager::setCameraRot(this) (ov001 0x0213DBF8): the L / R cases
// as the game's (rotateL / rotateR, then the hero's direction turned with the
// camera), with the eased speed and, for free turning, without the map's
// limits (a side of -1 still does not turn). L+R (to the north) is the game's.
u64 camera_rot(HookFrame* f) {
    u32 self = f->r[0];
    bool smooth = smooth_turn, free = free_turn;
    s32 rot = mem::at<s32>(self + TPM_CAMERA_ROT);
    if ((!smooth && !free) || (rot != ROT_NONE && rot != ROT_TO_R && rot != ROT_TO_L)) {
        g_turn = 0;
        return os::resume(camera_rot_original, false);
    }
    int want = rot == ROT_TO_L ? TURN_STEP : rot == ROT_TO_R ? -TURN_STEP : 0;
    if (mem::at<s32>(PlayerManager_locked) != 0) want = 0, g_turn = 0;
    if (!smooth) g_turn = want;
    else if (g_turn < want) g_turn = std::min(want, g_turn + TURN_ACCEL);
    else if (g_turn > want) g_turn = std::max(want, g_turn - TURN_ACCEL);
    if (g_turn != 0) {
        bool left = g_turn > 0;
        s16 old = mem::at<s16>(TCAM + TCAM_ANGLE + 2);
        s16 a = static_cast<s16>(old + g_turn);
        s32 lim = mem::at<s32>(TCAM + (left ? TCAM_LIMIT_L : TCAM_LIMIT_R));
        bool rule = mem::at<s32>(PARTY_INFO + PI_UNK_11C) == 1;
        if (lim == LIMIT_NONE) {
            if (rule) a = 0;
        } else if (lim != 0 && rule && !free) {
            int lo = -degree_to_angle(mem::at<s32>(TCAM + TCAM_LIMIT_R));
            int hi = degree_to_angle(mem::at<s32>(TCAM + TCAM_LIMIT_L));
            a = static_cast<s16>(std::min(std::max(static_cast<int>(a), lo), hi));
        }
        mem::at<s32>(TCAM + (left ? TCAM_FLAG_L : TCAM_FLAG_R)) = a != 0;
        if (a != old) {
            u32 sp = (os::game_sp() - 0x20) & ~7u;  // the angle, under the game's stack
            mem::at<s16>(sp) = mem::at<s16>(TCAM + TCAM_ANGLE);
            mem::at<s16>(sp + 2) = a;
            mem::at<s16>(sp + 4) = mem::at<s16>(TCAM + TCAM_ANGLE + 4);
            u32 args[4] = {TCAM + 4, sp, 0, 0};
            dq_call_game(thumb(Camera_setAngle), sp, args);
            // the hero keeps facing the same way on screen (not on the rope)
            if (mem::at<s32>(self + TPM_ACTION_TYPE) != ACTION_ROPE) {
                mem::at<s16>(PARTY_INFO + PI_DIR) = static_cast<s16>(mem::at<s16>(PARTY_INFO + PI_DIR) + (a - old));
                game_call(thumb(TownActionWalk_forget), self + TPM_WALK);
            }
        } else if (want == 0) {
            g_turn = 0;  // stopped at a limit
        }
    }
    // (while turning, the previous type stays set: the manager calls this again next frame)
    mem::at<s32>(self + TPM_PREV_CAMERA_ROT) = g_turn > 0 ? ROT_TO_L : g_turn < 0 ? ROT_TO_R : ROT_NONE;
    mem::at<s32>(self + TPM_CAMERA_ROT) = ROT_NONE;
    return os::resume(f->lr, false);
}

// ------------------------------------------------------------------ run
namespace {
u64 g_ran_frame = ~0ull;  // the frame the walk last ran
s32 g_step_base;          // the trail's step length as the game set it (0: not changed)
float g_anim_left[8];     // walk cycle steps owed per member
u32 g_run_frames, g_anim_steps[2];  // frames run, walk cycle steps of the leader and the others (log)
}  // namespace

bool running() { return run_percent > 100 && (run_held || run_debug); }

// TownActionCalculate::normalMove(position, dirIdx, speed) (ov001 0x0213BBC8):
// from the walk, the speed (a copy on the caller's stack) scaled while
// running, and the trail's step length with it so the members keep their
// distance
u64 normal_move(HookFrame* f) {
    if (f->lr != Walk_NormalMove_Return) return os::resume(normal_move_original, false);
    s32& step = mem::at<s32>(PartyTrail_stepLength);
    bool run = running() && town_overlay();
    if (run) {
        s32& speed = mem::at<s32>(f->r[2]);
        if (!g_step_base) g_step_base = step;
        speed = static_cast<s32>(static_cast<s64>(speed) * run_percent / 100);
        step = static_cast<s32>(static_cast<s64>(g_step_base) * run_percent / 100);
        if (g_ran_frame != hw::frames()) g_run_frames++;
        g_ran_frame = hw::frames();
    } else if (g_step_base) {
        step = g_step_base;
        g_step_base = 0;
        rt_log("town: ran %u frames at %d%%: walk cycle steps %u (leader), %u (the others)", g_run_frames,
               static_cast<int>(run_percent), g_anim_steps[0], g_anim_steps[1]);
        g_run_frames = g_anim_steps[0] = g_anim_steps[1] = 0;
    }
    return os::resume(normal_move_original, false);
}

// The world map (ov005): DqvFieldAction::move(speed, xSpeed, ySpeed) (0x0212AE84)
// sets the player's next position from its direction and the three speeds
// (Fix32s passed by value: r1-r3 point at the caller's copies on its stack,
// so they are scaled in place); the walk, the ship and the carriers call it each
// frame. playerFixMove's own speed only shapes the slide along a coast or
// wall, so it stays. The party trail's step goes with the speed as in towns
// (the world map's party sets it to DqvFieldAction::Speed in its setup).
namespace {
s32 g_world_step_base;
u32 g_world_run_frames;
}  // namespace
u32 world_move_original;

u64 world_move(HookFrame* f) {
    if (!world_overlay()) return os::resume(world_move_original, false);
    s32& step = mem::at<s32>(PartyTrail_stepLength);
    if (running()) {
        for (int k = 1; k <= 3; k++) {  // pointers to the caller's copies on its stack (Fix32 by value)
            s32& v = mem::at<s32>(f->r[k]);
            v = static_cast<s32>(static_cast<s64>(v) * run_percent / 100);
        }
        if (!g_world_step_base) g_world_step_base = step;
        step = static_cast<s32>(static_cast<s64>(g_world_step_base) * run_percent / 100);
        g_world_run_frames++;
    } else if (g_world_step_base) {
        step = g_world_step_base;
        g_world_step_base = 0;
        rt_log("world map: ran %u frames at %d%%", g_world_run_frames, static_cast<int>(run_percent));
        g_world_run_frames = 0;
    }
    return os::resume(world_move_original, false);
}

// BillboardCharacter::execute(this) (main 0x02055CD4, ARM): one step of a
// character's animation. A party member's runs as many more times as the
// run is faster, while the leader runs and moves.
u64 billboard_execute(HookFrame* f) {
    u32 self = f->r[0], first = TPM + TPM_PARTY_DRAW;
    if (self < first || self >= first + 8 * PARTY_MEMBER_SIZE || (self - first) % PARTY_MEMBER_SIZE != 0 ||
        hw::frames() - g_ran_frame > 1 || mem::at<s32>(TPM + TPM_WALK + WALK_MOVE_FLAG) == 0 || !town_overlay())
        return os::resume(billboard_original, false);
    int k = static_cast<int>((self - first) / PARTY_MEMBER_SIZE);
    g_anim_left[k] += run_percent / 100.0f;
    int n = static_cast<int>(g_anim_left[k]);
    g_anim_left[k] -= n;
    u32 args[4] = {self, 0, 0, 0};
    for (int i = 0; i < n; i++) dq_call_game(billboard_original, os::game_sp(), args);
    g_anim_steps[k == 0 ? 0 : 1] += n;
    return os::resume(f->lr, false);
}

// --------------------------------------------------------------- travel
namespace {
// The Zoom menu (ov019 0x021772F8) lists destinations 1-20 whose flag in this
// GameFlag set is on; the chosen one goes to DqvStageFlags +0x230
// (0x02032474), CommonPartyInfo's menu result becomes 1 and the town (or the
// world map) starts the Zoom. Its landing (DqvGameStart 0x02013E1C) goes to the
// world map at VehiclesData's record: the n-th different map number among the
// records of this world (func_02038B64).
constexpr u32 RuraFlags = 0x020d432c, GameFlag_check = 0x0203133c;
constexpr u32 StageFlags_setRura = 0x02032474;
constexpr u32 RuraRecord = 0x02038b64, g_charaData = 0x020de5d0;
constexpr u32 LevelDataTable_get = 0x0206e36c;
constexpr u32 Vehicles_table = 0x020de3cc, Vehicles_buffer = 0x020de3c4, Vehicles_arg = 0x020de3c8,
              Vehicles_file = 0x02097178;
constexpr u32 Global_getMapNameOf = 0x02009dac, SaveLoad_getPlaceNameNo = 0x020412dc;
constexpr u32 TextExtractor_extract_text = 0x0206cf40, g_text_extractor = 0x0211becc;
constexpr u32 PartyTalk_singleton = 0x020a1644, PartyTalk_reset = 0x02016e58;
constexpr int RURA_MAX = 20;

struct Place {
    int dest, map;
    bool visited;
    std::string name;
};
std::mutex g_lock;
std::vector<Place> g_places;
s32 g_places_map = -1;      // the map the list was made on
std::atomic<int> g_travel{0};  // a destination waiting for the field (0: none)

std::string text_of(u32 id) {
    u32 sp = (os::game_sp() - 0x200) & ~7u, dst = sp + 0x20;
    mem::at<u32>(sp) = id & 0x0fffffffu;
    mem::at<u32>(sp + 4) = 0;
    mem::at<u32>(sp + 8) = 0;
    mem::at<u8>(dst) = 0;
    u32 args[4] = {g_text_extractor, dst, 0x80, id & 0xf0000000u};
    dq_call_game(thumb(TextExtractor_extract_text), sp, args);
    std::string r;
    for (u32 k = 0; k < 0x80; k++) {
        u8 c = mem::at<u8>(dst + k);
        if (!c) break;
        if (c >= 0x20 && c != 0x7f) r += static_cast<char>(c);
    }
    return r;
}

// The destination's map number (VehiclesData's record: x, z, the world map
// symbol +8, the place's map +0xA), -1 if this world has no such one
u32 dest_record(int dest) {  // its VehiclesData record, 0: none in this world
    s32 index = static_cast<s32>(game_call(thumb(RuraRecord), g_charaData, static_cast<u32>(dest)));
    if (index < 0) return 0;
    u32 sp = (os::game_sp() - 0x200) & ~7u;
    mem::at<u32>(sp) = mem::at<u32>(Vehicles_arg);
    u32 args[4] = {Vehicles_table, static_cast<u32>(index), mem::at<u32>(Vehicles_buffer), mem::at<u32>(Vehicles_file)};
    return dq_call_game(LevelDataTable_get, sp, args);
}
int dest_map(int dest) {
    u32 rec = dest_record(dest);
    return rec ? mem::at<u16>(rec + 0xa) : -1;
}

// The place's name: the save slots' town names (getPlaceNameNo by the map's
// name), else the map's name itself
std::string place_of(int map) {
    u32 sp = (os::game_sp() - 0x200) & ~7u, name = sp + 0x100;
    u32 args[4] = {dqv::g_Global, name, static_cast<u32>(map), 0};
    mem::at<u8>(name) = 0;
    dq_call_game(thumb(Global_getMapNameOf), sp, args);
    u32 id = mem::at<u8>(name) ? game_call(thumb(SaveLoad_getPlaceNameNo), 0, name) : 0;
    std::string r = id ? text_of(id) : std::string();
    if (r.empty())
        for (u32 k = 0; k < 15 && mem::at<char>(name + k); k++) r += mem::at<char>(name + k);
    return r;
}

void make_places() {
    std::vector<Place> list;
    for (int d = 1; d <= RURA_MAX; d++) {
        int map = dest_map(d);
        if (map <= 0) continue;
        bool visited = game_call(thumb(GameFlag_check), RuraFlags, static_cast<u32>(d)) != 0;
        list.push_back({d, map, visited, place_of(map)});
        rt_log("town: Zoom destination %d: map %d \"%s\"%s", d, map, list.back().name.c_str(), visited ? " (open)" : "");
    }
    std::lock_guard<std::mutex> l(g_lock);
    g_places.swap(list);
}

}  // namespace

std::vector<WorldPlace> world_places() {
    std::vector<WorldPlace> list;
    for (int d = 1; d <= RURA_MAX; d++) {
        u32 rec = dest_record(d);
        if (!rec) continue;
        int map = mem::at<u16>(rec + 0xa);
        if (map <= 0) continue;
        WorldPlace p;
        p.name = place_of(map);
        p.visited = game_call(thumb(GameFlag_check), RuraFlags, static_cast<u32>(d)) != 0;
        p.symbol = mem::at<u16>(rec + 8);
        list.push_back(p);
    }
    return list;
}

std::string places() {
    std::lock_guard<std::mutex> l(g_lock);
    std::string r;
    for (const Place& p : g_places)
        r += std::to_string(p.dest) + "\t" + p.name + "\t" + (p.visited ? "1" : "0") + "\n";
    // Testing (the owner, 2026-11-12): the minigames started directly, as the
    // game's own menus and scripts start them (start_test); not in a release
    if (!kRelease)
        r += "1001\tTest: Bruise the Ooze\t1\n1002\tTest: Slurpodrome (slime race)\t1\n1003\tTest: Casino poker\t1\n"
             "1004\tTest: Casino slots\t1\n1005\tTest: T'n'T board (Fortuna's)\t1\n";
    return r;
}

void travel(int dest) { g_travel = dest; }
// Testing: the minigames started directly (the Travel list's "Test:" rows).
// Bruise the Ooze is the wireless part's game (DqvWirelessPart, part 10, as
// the Tag Mode menu starts it); the slime race part 9 (the counter menu's
// call, the map to come back to noted first); poker and the slots the
// script command cmd_dqv_0202ed28 with 0 and 1; the T'n'T board: its map
// (0x97: DqvTownUnk0214baa8::isBoardMap), then that command with 5.
constexpr int TNT_BOARD_MAP = 0x97;
constexpr u32 DqvGlobal_startWireless = 0x02009cac, DqvGlobal_startSlimeRace = 0x02009c70, g_DqvGlobal = 0x0209d6cc;
constexpr u32 g_Tally = 0x020f2f24, TALLY_RETURN_MAP = 0x44;
bool g_board_wait;
std::atomic<int> g_minigame_cmd{-1};
std::atomic<int> g_warp{-1};
// (a slot machine of a type, 1-9, as its menu starts it: MaterielMenu_SlotEnter::enableUpdate)
std::atomic<int> g_slot_type{0};
void slot_cmd(int type) { g_slot_type = type, g_minigame_cmd = 1; }
void start_test(int which, s32 map) {
    rt_log("town: test start %d from map %d", which, map);
    switch (which) {
    case 1001: game_call(thumb(DqvGlobal_startWireless), g_DqvGlobal); break;
    case 1002:
        mem::at<s32>(g_Tally + TALLY_RETURN_MAP) = map;
        game_call(thumb(DqvGlobal_startSlimeRace), g_DqvGlobal);
        break;
    case 1003: g_minigame_cmd = 0; break;
    case 1004: slot_cmd(1); break;
    case 1005: g_warp = TNT_BOARD_MAP, g_board_wait = true; break;
    }
}
// Testing: into map `map` (data/MAP/_list.txt's number) by its exit `exit`,
// as a script's map change does (DqvGameStart::setExtraExitTown)
std::atomic<u32> g_start_part{0};  // testing: a DqvGlobal part-start function to call (its address)
void start_part(u32 fn) { g_start_part = fn; }
// (the script command that starts the casino's games and the board game:
// cmd_dqv_0202ed28, its first two parameters)
void minigame_cmd(int p0, int p1) { g_minigame_cmd = (p0 & 0xff) | (p1 & 0xff) << 8; }
void warp(int map, int exit) { g_warp = map | exit << 16; }
// (any script commands, those waiting all in one frame: CommandFunction with a CommandParameter:
// the number, the flags, the parameters. Sets story flags, the part of the
// story and the party, so an event can be reached from any save)
std::mutex g_script_lock;
std::deque<std::vector<s32>> g_script;
void script_cmds(const std::vector<std::vector<s32>>& cmds) {
    std::lock_guard<std::mutex> l(g_script_lock);
    g_script.insert(g_script.end(), cmds.begin(), cmds.end());
}

// --------------------------------------------------------- party talk mark
namespace {
// PartyTalk (main 0x020A1644, 0x127C bytes): its chooser (func_02016BA4, the
// party talk menu's) clears 50 lines of 0x5C, notes the map, the members out
// of the carriage and the part of the story, loads that part's talk tables
// and runs func_02016F84, which collects the lines that apply now and were
// not said yet (+0x1250: their count); then it picks one, marks it said
// (game flags) and unloads the tables. Here the same steps up to the count,
// on a copy, the random number generator's state kept.
constexpr u32 PT_SIZE = 0x127c, PT_LINES = 50, PT_LINE = 0x5c;
constexpr u32 PT_TABLE = 0x1248, PT_COUNT = 0x1250, PT_PICK = 0x1251, PT_MAP = 0x1264, PT_PART = 0x126c,
              PT_1270 = 0x1270, PT_1274 = 0x1274, PT_CARRIAGE = 0x1278;
constexpr u32 PartyTalk_collect = 0x02016f84;
constexpr u32 g_Party = 0x0209d7e0, PartyStatus_setDisplayMode = 0x0200c060;
constexpr u32 PartyStatus_getCarriageOutCount = 0x0200c8dc, PartyStatus_getPlayerStatus = 0x0200bd90;
constexpr u32 PartyStatus_leader = 0x0200be88, HaveStatusInfo_isDeath = 0x0200f05c;
constexpr u32 StoryPart = 0x020d4718 + 4, Global_getFieldType = 0x02009e18, GLOBAL_EVENT = 0x0c;
constexpr u32 g_Random = 0x02101564;
struct TalkTables { u32 load, index_load, unload, index_unload, index_table; };
// by story part (1 child, 2 young, 3 adult, 5 the ending)
const TalkTables kTables[6] = {
    {},
    {0x02039b30, 0x0204382c, 0x02039b74, 0x02043884, 0x020f3314},
    {0x02039a78, 0x0204374c, 0x02039abc, 0x020437a4, 0x020f32dc},
    {0x02039ad4, 0x020437bc, 0x02039b18, 0x02043814, 0x020f32f8},
    {},
    {0x02039a1c, 0x0204389c, 0x02039a60, 0x020438f4, 0x020f3330},
};
u32 g_copy;  // the copy (stub memory, outside the DS's)
int g_new_lines = -1;  // the last count (-1: not known)
u64 g_checked_frame;
u32 g_sig;  // what the count depends on, as last checked

// The lines the party has to say now that it has not said (-1: no party talk)
int count_new_lines() {
    if (!g_copy) g_copy = hooks::stub_alloc(PT_SIZE + 4);
    if (!g_copy) return -1;
    s32 lead = static_cast<s32>(game_call(thumb(PartyStatus_leader), g_Party, 1));
    if (lead < 0) return -1;
    u32 info = game_call(thumb(PartyStatus_getPlayerStatus), g_Party, static_cast<u32>(lead)) + 8;
    if (game_call(thumb(HaveStatusInfo_isDeath), info) & 0xff) return -1;
    memcpy(mem::ptr(g_copy), mem::ptr(PartyTalk_singleton), PT_SIZE);
    u32 c = g_copy;
    game_call(thumb(PartyStatus_setDisplayMode), g_Party);
    for (u32 i = 0; i < PT_LINES; i++) {
        u32 e = c + i * PT_LINE;
        for (u32 k = 0; k < 10; k++) mem::at<s32>(e + 4 * k) = 0x30, mem::at<s32>(e + 0x28 + 4 * k) = 0;
        mem::at<u8>(e + 0x50) = mem::at<u8>(e + 0x51) = mem::at<u8>(e + 0x52) = 0;
        mem::at<s16>(e + 0x54) = mem::at<s16>(e + 0x56) = 0;
        mem::at<u8>(e + 0x58) = mem::at<u8>(e + 0x59) = 0;
    }
    mem::at<u8>(c + PT_PICK) = 0, mem::at<u8>(c + PT_COUNT) = 0;
    mem::at<s32>(c + PT_1270) = 0, mem::at<s32>(c + PT_1274) = 0, mem::at<s32>(c + PT_TABLE) = 0;
    s32 part = mem::at<s32>(StoryPart);
    mem::at<s32>(c + PT_PART) = part;
    int carriage = static_cast<s8>(game_call(thumb(PartyStatus_getCarriageOutCount), g_Party));
    mem::at<s8>(c + PT_CARRIAGE) = static_cast<s8>(carriage);
    s32 map = mem::at<s32>(dqv::g_Global + dqv::GLOBAL_MAP_NO);
    if (map == 999) {  // the world map: by its field type
        static const s16 kWorld[4] = {0x385, 0x387, 0x386, 0x388};
        u32 type = game_call(thumb(Global_getFieldType), dqv::g_Global);
        if (type < 4) map = kWorld[type];
    }
    mem::at<s16>(c + PT_MAP) = static_cast<s16>(map);
    int alive = 0;
    for (int i = 0; i < carriage; i++) {
        u32 m = game_call(thumb(PartyStatus_getPlayerStatus), g_Party, static_cast<u32>(i)) + 8;
        if (!(game_call(thumb(HaveStatusInfo_isDeath), m) & 0xff) || mem::at<s8>(m + 0xd1) == 4) alive++;
    }
    if (alive <= 1) return -1;
    if (mem::at<s32>(dqv::g_Global + GLOBAL_EVENT) == 0x5d) part = 2, mem::at<s32>(c + PT_PART) = 2;
    if (part < 0 || part > 5 || !kTables[part].load) return -1;
    const TalkTables& t = kTables[part];
    u32 rng[3];
    memcpy(rng, mem::ptr(g_Random), sizeof(rng));
    game_call(thumb(t.load));
    game_call(thumb(t.index_load));
    mem::at<u32>(c + PT_TABLE) = mem::at<u32>(t.index_table + 4);
    game_call(thumb(PartyTalk_collect), c);
    int n = mem::at<s8>(c + PT_COUNT);
    game_call(thumb(t.unload));
    game_call(thumb(t.index_unload));
    memcpy(mem::ptr(g_Random), rng, sizeof(rng));
    return n;
}

// What the chooser reads that changes as the game goes: the lines said and the
// counters (the object's tail), the map, the party and the walk counter's resets
u32 talk_signature() {
    u32 h = 2166136261u;
    auto mix = [&](u32 v) { h = (h ^ v) * 16777619u; };
    for (u32 o = 0x11f8; o < PT_SIZE; o += 4) mix(mem::at<u32>(PartyTalk_singleton + o));
    mix(mem::at<u32>(dqv::g_Global + dqv::GLOBAL_MAP_NO));
    mix(mem::at<u32>(g_Party + dqv::PARTY_COUNT));
    for (u32 i = 0; i < 8; i++) mix(mem::at<u32>(g_Party + dqv::PARTY_LIST + 4 * i));
    return h;
}

// The mark's picture: the game's data/RISE/exclamation.tex (a TextureObject:
// 32x32, 8-bit palette, colour 0 clear), read from the cartridge dump
std::vector<u32> g_mark_px;
bool g_mark_tried;

void load_mark() {
    g_mark_tried = true;
    std::vector<u8> d;
    if (!files::read_rom("data/RISE/exclamation.tex", d) || d.size() < 0x40) {
        rt_log("town: data/RISE/exclamation.tex not read");
        return;
    }
    auto w = [&](u32 o) { return o + 4 <= d.size() ? *reinterpret_cast<const u32*>(&d[o]) : 0u; };
    u32 fmt = w(0x20), sw = w(0x24), sh = w(0x28), toff = w(0x34), poff = w(0x3c);
    if (fmt != 4 || sw != 2 || sh != 2 || toff + 1024 > d.size() || poff + 512 > d.size()) {
        rt_log("town: exclamation.tex: format %u size %u x %u not known", fmt, sw, sh);
        return;
    }
    g_mark_px.assign(32 * 32, 0);
    for (u32 i = 0; i < 32 * 32; i++) {
        u8 c = d[toff + i];
        if (!c) continue;
        u16 v = static_cast<u16>(d[poff + 2 * c] | d[poff + 2 * c + 1] << 8);
        u32 r = (v & 31) * 255 / 31, g = (v >> 5 & 31) * 255 / 31, b = (v >> 10 & 31) * 255 / 31;
        g_mark_px[i] = 0xff000000u | b << 16 | g << 8 | r;  // RGBA in memory order
    }
    rt_log("town: the party talk mark from data/RISE/exclamation.tex");
}

}  // namespace

// Once a frame on the game thread (ScreenEffectManager::draw): the travel list
// and a waiting trip, the party talk count
void update() {
    bool town = wide::part() == dqv::PART_TOWN && town_overlay();
    bool world = wide::part() == dqv::PART_FIELD && wide::world();
    if (!(town || world)) {
        g_new_lines = -1;
        return;
    }
    // a quiet moment: the field shown, no menu, message, effect or script, the hero free
    bool idle = wide::field_on && !wide::capture_mode() && !wide::screen_effect() &&
                mem::at<s32>(PlayerManager_locked) == 0 && mem::at<s32>(PARTY_INFO + PI_MENU_ACTION) == 0 &&
                (!town || mem::at<s32>(TPM + TPM_ACTION_TYPE) == ACTION_WALK);
    if (!idle) return;
    s32 map = mem::at<s32>(dqv::g_Global + dqv::GLOBAL_MAP_NO);
    if (map != g_places_map || hw::frames() % 600 == 0) {  // (flags may change: anew now and then)
        g_places_map = map;
        make_places();
    }
    // a T'n'T board asked for (start_test): once its map is up, the script command that starts the game
    static u32 s_board_since;
    if (g_board_wait && map == TNT_BOARD_MAP) {
        if (!s_board_since) s_board_since = hw::frames();
        if (hw::frames() - s_board_since > 150) g_board_wait = false, s_board_since = 0, g_minigame_cmd = 5;
    }
    int mg = g_minigame_cmd.exchange(-1);
    if (mg >= 0) {
        u32 sp = (os::game_sp() - 0x200) & ~7u;
        for (int k = 0; k < 8; k++) mem::at<s32>(sp + 4 * k) = 0;
        mem::at<s32>(sp) = mg & 0xff, mem::at<s32>(sp + 4) = mg >> 8;
        game_call(thumb(0x0202ed28), sp);
        if (int type = g_slot_type.exchange(0)) {
            mem::at<s32>(g_DqvGlobal + 0x14) = type < 5 ? 1 : type < 9 ? 10 : 100;  // minigame_: the coin
            mem::at<s32>(g_DqvGlobal + 0x18) = type;                                // gameStatus_: the machine
        }
        rt_log("town: minigame command %d %d", mg & 0xff, mg >> 8);
        return;
    }
    if (u32 fn = g_start_part.exchange(0)) {
        game_call(thumb(fn), 0x0209d6cc);
        rt_log("town: part start %08x", fn);
        return;
    }
    std::deque<std::vector<s32>> scripts;
    {
        std::lock_guard<std::mutex> l(g_script_lock);
        scripts.swap(g_script);
    }
    for (const std::vector<s32>& script : scripts) {
        u32 sp = (os::game_sp() - 0x200) & ~7u;
        for (u32 k = 0; k < 16; k++) mem::at<s32>(sp + 4 * k) = k < script.size() ? script[k] : 0;
        u32 r = game_call(thumb(0x02024120), sp);
        rt_log("town: script command %x %d %d %d: %u", script[0], mem::at<s32>(sp + 4), mem::at<s32>(sp + 8), mem::at<s32>(sp + 12), r);
    }
    if (!scripts.empty()) return;
    int warp_to = g_warp.exchange(-1);
    if (warp_to >= 0) {
        game_call(thumb(0x0201379c), 0x020a10f8, static_cast<u32>(warp_to & 0xffff), static_cast<u32>(warp_to >> 16));
        rt_log("town: warp to map %d, exit %d", warp_to & 0xffff, warp_to >> 16);
        return;
    }
    int dest = g_travel.exchange(0);
    if (dest >= 1000) {
        if (!kRelease) start_test(dest, map);
        return;
    }
    if (dest > 0) {
        game_call(thumb(StageFlags_setRura), dqv::StageFlags, static_cast<u32>(dest));
        game_call(thumb(PartyTalk_reset), PartyTalk_singleton);  // as the Zoom menu does
        mem::at<s32>(PARTY_INFO + PI_MENU_ACTION) = 1;  // MENU_RURA_SUCCESS
        std::string name;
        {
            std::lock_guard<std::mutex> l(g_lock);
            for (const Place& p : g_places)
                if (p.dest == dest) name = p.name;
        }
        rt_log("town: travel to destination %d (%s) from map %d", dest, name.c_str(), map);
        party::post_result("Off to " + (name.empty() ? "destination " + std::to_string(dest) : name));
        g_new_lines = -1;
        return;
    }
    if (!mark_on || !town) {
        g_new_lines = -1;
        return;
    }
    u32 sig = talk_signature();
    if ((sig != g_sig && hw::frames() - g_checked_frame >= 20) || hw::frames() - g_checked_frame >= 1200) {
        g_sig = sig;
        g_checked_frame = hw::frames();
        int n = count_new_lines();
        if (n != g_new_lines) rt_log("town: party talk: %d new line(s)", n);
        g_new_lines = n;
    }
}

// The mark over the leader: its picture (32x32 RGBA) and its place in the
// wide view (fractions, top left x y, w h); false: none now
bool mark(const u32** px, float* rect) {
    if (!mark_on || g_new_lines <= 0 || !wide::field_on || wide::capture_mode() || wide::screen_effect() ||
        !town_overlay())
        return false;
    if (!g_mark_tried) load_mark();
    if (g_mark_px.empty()) return false;
    float p[3];
    for (int i = 0; i < 3; i++) p[i] = mem::at<s32>(PARTY_INFO + PI_POSITION + 4 * i) / 4096.0f;
    // above the head: the sprites stand about 1.3 units tall; the mark as wide
    // as a 32-pixel character
    float head[3] = {p[0], p[1] + 1.45f, p[2]}, foot[3] = {p[0], p[1], p[2]};
    float a[2], b[2];
    if (!wide::project(head, a) || !wide::project(foot, b)) return false;
    float h = std::fabs(b[1] - a[1]) / 1.45f;  // one unit, in view heights
    // its 32 texels as a 32-pixel character's (about 1.4 units), just over the head
    float size = h * 1.4f;
    rect[2] = size / wide::view_aspect, rect[3] = size;
    rect[0] = a[0] - rect[2] / 2, rect[1] = a[1] - rect[3] - h * 0.05f;
    *px = g_mark_px.data();
    return true;
}

}  // namespace town
