// PC host: updates from the port's GitHub releases (update.cpp). At launch
// the latest release is looked up (at most once every 6 hours); a newer one
// is offered on a screen of its own (screens.cpp), as is Settings > General >
// Check for updates. The download is checked against the SHA-256 GitHub lists
// for it, then the game closes and the outer process puts the new dqv.exe in
// place and starts it. Saves and settings (the data folder) are not touched.
// Test builds do not update themselves.
#pragma once
#include "pc_host.h"

#include <string>

namespace pcupdate {
enum State { IDLE, CHECKING, UP_TO_DATE, CHECK_FAILED, AVAILABLE, DOWNLOADING, DOWNLOAD_FAILED, READY };
struct Info {
    State state = IDLE;
    std::string version;  // the newer release's ("0.1.2")
    std::string notes;    // its notes, a few plain lines
    std::string error;    // DOWNLOAD_FAILED: why
    u64 got = 0, total = 0;  // DOWNLOADING: bytes
};
bool enabled();  // a release build
Info info();

// the game process, on its main thread
void start();          // at launch: a quiet check when one is due
bool take_offer();     // once: the launch check found a version not put off
void check();          // now (Settings > General)
void download();       // AVAILABLE (or DOWNLOAD_FAILED) to READY
void cancel();         // a running download
void skip();           // "Later": not offered at launch again (a newer one is)
[[noreturn]] void install();  // READY: the game closes for the outer process's apply()

// the outer process (wmain)
void clean_up();       // the replaced exe an update left
// The downloaded release put in place of this exe and started: true, then
// this process ends. False with why: nothing was changed.
bool apply(const std::wstring& data_dir, std::string& why);
}  // namespace pcupdate
