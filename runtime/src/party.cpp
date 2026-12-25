// The panel's party and monster information, from the decompiled status
// classes (src/main/status):
//  - each member's item list is a HaveItem inside the member, its entries
//    {u16 item, u8 count, u8 flags: bit 0 equipped, bit 1 cursed};
//  - the monster book is BattleResult (g_BattleResult): per book entry
//    {u16 defeated, u16 drops seen, u8 level}, encounter flags at 0x4bc;
//    its monster, EXP, gold and drop come from the book's and the monsters'
//    data files through BattleResult's own functions.
// Names and types come from the game itself (TextExtractor::extract_text,
// UseItem::getItemType), called on the game thread from
// ScreenEffectManager::draw (once a frame, between the game's own work),
// and kept.
#include "rt.h"
#include "dqv_eur.h"

#include <algorithm>
#include <cctype>
#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace party {

bool always_drops;   // Settings: drops shown before one has dropped or 10 kills
int equip_sort = 1;  // Settings: HaveItem::sortOn_ (1: the game sorts equipment)
u32 item_index_original;

namespace {

// HaveItem (main 0x0200c9d4): vtable, item_ (its own array, +0x0c), itemMax_ = 12
constexpr u32 ITEMS = 0x0c, COUNT = 12;
constexpr u32 HaveItem_sortOn = 0x02093ec8;
constexpr u32 TextExtractor_extract_text = 0x0206cf40, g_text_extractor = 0x0211becc;
constexpr u32 UseItem_getItemType = 0x020229cc;
constexpr u32 TEXT_ITEM = 0x40000000, TEXT_MONSTER = 0x60000000;
// BattleResult (main 0x02030e6c)
constexpr u32 g_BattleResult = 0x020d3d78, RESULT_SIZE = 6, ENCOUNT_FLAGS = 0x4bc;
constexpr u32 BattleResult_getMaxExp = 0x02030f2c, BattleResult_getMaxGold = 0x02030f5c;
constexpr u32 BattleResult_getMonsterNo = 0x020310f8;
constexpr u32 BookData_count = 0x020efd14 + 4;  // BookData::s_table.count_ (record 0: none)
// LevelDataTable::get(table, index, buffer, file, arg) (ARM) and the tables it reads:
// {table, buffer, arg, file} (src/main/data/LevelData.hpp)
constexpr u32 LevelDataTable_get = 0x0206e36c;
struct Table { u32 table, buffer, arg, file; };
constexpr Table kMonsterData = {0x020cba78, 0x020cba70, 0x020cba74, 0x02096924};
constexpr Table kActionData = {0x020c3d5c, 0x020c3d54, 0x020c3d58, 0x02096900};
constexpr u32 MONSTER_RESIST = 0x2a, ACTION_DEFENCE_KIND = 0x31, ACTION_DEFENCE = 0x3c;

struct Item {
    int type;
    std::string name;
};
struct Monster {
    int no;            // the monster's number (its data record)
    std::string name;  // as the game writes it in text
    int exp, gold, drop;
    std::string dropName;
    u8 resist[8];      // the monster record's ActionDefence bytes (2 bits a value)
};
std::map<int, Item> g_items;     // by item number
std::vector<Monster> g_monsters;  // by book entry, filled a few a frame
int g_bookCount = -1;
u32 g_offset;                     // of the HaveItem in a party member (found once)
std::mutex g_lock;
std::string g_lines[4];           // per member shown: "type\tname\tcursed" lines
int g_frames, g_sortApplied = -1;

u32 thumb(u32 fn) { return fn | 1; }


// The game's text of a name (items, monsters), printable characters only
std::string text(u32 type, int no) {
    // extract_text(this, dst, size, type, no, form, plural): three on the stack,
    // the text above them, all below the game's stack in use
    u32 sp = (os::game_sp() - 0x200) & ~7u;
    u32 dst = sp + 0x20;
    mem::at<u32>(sp) = static_cast<u32>(no);
    mem::at<u32>(sp + 4) = 0;
    mem::at<u32>(sp + 8) = 0;
    mem::at<u8>(dst) = 0;
    u32 args[4] = {g_text_extractor, dst, 0x80, type};
    dq_call_game(thumb(TextExtractor_extract_text), sp, args);
    std::string r;
    for (u32 k = 0; k < 0x80; k++) {
        u8 c = mem::at<u8>(dst + k);
        if (!c) break;
        if (c == ';' || c == '$') continue;  // where a narrow menu may break the name (not shown)
        if (c >= 0x20 && c != 0x7f) r += static_cast<char>(c);
    }
    return r;
}

// A record of one of the game's data tables (read a page at a time into its buffer)
u32 record(const Table& t, int index) {
    u32 sp = (os::game_sp() - 0x200) & ~7u;
    mem::at<u32>(sp) = mem::at<u32>(t.arg);
    u32 args[4] = {t.table, static_cast<u32>(index), mem::at<u32>(t.buffer), mem::at<u32>(t.file)};
    return dq_call_game(LevelDataTable_get, sp, args);
}

// The member's HaveItem: its vtable, then a pointer to its own array, then 12
u32 find_items(u32 member) {
    if (g_offset) return member + g_offset;
    for (u32 o = 0; o + 0x3c <= dqv::MEMBER_SIZE; o += 4) {
        u32 a = member + o;
        if (mem::at<u32>(a) == game_vtable(dqv::HAVEITEM_VTABLE) && mem::at<u32>(a + 4) == a + ITEMS &&
            mem::at<u32>(a + 8) == COUNT) {
            g_offset = o;
            rt_log("party: item list at member + %#x", o);
            return a;
        }
    }
    return 0;
}

// The item's name (the game's own text) and type, asked once
const Item& item(int no) {
    auto it = g_items.find(no);
    if (it != g_items.end()) return it->second;
    Item& r = g_items[no];
    r.type = static_cast<int>(game_call_thumb(UseItem_getItemType, static_cast<u32>(no)));
    r.name = text(TEXT_ITEM, no);
    return r;
}

// The book entry's drop as the game has it, the 10-kill rule aside
int real_drop(int entry) {
    u32 a = g_BattleResult + entry * RESULT_SIZE;
    u16 kills = mem::at<u16>(a);
    mem::at<u16>(a) = 11;
    u32 args[4] = {g_BattleResult, static_cast<u32>(entry), 0, 0};
    s32 drop = static_cast<s32>(dq_call_game(item_index_original, os::game_sp(), args));
    mem::at<u16>(a) = kills;
    return drop;
}

bool loaded() { return dqv::adventure_loaded(); }

void update_equipment() {
    std::string lines[4];
    s32 count = mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT);
    count = count < 0 ? 0 : count > 4 ? 4 : count;
    int n = 0;
    for (int i = 0; i < count; i++) {
        s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        u32 m = dqv::g_Party + dqv::PARTY_MEMBERS + id * dqv::MEMBER_SIZE;
        if (mem::at<u16>(m + dqv::MEMBER_RECORD) > 300) continue;  // as nativeParty skips it
        u32 list = find_items(m);
        if (list) {
            for (u32 k = 0; k < COUNT; k++) {
                u32 e = list + ITEMS + 4 * k;
                int no = mem::at<u16>(e);
                u8 flags = mem::at<u8>(e + 3);
                if (!no || !(flags & 1)) continue;
                const Item& it = item(no);
                lines[n] += std::to_string(it.type) + "\t" + it.name + "\t" + ((flags & 2) ? "1" : "0") + "\n";
            }
        }
        n++;
    }
    std::lock_guard<std::mutex> l(g_lock);
    for (int i = 0; i < 4; i++) g_lines[i] = lines[i];
}

// A few book entries a frame (each reads the data files a page at a time)
void update_monsters() {
    if (g_bookCount < 0) {
        s32 c = mem::at<s32>(BookData_count);
        if (c <= 1 || c > 1000) return;  // not read yet
        g_bookCount = c - 1;
        rt_log("party: monster book of %d", g_bookCount);
    }
    for (int k = 0; k < 4 && static_cast<int>(g_monsters.size()) < g_bookCount; k++) {
        int entry = static_cast<int>(g_monsters.size());
        Monster m;
        s32 no = static_cast<s32>(game_call_thumb(BattleResult_getMonsterNo, g_BattleResult, static_cast<u32>(entry)));
        m.no = no;
        m.name = text(TEXT_MONSTER, no);
        m.exp = static_cast<int>(game_call_thumb(BattleResult_getMaxExp, g_BattleResult, static_cast<u32>(entry)));
        m.gold = static_cast<int>(game_call_thumb(BattleResult_getMaxGold, g_BattleResult, static_cast<u32>(entry)));
        m.drop = real_drop(entry);
        if (m.drop > 0) m.dropName = item(m.drop).name;
        u32 rec = record(kMonsterData, no);
        for (int i = 0; i < 8; i++) m.resist[i] = rec ? mem::at<u8>(rec + MONSTER_RESIST + i) : 0;
        std::lock_guard<std::mutex> l(g_lock);
        g_monsters.push_back(m);
    }
}

// ActionDefence (src/main/status/ActionDefence.cpp): each kind's value, from the
// monster record's bytes as setupMonster unpacks them {byte, shift}, and a name
// from the actions of that kind (dq5ds_action.dat). 0 none, 1-2 resists, 3 immune.
struct Resist { const char* name; int byte, shift; };
const Resist kResists[] = {
    {"Frizz", 0, 4}, {"Sizz", 0, 6}, {"Bang", 1, 0}, {"Crack", 1, 2}, {"Woosh", 1, 4}, {"Zap", 1, 6},
    {"Whack", 2, 4}, {"Kamikazee", 4, 2}, {"Poof", 2, 6}, {"Dazzle", 2, 0}, {"Fuddle", 3, 4},
    {"Snooze", 7, 0}, {"Kasnooze", 2, 2}, {"Fizzle", 3, 2}, {"MP drain", 3, 0}, {"Sap", 3, 6},
    {"Kasap", 4, 0}, {"Fire breath", 6, 4}, {"Cold breath", 6, 2}, {"Poison", 4, 6}, {"Venom", 5, 0},
    {"Burning breath", 5, 2}, {"Stun", 5, 4},
};

// "name:level" for each resistance the monster has, comma separated
std::string resists(const Monster& m) {
    std::string r;
    for (const Resist& x : kResists) {
        int v = (m.resist[x.byte] >> x.shift) & 3;
        if (!v) continue;
        if (!r.empty()) r += ",";
        r += std::string(x.name) + ":" + std::to_string(v);
    }
    return r;
}

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// The entry's line: name, kills, drops seen, EXP, gold, drop shown ("?": not
// yet, "": none), encountered
std::string row(int entry) {
    const Monster& m = g_monsters[entry];
    u32 a = g_BattleResult + entry * RESULT_SIZE;
    int kills = mem::at<u16>(a), drops = mem::at<u16>(a + 2);
    bool met = (mem::at<u32>(g_BattleResult + ENCOUNT_FLAGS + 4 * (entry >> 5)) >> (entry & 31)) & 1;
    std::string drop = m.drop <= 0 ? "" : (always_drops || drops > 0 || kills > 10) ? m.dropName : "?";
    return m.name + "\t" + std::to_string(kills) + "\t" + std::to_string(drops) + "\t" + std::to_string(m.exp) +
           "\t" + std::to_string(m.gold) + "\t" + drop + "\t" + (met || kills ? "1" : "0") + "\t" + resists(m);
}

// ---- the panel's extras: status, the next actions, walking effects, item previews ----
// HaveStatusInfo at member + 8 (src/main/status/HaveStatusInfo.cpp); its
// StatusChange (+0x1c4): 51 StatusChangeOne of 12 bytes, bit 0 of each: on
constexpr u32 MEMBER_INFO = 0x8, STATUS_ONES = MEMBER_INFO + 0x1c4, ONE_SIZE = 12;
constexpr u32 HAVESTATUS = dqv::MEMBER_RECORD;  // HaveStatus: charaIndex_ +2, level_ +0x13, levelMax_ +0x14
constexpr u32 HaveStatus_getLevelupInfo = 0x0200d7c8;  // static (chara, level): LevelEntry*
constexpr u32 LEVEL_BATTLE = 0x10, LEVEL_USUALLY = 0x18;  // 4 action numbers each (u16)
constexpr u32 UseAction_getWordDBIndex = 0x02021c58, TEXT_ACTION = 0x70000000;
// StatusChange's statics for the walking effects (holy water and its kin): kinds
// 0x2B, 0x2C, 0x2F; each StatusChangeOne: flag +0, action +4 (s16), count +7, turns +8
constexpr u32 kEffects[3] = {0x020a1074, 0x020a108c, 0x020a10a4};
constexpr u32 PLAYER_WALK = 0x50c;  // PlayerStatus::walkCount_ (the counts run every 16 steps)
// HaveStatusInfo's previews of an item (the shop and the equipment menu ask them)
constexpr u32 HSI_isEquipEnable = 0x0200f314;
struct Preview {
    const char* name;
    u32 fn;
    bool byte;  // returns an unsigned char (else a short)
};
const Preview kPreviews[] = {
    {"ATK", 0x0200eed8, false}, {"DEF", 0x0200ef7c, false}, {"STR", 0x0200ec30, true},
    {"AGI", 0x0200eccc, true},  {"WIS", 0x0200ed74, true},  {"LCK", 0x0200ee38, true},
};
constexpr int STATUS_POISON = 1, STATUS_STRONG_POISON = 2, STATUS_CURSE = 4;

std::map<int, std::string> g_actionNames;
std::map<u32, std::pair<int, std::string>> g_nextSpell;  // by chara << 8 | level
std::string g_extras;
std::atomic<int> g_previewItem{0};
std::atomic<u32> g_previewFrame{0};
bool g_ownPreview;  // our own previews (not the game's: the hooks leave them out)

const std::string& action_name(int action) {
    auto it = g_actionNames.find(action);
    if (it != g_actionNames.end()) return it->second;
    int word = static_cast<int>(game_call_thumb(UseAction_getWordDBIndex, static_cast<u32>(action)));
    return g_actionNames[action] = text(TEXT_ACTION, word);
}

// The first actions learned after the member's level: the level and their names
// (0 and "" when none are left)
std::pair<int, std::string> next_spell(u32 m) {
    u32 chara = mem::at<u16>(m + HAVESTATUS + 2);
    int level = mem::at<u8>(m + HAVESTATUS + 0x13), max = std::min<int>(mem::at<u8>(m + HAVESTATUS + 0x14), 99);
    u32 key = chara << 8 | static_cast<u32>(level);
    auto it = g_nextSpell.find(key);
    if (it != g_nextSpell.end()) return it->second;
    std::pair<int, std::string> r{0, ""};
    for (int lv = level + 1; lv <= max && !r.first; lv++) {
        u32 e = game_call_thumb(HaveStatus_getLevelupInfo, chara, static_cast<u32>(lv));
        if (!e) break;
        for (u32 k = 0; k < 4; k++) {
            int a = mem::at<u16>(e + LEVEL_BATTLE + 2 * k), b = mem::at<u16>(e + LEVEL_USUALLY + 2 * k);
            for (int act : {a, b}) {
                if (!act) continue;
                std::string n = action_name(act);
                if (n.empty()) continue;
                if (!r.first) r = {lv, n};
                else if (r.second.find(n) == std::string::npos) r.second += ", " + n;
            }
        }
    }
    return g_nextSpell[key] = r;
}

int status_bits(u32 m) {
    auto on = [&](int kind) { return (mem::at<u32>(m + STATUS_ONES + kind * ONE_SIZE) & 1) != 0; };
    int bits = 0;
    if (on(0x21)) bits |= STATUS_POISON;
    if (on(0x22)) bits |= STATUS_STRONG_POISON;
    for (int k : {0x24, 0x25, 0x26, 0x2d, 0x2e})
        if (on(k)) bits |= STATUS_CURSE;
    return bits;
}

// The members shown, as nativeParty lists them
std::vector<u32> shown_members() {
    std::vector<u32> r;
    s32 count = mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT);
    count = count < 0 ? 0 : count > 4 ? 4 : count;
    for (int i = 0; i < count; i++) {
        s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        u32 m = dqv::g_Party + dqv::PARTY_MEMBERS + id * dqv::MEMBER_SIZE;
        if (mem::at<u16>(m + dqv::MEMBER_RECORD) > 300) continue;
        r.push_back(m);
    }
    return r;
}

// The place's name (towns and castles with a church), as the adventure log's
// slots name a save (src/main/profile/SaveLoad.cpp): getPlaceNameNo by the map
// name's first two letters (StageStatus::map_, g_Stage + 0x30); empty elsewhere
// (the world map, caves, towers). Asked again when the map changes. Seen on
// the Thor: 0x2bd "Coburg" ... 0x2ca "Whealbrook" (ma) ... 0x2d7 "Knightmare Towers".
constexpr u32 SaveLoad_getPlaceNameNo = 0x020412dc, g_StageStatus = 0x020de5f0, STAGESTATUS_MAP = 0x30;
std::string place_name() {
    static std::string s_map, s_name;
    u32 p = mem::at<u32>(g_StageStatus + STAGESTATUS_MAP);
    if (!mem::in_main(p, 16)) return std::string();
    std::string map;
    for (u32 k = 0; k < 15 && mem::at<char>(p + k); k++) map += mem::at<char>(p + k);
    if (map == s_map) return s_name;
    s_map = map;
    u32 id = map.size() >= 2 ? game_call_thumb(SaveLoad_getPlaceNameNo, 0, p) : 0;
    s_name = id ? text(id & 0xF0000000u, static_cast<int>(id & 0x0FFFFFFFu)) : std::string();
    rt_log("party: map %s, place %08x \"%s\"", map.c_str(), id, s_name.c_str());
    return s_name;
}

// Lines for the app: "M\tn\tstatus bits\tnext level\tnext actions" per member;
// "E\tname\tsteps left (-1: lasting)" per walking effect; "P\tplace" (see
// place_name); and while the shop or the equipment menu previews an item,
// "S\titem\ttype", then "C\tn\tcan equip\tSTAT:now:then,..." per member
void update_extras() {
    std::string out;
    out += "P\t" + place_name() + "\n";
    std::vector<u32> members = shown_members();
    for (size_t i = 0; i < members.size(); i++) {
        u32 m = members[i];
        std::pair<int, std::string> nx = next_spell(m);
        out += "M\t" + std::to_string(i) + "\t" + std::to_string(status_bits(m)) + "\t" + std::to_string(nx.first) +
               "\t" + nx.second + "\n";
    }
    s32 walk = members.empty() ? 0 : mem::at<s16>(members[0] + PLAYER_WALK);
    for (u32 e : kEffects) {
        if (!(mem::at<u32>(e) & 1)) continue;
        s16 act = mem::at<s16>(e + 4);
        int turns = mem::at<u8>(e + 8), count = mem::at<u8>(e + 7);
        int steps = turns == 0xff ? -1 : std::max(0, (turns - count) * 16 - walk);
        std::string name = act > 0 ? action_name(act) : std::string();
        if (name.empty()) name = "Protection";
        out += "E\t" + name + "\t" + std::to_string(steps) + "\n";
    }
    int it = g_previewItem;
    if (it > 0 && hw::frames() - g_previewFrame < 90 && wide::capture_mode()) {
        const Item& shown = item(it);
        out += "S\t" + shown.name + "\t" + std::to_string(shown.type) + "\n";
        for (size_t i = 0; i < members.size(); i++) {
            u32 info = members[i] + MEMBER_INFO;
            bool can = (game_call_thumb(HSI_isEquipEnable, info, static_cast<u32>(it)) & 0xff) != 0;
            std::string stats;
            if (can) {
                g_ownPreview = true;
                for (const Preview& p : kPreviews) {
                    u32 a = game_call_thumb(p.fn, info, 0), b = game_call_thumb(p.fn, info, static_cast<u32>(it));
                    int now = p.byte ? static_cast<int>(a & 0xff) : static_cast<s16>(a & 0xffff);
                    int then = p.byte ? static_cast<int>(b & 0xff) : static_cast<s16>(b & 0xffff);
                    if (now == then) continue;
                    stats += (stats.empty() ? "" : ",") + std::string(p.name) + ":" + std::to_string(now) + ":" +
                             std::to_string(then);
                }
                g_ownPreview = false;
            }
            out += "C\t" + std::to_string(i) + "\t" + (can ? "1" : "0") + "\t" + stats + "\n";
        }
    }
    std::lock_guard<std::mutex> l(g_lock);
    g_extras = out;
}

}  // namespace

// ---- cheats (the app's Cheats page) ----
// Every item's name, a few a frame (item numbers 1-511; unnamed ones left out)
std::vector<std::pair<int, std::string>> g_all_items;
int g_item_scan = 1;
constexpr int ITEM_LAST = 511;
// Gifts waiting for the field: item number and count
std::vector<std::pair<int, int>> g_gifts;
int g_refight = -1;  // a book entry to fight again, waiting for the field
std::string g_result;  // the last cheat's outcome, for the app (taken once)
constexpr u32 HaveItemSack_adds = 0x02010a30, PARTY_SACK = 0x2c;
// encount::Encount (main 0x02023b1c): brew() picks up to 4 groups, monster
// numbers at +0x1c, counts at +0x2c (4 each), from the tile at +0x8; the
// thinning (+0x17c) fits them on screen; then their names' forms (0x02023ed8)
constexpr u32 Encount_brew = 0x02023d60, Encount_names = 0x02023ed8, Thinning_set = 0x02036fa4,
              Thinning_exec = 0x02036fac, ENC_TILE = 0x8, ENC_MONSTER = 0x1c, ENC_COUNT = 0x2c, ENC_THINNING = 0x17c;
constexpr u32 EncountParam_setup = 0x020353c0, ENC_PARAM = 0x78;
constexpr u32 Global_startBattle = 0x02009e54, g_Global = 0x0209d6cc;

void scan_items() {
    for (int k = 0; k < 8 && g_item_scan <= ITEM_LAST; k++, g_item_scan++) {
        std::string name = text(TEXT_ITEM, g_item_scan);
        if (name.empty() || name == "?" || name.find("--") == 0) continue;
        std::lock_guard<std::mutex> l(g_lock);
        g_all_items.push_back({g_item_scan, name});
    }
}

// In the field with nothing else going on: no menu or dialogue, no screen effect
bool idle_field() { return wide::field_on && !wide::capture_mode() && !wide::screen_effect() && !wide::battle(); }

void give_items() {
    std::vector<std::pair<int, int>> gifts;
    {
        std::lock_guard<std::mutex> l(g_lock);
        gifts.swap(g_gifts);
    }
    std::string done;
    for (auto& g : gifts) {
        u32 args[4] = {dqv::g_Party + PARTY_SACK, static_cast<u32>(g.first), static_cast<u32>(g.second), 0};
        dq_call_game(thumb(HaveItemSack_adds), os::game_sp(), args);
        done += (done.empty() ? "" : ", ") + item(g.first).name + (g.second > 1 ? " x" + std::to_string(g.second) : "");
        rt_log("cheat: gave item %d x%d", g.first, g.second);
    }
    std::lock_guard<std::mutex> l(g_lock);
    g_result = "Added to the bag: " + done;
}

void refight(int entry) {
    int no = -1;
    {
        std::lock_guard<std::mutex> l(g_lock);
        if (entry >= 0 && entry < static_cast<int>(g_monsters.size())) no = g_monsters[entry].no;
    }
    if (no < 0) return;
    u32 none[4] = {0, 0, 0, 0};
    u32 enc = dq_call_game(thumb(dqv::Encount_getSingleton), os::game_sp(), none);
    // the area's own monsters first (a valid tile: the field's first table row)
    if (mem::at<s32>(enc + ENC_TILE) <= 0) mem::at<s32>(enc + ENC_TILE) = 1;
    u32 p[4] = {enc + ENC_PARAM, static_cast<u32>(mem::at<s32>(enc + ENC_TILE)), 0, 0};
    dq_call_game(thumb(EncountParam_setup), os::game_sp(), p);
    u32 self[4] = {enc, 0, 0, 0};
    dq_call_game(thumb(Encount_brew), os::game_sp(), self);
    rt_log("cheat: refight entry %d monster %d (brew had %d x%d)", entry, no, mem::at<s32>(enc + ENC_MONSTER),
           mem::at<s32>(enc + ENC_COUNT));
    for (int k = 0; k < 4; k++) {
        mem::at<s32>(enc + ENC_MONSTER + 4 * k) = k == 0 ? no : 0;
        mem::at<s32>(enc + ENC_COUNT + 4 * k) = k == 0 ? 3 : 0;
    }
    u32 t[4] = {enc + ENC_THINNING, enc + ENC_MONSTER, enc + ENC_COUNT, 0};
    dq_call_game(thumb(Thinning_set), os::game_sp(), t);
    u32 t2[4] = {enc + ENC_THINNING, 0, 0, 0};
    dq_call_game(thumb(Thinning_exec), os::game_sp(), t2);
    dq_call_game(thumb(Encount_names), os::game_sp(), self);
    u32 g[4] = {g_Global, 0, 0, 0};
    dq_call_game(thumb(Global_startBattle), os::game_sp(), g);
}

void cheats() {
    if (g_item_scan <= ITEM_LAST) scan_items();
    if (!idle_field()) return;
    bool gifts;
    int entry;
    {
        std::lock_guard<std::mutex> l(g_lock);
        gifts = !g_gifts.empty();
        entry = g_refight;
        g_refight = -1;
    }
    if (gifts) give_items();
    if (entry >= 0) refight(entry);
}

void update() {
    if (!loaded()) return;
    cheats();
    if (equip_sort != g_sortApplied || !equip_sort) {  // the game may set it back (ov019)
        mem::at<u32>(HaveItem_sortOn) = static_cast<u32>(equip_sort);
        g_sortApplied = equip_sort;
    }
    update_monsters();
    if (++g_frames % 10) return;
    update_extras();
    if (g_frames % 20) return;
    update_equipment();
}

std::string items() {
    std::lock_guard<std::mutex> l(g_lock);
    std::string out;
    for (auto& it : g_all_items) out += std::to_string(it.first) + "\t" + it.second + "\n";
    return out;
}

void give(int item, int count) {
    std::lock_guard<std::mutex> l(g_lock);
    g_gifts.push_back({item, std::max(1, std::min(99, count))});
}

void fight_again(int entry) {
    std::lock_guard<std::mutex> l(g_lock);
    g_refight = entry;
}

void post_result(const std::string& r) {
    std::lock_guard<std::mutex> l(g_lock);
    g_result = r;
}

std::string take_result() {
    std::lock_guard<std::mutex> l(g_lock);
    std::string r;
    r.swap(g_result);
    return r;
}

std::string extras() {
    std::lock_guard<std::mutex> l(g_lock);
    return g_extras;
}

// HaveStatusInfo::getChange*(item): the shop or the equipment menu previewing an
// item; kept for the panel's comparison (item 0 is the game's own "as it is")
u32 preview_original[3];
template <int N>
u64 preview(HookFrame* f) {
    if (!g_ownPreview && f->r[1] > 0 && f->r[1] < 0x400) {
        g_previewItem = static_cast<int>(f->r[1]);
        g_previewFrame = hw::frames();
    }
    return os::resume(preview_original[N], false);
}
template u64 preview<0>(HookFrame*);
template u64 preview<1>(HookFrame*);
template u64 preview<2>(HookFrame*);

std::string equipment(int member) {
    std::lock_guard<std::mutex> l(g_lock);
    return member >= 0 && member < 4 ? g_lines[member] : std::string();
}

std::string bestiary() {
    std::lock_guard<std::mutex> l(g_lock);
    std::string out;
    for (int i = 0; i < static_cast<int>(g_monsters.size()); i++) out += std::to_string(i) + "\t" + row(i) + "\n";
    return out;
}

std::string monster_info(const std::string& label) {
    // the plate's text: the name, then two spaces and the group's count
    std::string name = label;
    size_t cut = name.find("  ");
    if (cut != std::string::npos) name.resize(cut);
    name = lower(name);
    std::lock_guard<std::mutex> l(g_lock);
    for (int i = 0; i < static_cast<int>(g_monsters.size()); i++)
        if (lower(g_monsters[i].name) == name) return row(i);
    return std::string();
}

// BattleResult::getItemIndex(entry): with "always show drops", as if 11 had
// been defeated (the game's rule: a drop shows once one has dropped or after
// more than 10 kills); the game's monster book shows it too
u64 item_index(HookFrame* f) {
    if (!always_drops) return os::resume(item_index_original, false);
    u32 a = f->r[0] + f->r[1] * RESULT_SIZE;
    u16 kills = mem::at<u16>(a);
    mem::at<u16>(a) = std::max<u16>(kills, 11);
    u32 args[4] = {f->r[0], f->r[1], 0, 0};
    u32 r = dq_call_game(item_index_original, os::game_sp(), args);
    mem::at<u16>(a) = kills;
    f->r[0] = r;
    return os::resume(f->lr, false);
}

// ---- the app's Settings, opened from inside the game ----
// The modded ROM's Misc > Settings and the title menu's Settings row write
// MOD_OPEN_SETTINGS (include/main/menu/ModSettings.hpp): on the Thor
// PC_OpenSettings (thor/host/frame_thor.cpp) calls request_settings. The game's
// own three settings (g_Option: OptionStatus, its 0-4 scales) are shown first,
// in the game's words, and changed through its own setters (the volumes
// reach the sound driver).
namespace {
constexpr u32 g_Option = 0x020d4444, OPTION_BGM = 1, OPTION_SE = 2, OPTION_SPEED = 5;
constexpr u32 Option_setBgmVolume = 0x02031494, Option_setSeVolume = 0x020314b8, Option_setBattleSpeed = 0x020314dc;
constexpr u32 TEXT_MENU = 0xe0000000;
// the game's settings screen (TownMenuScreens): BGM Volume, SE Volume,
// Battle Message Speed, then Fast, Slow, Low, High
constexpr int MSG_NAMES[3] = {0x1b5, 0x1b3, 0x1b4}, MSG_ENDS[4] = {0x1b7, 0x1b8, 0x1b9, 0x1ba};
std::atomic<bool> g_settings_asked{false};
std::string g_settings_words;  // (g_lock) the request for the app: the game's words, "" none
bool g_settings_waiting;       // (g_lock)
int g_option_set[3] = {-1, -1, -1};  // (g_lock) values to give the game, -1 none
}  // namespace

void request_settings() { g_settings_asked = true; }

std::string take_settings() {
    std::lock_guard<std::mutex> l(g_lock);
    if (!g_settings_waiting) return std::string();
    g_settings_waiting = false;
    return g_settings_words;
}

int game_option(int which, int value) {
    if (which < 0 || which > 2) return 0;
    if (value >= 0) {
        std::lock_guard<std::mutex> l(g_lock);
        g_option_set[which] = std::min(value, 4);
        return g_option_set[which];
    }
    {
        std::lock_guard<std::mutex> l(g_lock);
        if (g_option_set[which] >= 0) return g_option_set[which];
    }
    static const u32 field[3] = {OPTION_SPEED, OPTION_BGM, OPTION_SE};
    return mem::at<s8>(g_Option + field[which]);
}

void settings_frame() {
    if (g_settings_asked.exchange(false)) {
        // the labels in the game's language: "speed\tbgm\tse\tfast\tslow\tlow\thigh"
        std::string w;
        for (int k = 0; k < 3; k++) w += text(TEXT_MENU, MSG_NAMES[k]) + "\t";
        for (int k = 0; k < 4; k++) w += text(TEXT_MENU, MSG_ENDS[k]) + (k < 3 ? "\t" : "");
        std::lock_guard<std::mutex> l(g_lock);
        g_settings_words = w;
        g_settings_waiting = true;
        rt_log("settings: asked by the game (%s)", w.c_str());
    }
    int set[3];
    {
        std::lock_guard<std::mutex> l(g_lock);
        for (int k = 0; k < 3; k++) set[k] = g_option_set[k], g_option_set[k] = -1;
    }
    static const u32 setter[3] = {Option_setBattleSpeed, Option_setBgmVolume, Option_setSeVolume};
    for (int k = 0; k < 3; k++) {
        if (set[k] < 0) continue;
        u32 args[4] = {g_Option, static_cast<u32>(set[k]), 0, 0};
        dq_call_game(thumb(setter[k]), os::game_sp(), args);
    }
}

}  // namespace party
