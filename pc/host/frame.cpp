// PC host: the frame boundary. When every game thread waits (the idle
// thread's OS_Halt) time moves to the next VBlank: the frame is shown, the
// input read, the pace kept at 60 frames a second, and the VBlank
// interrupt requested.
#include "pc_host.h"
#include "pc_video.h"
#include "pc_3d.h"
#include "pc_present.h"
#include "pc_vram.h"
#include "gx3d.h"
#include "pc_audio.h"
#include "pc_input.h"
#include "pc_apply.h"
#include "pc_ra.h"
#include "pc_screens.h"
#include "pc_panel.h"
#include "hud/pc_hud.h"
#include "pc_control.h"
#include "version.h"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace pcframe {
namespace {
double g_draw_sum, g_draw_max;  // the picture's part of the frame's work (ms, since the last log line)
// the input's age: from reading the buttons to showing the first picture the
// game made after it (ms, since the last log line)
LARGE_INTEGER g_polled, g_logic_polled;  // the last read; the read the game's last frame ran with
double g_lag_sum;
int g_lag_n;
LARGE_INTEGER g_woke;              // the pace's last wait ended
// the frame's work since the pace's wait (ms, since the last log line): the
// game, its picture, and the game's own wait for the DS's line counter
double g_work_sum, g_work_max;
u32 g_top[256 * 192], g_bottom[256 * 192];
LARGE_INTEGER g_next, g_qpf;
u64 g_count;
int g_every = 1;  // every n-th frame is shown (fast-forward, battle speed)
pcinput::State g_input;  // this frame's (the presenter and the HUD read it)
}  // namespace

// debug: both DS screens as the game draws them, to `path` (a .bmp, 256x384): the test
// channel's `dsshot NAME`, what a picture of ours is compared with
std::wstring g_shot_ds;
int g_shot_wait;  // frames until it is saved
int g_n2d;  // frames whose 2D engines were drawn, since the last log line
void write_ds(const std::wstring& path, const u32* top, const u32* bottom) {
    FILE* f = _wfopen(path.c_str(), L"wb");
    if (!f) return;
    const s32 w = 256, h = -384;  // (rows top down)
    const u32 size = 54 + 256 * 384 * 4, start = 54, info = 40;
    const u16 planes = 1, bpp = 32;
    u8 hdr[54] = {'B', 'M'};
    memcpy(hdr + 2, &size, 4), memcpy(hdr + 10, &start, 4), memcpy(hdr + 14, &info, 4);
    memcpy(hdr + 18, &w, 4), memcpy(hdr + 22, &h, 4), memcpy(hdr + 26, &planes, 2), memcpy(hdr + 28, &bpp, 2);
    fwrite(hdr, 1, 54, f);
    for (const u32* s : {top, bottom})  // (a .bmp's pixels are B G R A)
        for (int i = 0; i < 256 * 192; i++) {
            const u8 px[4] = {static_cast<u8>(s[i] >> 16), static_cast<u8>(s[i] >> 8), static_cast<u8>(s[i]), 255};
            fwrite(px, 1, 4, f);
        }
    fclose(f);
}

// (the 2D drawn for six frames first: the field shows captures of the frames before)
void shot_ds(const std::wstring& path) { g_shot_ds = path, g_shot_wait = 6; }

u64 count() { return g_count; }

// The buttons as the game's next frame reads them: read just before it runs
// (after the pace's wait), so a press is as fresh as it can be
static void read_input() {
    // the messages first: the keys as they are now, and none of theirs left
    // for a screen that they open
    // (closed in the middle of a save: a few frames on, and it is whole in the file)
    if (!pcvideo::pump() && !pcarm7::save_pending()) pc_quit(0);
    // input: KEYINPUT (active low) and the ARM7's X, Y, pen and hinge bits
    pcinput::State in = pcinput::poll();
    QueryPerformanceCounter(&g_polled);
    // the app's screens (Settings, the book...): the game waits while one is
    // open; a button still held when it closes reaches the game once let go
    static u32 s_mask;
    pcscreens::frame(in.settings);
    static bool s_panel_was;
    if (in.panel && !s_panel_was) pcpanel::toggle();
    s_panel_was = in.panel;
    if (pcscreens::active() && !pcarm7::save_pending()) {
        pcscreens::run();
        in = pcinput::poll(true);
        s_mask = in.keys;
        s_panel_was = in.panel;  // (a key held as it closes is no new press)
    }
    s_mask &= in.keys;
    in.keys &= ~s_mask;
    u32 k = in.keys;
    // (Parked 2026-11-05, docs/REVIEW.md DUP-5: DQV_KEYS, keys by frame number; the
    // test channel's `keys HEX FRAMES` does it)
#if 0
    {
        static std::vector<std::pair<u64, u32>> script;
        static bool parsed;
        if (!parsed) {
            parsed = true;
            if (const char* e = test_env("DQV_KEYS")) {
                std::string s = e;
                size_t pos = 0;
                while (pos < s.size()) {
                    size_t comma = s.find(',', pos);
                    std::string tok = s.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
                    size_t colon = tok.find(':');
                    if (colon != std::string::npos)
                        script.push_back({strtoull(tok.c_str(), nullptr, 10), static_cast<u32>(strtoul(tok.c_str() + colon + 1, nullptr, 16))});
                    if (comma == std::string::npos) break;
                    pos = comma + 1;
                }
            }
        }
        for (auto& e : script)
            if (g_count >= e.first) k = e.second;
    }
#endif
    k |= pccontrol::frame(g_count);  // (the test channel's buttons)
    pcmem::reg16(0x04000130) = static_cast<u16>(~k & 0x3FF);
    // the ARM7's button word (the SDK's PAD_Read ORs it with KEYINPUT): X bit 10, Y bit 11,
    // debug 13 (1: released), the lid at bit 15 (0: open)
    u16 ext = static_cast<u16>(0x2C00 & ~((((k >> 10) & 1) << 10) | (((k >> 11) & 1) << 11)));
    pcmem::reg16(0x027FFFA8) = ext;
    g_input = in;
    g_every = pcapply::frame(in);
}

// The pace: the wait until the next frame's time
static void pace() {
    // the DS's frame (59.83 Hz, as the Thor paces): the sound made each frame
    // (pcaudio::frame, the same time) then plays as fast as it is made
    g_next.QuadPart += g_qpf.QuadPart * static_cast<LONGLONG>(pccpu::CYCLES_PER_FRAME) / 33513982;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    // the frame's work (the game, its drawing) since the last pace: the log's
    // average and slowest, to see how near the 16.7 ms a frame has it runs
    if (g_woke.QuadPart) {
        double ms = static_cast<double>(now.QuadPart - g_woke.QuadPart) * 1000.0 / g_qpf.QuadPart;
        g_work_sum += ms;
        g_work_max = ms > g_work_max ? ms : g_work_max;
    }
    if (g_every == 1) {
        if (now.QuadPart < g_next.QuadPart) {
            // asleep until just before it (a high-resolution timer, Windows 10
            // 1803 on; else Sleep's whole milliseconds), then the last bit spun
            static HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, 2 /* HIGH_RESOLUTION */, TIMER_ALL_ACCESS);
            LONGLONG left = (g_next.QuadPart - now.QuadPart) * 10000000 / g_qpf.QuadPart;  // 100 ns
            LARGE_INTEGER due;
            due.QuadPart = -(left - 5000);
            if (left > 5000 && timer && SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE))
                WaitForSingleObject(timer, 100);
            else if (left > 20000) Sleep(static_cast<DWORD>(left / 10000 - 1));
            do QueryPerformanceCounter(&now);
            while (now.QuadPart < g_next.QuadPart);
        } else if (now.QuadPart - g_next.QuadPart > g_qpf.QuadPart / 10) {
            g_next = now;  // far behind: no catching up
        }
    } else {
        g_next = now;
    }
    QueryPerformanceCounter(&g_woke);
}

// The frame boundary, first half: time moves to the VBlank, the VBlank
// interrupt is requested (the wait for its time and the buttons come at the
// end of the second half: the picture first, as soon as the frame is made)
void begin() {
    if (g_qpf.QuadPart == 0) {  // (the first frame)
        QueryPerformanceFrequency(&g_qpf);
        QueryPerformanceCounter(&g_next);
        read_input();
    }
    pcra::frame();  // RetroAchievements: the game's memory as this frame starts

    pccpu::add_cycles(pccpu::CYCLES_PER_FRAME);
    pcarm7::frame();
    pcaudio::frame(pccpu::CYCLES_PER_FRAME / 33513982.0);
    g_count++;
    pc_frame_done();
    if (g_count % 300 == 0) {
        static LARGE_INTEGER last;
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        double s = last.QuadPart ? static_cast<double>(t.QuadPart - last.QuadPart) / g_qpf.QuadPart : 0;
        last = t;
        pc_log("frame %llu (%.1f fps; work %.1f ms a frame, slowest %.1f; of it the picture %.1f, slowest %.1f; "
               "input to picture %.1f ms; DS 2D drawn %d)",
               static_cast<unsigned long long>(g_count), s > 0 ? 300 / s : 0.0, g_work_sum / 300, g_work_max,
               g_draw_sum / 300, g_draw_max, g_lag_n ? g_lag_sum / g_lag_n : 0.0, g_n2d);
        g_n2d = 0;
        g_work_sum = g_work_max = g_draw_sum = g_draw_max = g_lag_sum = 0;
        g_lag_n = 0;
    }

    // the VBlank: DISPSTAT's flag and line counter, its interrupt if enabled
    u16& dispstat = pcmem::reg16(0x04000004);
    dispstat |= 1;
    pcmem::reg16(0x04000006) = 192;
    if (dispstat & 8) pcmem::reg32(0x04000214) |= 1;
}

// Second half, after the VBlank's handlers (the registers as the DS shows
// this frame; the 3D swapped in the frame before): the picture
void end() {
    // the game waits to be switched off (the priest's "Please turn the power
    // OFF.", a save error's end): the HUD asks for the Thor's restart after
    // 2.5 s; the save is on disk already
    if (pchud::take_restart()) {
        pc_log("restart: the game asked to be switched off and on");
        pc_quit(PC_EXIT_RESTART);
    }
    // the frame's picture: the 3D frame drawn, then the 2D engines over it
    // (fast-forward, battle speed: only every n-th frame is drawn)
    if (g_count % g_every == 0) {
        LARGE_INTEGER t0, t1;
        QueryPerformanceCounter(&t0);
        // The 2D engines (2-4 ms on the CPU) and the DS's own 3D picture, read
        // back for them, only when something shows them (as the Thor's
        // needs_2d): in the HD views the HUD draws the windows. The game's
        // display capture goes with them (in the field it captures every
        // frame, for the DS's two screens); its enable bit still clears
        pcpresent::prepare();
        const bool draw2d = pcpresent::needs_2d() || !g_shot_ds.empty();
        if (!draw2d) {
            pcmem::reg32(0x04000064) &= ~0x80000000u;  // DISPCAPCNT
            if (gx3d::ready()) gx3d::ds_wanted = false;
        } else if (!g_shot_ds.empty()) {
            gx3d::ds_wanted = true;
        }
        pc3d::want_lines(draw2d);
        pc3d::frame();
        if (draw2d) pc2d::render(g_top, g_bottom);
        else pcvram::sync();
        g_n2d += draw2d;
        if (!g_shot_ds.empty() && --g_shot_wait <= 0) write_ds(g_shot_ds, g_top, g_bottom), g_shot_ds.clear();
        pcvideo::hurry(g_every != 1);
        if (!pcvideo::present(draw2d ? g_top : nullptr, draw2d ? g_bottom : nullptr) && !pcarm7::save_pending()) pc_quit(0);
        QueryPerformanceCounter(&t1);
        if (g_logic_polled.QuadPart) {
            g_lag_sum += static_cast<double>(t1.QuadPart - g_logic_polled.QuadPart) * 1000.0 / g_qpf.QuadPart;
            g_lag_n++;
        }
        double ms = static_cast<double>(t1.QuadPart - t0.QuadPart) * 1000.0 / g_qpf.QuadPart;
        g_draw_sum += ms;
        g_draw_max = ms > g_draw_max ? ms : g_draw_max;
    } else if (!pcvideo::pump()) {
        pc_quit(0);
    }
#if 0  // Parked 2026-11-05 (docs/REVIEW.md DUP-5, PC-2): DQV_SHOT and DQV_EXIT by frame number
       // (the test channel's `shot NAME` and `quit`), DQV_REGS's register dump from the
       // first picture's bring-up. Out of the build, kept for reference.
    {
        static std::string shots = test_env("DQV_SHOT") ? test_env("DQV_SHOT") : "";
        static u64 exit_at = test_env("DQV_EXIT") ? strtoull(test_env("DQV_EXIT"), nullptr, 10) : 0;
        char key[24];
        snprintf(key, sizeof(key), ",%llu,", static_cast<unsigned long long>(g_count));
        if (!shots.empty() && ("," + shots + ",").find(key) != std::string::npos) {
            shot(g_top, g_bottom, g_count);
            wchar_t name[48];
            swprintf(name, 48, L"/window_%05llu.bmp", static_cast<unsigned long long>(g_count + 1));
            pcvideo::shot_window(pc_data_dir() + name);
        }
        if (exit_at && g_count >= exit_at) pc_quit(0);
        if (test_env("DQV_REGS") && g_count % 100 == 0) {
            for (u32 io : {0x04000000u, 0x04001000u})
                pc_log("regs %08x: dispcnt %08x bg %04x %04x %04x %04x bld %04x %04x %04x bright %04x", io, pcmem::reg32(io),
                       pcmem::reg16(io + 8), pcmem::reg16(io + 10), pcmem::reg16(io + 12), pcmem::reg16(io + 14),
                       pcmem::reg16(io + 0x50), pcmem::reg16(io + 0x52), pcmem::reg16(io + 0x54), pcmem::reg16(io + 0x6C));
            pc_log("powcnt %04x vramcnt %08x %04x 3dcnt %04x cap %08x pal %04x %04x", pcmem::reg16(0x04000304),
                   pcmem::reg32(0x04000240), pcmem::reg16(0x04000248), pcmem::reg16(0x04000060), pcmem::reg32(0x04000064),
                   pcmem::at<u16>(0x05000000), pcmem::at<u16>(0x05000002));
        }
    }
#endif
    // then the wait for the next frame's time, and the buttons for it
    pace();
    read_input();
    g_logic_polled = g_polled;  // (the game's next frame runs with it)
}

}  // namespace pcframe
