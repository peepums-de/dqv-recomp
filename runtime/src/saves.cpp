// Saves brought in and taken out (saves.h)
#include "saves.h"

#include <cstdio>
#include <cstring>

namespace saves {
namespace {

// DeSmuME's .dsv: the raw save, then a footer that starts with this line
// and ends with "|-DESMUME SAVE-|"
const char kDsvSnip[] = "|<--Snip above here to create a raw sav by excluding this DeSmuME savedata footer:";
const char kDsvEnd[] = "|-DESMUME SAVE-|";

bool all_same(const uint8_t* p, size_t n, uint8_t v) {
    for (size_t i = 0; i < n; i++)
        if (p[i] != v) return false;
    return true;
}

std::string with_commas(uint64_t v) {
    std::string s = std::to_string(v);
    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(static_cast<size_t>(i), ",");
    return s;
}

// a raw save of n bytes (64 KB, or padded) into out
bool raw(const uint8_t* data, size_t n, std::vector<uint8_t>& out, bool& padded) {
    padded = false;
    if (n == SIZE) {
        out.assign(data, data + SIZE);
        return true;
    }
    // a power of two from 128 KB to 1 MB: the first 64 KB, the rest empty or the same again
    if (n < 2 * SIZE || n > 16 * SIZE || (n & (n - 1)) != 0) return false;
    const uint8_t* rest = data + SIZE;
    const size_t rn = n - SIZE;
    bool mirror = true;
    for (size_t at = 0; at < rn && mirror; at += SIZE) mirror = memcmp(rest + at, data, SIZE) == 0;
    if (!mirror && !all_same(rest, rn, 0xFF) && !all_same(rest, rn, 0x00)) return false;
    out.assign(data, data + SIZE);
    padded = true;
    return true;
}

}  // namespace

bool convert(const uint8_t* data, size_t n, std::vector<uint8_t>& out, std::string& kind, std::string& why) {
    kind.clear();
    why.clear();
    bool padded = false;
    size_t raw_n = n;
    bool dsv = false;
    // DeSmuME's footer: the save is what comes before it
    const size_t snip = sizeof(kDsvSnip) - 1, end = sizeof(kDsvEnd) - 1;
    if (n > snip + end && memcmp(data + n - end, kDsvEnd, end) == 0) {
        for (size_t i = n - end; i-- > 0;)
            if (i + snip <= n && memcmp(data + i, kDsvSnip, snip) == 0) {
                raw_n = i;
                dsv = true;
                break;
            }
        if (!dsv) {
            why = "This DeSmuME save (.dsv) is damaged: its end marker is there but not the line before the save data.";
            return false;
        }
    }
    if (!raw(data, raw_n, out, padded)) {
        why = std::string(dsv ? "The save in this DeSmuME file" : "This file") + " is " + with_commas(raw_n) +
              (raw_n == 1 ? " byte" : " bytes") +
              ", which is not a Dragon Quest V save. A Dragon Quest V save is 64 KB (65,536 bytes): the Thor app's "
              "dqv.sav, a melonDS .sav, a cartridge save dump, or DeSmuME's .dsv.";
        return false;
    }
    if (all_same(out.data(), SIZE, 0xFF) || all_same(out.data(), SIZE, 0x00)) {
        why = "This save file is empty: it holds no adventure logs.";
        return false;
    }
    kind = dsv ? "a DeSmuME save" : padded ? "a save dump of " + with_commas(raw_n) + " bytes (the first 64 KB taken)"
                                           : "a 64 KB save";
    return true;
}

std::string dated_name(int year, int month, int day, int hour, int minute, int second) {
    char b[48];
    snprintf(b, sizeof(b), "dqv_%04d%02d%02d_%02d%02d%02d.sav", year, month, day, hour, minute, second);
    return b;
}

}  // namespace saves
