// Dragon Quest V: not in DQV. The app's Settings opened from inside the game
// (DQ5_MOD: Misc > Settings, the title menu's Settings row).
#pragma once

#ifdef DQ5_MOD
#ifdef DQ5_PC
// the PC draws its Settings pages itself (pc/host/screens.cpp)
#define MOD_OPEN_SETTINGS() PC_OpenSettings()
#else
// The modded ROM: a write to an IO address no DS hardware decodes (the DS
// ignores it), so the row does nothing there; no game memory changes, so the
// game's data stays as RetroAchievements reads it.
#define MOD_SETTINGS_PORT 0x04fff100
#define MOD_OPEN_SETTINGS() (*(volatile unsigned long*)MOD_SETTINGS_PORT = 1)
#endif
#endif
