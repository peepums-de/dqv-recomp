// PC host: PlayStation controllers over HID (sony_pad.cpp)
#pragma once
#include "pc_host.h"

#include <windows.h>
#include <xinput.h>

namespace sonypad {
void init();                        // starts the thread that finds and reads the controller
bool state(XINPUT_GAMEPAD* out);    // the state in XInput's shape; false while none is connected
bool connected();
void rumble(float strength);        // 0-1 (0: off)
void devices_changed();             // Windows reported a device added or removed (WM_DEVICECHANGE)
const char* present();              // "DualSense", "DualShock 4" or null: one plugged in (opened only to ask)
}  // namespace sonypad
