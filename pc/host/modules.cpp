// PC host: the game's modules in RAM as the DS's loader and the SDK's
// startup code leave them (docs/PC.md, "Globals at retail addresses"):
// the ARM9 image from the ROM (decompressed, its autoloads in the TCMs, its
// .bss cleared), the system area the boot leaves, then each module's
// globals' initial values over their retail addresses and its static
// constructors.
#include "pc_host.h"
#include "pc_modules.h"

#include <cstdio>
#include <cstring>
#include <vector>

extern "C" void MIi_UncompressBackward(void* bottom);

namespace pcmod {
namespace {

struct ModuleParams {  // the SDK's, in the ARM9 image
    u32 autoload_list_start, autoload_list_end, autoload_start;
    u32 static_bss_start, static_bss_end, compressed_static_end;
    u32 sdk_version, nitro_code_be, nitro_code_le;
};

const PcModuleTable* find(const char* name) {
    for (const PcModuleTable* m = g_PcModules; m->name; m++)
        if (strcmp(m->name, name) == 0) return m;
    return nullptr;
}

void start_module(const PcModuleTable* m) {
    if (!m) return;
    u32 np = 0;
    for (const PcPatch* p = m->patches; p->addr; p++)
        if (p->func) {
            pcmem::at<u32>(p->addr) = static_cast<u32>(reinterpret_cast<uintptr_t>(p->func));
            np++;
        }
    for (unsigned char* const* g = m->guards; *g; g++) **g = 0;
    u32 n = 0;
    for (const PcGlobal* g = m->globals; g->size; g++) {
        if (g->init) memcpy(pcmem::ptr(g->addr), g->init, g->size);
        n++;
    }
    u32 c = 0;
    for (void (*const* f)() = m->ctors; *f; f++, c++) (*f)();
    pc_log("module %s: %u globals, %u constructors, %u code pointers", m->name, n, c, np);
}

}  // namespace

bool boot(std::string& error) {
    const u8* rom = pcrom::data();
    u32 a9off = *reinterpret_cast<const u32*>(rom + 0x20);
    u32 a9ram = *reinterpret_cast<const u32*>(rom + 0x28);
    u32 a9size = *reinterpret_cast<const u32*>(rom + 0x2C);
    if (a9ram != pcmem::MAIN || a9size > 0x200000) {
        error = "unexpected ARM9 image in the ROM header";
        return false;
    }
    pcrom::read(a9off, pcmem::ptr(a9ram), a9size);

    // the SDK's module parameters (the NITRO code magic ends them)
    ModuleParams* mp = nullptr;
    for (u32 off = 0; off + sizeof(ModuleParams) <= a9size; off += 4) {
        const u32* w = reinterpret_cast<const u32*>(pcmem::ptr(a9ram + off));
        if (w[7] == 0xDEC00621 && w[8] == 0x2106C0DE) {
            mp = reinterpret_cast<ModuleParams*>(pcmem::ptr(a9ram + off));
            break;
        }
    }
    if (!mp) {
        error = "no module parameters in the ARM9 image";
        return false;
    }
    if (mp->compressed_static_end) {
        MIi_UncompressBackward(pcmem::ptr(mp->compressed_static_end));
        mp->compressed_static_end = 0;
    }
    // autoloads (ITCM, DTCM): {destination, size, bss size}, their data from autoload_start
    u32 src = mp->autoload_start;
    for (u32 e = mp->autoload_list_start; e < mp->autoload_list_end; e += 12) {
        u32 dst = pcmem::at<u32>(e), size = pcmem::at<u32>(e + 4), bss = pcmem::at<u32>(e + 8);
        memmove(pcmem::ptr(dst), pcmem::ptr(src), size);
        memset(pcmem::ptr(dst + size), 0, bss);
        src += size;
    }
    memset(pcmem::ptr(mp->static_bss_start), 0, mp->static_bss_end - mp->static_bss_start);

    // the system area as the BIOS and the ARM7 leave it
    u8* sys = pcmem::ptr(0x027FF000);
    memset(sys, 0, 0x1000);
    memcpy(pcmem::ptr(0x027FFE00), rom, 0x170);                 // the ROM header
    const u32 chip_id = 0x00007FC2;                               // a 128 MB mask ROM
    pcmem::at<u32>(0x027FF800) = chip_id;
    pcmem::at<u32>(0x027FF804) = chip_id;
    pcmem::at<u32>(0x027FFC00) = chip_id;
    pcmem::at<u32>(0x027FFC04) = chip_id;
    pcmem::at<u16>(0x027FFC40) = 1;                               // booted from the card
    pcmem::at<u32>(0x027FFFB0) = 0xFFFFFFFF;                     // free lock IDs
    pcmem::at<u32>(0x027FFFB4) = 0xFFFFFFFF;
    // the firmware's user settings (0x027FFC80): English, a name
    u8* user = pcmem::ptr(0x027FFC80);
    user[0x00] = 5;                                               // version
    const char16_t name[] = u"PC";
    memcpy(user + 0x06, name, 4);
    user[0x1A] = 2;                                               // name length
    pcmem::at<u16>(0x027FFC80 + 0x64) = 1;                        // language: English

    start_module(find("itcm"));
    start_module(find("dtcm"));
    start_module(find("main"));
    return true;
}

}  // namespace pcmod

// The overlays in RAM now (one started takes the place of those it overlaps)
static std::vector<const PcModuleTable*> g_loaded;

extern "C" void PC_OverlayStart(pc_u32 target, pc_u32 id) {
    if (target != 0) return;
    char name[8];
    snprintf(name, sizeof(name), "ov%03u", id);
    const PcModuleTable* m = pcmod::find(name);
    if (!m) return;
    for (size_t i = 0; i < g_loaded.size();) {
        if (g_loaded[i]->start < m->end && m->start < g_loaded[i]->end) g_loaded.erase(g_loaded.begin() + i);
        else i++;
    }
    g_loaded.push_back(m);
    pcmod::start_module(m);
}

extern "C" int PC_OverlayLoaded(pc_u32 id) {
    char name[8];
    snprintf(name, sizeof(name), "ov%03u", id);
    for (const PcModuleTable* m : g_loaded)
        if (strcmp(m->name, name) == 0) return 1;
    return 0;
}
