// PC host: the game's sound out of the PC's speakers. The Thor runtime's
// native sound driver (snd_native.cpp) mixes 48 kHz stereo; each frame
// boundary asks it for a frame's worth (with its alarms) and queues it to
// waveOut. 50-83 ms is kept queued: the game's frames come a little
// unevenly, and the queue must never run dry (a crackle). The PC's clock
// and the sound card's drift apart slowly: the frame's sound is stretched
// or squeezed by 0.4% to keep the queue where it should be, never dropped
// (a click); only far ahead (fast-forward) is a frame's sound left out.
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
constexpr int LOW = 3 * FRAME, HIGH = 5 * FRAME;     // the queue kept between these (50-83 ms)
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
}  // namespace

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


// A frame of the game's time: the driver runs (its channels, sequences and
// alarms) and its sound is queued; muted (dropped) when the queue is full
void frame(double seconds) {
    g_carry += seconds * RATE;
    int n = static_cast<int>(g_carry);
    g_carry -= n;
    if (n <= 0) return;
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
    float gain = volume / 100.0f;
    for (int i = 0; i < n * 2; i++) mix[i] = snd::soft_limit(mix[i] * gain);
    // at the start, and after the queue ran dry (a stall), silence first: the
    // queue back at its level instead of running dry again at once
    if (q < FRAME) {
        if (g_started) g_underruns++;
        static std::vector<s16> quiet(static_cast<size_t>(LOW) * 2);
        write(quiet.data(), LOW - q);
        q = LOW;
        g_started = true;
    }
    // the drift: a little more sound when the queue is low, a little less when high
    double ratio = q < LOW ? 1.0 + STRETCH : q > HIGH ? 1.0 - STRETCH : 1.0;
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
    static int frames;
    if (++frames % 600 == 0 && (g_underruns || g_dropped)) {
        pc_log("audio: %d ms queued, %d underruns, %d frames left out (last 10 s)", q * 1000 / RATE, g_underruns, g_dropped);
        g_underruns = g_dropped = 0;
    }
}

}  // namespace pcaudio
