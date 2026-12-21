// PC host: the setup (launcher.cpp, docs/PC.md). Runs in the parent
// process, before the game process is started.
#pragma once
#include <string>

// Makes sure data_dir holds the checked ROM (data_dir\dqv.nds and its
// manifest data_dir\build.txt). When it does and force is false (the owner
// did not hold Shift, nor chose Settings > General > Run the setup again),
// returns true at once without showing anything. Otherwise shows the setup:
// Welcome, the ROM (checked, unzipped or filled back, copied in), a save
// (imported in the formats runtime/src/saves takes), the controls, Play.
// Returns true when the game should start (the ROM is built and checked),
// false to quit.
bool launcher_run(const std::wstring& data_dir, bool force);
