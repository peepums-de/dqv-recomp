// The names of the 3D textures the game draws with, read from its loaded
// models: each NitroSystem model set (an MDL0 block in main RAM) lists its
// textures by name, each with the materials that use it, and a bound
// material holds the very texture parameter (TEXIMAGE_PARAM, with its VRAM
// address) and palette base the game then sends. So a batch's texture
// parameter gives its texture's name: "outwt1" is a town's water, "wtkira1"
// its sparkles. Found 2026-10-27 from a RAM dump (scratch/water/mdl0.py is
// the same parser in Python).
#include "texnames.h"
#include "rt.h"

#include <cstring>
#include <string>
#include <unordered_map>

namespace texnames {

namespace {
struct Entry {
    char name[17];
    char model[17];
    Kind kind;
};
std::unordered_map<u64, Entry> g_names;  // (texparam, palette base) -> its texture
unsigned g_scans;

u64 key(u32 texparam, u32 pltt) { return static_cast<u64>(texparam) | static_cast<u64>(pltt & 0x1FFF) << 32; }

bool in_ram(u32 a, u32 n) { return a >= mem::MAIN && a + n <= mem::MAIN + mem::MAIN_SIZE && a + n >= a; }
u8 r8(u32 a) { return mem::at<u8>(a); }
u16 r16(u32 a) { return static_cast<u16>(r8(a) | r8(a + 1) << 8); }
u32 r32(u32 a) { return r16(a) | static_cast<u32>(r16(a + 2)) << 16; }

// A NitroSystem dictionary (NNSG3dResDict) at d: its entries' data and names
struct Dict {
    u32 entries = 0, unit = 0, names = 0;
    int n = 0;
    bool read(u32 d) {
        if (!in_ram(d, 8) || r8(d) != 0) return false;
        n = r8(d + 1);
        if (n == 0 || n > 128) return false;
        entries = d + r16(d + 6);
        if (!in_ram(entries, 4)) return false;
        unit = r16(entries);
        names = entries + r16(entries + 2);
        return unit > 0 && unit <= 64 && in_ram(entries + 4, unit * n) && in_ram(names, 16u * n);
    }
    u32 data(int i) const { return entries + 4 + unit * i; }
    void name(int i, char* out) const {
        memcpy(out, mem::ptr(names + 16u * i), 16);
        out[16] = 0;
    }
};

Kind classify(const char* tex, const char* model) {
    if (strstr(tex, "kira") || strstr(model, "wtkr")) return WATER_SPARKLE;
    // what lies under or around the water, with "wt" or "mizu" in its name too: a pool's
    // floor (yuka: dgwtyk1, mizuyk2; not outwt1ff2yki, a water surface), its banks (dgwtht1),
    // its rim (fuchi: mizufuti), walls (mizubawl; the snow lodge's ice, mcinwtwl01).
    // The water itself is a see-through sheet over them (issue 13:
    // the Waterfall Cave's deep pools and its shallow floor were all one water)
    if (strstr(tex, "wtyk") || strstr(tex, "mizuyk") || strstr(tex, "wtht") || strstr(tex, "mizufuti") || strstr(tex, "wtwl") || strstr(tex, "mizubawl"))
        return OTHER;
    if (strstr(tex, "wt") || strstr(model, "wt") || strstr(tex, "mizu")) return WATER;  // (mizu: water)
    if (strstr(tex, "hsi") || strstr(tex, "hasi") || strstr(model, "hasi")) return BRIDGE;  // (hashi)
    return OTHER;
}

// One model set: each model's textures, through their materials
void read_mdl0(u32 blk) {
    Dict models;
    if (!models.read(blk + 8)) return;
    for (int mi = 0; mi < models.n; mi++) {
        u32 mdl = blk + r32(models.data(mi));
        if (!in_ram(mdl, 0x20)) continue;
        char model[17];
        models.name(mi, model);
        u32 mat = mdl + r32(mdl + 8);
        Dict mats, texs;
        if (!in_ram(mat, 4) || !mats.read(mat + 4) || !texs.read(mat + r16(mat))) continue;
        for (int ti = 0; ti < texs.n; ti++) {
            u32 v = r32(texs.data(ti)), list = mat + (v & 0xFFFF), count = (v >> 16) & 0xFF;
            if (!in_ram(list, count)) continue;
            Entry e;
            texs.name(ti, e.name);
            memcpy(e.model, model, sizeof(model));
            e.kind = classify(e.name, model);
            for (u32 k = 0; k < count; k++) {
                int idx = r8(list + k);
                if (idx >= mats.n) continue;
                u32 md = mat + r32(mats.data(idx));
                if (!in_ram(md, 0x24)) continue;
                u32 tp = r32(md + 0x14), pltt = r16(md + 0x1C);
                if ((tp & 0xFFFF) == 0 && ((tp >> 26) & 7) == 0) continue;  // not bound
                auto it = g_names.find(key(tp, pltt));
                // two names for one texture: an older model set left in memory; the
                // water kinds win (logged: a stale one shows here)
                if (it != g_names.end() && strcmp(it->second.name, e.name) != 0) {
                    if (it->second.kind != OTHER && e.kind == OTHER) continue;
                    rt_log("texnames: %08x/%x is %s (%s) and %s (%s)", tp, pltt, it->second.name, it->second.model, e.name, model);
                }
                g_names[key(tp, pltt)] = e;
            }
        }
    }
}
}  // namespace

void rescan() {
    g_names.clear();
    g_scans++;
    const u8* base = mem::ptr(mem::MAIN);
    size_t models = 0;
    for (u32 o = 0; o + 4 <= mem::MAIN_SIZE; o += 4)
        if (base[o] == 'M' && base[o + 1] == 'D' && base[o + 2] == 'L' && base[o + 3] == '0') {
            read_mdl0(mem::MAIN + o);
            models++;
        }
    size_t water = 0;
    for (auto& kv : g_names) water += kv.second.kind != OTHER;
    rt_log("texnames: scan %u: %zu model sets, %zu textures, %zu water", g_scans, models, g_names.size(), water);
}

Kind kind(u32 texparam, u32 pltt) {
    auto it = g_names.find(key(texparam, pltt));
    return it == g_names.end() ? UNKNOWN : it->second.kind;
}

const char* name(u32 texparam, u32 pltt) {
    auto it = g_names.find(key(texparam, pltt));
    return it == g_names.end() ? "" : it->second.name;
}

const char* model(u32 texparam, u32 pltt) {
    auto it = g_names.find(key(texparam, pltt));
    return it == g_names.end() ? "" : it->second.model;
}

}  // namespace texnames
