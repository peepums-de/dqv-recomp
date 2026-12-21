// PC host: the settings to the game and the runtime (the Thor app's
// MainActivity.applySettings and the JNI setters in main_android.cpp, as
// they are), the controller's rumble for the game's sound effects (the
// Thor's Haptics.java), and the per-frame runtime calls the Thor's frame
// callback makes.
#include "pc_apply.h"
#include "pc_input.h"
#include "pc_screens.h"
#include "pc_settings.h"
#include "hud/pc_hud.h"

#include "gx3d.h"
#include "rt.h"

#include <algorithm>
#include <map>

extern "C" void PC_OpenSettings(void) { pcscreens::open_settings(); }

extern "C" int PC_CheatOn(int which) {
    static const char* const keys[] = {"alwaysFlee", "alwaysDrop", "alwaysJoin", "alwaysFirst", "throughWalls"};
    return which >= 0 && which < 5 && pcsettings::value(keys[which]) != 0;
}

namespace pcapply {
namespace {
int g_applied_zoom = -1;
int g_battle_speed = 1;
bool g_dof = true;

// ---- haptics -> rumble (Haptics.java's patterns: strength, ms; 0 strength a gap)
struct Pattern {
    bool menu;
    std::vector<std::pair<float, int>> steps;
};
std::map<int, Pattern> g_patterns;
const Pattern* g_playing;
size_t g_step;
int g_step_ms;
float g_level = 0.75f;  // Vibration: Off, Light, Medium, Strong -> 0, 0.5, 0.75, 1

void map(const Pattern& p, std::initializer_list<int> ids) {
    for (int id : ids) g_patterns[id] = p;
}
void range(const Pattern& p, int from, int to) {
    for (int id = from; id <= to; id++) g_patterns[id] = p;
}
void init_patterns() {
    Pattern MENU_OK{true, {{0.85f, 18}}};
    Pattern HIT{false, {{0.85f, 35}}};
    Pattern HIT_CRITICAL{false, {{1.f, 45}, {0, 30}, {1.f, 25}}};
    Pattern SWING{false, {{0.55f, 18}}};
    Pattern HEAVY{false, {{1.f, 40}, {0, 25}, {0.7f, 20}}};
    Pattern RUMBLE{false, {{0.9f, 50}, {0.7f, 50}, {0.5f, 50}, {0.3f, 50}}};
    Pattern ZAP{false, {{0.65f, 14}, {0, 15}, {0.65f, 14}, {0, 15}, {0.65f, 14}}};
    Pattern HIT_WEAK{false, {{0.5f, 25}}};
    Pattern THUD{false, {{1.f, 35}, {0.6f, 40}}};
    map(MENU_OK, {300});
    map(HIT_WEAK, {315, 316});
    map(THUD, {312});
    map(SWING, {400, 401});
    map(HIT, {402, 404});
    map(HIT_CRITICAL, {403, 405});
    map(THUD, {408});
    range(SWING, 410, 470);
    range(HEAVY, 471, 479);
    map(ZAP, {577, 578, 581, 585});
    map(RUMBLE, {579, 580, 582, 583});
    map(RUMBLE, {652, 653});
    // SND_SE_M_MAT_*_AT: a monster's attack
    map(SWING, {660, 661, 662, 663, 664, 700, 701, 705, 708, 710, 712, 714, 716, 718, 719, 722, 724, 727,
                728, 729, 732, 735, 738, 742, 745, 748, 749, 750, 751, 753, 755, 758, 762, 764, 768, 771, 773,
                776, 778, 781, 785, 787, 789, 794, 801, 805, 808, 810, 814, 817, 821, 825, 827, 830, 831, 833,
                838, 841, 844, 846, 848, 853, 855, 858, 861, 865, 868, 872, 874, 880, 885, 888, 894, 897, 900,
                903, 907, 909, 912, 914, 917, 921, 924, 928, 930, 931, 937, 942, 945, 949, 952, 957, 960, 961,
                966, 968, 973, 978, 981, 983, 985, 988, 991, 994, 996, 999, 1000, 1004, 1008, 1011, 1014, 1017,
                1021, 1022, 1025, 1026, 1027, 1029});
    // SND_SE_M_MAT_*_BR: breath attacks
    map(RUMBLE, {665, 666, 667, 668, 669, 715, 746, 756, 759, 777, 811, 818, 828, 845, 849, 859, 875, 881,
                 886, 889, 922, 946, 950, 969, 974, 986, 1012});
    // SND_SE_M_EVE_*: deaths, falls, crashes, lightning, landing
    map(THUD, {1106, 1110, 1111, 1116, 1117, 1120, 1121, 1122, 1125, 1127, 1137, 1150, 1160, 1172, 1176, 1178});
    map(ZAP, {1123});
    // (Haptics.java's KICK_MS, a full-strength start for the phone's motor,
    // has no use for a controller's rumble motors)
}

// An effect can start again every few frames: one pulse per 45 ms
// (Haptics.java's MIN_GAP_MS), here 3 frames
constexpr int MIN_GAP_FRAMES = 3;
const Pattern* g_last;
int g_since_last = MIN_GAP_FRAMES;

void haptics(bool fast) {
    u16 ids[64];
    int n = sound::effects(ids, 64);
    if (g_since_last < MIN_GAP_FRAMES) g_since_last++;
    for (int k = 0; k < n; k++) {
        auto it = g_patterns.find(ids[k]);
        if (it == g_patterns.end() || (fast && it->second.menu)) continue;
        if (&it->second == g_last && g_since_last < MIN_GAP_FRAMES) continue;
        g_last = &it->second;
        g_since_last = 0;
        g_playing = &it->second;
        g_step = 0;
        g_step_ms = 0;
    }
    if (!g_playing || g_level <= 0) {
        if (g_playing) g_playing = nullptr;
        return;
    }
    // a frame's 16.7 ms of the pattern: its strongest step now
    float s = g_playing->steps[g_step].first;
    pcinput::rumble(s * g_level, 2);
    g_step_ms += 17;
    while (g_playing && g_step_ms >= g_playing->steps[g_step].second) {
        g_step_ms -= g_playing->steps[g_step].second;
        if (++g_step >= g_playing->steps.size()) g_playing = nullptr;
    }
}

bool g_l_was, g_r_was;
}  // namespace

void settings() {
    using pcsettings::value;
    static bool once = (init_patterns(), true);
    (void)once;
    static const float kLevels[4] = {0.f, 0.5f, 0.75f, 1.f};
    g_level = kLevels[std::max(0, std::min(3, value("haptics")))];
    sound::music_percent = std::max(0, std::min(100, value("music")));
    sound::effects_percent = std::max(0, std::min(100, value("effects")));
    sound::fast_music_percent = std::max(0, std::min(100, value("fastMusic")));
    text::speed = std::max(1, std::min(text::INSTANT, value("textSpeed")));
    pchud::message_text_size = std::max(0, std::min(2, value("messageText")));
    int zoom = value("zoom");
    if (zoom != g_applied_zoom) wide::set_zoom(zoom / 100.0f);  // (the stick zooms in between)
    g_applied_zoom = zoom;
    wide::tilt = std::max(-30, std::min(40, value("tilt")));
    g_dof = value("dof") != 0;
    gx3d::water_on = value("water") != 0;
    gx3d::water_reflect = value("waterReflections") != 0;
    gx3d::hd_lighting = value("hdLighting") != 0;
    party::always_drops = value("alwaysDrops") != 0;
    party::equip_sort = value("equipSort") != 0 ? 1 : 0;
    play::heal_on_level = value("healOnLevel") != 0;
    play::encounters = std::max(0, std::min(3, value("encounters")));
    play::exp_mult = std::max(1, std::min(10, value("expMult")));
    play::gold_mult = std::max(1, std::min(10, value("goldMult")));
    static const char* kCheats[] = {"infiniteHp", "infiniteMp", "infiniteGold", "weakMonsters", "infiniteTokens",
                                    "alwaysFlee", "alwaysDrop", "alwaysJoin", "alwaysFirst", "throughWalls"};
    int cheats = 0;
    for (int i = 0; i < 10; i++)
        if (value(kCheats[i])) cheats |= 1 << i;
    play::set_cheats(cheats);
    pchud::native_set_game_info(value("gameInfo") != 0);
    town::free_turn = value("freeTurn") != 0;
    town::smooth_turn = value("smoothTurn") != 0;
    town::mark_on = value("talkMark") != 0;
    town::run_percent = std::max(100, std::min(300, value("runSpeed")));
    turns::on = value("turnOrder") != 0;
    pchud::show_battle_party = value("battleParty") != 0;
    g_battle_speed = std::max(1, std::min(4, value("battleSpeed")));
    pchud::battle_speed = g_battle_speed;
}

int frame(const pcinput::State& in) {
    // the battle speed: L and R step it in a battle (Settings keeps it)
    bool battle = wide::battle();
    if (battle && in.l && !g_l_was && g_battle_speed > 1) pcsettings::set_index("battleSpeed", --g_battle_speed - 1);
    if (battle && in.r && !g_r_was && g_battle_speed < 4) pcsettings::set_index("battleSpeed", ++g_battle_speed - 1);
    pchud::battle_speed = g_battle_speed;  // (the HUD's caption)
    g_l_was = in.l;
    g_r_was = in.r;
    town::run_held = in.run;
    sound::fast = in.fast;
    wide::zoom_by(in.zoom_axis);
    play::update();
    turns::update();
    haptics(in.fast);
    // frames shown: every 4th fast-forwarding, every n-th at battle speed n
    return in.fast ? 4 : battle ? g_battle_speed : 1;
}

bool dof() { return g_dof; }

}  // namespace pcapply
