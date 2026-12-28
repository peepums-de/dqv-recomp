// PC host: the test channel (control.cpp; debug, DQV_CONTROL=1)
#pragma once
#include "pc_host.h"

namespace pccontrol {
void init();
u32 frame(u64 frame);  // once a game frame: the DS buttons the script holds
void pad(u32* buttons);  // the controller's buttons a `pad` line holds (input.cpp's bits)
void stick(float* x, float* y);  // once a frame: the script's right stick, while it holds it
void idle();           // while an app screen holds the game
}  // namespace pccontrol
