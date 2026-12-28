// PC host: keyboard and controller input (input.cpp)
#pragma once
#include "pc_host.h"

namespace pcinput {
struct State {
    u32 keys;         // the DS's buttons: A B Sel Start Right Left Up Down R L X Y (bits 0-11)
    bool fast;        // fast-forward on
    bool run;         // the run button on (town.cpp)
    float zoom_axis;  // camera zoom: -1 in .. 1 out (the right stick, or keys)
    bool settings;    // the settings button held
    bool panel;       // the panel button held (full, compact, off)
    bool l, r;        // L, R held (the battle speed steps)
    u32 pad_keys;     // the DS's buttons from the controller alone (the screens' navigation)
};
void init();  // after the settings are loaded
void load_bindings();  // the bindings alone (the setup's Controls page: no controller opened)
// once a frame; `screens`: an app screen is open (its keys are not the switches
// for fast-forward and run)
State poll(bool screens = false);
void key_event(int vk, bool down);  // the window's key messages (window.cpp), before poll
void keys_released();               // the window lost the keyboard: no key is held
void rumble(float strength, int frames);  // 0-1 for a number of frames (0: off)
bool controller();  // a controller is connected

// The bindings (Settings > Controls > Keyboard keys / Controller buttons):
// the actions in order, their names, and the key or button each has
int actions();
const char* action_label(int a);       // "A", "Fast-forward", ...
std::string key_name(int a);           // "X", "Enter", "" (none)
std::string pad_name(int a);           // "A", "RT", "" (none)
// The same for the player to read: "Page Up", "Left stick press"; a PlayStation pad's own
// names when one is there ("Cross"); "" (none)
std::string key_text(int a);
std::string pad_text(int a);
std::string pad_label(const std::string& name, bool playstation);  // a pad_name's
// what was played on last, for the hints: a controller (else the keyboard or mouse)
bool pad_last();
void keyboard_used();                  // a key went down (window.cpp's keys, the screens)
void bind_key(int a, int vk);          // 0: none; saved at once
void bind_pad(int a, int button);      // an XInput bit (or LT/RT/stick), 0: none
bool key_bindable(int vk);             // a key a binding can use
u32 pad_raw();                         // the controller's buttons now (XInput bits, LT/RT/stick)
}  // namespace pcinput
