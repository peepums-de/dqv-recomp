// PC host: the game's sound out of the PC's speakers. The Thor runtime's
// native sound driver (snd_native.cpp) mixes 48 kHz stereo; each frame
// boundary asks it for a frame's worth (with its alarms) and queues it to
// waveOut. 50-83 ms is kept queued: the game's frames come a little
// unevenly, and the queue must never run dry (a crackle). The PC's clock
// and the sound card's drift apart slowly: the frame's sound is stretched
// or squeezed by 0.4% to keep the queue where it should be, never dropped
// (a click); only far ahead (fast-forward) is a frame's sound left out.
// A slow PC (issue 12): when the game's frames come late the driver runs on
// for the time they missed, so the music keeps its own time and has no gaps;
// a queue that ran dry all the same is kept a frame longer from then on.
#include "pc_audio.h"

#include "rt.h"
#include "version.h"

#include <windows.h>
#include <mmsystem.h>

#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace pcaudio {
namespace {
constexpr int RATE = 48000;
constexpr int NBUF = 32;
constexpr int FRAME = RATE / 60;                     // a frame's sound, about (samples)
constexpr int LOW = 3 * FRAME;                       // the queue kept from here (50 ms) to two frames more
constexpr int LOW_MOST = 6 * FRAME;                  // ... from here at most, after it ran dry (100 ms)
constexpr int CATCH_UP = 6;                          // frames' worth of sound made for late frames, at most, in one
constexpr int AHEAD = 9 * FRAME;                       // fast-forward: beyond this, left out
constexpr double STRETCH = 0.004;                    // the correction (0.4%: unheard)
HWAVEOUT g_out;
WAVEHDR g_hdr[NBUF];
std::vector<s16> g_buf[NBUF];
int g_next;
double g_carry;
bool g_ok;
bool g_started;               // sound queued since the start (an empty queue is then an underrun)
int g_underruns, g_dropped;   // since the last report
int g_caught_up;              // ... and the samples made for late frames
int g_low = LOW;              // the queue's level now

// queues `n` stereo samples (s16) in the next free buffer; false when none is free
bool write(const s16* d, int n) {
    WAVEHDR& h = g_hdr[g_next];
    if ((h.dwFlags & WHDR_PREPARED) && !(h.dwFlags & WHDR_DONE)) return false;
    if (h.dwFlags & WHDR_PREPARED) waveOutUnprepareHeader(g_out, &h, sizeof(h));
    std::vector<s16>& b = g_buf[g_next];
    b.assign(d, d + static_cast<size_t>(n) * 2);
    h = WAVEHDR{};
    h.lpData = reinterpret_cast<LPSTR>(b.data());
    h.dwBufferLength = static_cast<DWORD>(b.size() * 2);
    waveOutPrepareHeader(g_out, &h, sizeof(h));
    waveOutWrite(g_out, &h, sizeof(h));
    g_next = (g_next + 1) % NBUF;
    return true;
}

// the samples queued and not played yet
int queued_samples() {
    int n = 0;
    for (int i = 0; i < NBUF; i++)
        if ((g_hdr[i].dwFlags & WHDR_PREPARED) && !(g_hdr[i].dwFlags & WHDR_DONE))
            n += static_cast<int>(g_hdr[i].dwBufferLength / 4);
    return n;
}

// on by default (the owner checked the output); DQV_SOUND=0 mutes, DQV_SOUND=N sets the volume (0-100)
int volume = 100;
bool g_mute;
}  // namespace

void mute(bool on) { g_mute = on; }
bool muted() { return g_mute; }

bool init() {
    snd::init(rt_dir());
    if (const char* v = test_env("DQV_SOUND")) volume = std::max(0, std::min(100, atoi(v)));
    WAVEFORMATEX wf = {};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 2;
    wf.nSamplesPerSec = RATE;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = 4;
    wf.nAvgBytesPerSec = RATE * 4;
    g_ok = waveOutOpen(&g_out, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR;
    // Sleep to the millisecond (the frame pace sleeps; Windows' default step is 15.6 ms)
    timeBeginPeriod(1);
    if (!g_ok) pc_log("audio: no output device");
    return g_ok;
}


// `n` samples of the driver's time: it runs (its channels, sequences and
// alarms) and its sound is queued; muted (dropped) when the queue is full
static void make(int n) {
    static std::vector<float> mix;
    mix.assign(static_cast<size_t>(n) * 2, 0.0f);
    snd::frame(mix.data(), n);
    snd::run_alarms();
    // debug: DQV_WAV=FILE: the sound at full volume into a raw 48 kHz stereo file (no speakers needed)
    static FILE* wav = test_env("DQV_WAV") ? fopen(test_env("DQV_WAV"), "wb") : nullptr;
    if (wav) {
        for (int i = 0; i < n * 2; i++) {
            s16 v = static_cast<s16>(snd::soft_limit(mix[i]));
            fwrite(&v, 2, 1, wav);
        }
    }
    if (!g_ok) return;
    int q = queued_samples();
    if (q >= AHEAD) {  // fast-forward (or the game far ahead): this frame's sound left out
        g_dropped++;
        return;
    }
    // as the Thor's (thor/host/frame_thor.cpp): the mix is in sample units;
    // the volume, then the shared soft knee
    // (to silence and back over a frame: no click)
    static float s_gain = volume / 100.0f;
    const float from = s_gain, to = g_mute ? 0.0f : volume / 100.0f;
    s_gain = to;
    for (int i = 0; i < n * 2; i++) mix[i] = snd::soft_limit(mix[i] * (from + (to - from) * static_cast<float>(i / 2) / n));
#if 0  // Parked 2026-12-27 (issue 12): at a steady 45 frames a second this put 50 ms of
       // silence in several times a second; frame() makes the missing sound instead.
    if (q < FRAME) {
        if (g_started) g_underruns++;
        static std::vector<s16> quiet(static_cast<size_t>(LOW) * 2);
        write(quiet.data(), LOW - q);
        q = LOW;
        g_started = true;
    }
#endif
    // the drift: a little more sound when the queue is low, a little less when high
    double ratio = q < g_low ? 1.0 + STRETCH : q > g_low + 2 * FRAME ? 1.0 - STRETCH : 1.0;
    int out = static_cast<int>(n * ratio + 0.5);
    static std::vector<s16> b;
    b.resize(static_cast<size_t>(out) * 2);
    for (int i = 0; i < out; i++) {  // (linear between the mix's samples)
        double at = out > 1 ? static_cast<double>(i) * (n - 1) / (out - 1) : 0;
        int j = static_cast<int>(at);
        double f = at - j;
        int j2 = j + 1 < n ? j + 1 : j;
        for (int ch = 0; ch < 2; ch++)
            b[static_cast<size_t>(i) * 2 + ch] =
                static_cast<s16>(mix[static_cast<size_t>(j) * 2 + ch] * (1 - f) + mix[static_cast<size_t>(j2) * 2 + ch] * f);
    }
    if (!write(b.data(), out)) g_dropped++;
}

// A frame of the game's time, and the time late frames missed
void frame(double seconds) {
    g_carry += seconds * RATE;
    int n = static_cast<int>(g_carry);
    g_carry -= n;
    if (n <= 0) return;
    if (g_ok) {
        static LARGE_INTEGER s_freq, s_last;
        LARGE_INTEGER now;
        if (!s_freq.QuadPart) QueryPerformanceFrequency(&s_freq);
        QueryPerformanceCounter(&now);
        double since = static_cast<double>(now.QuadPart - s_last.QuadPart) / s_freq.QuadPart;
        s_last = now;
        int q = queued_samples();
        if (q == 0 && g_started) {
            g_underruns++;
            // late frames, not a stop (a loading, the app's screens): more kept from now on
            if (since < 0.25) g_low = std::min(g_low + FRAME, LOW_MOST);
        }
        g_started = true;
        // the queue low: the driver runs on, a frame at a time (its alarms refill the
        // streams it plays from), until the queue is back at its level
        for (int k = 0; k < CATCH_UP && q + n < g_low; k++, q += n) {
            make(n);
            g_caught_up += n;
        }
    }
    make(n);
    static int frames;
    if (++frames % 600 == 0) {
        if (g_underruns || g_dropped || g_caught_up)
            pc_log("audio: %d ms kept, %d underruns, %d frames left out, %d ms made for late frames (last 600 frames)",
                   g_low * 1000 / RATE, g_underruns, g_dropped, g_caught_up * 1000 / RATE);
        g_underruns = g_dropped = g_caught_up = 0;
    }
}

}  // namespace pcaudio
