// Game changes the app's settings ask for, through the decompiled code's
// structures: the message text's speed; the encounter rate, EXP and gold.
#include "rt.h"
#include "dqv_eur.h"

#include <algorithm>
#include <cstring>
#include <mutex>
#include <string>

namespace text {

std::atomic<int> speed{1};

// MessageWindow (include/main/menu/MessageWindow.hpp)
constexpr u32 MW_STATE = 0x9A4, MW_PRINT_TIMER = 0x9F0;
constexpr u32 STATE_PRINT = 2;

// MessageWindow::statePrint (once a frame while a line prints): run it
// `speed` times, without the frames it waits between steps; at the largest
// speed until the line is out. The game's own pauses (wait_ at a line's
// end) count down as many times faster.
u32 print_original;
u64 print(HookFrame* f) {
    int n = speed;
    u32 self = f->r[0];
    if (n <= 1) return os::resume(print_original, false);
    if (n >= INSTANT) n = 64;
    u32 args[4] = {self, 0, 0, 0};
    for (int k = 0; k < n && mem::at<u32>(self + MW_STATE) == STATE_PRINT; k++) {
        mem::at<s32>(self + MW_PRINT_TIMER) = 0;
        dq_call_game(print_original, os::game_sp(), args);
    }
    return os::resume(f->lr, false);
}

}  // namespace text

// The encounter rate, EXP and gold (the app's settings)
namespace play {

std::atomic<int> encounters{2}, exp_mult{1}, gold_mult{1};
std::atomic<bool> heal_on_level;

// encount::Encount (main 0x02023b1c): exec() runs a step of the countdown to
// a random battle (every 16 steps of walking); brewCount_ (+0x14) counts the
// battles it has brewed. While none is brewing the rate applies: off skips
// the step, half skips every other one, double runs it twice.
constexpr u32 ENC_BREW_COUNT = 0x14;
u32 encount_exec_original;
u64 encount_exec(HookFrame* f) {
    u32 self = f->r[0];
    int rate = encounters;
    if (rate == 2 || mem::at<s32>(self + ENC_BREW_COUNT) != 0) return os::resume(encount_exec_original, false);
    if (rate == 0) return os::resume(f->lr, false);
    static bool s_skip;
    if (rate == 1) {
        s_skip = !s_skip;
        if (s_skip) return os::resume(f->lr, false);
        return os::resume(encount_exec_original, false);
    }
    u32 args[4] = {self, 0, 0, 0};
    dq_call_game(encount_exec_original, os::game_sp(), args);
    if (mem::at<s32>(self + ENC_BREW_COUNT) != 0) return os::resume(f->lr, false);
    return os::resume(encount_exec_original, false);
}

// BasePartyStatus (g_Party): a battle's EXP and gold add up at +0x10 and
// +0x14 as monsters fall (DQIV's battleExp_, battleGold_), the victory
// messages show them, then they go to the party. Each rise is scaled once
// a frame during a battle.
constexpr u32 PARTY_BATTLE_EXP = 0x10, PARTY_BATTLE_GOLD = 0x14;
void scale(u32 addr, int mult, s32& seen) {
    s32 v = mem::at<s32>(addr);
    if (v > seen && mult > 1) {
        s64 boosted = seen + static_cast<s64>(v - seen) * mult;
        v = static_cast<s32>(std::min<s64>(boosted, 9999999));
        mem::at<s32>(addr) = v;
        rt_log("play: battle %s %d -> %d (x%d)", addr == dqv::g_Party + 0x10 ? "exp" : "gold", seen, v, mult);
    }
    seen = v;
}

// Heal on level up: a party member's level (its HaveStatus at +0xc4, level_
// +0x13) rising during a battle refills its HP and MP (+0xf0: hp, hpMax, mp,
// mpMax, u16) for a second, so the new maximums the level brings count too.
constexpr u32 MEMBER_LEVEL = dqv::MEMBER_RECORD + 0x13;
void heal_on_level_up() {
    static u8 s_level[13];
    static int s_heal[13];
    if (!dqv::adventure_loaded()) {
        for (u8& l : s_level) l = 0;
        return;
    }
    bool battle = wide::battle();
    for (int id = 0; id < 13; id++) {
        u32 m = dqv::g_Party + dqv::PARTY_MEMBERS + id * dqv::MEMBER_SIZE;
        u8 level = mem::at<u8>(m + MEMBER_LEVEL);
        if (level > s_level[id] && s_level[id] != 0 && battle && heal_on_level) s_heal[id] = 60;
        s_level[id] = level;
        if (s_heal[id] > 0) {
            s_heal[id]--;
            u16 hp = mem::at<u16>(m + dqv::MEMBER_HP), mp = mem::at<u16>(m + dqv::MEMBER_HP + 4);
            u16 hp_max = mem::at<u16>(m + dqv::MEMBER_HP + 2), mp_max = mem::at<u16>(m + dqv::MEMBER_HP + 6);
            if (hp == 0) continue;  // (fallen: not raised)
            if (s_heal[id] == 59) rt_log("play: member %d reached level %d, healed", id, level);
            if (hp < hp_max) mem::at<u16>(m + dqv::MEMBER_HP) = hp_max;
            if (mp < mp_max) mem::at<u16>(m + dqv::MEMBER_HP + 4) = mp_max;
        }
    }
}

// ---- cheats (the app's Cheats page) ----
std::atomic<bool> inf_hp, inf_mp, inf_gold, weak_monsters, inf_tokens, always_flee, always_drop, always_join;
std::atomic<bool> always_first, through_walls;  // (tests in the game's source: PC_CheatOn)
std::atomic<int> g_action;  // a cheat action waiting for the game thread (CHEAT_*)
std::mutex g_name_lock;
std::string g_name;  // a new name for the hero, waiting ("" none)
constexpr s32 GOLD_MAX = 999999;
// BasePartyStatus::casinoCoin_ (its setter clamps to 9,999,999)
constexpr u32 PARTY_TOKENS = 0x24;
constexpr s32 TOKENS_MAX = 9999999;

// Cheats made as one changed instruction of the battle overlay (ov000), made
// while it is loaded (its neighbours checked: another overlay may be at that
// address) and undone when the cheat is turned off
struct CodePatch {
    u32 at;
    u16 before, original, after, patched;  // the halfwords at at - 2, at, at + 2; the replacement
    const std::atomic<bool>* on;
};
const CodePatch kPatches[] = {
    // BattleActorManager2::setEscape (0x02135b08): "everyone unable to act? then
    // escaped" made unconditional (event battles still refuse it first)
    {0x02135b68, 0x42be, 0xd103, 0x4824, 0x46c0, &always_flee},
    // MonsterStatus::getDropItem (0x021293f8): the monster's item, not the roll's result
    {0x021294a8, 0x1c25, 0x1c28, 0xbd38, 0x1c20, &always_drop},
    // the "a monster wants to join" check (0x021356f4): its roll's failure branch
    // skipped (the wagon, the story flag, room and the level still count)
    {0x02135786, 0x2800, 0xd002, 0xb001, 0x46c0, &always_join},
};
void apply_patches() {
    for (const CodePatch& p : kPatches) {
        if (mem::at<u16>(p.at - 2) != p.before || mem::at<u16>(p.at + 2) != p.after) continue;
        u16 now = mem::at<u16>(p.at), want = *p.on ? p.patched : p.original;
        if (now == want || (now != p.original && now != p.patched)) continue;
        mem::at<u16>(p.at) = want;
        mem::flush_code(p.at, p.at + 2);
        rt_log("cheat: %08x %s", p.at, *p.on ? "patched" : "restored");
    }
}

bool adventure_loaded() {
    return dqv::adventure_loaded();
}

// The party's members (the party list, as the game keeps it)
template <typename F>
void each_member(F f) {
    s32 count = mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT);
    count = std::max(0, std::min(count, 12));
    for (int i = 0; i < count; i++) {
        s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        u32 m = dqv::g_Party + dqv::PARTY_MEMBERS + id * dqv::MEMBER_SIZE;
        if (mem::at<u16>(m + dqv::MEMBER_RECORD) > 300) continue;
        f(m);
    }
}

// HP and MP to their maximums (fallen members stay down: their state is more than HP)
void refill(u32 m, bool hp, bool mp) {
    u16 h = mem::at<u16>(m + dqv::MEMBER_HP), h_max = mem::at<u16>(m + dqv::MEMBER_HP + 2);
    u16 p = mem::at<u16>(m + dqv::MEMBER_HP + 4), p_max = mem::at<u16>(m + dqv::MEMBER_HP + 6);
    if (h == 0) return;
    if (hp && h < h_max) mem::at<u16>(m + dqv::MEMBER_HP) = h_max;
    if (mp && p < p_max) mem::at<u16>(m + dqv::MEMBER_HP + 4) = p_max;
}

// The hero's name in its character record: 8 characters at most, ended by
// 0, the rest of the field the name entry's filler 'W', a 0 after it
void write_name(const std::string& name) {
    u32 at = dqv::PlayerRecords + 1 * dqv::RECORD_SIZE + dqv::RECORD_NAME;
    size_t n = std::min<size_t>(name.size(), 8);
    for (size_t k = 0; k < 9; k++)
        mem::at<u8>(at + k) = k < n ? static_cast<u8>(name[k]) : k == n || k == 8 ? 0 : 'W';
    rt_log("cheat: hero renamed %s", name.c_str());
}

void cheats() {
    if (!adventure_loaded()) return;
    each_member([](u32 m) { refill(m, inf_hp, inf_mp); });
    if (inf_gold && mem::at<s32>(dqv::g_Party + dqv::PARTY_GOLD) < GOLD_MAX)
        mem::at<s32>(dqv::g_Party + dqv::PARTY_GOLD) = GOLD_MAX;
    if (inf_tokens && mem::at<s32>(dqv::g_Party + PARTY_TOKENS) < TOKENS_MAX)
        mem::at<s32>(dqv::g_Party + PARTY_TOKENS) = TOKENS_MAX;
    apply_patches();
    if (weak_monsters && mem::at<u32>(dqv::g_Monsters) == game_vtable(dqv::MONSTERS_VTABLE)) {
        for (u32 k = 0; k < dqv::MONSTER_MAX; k++) {
            u32 m = dqv::MONSTER_SLOTS + k * dqv::MONSTER_SIZE;
            u32 species = mem::at<u32>(m + dqv::MONSTER_SPECIES);
            u16 hp = mem::at<u16>(m + dqv::MONSTER_HP), hp_max = mem::at<u16>(m + dqv::MONSTER_HP + 2);
            if (species && species <= dqv::MONSTER_NAMES_COUNT && hp_max && hp_max <= 60000 && hp > 1)
                mem::at<u16>(m + dqv::MONSTER_HP) = 1;
        }
    }
    int action = g_action.exchange(0);
    switch (action) {
        case CHEAT_HEAL:
            each_member([](u32 m) { refill(m, true, true); });
            party::post_result("The party's HP and MP are full");
            break;
        case CHEAT_NEXT_LEVEL:
            each_member([](u32 m) {
                s32 exp = mem::at<s32>(m + dqv::MEMBER_EXP), next = mem::at<s32>(m + dqv::MEMBER_NEXT_EXP);
                if (next > exp) mem::at<s32>(m + dqv::MEMBER_EXP) = next;
            });
            party::post_result("EXP at the next level: the party levels up after the next battle");
            break;
        case CHEAT_MORNING:
        case CHEAT_DAY:
        case CHEAT_EVENING:
        case CHEAT_NIGHT: {
            // as DqvStageFlags::setWorldTime (0x02031F3C) does: the world time (0..2099),
            // then its time zone (dq5ds_timezone.dat: morning to 179, day to 1079, evening
            // to 1259, night to 2099); a map shows it from its next load
            static const u16 times[] = {60, 600, 1100, 1400};
            static const char* names[] = {"morning", "day", "evening", "night"};
            int k = action - CHEAT_MORNING;
            mem::at<u16>(dqv::StageFlags + dqv::STAGE_WORLD_TIME) = times[k];
            mem::at<s32>(dqv::StageFlags + dqv::STAGE_TIME_ZONE) = k + 1;
            party::post_result(std::string("It is now ") + names[k] + " (from the next map)");
            break;
        }
        default: break;
    }
    std::string name;
    {
        std::lock_guard<std::mutex> l(g_name_lock);
        name.swap(g_name);
    }
    if (!name.empty()) {
        write_name(name);
        party::post_result("The hero is now " + name);
    }
}

void action(int what) { g_action = what; }

void set_cheats(int flags) {
    inf_hp = flags & CHEAT_INF_HP, inf_mp = flags & CHEAT_INF_MP, inf_gold = flags & CHEAT_INF_GOLD;
    weak_monsters = flags & CHEAT_WEAK, inf_tokens = flags & CHEAT_INF_TOKENS, always_flee = flags & CHEAT_FLEE;
    always_drop = flags & CHEAT_DROPS, always_join = flags & CHEAT_JOIN;
    always_first = flags & CHEAT_FIRST, through_walls = flags & CHEAT_WALLS;
}

void rename(const std::string& name) {
    std::lock_guard<std::mutex> l(g_name_lock);
    g_name = name;
}

std::string hero_name() {
    if (!hw::frames() || !adventure_loaded()) return "";
    std::string r;
    for (u32 k = 0; k < 8; k++) {
        char c = static_cast<char>(mem::at<u8>(dqv::PlayerRecords + 1 * dqv::RECORD_SIZE + dqv::RECORD_NAME + k));
        if (c < 32 || c >= 127) break;
        r += c;
    }
    return r;
}

void update() {
    heal_on_level_up();
    cheats();
    static s32 s_exp, s_gold;
    if (!wide::battle()) {
        s_exp = mem::at<s32>(dqv::g_Party + PARTY_BATTLE_EXP);
        s_gold = mem::at<s32>(dqv::g_Party + PARTY_BATTLE_GOLD);
        return;
    }
    scale(dqv::g_Party + PARTY_BATTLE_EXP, exp_mult, s_exp);
    scale(dqv::g_Party + PARTY_BATTLE_GOLD, gold_mult, s_gold);
}

}  // namespace play
