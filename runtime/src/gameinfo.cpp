// The game's state as its own debug page (src/main/debug/DebugInfo.cpp) shows
// it, read from memory: the part, the map, the exit, the walk counter, the
// world time and the play time. Shown by the app (Settings > Gameplay > Game
// info) and written to files/gameinfo.txt; part changes are logged.
#include "rt.h"
#include "dqv_eur.h"

#include <cstdio>
#include <string>

namespace gameinfo {

namespace {
// where the debug page reads them (DQV's addresses)
constexpr u32 DqvGlobal = 0x0209d6cc, DQVGLOBAL_FIELD_TYPE = 0x04, DQVGLOBAL_MAP_NO = 0x6c;
constexpr u32 TownExitIndex = 0x02093e84;            // StageLink::getTownExitIndex
constexpr u32 PartyInfo = 0x020a1444, PARTY_POS = 0x60, PARTY_DIR = 0x6c;  // g_cmnPartyInfo
constexpr u32 TownPlayerManager = 0x02153bf0, TOWN_WALK = 0x3ec4;          // ov001, its singleton
constexpr u32 WorldPlayerManager = 0x02169e0c, WORLD_WALK = 0xa4;          // ov005, its singleton

const char* part_name(s32 p) {
    switch (p) {
        case dqv::PART_LOGO: return "logo";
        case dqv::PART_GAME_START: return "game start";
        case dqv::PART_TOWN: return "town";
        case dqv::PART_BATTLE: return "battle";
        case dqv::PART_FIELD: return "world map";
        case dqv::PART_CASINO: return "casino";
        case dqv::PART_BOOK: return "monster book";
        case dqv::PART_SLIME_RACE: return "slime race";
        case dqv::PART_WIRELESS: return "wireless";
        case dqv::PART_OPENING: return "opening";
        case dqv::PART_CARD_CHECK: return "card check";
        case dqv::PART_GAME_END: return "game end";
        case dqv::PART_BATTLE_MENU: return "battle menu";
        default: return "?";
    }
}

const char* zone_name(s32 z) {
    switch (z) {
        case 1: return "morning";
        case 2: return "day";
        case 3: return "evening";
        case 4: return "night";
        default: return "?";
    }
}

s32 g_last_part = -1;
}  // namespace

std::string lines() {
    char b[512];
    s32 p = wide::part();
    s32 walk = -1;
    if (p == dqv::PART_TOWN && wide::field() && !wide::world()) walk = mem::at<s32>(TownPlayerManager + TOWN_WALK) / 16;
    if (p == dqv::PART_FIELD && wide::world()) walk = mem::at<s32>(WorldPlayerManager + WORLD_WALK) / 16;
    float x = mem::at<s32>(PartyInfo + PARTY_POS) / 4096.0f, y = mem::at<s32>(PartyInfo + PARTY_POS + 4) / 4096.0f,
          z = mem::at<s32>(PartyInfo + PARTY_POS + 8) / 4096.0f;
    u32 play = mem::at<u32>(dqv::GamePlayTime);
    snprintf(b, sizeof(b),
             "part %d %s\n"
             "map %d  type %d  exit %d  walk %d\n"
             "x %.2f  y %.2f  z %.2f  dir %04x\n"
             "world time %d (%s)  play %u:%02u:%02u",
             p, part_name(p), mem::at<s32>(DqvGlobal + DQVGLOBAL_MAP_NO), mem::at<s32>(DqvGlobal + DQVGLOBAL_FIELD_TYPE),
             mem::at<s32>(TownExitIndex), walk, x, y, z, mem::at<u16>(PartyInfo + PARTY_DIR),
             mem::at<u16>(dqv::StageFlags + dqv::STAGE_WORLD_TIME), zone_name(mem::at<s32>(dqv::StageFlags + dqv::STAGE_TIME_ZONE)),
             play / 216000, play / 3600 % 60, play / 60 % 60);
    return b;
}

// Once a frame: a part change goes to the log; files/gameinfo.txt every half second when on.
void update(bool on, const std::string& dir) {
    s32 p = wide::part();
    if (p != g_last_part) {
        rt_log("part %d (%s) -> %d (%s), map %d", g_last_part, part_name(g_last_part), p, part_name(p),
               mem::at<s32>(DqvGlobal + DQVGLOBAL_MAP_NO));
        g_last_part = p;
    }
    if (on && hw::frames() % 30 == 0)
        if (FILE* f = fopen((dir + "/gameinfo.txt").c_str(), "wb")) {
            std::string s = lines();
            fwrite(s.data(), 1, s.size(), f);
            fclose(f);
        }
}

}  // namespace gameinfo
