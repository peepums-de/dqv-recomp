// PC host: Settings > General (general.cpp; docs/RELEASE.md 3.3, 3.4): the
// save's export, the data folder, a bug report, the setup again. Each
// returns the note the Settings screen shows (UTF-8; empty: none).
#pragma once
#include <string>

namespace pcgeneral {
std::string export_save();     // a dated copy of dqv.sav where the owner chooses
std::string open_folder();     // the data folder in Explorer
std::string copy_report();     // the version, the system, the settings (no sign-in) and the logs, to the clipboard
std::string setup_again();     // the game closes and the setup opens (pressed twice)
}  // namespace pcgeneral
