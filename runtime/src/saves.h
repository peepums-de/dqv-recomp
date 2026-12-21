// Saves brought in and taken out (docs/RELEASE.md 1.3 and 3.3), shared by the
// Windows launcher and the Android app: a save file from another place made
// into the game's own 64 KB EEPROM image (dqv.sav), and the dated name an
// exported copy gets. No file or OS calls here.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace saves {

constexpr size_t SIZE = 64u << 10;  // the cartridge's EEPROM: 65,536 bytes

// data: a save file's bytes. Accepts the raw 64 KB (the Thor app's dqv.sav,
// melonDS, a cartridge dump), DeSmuME's .dsv (the raw save and its footer),
// and dumps padded to a larger size (128 KB to 1 MB: the rest empty, or the
// 64 KB repeated). On success out is the 64 KB image and kind names what the
// file was; else why says what it is (plain words).
bool convert(const uint8_t* data, size_t n, std::vector<uint8_t>& out, std::string& kind, std::string& why);

// "dqv_YYYYMMDD_HHMMSS.sav": the name of a copy made at that time
std::string dated_name(int year, int month, int day, int hour, int minute, int second);

}  // namespace saves
