// PC host: the player's input. Keyboard, XInput controllers (any of the
// four slots) and PlayStation controllers (sony_pad.cpp, merged in XInput's
// shape), mapped to the DS's buttons and the Thor build's extras
// (fast-forward, run, camera zoom), as the Thor's MainActivity maps its
// controller. Every binding can be changed in data\settings.ini
// ("[keys]" and "[pad]" sections: action = key or button name).
#include "pc_input.h"
#include "pc_control.h"
#include "pc_settings.h"
#include "pc_sony.h"
#include "pc_video.h"

#include <windows.h>
#include <xinput.h>

#include <cmath>
#include <cstring>
#include <string>

namespace pcinput {
namespace {

typedef DWORD(WINAPI* GetStateFn)(DWORD, XINPUT_STATE*);
typedef DWORD(WINAPI* SetStateFn)(DWORD, XINPUT_VIBRATION*);
GetStateFn g_get;
SetStateFn g_set;
int g_pad = -1;   // the slot in use: the one played on last
bool g_slot[4];   // the slots with a controller, as last looked at
u32 g_retry;      // frames until slots are looked at again
u32 g_rumble_frames;

// the actions: the DS's twelve buttons, then the extras
enum Action {
    A_A, A_B, A_SELECT, A_START, A_RIGHT, A_LEFT, A_UP, A_DOWN, A_R, A_L, A_X, A_Y,
    A_FAST, A_RUN, A_ZOOM_IN, A_ZOOM_OUT, A_SETTINGS, A_PANEL, A_COUNT
};
const char* kActionNames[A_COUNT] = {"A", "B", "Select", "Start", "Right", "Left", "Up", "Down", "R", "L", "X", "Y",
                                     "FastForward", "Run", "ZoomIn", "ZoomOut", "Settings", "Panel"};

struct Name {
    const char* name;
    int code;
};
// keyboard keys by name (virtual-key codes)
const Name kKeys[] = {
    {"Up", VK_UP}, {"Down", VK_DOWN}, {"Left", VK_LEFT}, {"Right", VK_RIGHT}, {"Enter", VK_RETURN},
    {"Backspace", VK_BACK}, {"Space", VK_SPACE}, {"Tab", VK_TAB}, {"Shift", VK_SHIFT}, {"Ctrl", VK_CONTROL},
    {"Escape", VK_ESCAPE}, {"PageUp", VK_PRIOR}, {"PageDown", VK_NEXT}, {"Home", VK_HOME}, {"End", VK_END},
    {"Insert", VK_INSERT}, {"Delete", VK_DELETE}, {"F1", VK_F1}, {"F2", VK_F2}, {"F3", VK_F3}, {"F4", VK_F4},
    {"F5", VK_F5}, {"F6", VK_F6}, {"F7", VK_F7}, {"F8", VK_F8}, {"F9", VK_F9}, {"F10", VK_F10}, {"F12", VK_F12},
};
// controller buttons by name (XInput bits; triggers and the right stick as pseudo-buttons)
enum : int { PAD_LT = 0x10000, PAD_RT = 0x20000, PAD_RS_UP = 0x40000, PAD_RS_DOWN = 0x80000 };
const Name kPad[] = {
    {"A", XINPUT_GAMEPAD_A}, {"B", XINPUT_GAMEPAD_B}, {"X", XINPUT_GAMEPAD_X}, {"Y", XINPUT_GAMEPAD_Y},
    {"LB", XINPUT_GAMEPAD_LEFT_SHOULDER}, {"RB", XINPUT_GAMEPAD_RIGHT_SHOULDER}, {"LT", PAD_LT}, {"RT", PAD_RT},
    {"Back", XINPUT_GAMEPAD_BACK}, {"Start", XINPUT_GAMEPAD_START}, {"LS", XINPUT_GAMEPAD_LEFT_THUMB},
    {"RS", XINPUT_GAMEPAD_RIGHT_THUMB}, {"DpadUp", XINPUT_GAMEPAD_DPAD_UP}, {"DpadDown", XINPUT_GAMEPAD_DPAD_DOWN},
    {"DpadLeft", XINPUT_GAMEPAD_DPAD_LEFT}, {"DpadRight", XINPUT_GAMEPAD_DPAD_RIGHT}, {"RStickUp", PAD_RS_UP},
    {"RStickDown", PAD_RS_DOWN}, {"None", 0},
};

// defaults: the keyboard; the controller as the Thor's (its A, B, X, Y by name,
// R2 fast-forward, L2 run, right stick zoom; the right stick's press the
// settings, the left's the panel)
const char* kKeyDefaults[A_COUNT] = {"X", "Z", "Backspace", "Enter", "Right", "Left", "Up", "Down", "W", "Q", "S", "A",
                                     "Tab", "Shift", "PageUp", "PageDown", "Escape", "P"};
const char* kPadDefaults[A_COUNT] = {"A", "B", "Back", "Start", "DpadRight", "DpadLeft", "DpadUp", "DpadDown", "RB",
                                     "LB", "X", "Y", "RT", "LT", "RStickUp", "RStickDown", "RS", "LS"};

int g_key[A_COUNT], g_padbtn[A_COUNT];

int key_code(const std::string& n) {
    if (n.size() == 1) {
        char c = static_cast<char>(toupper(static_cast<unsigned char>(n[0])));
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return c;
    }
    for (const Name& k : kKeys)
        if (_stricmp(k.name, n.c_str()) == 0) return k.code;
    return 0;
}
int pad_code(const std::string& n) {
    for (const Name& k : kPad)
        if (_stricmp(k.name, n.c_str()) == 0) return k.code;
    return 0;
}

bool g_fast_toggle, g_fast_was, g_run_toggle, g_run_was;
u32 g_raw;

// The keyboard as the window's messages tell it (key_event), not as
// GetAsyncKeyState has it at the moment it is asked: a key read ahead of its own
// message opened Settings, and the message then closed it again (2026-12-28).
// A press counts for two reads even when it is let go sooner: the game's loop
// takes two frames, and a frame can be long
bool g_down[256];
u8 g_fresh[256];
bool key_held(int vk) { return vk > 0 && vk < 256 && (g_down[vk] || g_fresh[vk]); }

// (the same words as the Thor's Settings > Controls > Buttons)
const char* kActionLabels[A_COUNT] = {"The game's A (confirm, talk)", "The game's B (cancel)", "The game's Select",
                                      "The game's Start", "Right", "Left", "Up", "Down", "The game's R (turn the camera)",
                                      "The game's L (turn the camera)", "The game's X (menu)",
                                      "The game's Y (large map)", "Fast-forward", "Run", "Zoom in", "Zoom out",
                                      "Settings", "Party windows"};
bool g_pad_last;  // the last thing played on was a controller


// A button, a trigger or a stick well off its middle: someone plays on it
bool in_use(const XINPUT_GAMEPAD& g) {
    auto off = [](SHORT v) { return v > 16384 || v < -16384; };
    return g.wButtons || g.bLeftTrigger > 100 || g.bRightTrigger > 100 || off(g.sThumbLX) || off(g.sThumbLY) ||
           off(g.sThumbRX) || off(g.sThumbRY);
}

std::string name_of_key(int vk) {
    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) return std::string(1, static_cast<char>(vk));
    for (const Name& k : kKeys)
        if (k.code == vk) return k.name;
    return "";
}

}  // namespace

void init() {
    HMODULE x = LoadLibraryA("xinput1_4.dll");
    if (!x) x = LoadLibraryA("xinput9_1_0.dll");
    if (!x) x = LoadLibraryA("xinput1_3.dll");
    if (x) {
        g_get = reinterpret_cast<GetStateFn>(GetProcAddress(x, "XInputGetState"));
        g_set = reinterpret_cast<SetStateFn>(GetProcAddress(x, "XInputSetState"));
    }
    load_bindings();
    sonypad::init();
    pc_log("input: controller support %s", g_get ? "ready" : "missing (no XInput)");
}

void load_bindings() {
    for (int a = 0; a < A_COUNT; a++) {
        g_key[a] = key_code(pcsettings::text("keys", kActionNames[a], kKeyDefaults[a]));
        g_padbtn[a] = pad_code(pcsettings::text("pad", kActionNames[a], kPadDefaults[a]));
    }
}

void key_event(int vk, bool down) {
    if (vk <= 0 || vk >= 256) return;
    if (down && !g_down[vk]) g_fresh[vk] = 2;
    g_down[vk] = down;
}

void keys_released() {
    memset(g_down, 0, sizeof(g_down));
    memset(g_fresh, 0, sizeof(g_fresh));
}

State poll(bool screens) {
    State s = {};
    // the controller: of the slots that answer, the one played on (Windows may list another
    // or a virtual one first; the slots are looked at again every 2 s, an empty one is slow to ask)
    u32 pad = 0;
    float rsx = 0, rsy = 0, lsx = 0, lsy = 0;
    if (g_get) {
        bool look = g_retry-- == 0;
        if (look) g_retry = 120;
        for (DWORD i = 0; i < 4; i++) {
            if (!g_slot[i] && !look) continue;
            XINPUT_STATE st;
            bool there = g_get(i, &st) == ERROR_SUCCESS;
            if (there != g_slot[i]) pc_log("input: controller %lu %s", i, there ? "connected" : "gone");
            g_slot[i] = there;
            if (!there) {
                if (g_pad == static_cast<int>(i)) g_pad = -1;
            } else if (g_pad < 0) {
                g_pad = static_cast<int>(i);
            } else if (g_pad != static_cast<int>(i) && in_use(st.Gamepad)) {
                XINPUT_STATE now;
                if (g_get(static_cast<DWORD>(g_pad), &now) == ERROR_SUCCESS && in_use(now.Gamepad)) continue;
                rumble(0, 0);
                g_pad = static_cast<int>(i);
                pc_log("input: controller %lu is played on now", i);
            }
        }
        if (g_pad >= 0) {
            XINPUT_STATE st;
            if (g_get(static_cast<DWORD>(g_pad), &st) != ERROR_SUCCESS) {
                pc_log("input: controller %d gone", g_pad);
                g_slot[g_pad] = false;
                g_pad = -1;
            } else {
                const XINPUT_GAMEPAD& gp = st.Gamepad;
                pad = gp.wButtons;
                if (gp.bLeftTrigger > 100) pad |= PAD_LT;
                if (gp.bRightTrigger > 100) pad |= PAD_RT;
                rsx = gp.sThumbRX / 32767.0f;
                rsy = gp.sThumbRY / 32767.0f;
                lsx = gp.sThumbLX / 32767.0f;
                lsy = gp.sThumbLY / 32767.0f;
                if (rsy > 0.5f) pad |= PAD_RS_UP;
                if (rsy < -0.5f) pad |= PAD_RS_DOWN;
            }
        }
    }
    // a PlayStation controller (DualSense, DualShock 4): its buttons added, the stronger stick wins
    XINPUT_GAMEPAD sg;
    if (sonypad::state(&sg)) {
        pad |= sg.wButtons;
        if (sg.bLeftTrigger > 100) pad |= PAD_LT;
        if (sg.bRightTrigger > 100) pad |= PAD_RT;
        float srsx = sg.sThumbRX / 32767.0f;
        float srsy = sg.sThumbRY / 32767.0f, slsx = sg.sThumbLX / 32767.0f, slsy = sg.sThumbLY / 32767.0f;
        if (std::fabs(srsx) > std::fabs(rsx)) rsx = srsx;
        if (std::fabs(srsy) > std::fabs(rsy)) rsy = srsy;
        if (std::fabs(slsx) > std::fabs(lsx)) lsx = slsx;
        if (std::fabs(slsy) > std::fabs(lsy)) lsy = slsy;
        if (rsy > 0.5f) pad |= PAD_RS_UP;
        if (rsy < -0.5f) pad |= PAD_RS_DOWN;
    }
    pccontrol::pad(&pad);  // (the test channel's)
    // another program in front: the controller is that one's. A button held on the way back
    // counts once it was let go
    static u32 s_away;
    if (!pcvideo::in_front()) {
        s_away = ~0u;
        pad = 0;
        rsx = rsy = lsx = lsy = 0;
        if (g_rumble_frames > 0) rumble(0, 0);
    }
    s_away &= pad | (pcvideo::in_front() ? 0 : ~0u);
    pad &= ~s_away;
    pccontrol::stick(&rsx, &rsy);  // (the test channel's)
    bool held[A_COUNT] = {};
    bool keyboard = false;
    for (int a = 0; a < A_COUNT; a++) {
        if (key_held(g_key[a])) held[a] = keyboard = true;
        if (g_padbtn[a] && (pad & static_cast<u32>(g_padbtn[a]))) held[a] = true;
    }
    // the left stick as the D-pad
    if (lsx > 0.5f) held[A_RIGHT] = true;
    if (lsx < -0.5f) held[A_LEFT] = true;
    if (lsy > 0.5f) held[A_UP] = true;
    if (lsy < -0.5f) held[A_DOWN] = true;
    for (int a = 0; a <= A_Y; a++)
        if (held[a]) s.keys |= 1u << a;
    // the right stick left and right turns the camera like L and R (as the Thor's; not the battle speed's s.l, s.r)
    if (rsx < -0.5f) s.keys |= 1u << A_L;
    if (rsx > 0.5f) s.keys |= 1u << A_R;
    // fast-forward and run: held, or pressed to switch (Settings)
    bool ff_switch = pcsettings::value("ffMode") == 0;  // the Thor's: 0 "Press to switch", 1 "While held"
    if (ff_switch) {
        if (held[A_FAST] && !g_fast_was && !screens) g_fast_toggle = !g_fast_toggle;
        s.fast = g_fast_toggle;
    } else {
        s.fast = held[A_FAST];
    }
    g_fast_was = held[A_FAST];
    bool run_switch = pcsettings::value("runMode") == 1;  // 0 "While held", 1 "Press to switch"
    if (run_switch) {
        if (held[A_RUN] && !g_run_was && !screens) g_run_toggle = !g_run_toggle;
        s.run = g_run_toggle;
    } else {
        s.run = held[A_RUN];
    }
    g_run_was = held[A_RUN];
    // the camera zoom: the right stick (as the Thor's), or the keys
    s.zoom_axis = std::fabs(rsy) > 0.2f ? -rsy : 0.0f;
    if (held[A_ZOOM_IN]) s.zoom_axis = -1.0f;
    if (held[A_ZOOM_OUT]) s.zoom_axis = 1.0f;
    s.settings = held[A_SETTINGS];
    s.panel = held[A_PANEL];
    s.l = held[A_L];
    for (int a = 0; a <= A_Y; a++)
        if (g_padbtn[a] && (pad & static_cast<u32>(g_padbtn[a]))) s.pad_keys |= 1u << a;
    if (lsx > 0.5f) s.pad_keys |= 1u << A_RIGHT;
    if (lsx < -0.5f) s.pad_keys |= 1u << A_LEFT;
    if (lsy > 0.5f) s.pad_keys |= 1u << A_UP;
    if (lsy < -0.5f) s.pad_keys |= 1u << A_DOWN;
    g_raw = pad;
    if (pad || lsx > 0.5f || lsx < -0.5f || lsy > 0.5f || lsy < -0.5f) g_pad_last = true;
    if (keyboard) g_pad_last = false;
    for (u8& f : g_fresh)
        if (f) f--;
    s.r = held[A_R];
    if (g_rumble_frames > 0 && --g_rumble_frames == 0) rumble(0, 0);
    return s;
}

void rumble(float strength, int frames) {
    if (!pcvideo::in_front()) strength = 0;
    sonypad::rumble(strength);
    g_rumble_frames = frames > 0 ? static_cast<u32>(frames) : 0;
    if (!g_set || g_pad < 0) return;
    XINPUT_VIBRATION v;
    WORD w = static_cast<WORD>(strength < 0 ? 0 : strength > 1 ? 65535 : strength * 65535);
    v.wLeftMotorSpeed = w;
    v.wRightMotorSpeed = w;
    g_set(static_cast<DWORD>(g_pad), &v);
}

int actions() { return A_COUNT; }
const char* action_label(int a) { return a >= 0 && a < A_COUNT ? kActionLabels[a] : ""; }
std::string key_name(int a) { return a >= 0 && a < A_COUNT ? name_of_key(g_key[a]) : ""; }
std::string pad_name(int a) {
    if (a < 0 || a >= A_COUNT || !g_padbtn[a]) return "";
    for (const Name& k : kPad)
        if (k.code == g_padbtn[a]) return k.name;
    return "";
}
std::string key_text(int a) {
    std::string n = key_name(a);
    return n == "PageUp" ? "Page Up" : n == "PageDown" ? "Page Down" : n;
}
std::string pad_label(const std::string& n, bool ps) {
    struct Label {
        const char *key, *xbox, *playstation;
    };
    static const Label labels[] = {
        {"A", "A", "Cross"},       {"B", "B", "Circle"},     {"X", "X", "Square"},
        {"Y", "Y", "Triangle"},    {"LB", "LB", "L1"},       {"RB", "RB", "R1"},
        {"LT", "LT", "L2"},        {"RT", "RT", "R2"},       {"Back", "View", "Create"},
        {"Start", "Menu", "Options"}, {"LS", "Left stick press", "L3 (left stick press)"},
        {"RS", "Right stick press", "R3 (right stick press)"},
        {"DpadUp", "D-pad up", "D-pad up"}, {"DpadDown", "D-pad down", "D-pad down"},
        {"DpadLeft", "D-pad left", "D-pad left"}, {"DpadRight", "D-pad right", "D-pad right"},
        {"RStickUp", "Right stick up", "Right stick up"}, {"RStickDown", "Right stick down", "Right stick down"},
    };
    for (const Label& l : labels)
        if (n == l.key) return ps ? l.playstation : l.xbox;
    return n;
}
std::string pad_text(int a) { return pad_label(pad_name(a), sonypad::present() != nullptr); }
bool pad_last() { return g_pad_last; }
void keyboard_used() { g_pad_last = false; }
bool key_bindable(int vk) { return !name_of_key(vk).empty(); }
void bind_key(int a, int vk) {
    if (a < 0 || a >= A_COUNT) return;
    g_key[a] = key_bindable(vk) ? vk : 0;
    pcsettings::set_text("keys", kActionNames[a], g_key[a] ? name_of_key(vk) : "None");
}
void bind_pad(int a, int button) {
    if (a < 0 || a >= A_COUNT) return;
    std::string n = "None";
    for (const Name& k : kPad)
        if (k.code == button && button) n = k.name;
    g_padbtn[a] = n == "None" ? 0 : button;
    pcsettings::set_text("pad", kActionNames[a], n);
}
u32 pad_raw() { return g_raw; }

}  // namespace pcinput
