// The setup's ROM check, shared by the Windows launcher and the Android app
// (docs/RELEASE.md 1.3): the owner's file, in memory, made into the
// European cartridge's 128 MB image when it is one (unzipped, a trimmed dump
// padded back), else a plain reason why not. No file or OS calls here: the
// callers read and write the files.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace romcheck {

constexpr uint64_t ROM_SIZE = 128u << 20;  // 134,217,728 bytes
extern const char ROM_SHA1[];              // the European cartridge (YV5P), lower-case hex

// Where the work reports to (any member may be left as it is)
struct Progress {
    virtual ~Progress() {}
    virtual void phase(const char* /*text*/) {}
    virtual void progress(int /*permille*/) {}
    virtual bool cancelled() { return false; }
};

enum Outcome { READY, WRONG_FILE, FAILED, CANCELLED };

// A .zip file (its first .nds file is taken out) or not: by its first bytes
bool is_zip(const uint8_t* data, size_t n);
// The first .nds file in a zip, into nds; false with why (plain words; empty
// when cancelled). Progress: 0-1000 as it is unpacked.
bool unzip_nds(const uint8_t* zip, size_t n, std::vector<uint8_t>& nds, std::string& why, Progress* p = nullptr);
// The same for the first file whose name ends in `end` (letter case ignored), of at
// most `limit` bytes (the Windows updater's; why is worded for the setup's ROM)
bool unzip_file(const uint8_t* zip, size_t n, const char* end, uint64_t limit, std::vector<uint8_t>& out, std::string& why,
                Progress* p = nullptr);

// rom: the file's bytes (a .zip already taken out). On READY it is the
// cartridge's exact image (a trimmed dump padded back: note says so);
// otherwise why says what the file is and what to do. name: the file's name,
// for the messages. Progress goes from..to (per mille) while hashing.
Outcome check(std::vector<uint8_t>& rom, const std::string& name, std::string& why, std::string& note,
              Progress* p = nullptr, int from = 0, int to = 1000);

// SHA-1 (lower-case hex) of n bytes
std::string sha1_hex(const uint8_t* data, size_t n, Progress* p = nullptr, int from = 0, int to = 1000);

}  // namespace romcheck
