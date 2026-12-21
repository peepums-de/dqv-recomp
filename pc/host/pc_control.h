// PC host: the test channel (control.cpp; debug, DQV_CONTROL=1)
#pragma once
#include "pc_host.h"

namespace pccontrol {
void init();
u32 frame(u64 frame);  // once a game frame: the DS buttons the script holds
void idle();           // while an app screen holds the game
}  // namespace pccontrol
