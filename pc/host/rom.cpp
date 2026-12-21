// PC host: the owner's ROM file, mapped read-only; the game's FS reads it
// through PC_CardReadRom as the DS reads the card.
#include "pc_host.h"
#include "pc_plat.h"

#include <cstring>

namespace pcrom {
namespace {
const u8* g_rom;
u32 g_size;
std::wstring g_path;

u32 rd32(u32 off) { return off + 4 <= g_size ? *reinterpret_cast<const u32*>(g_rom + off) : 0; }
u16 rd16(u32 off) { return off + 2 <= g_size ? *reinterpret_cast<const u16*>(g_rom + off) : 0; }
bool same_name(const char* a, const char* b, u32 n) {  // ASCII, case ignored
    for (u32 i = 0; i < n; i++) {
        char x = a[i], y = b[i];
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return false;
    }
    return true;
}
}  // namespace

const std::wstring& path() { return g_path; }

bool open(const std::wstring& path, std::string& error) {
    g_path = path;
    g_rom = pcplat::map_file(path, g_size);
    if (!g_rom) {
        error = "cannot open or map the ROM file";
        return false;
    }
    return true;
}

const u8* data() { return g_rom; }

bool read(u32 offset, void* dst, u32 len) {
    u8* d = static_cast<u8*>(dst);
    if (offset >= g_size) {
        memset(d, 0xFF, len);
        return false;
    }
    u32 n = len;
    if (offset + n > g_size || offset + n < offset) n = g_size - offset;
    memcpy(d, g_rom + offset, n);
    if (n < len) memset(d + n, 0xFF, len - n);
    return n == len;
}

bool file_range(u32 id, u32& start, u32& end) {
    u32 fat = rd32(0x48), fat_size = rd32(0x4C);
    if (id * 8 + 8 > fat_size) return false;
    start = rd32(fat + id * 8);
    end = rd32(fat + id * 8 + 4);
    return end >= start && end <= g_size;
}

// The file system's name table: directory entries from 0xF000
bool file(const std::string& path, std::vector<u8>& out) {
    u32 fnt = rd32(0x40);
    u32 dir = 0xF000;
    size_t pos = 0;
    while (pos <= path.size()) {
        size_t slash = path.find('/', pos);
        std::string part = path.substr(pos, slash == std::string::npos ? std::string::npos : slash - pos);
        bool last = slash == std::string::npos;
        u32 entry = fnt + (dir & 0xFFF) * 8;
        u32 sub = fnt + rd32(entry);
        u32 id = rd16(entry + 4);
        bool found = false;
        for (;;) {
            u8 len = sub < g_size ? g_rom[sub] : 0;
            if (len == 0) break;
            bool is_dir = len & 0x80;
            u32 n = len & 0x7F;
            std::string name(reinterpret_cast<const char*>(g_rom + sub + 1), n);
            // (the DS ignores case, and so do the runtime's paths: "data/chr/" is the
            // ROM's "data/CHR/")
            if (name.size() == part.size() && same_name(name.c_str(), part.c_str(), n)) {
                if (last && !is_dir) {
                    u32 s, e;
                    if (!file_range(id, s, e)) return false;
                    out.assign(g_rom + s, g_rom + e);
                    return true;
                }
                if (!last && is_dir) {
                    dir = rd16(sub + 1 + n);
                    found = true;
                    break;
                }
                return false;
            }
            sub += 1 + n + (is_dir ? 2 : 0);
            if (!is_dir) id++;
        }
        if (!found) return false;
        pos = slash + 1;
    }
    return false;
}

}  // namespace pcrom

extern "C" void PC_CardReadRom(pc_u32 rom_offset, void* dst, pc_u32 size) {
    pcrom::read(rom_offset, dst, size);
}
