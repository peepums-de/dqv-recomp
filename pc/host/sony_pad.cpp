// PC host: PlayStation controllers (DualSense, DualSense Edge, DualShock 4)
// read directly over HID, on USB or Bluetooth. Windows gives these no XInput
// slot, so input.cpp merges this state with XInput's. The buttons are mapped
// by position (Cross = A, Circle = B, Square = X, Triangle = Y, Create/Share
// or the touchpad click = Back, Options = Start), so the bindings and their
// names stay the XInput ones. Rumble goes out as the controllers' own output
// reports (the DualSense's compatible vibration).
//
// A thread owns the device: it looks for one every 2 s while none is open,
// reads its reports, and sends rumble changes; poll() only copies the state.
#include "pc_sony.h"

#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <hidpi.h>

#include <atomic>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

namespace sonypad {
namespace {

enum Kind { NONE, DUALSENSE, DS4 };

struct Pad {
    HANDLE h = INVALID_HANDLE_VALUE;
    Kind kind = NONE;
    bool bt = false;
    USHORT in_len = 0, out_len = 0, feat_len = 0;
    u8 bt_seq = 0;
};

std::mutex g_lock;
XINPUT_GAMEPAD g_state;
bool g_connected;
std::atomic<int> g_rumble{0};  // 0-255, wanted
int g_rumble_sent = -1;
HANDLE g_wake;
std::thread g_thread;

Kind kind_of(USHORT vid, USHORT pid) {
    if (vid != 0x054c) return NONE;
    switch (pid) {
    case 0x0ce6:  // DualSense
    case 0x0df2:  // DualSense Edge
        return DUALSENSE;
    case 0x05c4:  // DualShock 4
    case 0x09cc:  // DualShock 4 (second version)
    case 0x0ba0:  // DualShock 4 USB wireless adaptor
        return DS4;
    default:
        return NONE;
    }
}

// the Bluetooth output reports end with a CRC-32 over a 0xA2 byte and the report
u32 crc32(const u8* p, size_t n, u32 crc) {
    crc = ~crc;
    for (size_t i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++) crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1)));
    }
    return ~crc;
}
void put_crc(std::vector<u8>& r, size_t len) {
    u8 seed = 0xa2;
    u32 c = crc32(&seed, 1, 0);
    c = crc32(r.data(), len - 4, c);
    r[len - 4] = static_cast<u8>(c);
    r[len - 3] = static_cast<u8>(c >> 8);
    r[len - 2] = static_cast<u8>(c >> 16);
    r[len - 1] = static_cast<u8>(c >> 24);
}

bool open_pad(Pad& pad) {
    GUID guid;
    HidD_GetHidGuid(&guid);
    HDEVINFO set = SetupDiGetClassDevsA(&guid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    SP_DEVICE_INTERFACE_DATA ifd = {};
    ifd.cbSize = sizeof(ifd);
    for (DWORD i = 0; !found && SetupDiEnumDeviceInterfaces(set, nullptr, &guid, i, &ifd); i++) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailA(set, &ifd, nullptr, 0, &need, nullptr);
        if (!need) continue;
        std::vector<u8> buf(need);
        auto* det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_A*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);
        if (!SetupDiGetDeviceInterfaceDetailA(set, &ifd, det, need, nullptr, nullptr)) continue;
        HANDLE h = CreateFileA(det->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES at = {};
        at.Size = sizeof(at);
        Kind k = HidD_GetAttributes(h, &at) ? kind_of(at.VendorID, at.ProductID) : NONE;
        PHIDP_PREPARSED_DATA pp = nullptr;
        HIDP_CAPS caps = {};
        if (k != NONE && HidD_GetPreparsedData(h, &pp)) {
            HidP_GetCaps(pp, &caps);
            HidD_FreePreparsedData(pp);
        }
        // the game controller collection (usage page 1, usage 5)
        if (k == NONE || caps.UsagePage != 1 || caps.Usage != 5 || caps.InputReportByteLength < 10) {
            CloseHandle(h);
            continue;
        }
        pad.h = h;
        pad.kind = k;
        pad.in_len = caps.InputReportByteLength;
        pad.out_len = caps.OutputReportByteLength;
        pad.feat_len = caps.FeatureReportByteLength;
        pad.bt = caps.InputReportByteLength != 64;  // USB reports are 64 bytes
        found = true;
        pc_log("input: %s found over %s (pid %04x, reports %u/%u bytes)", k == DUALSENSE ? "DualSense" : "DualShock 4",
               pad.bt ? "Bluetooth" : "USB", at.ProductID, caps.InputReportByteLength, caps.OutputReportByteLength);
    }
    SetupDiDestroyDeviceInfoList(set);
    if (found && pad.bt) {
        // over Bluetooth both send a short report until their calibration is read;
        // reading it switches them to the full report (0x31 DualSense, 0x11 DS4)
        std::vector<u8> feat(pad.feat_len > 64 ? pad.feat_len : 64, 0);
        feat[0] = pad.kind == DUALSENSE ? 0x05 : 0x02;
        HidD_GetFeature(pad.h, feat.data(), static_cast<ULONG>(feat.size()));
    }
    return found;
}

s16 axis(u8 v, bool flip) {
    int c = flip ? 127 - static_cast<int>(v) : static_cast<int>(v) - 128;
    c *= 258;
    return static_cast<s16>(c > 32767 ? 32767 : c < -32768 ? -32768 : c);
}

// sticks at s[0..3], the three button bytes at b[0..2], the triggers at t[0..1]
void decode(const u8* s, const u8* b, const u8* t, XINPUT_GAMEPAD& g) {
    g = {};
    static const WORD kHat[8] = {
        XINPUT_GAMEPAD_DPAD_UP, XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_RIGHT,
        XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_DOWN,
        XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT, XINPUT_GAMEPAD_DPAD_LEFT,
        XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_LEFT,
    };
    WORD w = 0;
    if ((b[0] & 0x0f) < 8) w |= kHat[b[0] & 0x0f];
    if (b[0] & 0x10) w |= XINPUT_GAMEPAD_X;  // Square
    if (b[0] & 0x20) w |= XINPUT_GAMEPAD_A;  // Cross
    if (b[0] & 0x40) w |= XINPUT_GAMEPAD_B;  // Circle
    if (b[0] & 0x80) w |= XINPUT_GAMEPAD_Y;  // Triangle
    if (b[1] & 0x01) w |= XINPUT_GAMEPAD_LEFT_SHOULDER;
    if (b[1] & 0x02) w |= XINPUT_GAMEPAD_RIGHT_SHOULDER;
    if (b[1] & 0x10) w |= XINPUT_GAMEPAD_BACK;   // Create / Share
    if (b[1] & 0x20) w |= XINPUT_GAMEPAD_START;  // Options
    if (b[1] & 0x40) w |= XINPUT_GAMEPAD_LEFT_THUMB;
    if (b[1] & 0x80) w |= XINPUT_GAMEPAD_RIGHT_THUMB;
    if (b[2] & 0x02) w |= XINPUT_GAMEPAD_BACK;  // the touchpad click
    g.wButtons = w;
    g.bLeftTrigger = t[0];
    g.bRightTrigger = t[1];
    g.sThumbLX = axis(s[0], false);
    g.sThumbLY = axis(s[1], true);
    g.sThumbRX = axis(s[2], false);
    g.sThumbRY = axis(s[3], true);
}

// one input report into the XInput shape; false when it is not a state report
bool parse(const Pad& pad, const u8* r, DWORD n, XINPUT_GAMEPAD& g) {
    if (n < 10) return false;
    if (pad.kind == DUALSENSE) {
        if (r[0] == 0x01 && !pad.bt && n >= 11) {
            decode(r + 1, r + 8, r + 5, g);  // USB: sticks, triggers, counter, buttons
            return true;
        }
        if (r[0] == 0x31 && n >= 12) {
            decode(r + 2, r + 9, r + 6, g);  // Bluetooth full report: as USB, one byte later
            return true;
        }
        if (r[0] == 0x01) {
            decode(r + 1, r + 5, r + 8, g);  // Bluetooth short report: sticks, buttons, triggers
            return true;
        }
        return false;
    }
    if (r[0] == 0x01) {
        decode(r + 1, r + 5, r + 8, g);  // DS4 USB, and its Bluetooth short report
        return true;
    }
    if (r[0] == 0x11 && n >= 12) {
        decode(r + 3, r + 7, r + 10, g);  // DS4 Bluetooth full report
        return true;
    }
    return false;
}

bool write_report(const Pad& pad, std::vector<u8>& r) {
    OVERLAPPED ov = {};
    ov.hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    DWORD done = 0;
    BOOL ok = WriteFile(pad.h, r.data(), static_cast<DWORD>(r.size()), nullptr, &ov);
    if (!ok && GetLastError() == ERROR_IO_PENDING) {
        if (WaitForSingleObject(ov.hEvent, 100) == WAIT_OBJECT_0) ok = GetOverlappedResult(pad.h, &ov, &done, FALSE);
        else CancelIo(pad.h);
    }
    CloseHandle(ov.hEvent);
    return ok != 0;
}

void send_rumble(Pad& pad, int v) {
    u8 m = static_cast<u8>(v);
    std::vector<u8> r;
    if (pad.kind == DUALSENSE) {
        if (!pad.bt) {
            r.assign(pad.out_len ? pad.out_len : 48, 0);
            r[0] = 0x02;
            r[1] = 0x03;  // compatible vibration, haptics select
            r[3] = m;     // right (small) motor
            r[4] = m;     // left (large) motor
        } else {
            r.assign(78, 0);
            r[0] = 0x31;
            r[1] = static_cast<u8>((pad.bt_seq++ & 0x0f) << 4);
            r[2] = 0x10;  // the effects that follow are output data
            r[3] = 0x03;
            r[5] = m;
            r[6] = m;
            put_crc(r, 78);
        }
    } else {
        if (!pad.bt) {
            r.assign(pad.out_len ? pad.out_len : 32, 0);
            r[0] = 0x05;
            r[1] = 0x01;  // rumble only (the light bar keeps its colour)
            r[4] = m;
            r[5] = m;
        } else {
            r.assign(78, 0);
            r[0] = 0x11;
            r[1] = 0xc0;
            r[3] = 0x01;
            r[6] = m;
            r[7] = m;
            put_crc(r, 78);
        }
    }
    if (pad.bt && pad.out_len && r.size() < pad.out_len) r.resize(pad.out_len, 0);
    write_report(pad, r);
}

void run() {
    Pad pad;
    std::vector<u8> buf;
    OVERLAPPED ov = {};
    ov.hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    bool reading = false;
    for (;;) {
        if (pad.h == INVALID_HANDLE_VALUE) {
            if (!open_pad(pad)) {
                // none: looked for again when Windows reports a device change
                // (devices_changed, from the window), at the latest in 30 s
                WaitForSingleObject(g_wake, 30000);
                continue;
            }
            buf.assign(pad.in_len, 0);
            g_rumble_sent = -1;
            reading = false;
        }
        if (!reading) {
            ResetEvent(ov.hEvent);
            if (!ReadFile(pad.h, buf.data(), pad.in_len, nullptr, &ov) && GetLastError() != ERROR_IO_PENDING) {
                pc_log("input: PlayStation controller gone");
                CloseHandle(pad.h);
                pad = Pad();
                std::lock_guard<std::mutex> l(g_lock);
                g_connected = false;
                g_state = {};
                continue;
            }
            reading = true;
        }
        HANDLE w[2] = {ov.hEvent, g_wake};
        DWORD r = WaitForMultipleObjects(2, w, FALSE, 500);
        if (r == WAIT_OBJECT_0) {
            reading = false;
            DWORD n = 0;
            if (!GetOverlappedResult(pad.h, &ov, &n, FALSE)) {
                pc_log("input: PlayStation controller gone");
                CloseHandle(pad.h);
                pad = Pad();
                std::lock_guard<std::mutex> l(g_lock);
                g_connected = false;
                g_state = {};
                continue;
            }
            XINPUT_GAMEPAD g;
            if (parse(pad, buf.data(), n, g)) {
                std::lock_guard<std::mutex> l(g_lock);
                g_state = g;
                g_connected = true;
            }
        }
        int want = g_rumble.load();
        if (want != g_rumble_sent) {
            send_rumble(pad, want);
            g_rumble_sent = want;
        }
    }
}

}  // namespace

void init() {
    g_wake = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    g_thread = std::thread(run);
    g_thread.detach();
}

bool state(XINPUT_GAMEPAD* out) {
    std::lock_guard<std::mutex> l(g_lock);
    if (!g_connected) return false;
    *out = g_state;
    return true;
}

bool connected() {
    std::lock_guard<std::mutex> l(g_lock);
    return g_connected;
}

void rumble(float strength) {
    int v = static_cast<int>((strength < 0 ? 0 : strength > 1 ? 1 : strength) * 255.0f);
    if (v != g_rumble.exchange(v) && g_wake) SetEvent(g_wake);
}

const char* present() {
    GUID guid;
    HidD_GetHidGuid(&guid);
    HDEVINFO set = SetupDiGetClassDevsA(&guid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return nullptr;
    Kind found = NONE;
    SP_DEVICE_INTERFACE_DATA ifd = {};
    ifd.cbSize = sizeof(ifd);
    for (DWORD i = 0; found == NONE && SetupDiEnumDeviceInterfaces(set, nullptr, &guid, i, &ifd); i++) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailA(set, &ifd, nullptr, 0, &need, nullptr);
        if (!need) continue;
        std::vector<u8> buf(need);
        auto* det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_A*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);
        if (!SetupDiGetDeviceInterfaceDetailA(set, &ifd, det, need, nullptr, nullptr)) continue;
        // (no access asked: enough for the attributes, and nothing is read)
        HANDLE h = CreateFileA(det->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES at = {};
        at.Size = sizeof(at);
        if (HidD_GetAttributes(h, &at)) found = kind_of(at.VendorID, at.ProductID);
        CloseHandle(h);
    }
    SetupDiDestroyDeviceInfoList(set);
    return found == DUALSENSE ? "DualSense" : found == DS4 ? "DualShock 4" : nullptr;
}

void devices_changed() {
    if (g_wake) SetEvent(g_wake);
}

}  // namespace sonypad
