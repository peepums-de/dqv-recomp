// The battle's turn order bar, from the decompiled battle overlay (src/ov000/btl):
//  - the order is the round's own: BattleRound::initialize (ov000 0x0212D978)
//    fills battleRound_ once the commands are chosen, a BattleTurn for each
//    actor in the order BattleActorManager2::setActorOrder sorted them (by
//    agility). The turn running is BattleRound +0x200; the turns before it
//    have acted. When a turn ends the game takes the actor out of the turns
//    of those who died (func_ov000_0212DAAC); fallen and vanished ones are
//    left out here too. Before the commands are chosen the order of the
//    round to come is not known yet: the bar shows nothing then (the last
//    round's order would mislead: it is drawn anew each round).
//  - portraits: a party member's from its own field sprite
//    (data/chr/h%03d.pack, the number HaveStatusInfo::getIconIndex gives, as
//    TownPartyDraw loads it): the front view's first frame, head and
//    shoulders. A monster's from its battle drawing (BattleMonsterDraw2,
//    ov018): the first frame of its first animation put together from its
//    parts as DSSAObject::draw does (src/main/object/DSSAObject.cpp), with
//    the texture and palette the game put in VRAM. Nothing is shipped.
#include "rt.h"
#include "dqv_eur.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace turns {

std::atomic<bool> on{true};

namespace {


// btl::BattleRound (include/ov003/btl/BattleRound.hpp; DQV: 32 turns)
constexpr u32 BattleRound = 0x021478bc;  // battleRound_ (ov000 .bss)
constexpr u32 BR_CURRENT = 0x200, BR_COUNT = 0x208, BR_STEP = 0x214, BR_MAX = 32;
constexpr u32 TURN_SIZE = 0x10, TURN_ACTOR = 0x08;  // BattleTurn: its BattleActor2 (first word: the CharacterStatus)
enum { STEP_BEFORE = 0, STEP_TURNS = 1, STEP_AFTER = 2, STEP_OVER = 3 };
// btl::BattleActor2 (include/ov003/btl/BattleActor2.hpp): its UseActionParam, and the
// runner list (a DqvTaskList: index_ +8 the runner running, one per target) whose
// runners each hold the action's task list (index_: the task running)
constexpr u32 BA_SIZE = 0x1530, BA_PARAM = 0x008, BA_RUNNERS = 0x43c, BA_RUNNER0 = 0x43c + 0x90;
constexpr u32 RUNNER_SIZE = 0xfc, RUNNER_LIST = 0x08, LIST_INDEX = 0x08;
constexpr u32 UAP_TARGETS = 0x004, UAP_ACTION = 0x098, UAP_CURRENT_TARGET = 0x0b4;
enum { TASK_EXEC_MESSAGE = 2, TASK_RESULT = 4 };
// status::CharacterStatus: HaveStatusInfo at +8 (include/main/status/HaveStatusInfo.hpp)
constexpr u32 CS_INFO = 0x08;
constexpr u32 CS_DRAW = CS_INFO + 0x94;   // drawCtrlId_: the monster's BattleMonster
constexpr u32 CS_FLAG = CS_INFO + 0xac;   // flag_: 0x20 vanished (isDisappearFlag)
constexpr u32 CS_ICON = CS_INFO + 0xbc + 0x04;  // haveStatus_.iconIndex_ (HaveStatus::getIconIndex)
constexpr u32 MS_SORT = 0x50c;            // MonsterStatus::sortIndex_: its letter in the group (0 = A)
constexpr u32 HaveStatusInfo_getIconIndex = 0x0200e1d0;
// btl::BattleMonsterDraw2 (ov018 .bss; include/ov003/btl/BattleMonster.hpp)
constexpr u32 MonsterDraw = 0x021797d4, BM_SIZE = 0xf70;
constexpr u32 BM_DATA = 0xf14, BM_INDEX = 0xf1c;  // GameMonster's data (0: none), the monster's number
// DSSACharacter (include/main/object/DSSACharacter.hpp): 17 DSSAObjectWithCamera
constexpr u32 DC_ANIMS = 0x44, ANIM_SIZE = 0xa0, ANIM_COUNT = 17;
constexpr u32 DC_TEXTURE = 0xae4, DC_PALETTE = 0xae8;  // TextureObject*, CharacterPalette
constexpr u32 CP_ADDRESS = 0x408, CP_ENABLE = 0x410;    // its own palette in VRAM, used when enabled
constexpr u32 DO_DATA = 0x34;  // DSSAObject::data_: the animation's DSSA data
// TextureObject (include/main/dss/TextureObject.hpp)
constexpr u32 TO_FORMAT = 0x20, TO_SIZE_S = 0x24, TO_SIZE_T = 0x28, TO_TEX_ADDR = 0x48, TO_PLTT_ADDR = 0x4c;

struct Entry {
    std::string key;
    char kind;    // 'p' party, 'm' monster
    char letter;  // a monster's letter in its group ('A'...), 0: alone
    bool acting;
};

struct Portrait {
    int w = 0, h = 0;
    std::vector<u32> px;  // ARGB (Android colour ints)
};

std::mutex g_lock;
std::string g_rows;
std::map<std::string, Portrait> g_portraits;
std::map<int, Portrait> g_party_cache;  // by icon number, across battles
std::atomic<int> g_icons[13];           // each member record's sprite number (getIconIndex), 0: not known
int g_battle;                           // battles seen (monster portraits are per battle)
bool g_in_battle;
std::string g_last_log;



// A texel of a DS texture (format 1-4, 6, 7), colour 0 of the palette formats clear
u32 texel(int fmt, const u8* t, u32 tsize, const u8* pal, u32 psize, int w, int x, int y) {
    u32 i = static_cast<u32>(y * w + x);
    auto pc = [&](u32 c) { return 2 * c + 1 < psize ? static_cast<u16>(pal[2 * c] | pal[2 * c + 1] << 8) : 0; };
    switch (fmt) {
    case 1: {  // A3I5
        if (i >= tsize) return 0;
        u8 v = t[i];
        u32 a = (v >> 5) * 255 / 7;
        return a ? (argb555(pc(v & 31)) & 0xffffff) | a << 24 : 0;
    }
    case 2: case 3: case 4: {  // 4, 16, 256 colours
        int bits = fmt == 2 ? 2 : fmt == 3 ? 4 : 8;
        u32 bit = i * bits;
        if (bit / 8 >= tsize) return 0;
        u32 c = (t[bit / 8] >> (bit % 8)) & ((1u << bits) - 1);
        return c ? argb555(pc(c)) : 0;
    }
    case 6: {  // A5I3
        if (i >= tsize) return 0;
        u8 v = t[i];
        u32 a = (v >> 3) * 255 / 31;
        return a ? (argb555(pc(v & 7)) & 0xffffff) | a << 24 : 0;
    }
    case 7: {  // direct colour
        if (2 * i + 1 >= tsize) return 0;
        u16 v = static_cast<u16>(t[2 * i] | t[2 * i + 1] << 8);
        return (v & 0x8000) ? argb555(v) : 0;
    }
    }
    return 0;
}

void blend(u32& d, u32 s, u32 alpha) {  // s over d, s's alpha times alpha (0-255)
    u32 a = (s >> 24) * alpha / 255;
    if (!a) return;
    u32 da = d >> 24;
    u32 oa = a + da * (255 - a) / 255;
    if (!oa) return;
    u32 out = oa << 24;
    for (int sh = 0; sh < 24; sh += 8) {
        u32 sc = s >> sh & 255, dc = d >> sh & 255;
        out |= ((sc * a + dc * da * (255 - a) / 255) / oa) << sh;
    }
    d = out;
}

// The square around a picture's head (or the whole of a short one): side as
// wide as it is, from its top; taller than that by a quarter: its top part
Portrait crop(const std::vector<u32>& px, int w, int h, float tall) {
    int x0 = w, y0 = h, x1 = -1, y1 = -1;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (px[y * w + x] >> 24) x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y);
    Portrait p;
    if (x1 < 0) return p;
    int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
    int side = std::max(bw, std::min(bh, static_cast<int>(bw * tall + 0.5f)));
    int left = x0 + bw / 2 - side / 2;
    int top = bh > side ? y0 : y0 + bh / 2 - side / 2;
    p.w = p.h = side;
    p.px.assign(static_cast<size_t>(side) * side, 0);
    for (int y = 0; y < side; y++)
        for (int x = 0; x < side; x++) {
            int sx = left + x, sy = top + y;
            if (sx >= 0 && sy >= 0 && sx < w && sy < h) p.px[y * side + x] = px[sy * w + sx];
        }
    return p;
}

// A party member's face: its field sprite (h%03d.pack: TextureObjects for the
// four views, the front one third, frames side by side)
Portrait party_portrait(int icon) {
    auto it = g_party_cache.find(icon);
    if (it != g_party_cache.end()) return it->second;
    Portrait p;
    std::vector<u8> d;
    char path[64];
    snprintf(path, sizeof(path), "data/chr/h%03d.pack", icon);
    auto w32 = [&](u32 o) { return o + 4 <= d.size() ? *reinterpret_cast<const u32*>(&d[o]) : 0u; };
    if (!files::read_rom(path, d) || d.size() < 0x40) {
        rt_log("turns: %s not read", path);
    } else {
        u32 count = w32(0x10), base = w32(0x14);
        u32 to = base + w32(0x20 + 8 * (count >= 3 ? 2 : 0));
        int fmt = static_cast<int>(w32(to + 0x20));
        int tw = 8 << (w32(to + 0x24) & 7), th = 8 << (w32(to + 0x28) & 7);
        u32 tsize = w32(to + 0x30), toff = w32(to + 0x34), psize = w32(to + 0x38), poff = w32(to + 0x3c);
        if (to + toff + tsize > d.size() || to + poff + psize > d.size() || fmt < 1 || fmt > 7) {
            rt_log("turns: %s: front view not known (format %d)", path, fmt);
        } else {
            int fw = std::min(tw, th);  // the first frame, square
            std::vector<u32> px(static_cast<size_t>(fw) * th);
            for (int y = 0; y < th; y++)
                for (int x = 0; x < fw; x++)
                    px[y * fw + x] = texel(fmt, &d[to + toff], tsize, &d[to + poff], psize, tw, x, y);
            p = crop(px, fw, th, 1.0f);
            rt_log("turns: portrait of character %d from %s (%dx%d)", icon, path, p.w, p.h);
        }
    }
    g_party_cache[icon] = p;
    return p;
}

// A party member seen from behind, for the battlefield (HudView): its field
// sprite's first view (the back: the pack's views are back, right, front,
// left), the walk's frames side by side (32x32 each; the empty ones after
// them left out)
// `view`: 0 the back; -1 turned up and to the left (the battlefield's
// arrangement at the bottom right). A party member's pack has eight views,
// clockwise from the back (7: up and to the left); the others have four
// (back, right, front, left), and show their back.
std::map<int, Portrait> g_back_cache;
Portrait party_back(int icon, int view = 0) {
    auto it = g_back_cache.find(icon | (view & 0xff) << 16);
    if (it != g_back_cache.end()) return it->second;
    Portrait p;
    std::vector<u8> d;
    char path[64];
    snprintf(path, sizeof(path), "data/chr/h%03d.pack", icon);
    auto w32 = [&](u32 o) { return o + 4 <= d.size() ? *reinterpret_cast<const u32*>(&d[o]) : 0u; };
    const int key = icon | (view & 0xff) << 16;
    if (files::read_rom(path, d) && d.size() >= 0x40 && w32(0x10) >= 1) {
        if (view < 0) view = w32(0x10) >= 8 ? 7 : 0;
        if (static_cast<int>(w32(0x10)) <= view) view = 0;
        u32 to = w32(0x14) + w32(0x20 + 8 * view);
        int fmt = static_cast<int>(w32(to + 0x20));
        int tw = 8 << (w32(to + 0x24) & 7), th = 8 << (w32(to + 0x28) & 7);
        u32 tsize = w32(to + 0x30), toff = w32(to + 0x34), psize = w32(to + 0x38), poff = w32(to + 0x3c);
        if (to + toff + tsize <= d.size() && to + poff + psize <= d.size() && fmt >= 1 && fmt <= 7 && tw >= th) {
            int frames = 0;
            std::vector<u32> px(static_cast<size_t>(tw) * th);
            for (int f = 0; f < tw / th; f++) {
                bool any = false;
                for (int y = 0; y < th; y++)
                    for (int x = 0; x < th; x++) {
                        u32 c = texel(fmt, &d[to + toff], tsize, &d[to + poff], psize, tw, f * th + x, y);
                        px[y * tw + frames * th + x] = c;
                        any |= (c >> 24) != 0;
                    }
                if (any) frames++;
            }
            if (frames > 0) {
                p.w = frames * th;
                p.h = th;
                p.px.resize(static_cast<size_t>(p.w) * th);
                for (int y = 0; y < th; y++)
                    std::copy(&px[y * tw], &px[y * tw] + p.w, &p.px[y * p.w]);
            }
            rt_log("turns: view %d of character %d from %s: %d frames", view, icon, path, frames);
        }
    }
    g_back_cache[key] = p;
    return p;
}

// A monster's picture: the first frame of its first animation, as
// DSSAObject::draw puts the parts together (each a quad of its cell, placed
// at its position, turned and scaled about the cell's origin; drawn by
// priority), from the texture and palette in VRAM
Portrait monster_portrait(u32 bm) {
    Portrait p;
    u32 anim = 0, data = 0;
    for (u32 k = 0; k < ANIM_COUNT && !data; k++) {
        anim = bm + DC_ANIMS + k * ANIM_SIZE;
        data = mem::at<u32>(anim + DO_DATA);
    }
    u32 tex = mem::at<u32>(bm + DC_TEXTURE);
    if (!mem::in_main(data, 0x40) || !mem::in_main(tex, 0x50)) return p;
    s32 cells = mem::at<s32>(data + 0x10), frames = mem::at<s32>(data + 0x14);
    if (cells <= 0 || cells > 256 || frames <= 0) return p;
    u32 cell0 = data + 0x20;                     // BasicInfo: type, area (top left bottom right), origin (y x)
    u32 offsets = cell0 + cells * 0x10 + 8;      // after the bounding box
    u32 frame = data + mem::at<u32>(offsets);    // frame 0
    if (!mem::in_main(frame, 0x10)) return p;
    s32 usable = mem::at<s32>(frame + 8);
    if (usable <= 1 || usable > 128 || !mem::in_main(frame + 0x10, usable * 0x10)) return p;
    int fmt = static_cast<int>(mem::at<u32>(tex + TO_FORMAT));
    int tw = 8 << (mem::at<u32>(tex + TO_SIZE_S) & 7), th = 8 << (mem::at<u32>(tex + TO_SIZE_T) & 7);
    u32 taddr = mem::at<u32>(tex + TO_TEX_ADDR), paddr = mem::at<u32>(tex + TO_PLTT_ADDR);
    if (mem::at<u32>(bm + DC_PALETTE + CP_ENABLE)) paddr = mem::at<u32>(bm + DC_PALETTE + CP_ADDRESS);
    static u8 s_tex[0x80000], s_pal[0x20000];
    hw::Gx3dState st;
    hw::gx3d_state(st, s_tex, s_pal);
    if (taddr >= sizeof(s_tex) || paddr >= sizeof(s_pal)) return p;
    const u8* t = s_tex + taddr;
    const u8* pal = s_pal + paddr;
    u32 tsize = sizeof(s_tex) - taddr, psize = sizeof(s_pal) - paddr;

    struct Part { int prio, order, cell, flag, x, y; float sx, sy, ang; int trans; };
    std::vector<Part> parts;
    for (s32 i = 1; i < usable; i++) {
        u32 a = frame + 0x10 + i * 0x10;  // DSSAParts
        Part q;
        q.cell = mem::at<u8>(a), q.flag = mem::at<u8>(a + 1);
        q.x = mem::at<s16>(a + 4), q.y = mem::at<s16>(a + 6);
        q.sx = mem::at<u16>(a + 8) / 4096.0f, q.sy = mem::at<u16>(a + 10) / 4096.0f;
        q.ang = mem::at<s16>(a + 12) / 4096.0f;  // radians (the draw turns it into a 16-bit angle)
        q.trans = mem::at<s8>(a + 14);
        q.prio = std::max(0, std::min(63, static_cast<int>(mem::at<s8>(a + 15))));
        q.order = -i;
        // null points (type 2), unseen parts, the second texture's (alpha) parts: not drawn here
        if ((q.flag & 0xf) == 2 || q.trans <= 0 || (q.flag & 0x40) || q.cell >= cells) continue;
        parts.push_back(q);
    }
    std::sort(parts.begin(), parts.end(),
              [](const Part& a, const Part& b) { return a.prio != b.prio ? a.prio < b.prio : a.order < b.order; });
    constexpr int W = 320, H = 320, CX = 160, CY = 200;  // the root at (CX, CY)
    std::vector<u32> px(W * H, 0);
    for (const Part& q : parts) {
        u32 c = cell0 + q.cell * 0x10;
        int top = mem::at<s16>(c + 4), left = mem::at<s16>(c + 6), bottom = mem::at<s16>(c + 8),
            right = mem::at<s16>(c + 10), oy = mem::at<s16>(c + 12), ox = mem::at<s16>(c + 14);
        float w = static_cast<float>(right - left + 1), h = static_cast<float>(bottom - top + 1);
        if (w <= 0 || h <= 0 || q.sx == 0 || q.sy == 0) continue;
        int L = left, R = right, T = top, B = bottom;  // DQV: a flipped edge one texel in
        if (q.flag & 0x10) L = right - 1, R = left;
        if (q.flag & 0x20) T = bottom - 1, B = top;
        float ca = std::cos(q.ang), sa = std::sin(q.ang);
        // the quad's corners on the canvas (y up while turning, as the DS's matrices)
        float bx0 = 1e9f, by0 = 1e9f, bx1 = -1e9f, by1 = -1e9f;
        for (int k = 0; k < 4; k++) {
            float u = static_cast<float>(k & 1), v = static_cast<float>(k >> 1);
            float x = u * w - ox, y = -v * h + oy;
            x *= q.sx, y *= q.sy;
            float rx = ca * x - sa * y + ox, ry = sa * x + ca * y - oy;
            float X = CX + rx + (q.x - w / 2), Y = CY - ry + (q.y - h / 2);
            bx0 = std::min(bx0, X), by0 = std::min(by0, Y), bx1 = std::max(bx1, X), by1 = std::max(by1, Y);
        }
        int xa = std::max(0, static_cast<int>(bx0) - 1), xb = std::min(W - 1, static_cast<int>(bx1) + 1);
        int ya = std::max(0, static_cast<int>(by0) - 1), yb = std::min(H - 1, static_cast<int>(by1) + 1);
        u32 alpha = static_cast<u32>(std::min(31, q.trans)) * 255 / 31;
        for (int Y = ya; Y <= yb; Y++)
            for (int X = xa; X <= xb; X++) {
                float px0 = X + 0.5f - CX - (q.x - w / 2), py0 = -(Y + 0.5f - CY - (q.y - h / 2));
                float qx = px0 - ox, qy = py0 + oy;
                float rx = (ca * qx + sa * qy) / q.sx, ry = (-sa * qx + ca * qy) / q.sy;
                float u = (rx + ox) / w, v = -(ry - oy) / h;
                if (u < 0 || u >= 1 || v < 0 || v >= 1) continue;
                int tu = static_cast<int>(L + (R - L) * u), tv = static_cast<int>(T + (B - T) * v);
                if (tu < 0 || tv < 0 || tu >= tw || tv >= th) continue;
                u32 s = texel(fmt, t, tsize, pal, psize, tw, tu, tv);
                if (s >> 24) blend(px[Y * W + X], s, alpha);
            }
    }
    p = crop(px, W, H, 1.25f);
    rt_log("turns: portrait of monster %d (texture %dx%d format %d at %x, palette %x, %d parts): %dx%d",
           mem::at<s32>(bm + BM_INDEX), tw, th, fmt, taddr, paddr, static_cast<int>(parts.size()), p.w, p.h);
    return p;
}

bool battle_loaded() {
    return wide::part() == dqv::PART_BATTLE && mem::at<u32>(dqv::BattleOverlay) == dqv::BATTLE_OVERLAY_CODE0;
}

// The party on the battlefield (HudView): "pm\tkey\thp\tacting" for each
// member of the walking party (the party list's first four), in order
std::string g_party_rows;

void publish(const std::vector<Entry>& order) {
    std::string r = g_party_rows;
    for (const Entry& e : order) {
        r += "turn\t" + e.key + "\t" + e.kind + "\t" + (e.letter ? std::string(1, e.letter) : std::string()) + "\t" +
             (e.acting ? "1" : "0") + "\n";
    }
    std::lock_guard<std::mutex> l(g_lock);
    g_rows = r;
}

}  // namespace

// HaveStatusInfo::getIconIndex has its own cases (the hero's sprite by the
// story, Harry's by an item he wears, two more members by their own
// functions): asked where game code may be called, kept for the battles
void note_icons() {
    if (hw::frames() % 30 != 0 || battle_loaded()) return;
    // the members in the party's list (the wagon's too: 10 ids, -1 none)
    const u32 party0 = dqv::g_Party + dqv::PARTY_MEMBERS;
    s32 count = std::max(0, std::min(10, mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT)));
    for (s32 i = 0; i < count; i++) {
        s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        u32 m = party0 + id * dqv::MEMBER_SIZE;
        if (mem::at<u16>(m + dqv::MEMBER_RECORD) > 300) continue;  // (as the panel skips it)
        g_icons[id] = static_cast<int>(game_call_thumb(HaveStatusInfo_getIconIndex, m + CS_INFO) & 0xffff);
    }
}

void update() {
    bool battle = battle_loaded();
    if (battle && !g_in_battle) g_battle++;
    if (!battle && g_in_battle) {
        std::lock_guard<std::mutex> l(g_lock);
        g_portraits.clear();
    }
    g_in_battle = battle;
    std::vector<Entry> order;
    s32 step = battle ? mem::at<s32>(BattleRound + BR_STEP) : STEP_OVER;
    s32 count = battle ? mem::at<s32>(BattleRound + BR_COUNT) : 0;
    s32 cur = battle ? mem::at<s32>(BattleRound + BR_CURRENT) : 0;
    g_party_rows.clear();
    if (battle) {
        // the turn running: its CharacterStatus, the action's task at the current
        // target (BattleActor2's runner list: 0 before, 1 the action, 2 its
        // execute animation and effect, 3 a critical hit, 4 the result at the
        // target, 5 after), the action and that target
        u32 acting = 0, target = 0;
        s32 task = -1, action = -1;
        if (step == STEP_TURNS && cur >= 0 && cur < count && count <= static_cast<s32>(BR_MAX)) {
            u32 actor = mem::at<u32>(BattleRound + cur * TURN_SIZE + TURN_ACTOR);
            if (mem::in_main(actor, BA_SIZE)) {
                acting = mem::at<u32>(actor);
                s32 runner = mem::at<s32>(actor + BA_RUNNERS + LIST_INDEX);
                if (runner >= 0 && runner < 16) task = mem::at<s32>(actor + BA_RUNNER0 + runner * RUNNER_SIZE + RUNNER_LIST + LIST_INDEX);
                action = mem::at<s32>(actor + BA_PARAM + UAP_ACTION);
                s32 t = mem::at<s32>(actor + BA_PARAM + UAP_CURRENT_TARGET);
                if (t >= 0 && t < 18) target = mem::at<u32>(actor + BA_PARAM + UAP_TARGETS + 4 * t);
            }
            static s32 s_last_action = -2, s_last_task = -2;
            if (action != s_last_action || task != s_last_task) {
                s_last_action = action, s_last_task = task;
                rt_log("turns: acting %x action %d task %d target %x", acting, action, task, target);
            }
        }
        const u32 first = dqv::g_Party + dqv::PARTY_MEMBERS;
        s32 n = std::max(0, std::min(4, mem::at<s32>(dqv::g_Party + dqv::PARTY_COUNT)));
        for (s32 i = 0; i < n; i++) {
            s32 id = mem::at<s32>(dqv::g_Party + dqv::PARTY_LIST + 4 * i);
            if (id < 0 || id > 12) continue;
            u32 m = first + id * dqv::MEMBER_SIZE;
            int icon = g_icons[id];
            if (icon <= 0) icon = mem::at<u16>(m + CS_ICON);
            std::string key = "b" + std::to_string(icon);
            if (!g_portraits.count(key)) {
                Portrait p = party_back(icon), side = party_back(icon, -1);
                std::lock_guard<std::mutex> l(g_lock);
                g_portraits[key] = p;
                g_portraits["s" + std::to_string(icon)] = side;  // (the same row's, turned up and to the left)
            }
            // pm, key, hp, acting, its action's task (-1: not acting), the action, hit
            // (the target of someone else's action at its result)
            bool me = m == acting;
            g_party_rows += "pm\t" + key + "\t" + std::to_string(mem::at<u16>(m + dqv::MEMBER_HP)) + "\t" +
                            (me ? "1" : "0") + "\t" + std::to_string(me ? task : -1) + "\t" +
                            std::to_string(me ? action : -1) + "\t" +
                            (!me && m == target && task == TASK_RESULT ? "1" : "0") + "\n";
        }
    }
    // (after the turns, or when the battle ended in the middle of them, the
    // turn counter stays where it was: those left did not act)
    if (!on || step < STEP_BEFORE || step > STEP_TURNS || count <= 0 || count > static_cast<s32>(BR_MAX)) {
        publish(order);
        return;
    }
    const u32 party0 = dqv::g_Party + dqv::PARTY_MEMBERS;
    std::string log;
    for (s32 i = std::max(0, step == STEP_BEFORE ? 0 : cur); i < count; i++) {
        u32 actor = mem::at<u32>(BattleRound + i * TURN_SIZE + TURN_ACTOR);
        if (!mem::in_main(actor)) continue;  // fallen: the game took it out
        u32 chara = mem::at<u32>(actor);
        if (!mem::in_main(chara, 0x524)) continue;
        if (mem::at<u16>(chara + dqv::MEMBER_HP) == 0 || (mem::at<u32>(chara + CS_FLAG) & 0x20)) continue;
        Entry e;
        e.acting = step == STEP_TURNS && i == cur;
        e.letter = 0;
        std::string pkey;
        if (chara >= party0 && chara < party0 + 13 * dqv::MEMBER_SIZE && (chara - party0) % dqv::MEMBER_SIZE == 0) {
            int icon = g_icons[(chara - party0) / dqv::MEMBER_SIZE];
            if (icon <= 0) icon = mem::at<u16>(chara + CS_ICON);  // (not seen outside a battle yet)
            e.kind = 'p';
            e.key = "p" + std::to_string(icon);
            if (!g_portraits.count(e.key)) {
                Portrait p = party_portrait(icon);
                std::lock_guard<std::mutex> l(g_lock);
                g_portraits[e.key] = p;
            }
        } else if (chara >= dqv::MONSTER_SLOTS && chara < dqv::MONSTER_SLOTS + dqv::MONSTER_MAX * dqv::MONSTER_SIZE) {
            s32 draw = mem::at<s32>(chara + CS_DRAW);
            if (draw < 0 || draw >= 12) continue;
            u32 bm = MonsterDraw + draw * BM_SIZE;
            if (!mem::at<u32>(bm + BM_DATA)) continue;  // its drawing is gone (fled)
            s32 kind = mem::at<s32>(bm + BM_INDEX);
            e.kind = 'm';
            e.key = "m" + std::to_string(g_battle) + "." + std::to_string(kind);
            // the letter the game names it by ("Dirty rat C"): counted over the
            // monsters of its kind, whatever their group (MonsterParty::isSortIndex);
            // none for one alone ("The dirty rat")
            bool several = false;
            for (u32 k = 0; k < dqv::MONSTER_MAX; k++) {
                u32 m = dqv::MONSTER_SLOTS + k * dqv::MONSTER_SIZE;
                s32 d = mem::at<s32>(m + CS_DRAW);
                // (a record of a battle before can still point at this drawing)
                if (m == chara || d == draw || d < 0 || d >= 12) continue;
                u32 ob = MonsterDraw + d * BM_SIZE;
                if (mem::at<u32>(ob + BM_DATA) && mem::at<s32>(ob + BM_INDEX) == kind) several = true;
            }
            s32 sort = mem::at<s32>(chara + MS_SORT);
            if (several && sort >= 0 && sort < 26) e.letter = static_cast<char>('A' + sort);
            if (!g_portraits.count(e.key)) {
                Portrait p = monster_portrait(bm);
                std::lock_guard<std::mutex> l(g_lock);
                g_portraits[e.key] = p;
            }
        } else {
            continue;
        }
        log += " " + e.key + (e.letter ? std::string(1, e.letter) : std::string()) + (e.acting ? "*" : "");
        order.push_back(e);
    }
    publish(order);
    log = "step " + std::to_string(step) + " turn " + std::to_string(cur) + "/" + std::to_string(count) + ":" + log;
    if (log != g_last_log) {
        g_last_log = log;
        rt_log("turns: %s", log.c_str());
    }
}

std::string rows() {
    std::lock_guard<std::mutex> l(g_lock);
    return g_rows;
}

bool portrait(const std::string& key, std::vector<u32>& px, int& w, int& h) {
    std::lock_guard<std::mutex> l(g_lock);
    auto it = g_portraits.find(key);
    if (it == g_portraits.end() || it->second.px.empty()) return false;
    px = it->second.px;
    w = it->second.w, h = it->second.h;
    return true;
}

}  // namespace turns
