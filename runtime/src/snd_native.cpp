// The native sound driver: replaces the DS's ARM7 sound driver (and its
// SPU) with native code. The game's SND library queues commands in main RAM
// and sends the list's address over the PXI FIFO (tag 7); here the lists
// are run directly: sequences (the game's SSEQ/SSAR data, its SBNK banks and
// SWAR waves, all read from main RAM where the game loaded them), the
// direct PCM channels the stream player uses, alarms (the stream's refill
// callbacks, called in the game), and the shared work the game reads back
// (finished command lists, player and channel status, variables).
//
// Timing follows the DS driver: a frame every 64 * 2728 ARM7 cycles
// (5.21 ms), sequences step by tempo (240 per tick); channels mix at 48 kHz
// with interpolation. (2026-11-05, docs/REVIEW.md OLD-2: the emulated ARM7's
// driver, files/emulated_snd.txt, parked: log_list below.)
#include "rt.h"
#include "dqv_eur.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <unistd.h>

namespace snd {

u32 pxi_send_original;

namespace {

constexpr u32 FIFO_SOUND = 7;

constexpr double ARM7_CLOCK = 33513982.0;
constexpr double FRAME_SECONDS = 64.0 * 2728.0 / ARM7_CLOCK;  // the driver's frame (5.21 ms)
constexpr double OUT_RATE = 48000.0;
constexpr double TIMER_CLOCK = ARM7_CLOCK / 2;  // channel timers count at 16.76 MHz

// ---- RAM access (the game's data) ----
bool in_ram(u32 a, u32 n = 1) { return a >= mem::MAIN && a <= mem::MAIN + mem::MAIN_SIZE - n; }  // (no wrap-around)
u8 rd8(u32 a) { return in_ram(a) ? mem::at<u8>(a) : 0; }
u16 rd16(u32 a) { return in_ram(a, 2) ? static_cast<u16>(rd8(a) | rd8(a + 1) << 8) : 0; }
u32 rd32(u32 a) { return in_ram(a, 4) ? (rd16(a) | static_cast<u32>(rd16(a + 2)) << 16) : 0; }
void wr16(u32 a, u16 v) {
    if (in_ram(a, 2)) mem::at<u8>(a) = static_cast<u8>(v), mem::at<u8>(a + 1) = static_cast<u8>(v >> 8);
}
void wr32(u32 a, u32 v) {
    wr16(a, static_cast<u16>(v));
    wr16(a + 2, static_cast<u16>(v >> 16));
}

// ---- tables (the SDK's, computed) ----
s16 g_db_square[128];  // 0-127 as volume (squared) in 0.1 dB: -723 .. 0
const u8 kAttackTable[19] = {0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143};
constexpr int AMPL_MIN = -92544;  // -723 * 128: silence

void make_tables() {
    for (int i = 0; i < 128; i++)
        g_db_square[i] = i == 0 ? -723 : static_cast<s16>(std::max(-723.0, std::round(400.0 * std::log10(i / 127.0))));
}
int sine(int x) {  // the SDK's sine, x 0..127 a cycle, -127..127
    return static_cast<int>(std::lround(std::sin(x * 2.0 * M_PI / 128.0) * 127.0));
}
u16 decay_rate(int rate) {
    if (rate == 127) return 0xFFFF;
    if (rate == 126) return 0x3C00;
    if (rate < 50) return static_cast<u16>(rate * 2 + 1);
    return static_cast<u16>(0x1E00 / (126 - rate));
}
int attack_level(int attack) { return attack < 109 ? 255 - attack : kAttackTable[127 - attack]; }

// ---- data structures ----
enum InstType { INST_NONE = 0, INST_PCM = 1, INST_PSG = 2, INST_NOISE = 3, INST_DIRECT = 4 };

struct Inst {
    int type = 0;
    u32 wave = 0;  // PCM: the wave's data (its param first); PSG: the duty
    u8 key = 60, attack = 127, decay = 127, sustain = 127, release = 127, pan = 64;
};

enum { FMT_PCM8 = 0, FMT_PCM16 = 1, FMT_ADPCM = 2, FMT_PSG = 3 };

struct Track;
struct Player;

struct Channel {
    bool active = false;
    int kind = 0;  // INST_*
    // sound source
    int format = FMT_PCM8;
    u32 data = 0;        // samples
    u32 loop_start = 0;  // in samples
    u32 length = 0;      // in samples (the loop's end)
    bool loop = false;
    double base_rate = 0;  // samples a second at pitch 0
    int duty = 0;
    // playback
    double pos = 0;  // fraction to the next source sample
    s16 hist[4] = {};
    u32 decoded = 0;  // samples taken so far
    int adpcm_pred = 0, adpcm_index = 0, loop_pred = 0, loop_index = 0;
    bool loop_saved = false;
    u32 lfsr = 0x7FFF;
    // sequence state
    Track* track = nullptr;
    Player* player = nullptr;
    int prio = 0;
    int key = 60, orig_key = 60, velocity = 127;
    int inst_pan = 64;
    int note_length = -1;  // ticks left (-1: until stopped)
    int ampl = AMPL_MIN;
    int env = 0;  // 0 attack, 1 decay, 2 sustain, 3 release
    int attack = 0, sustain = 0;
    u16 decay = 0, release = 0;
    int sweep_pitch = 0, sweep_len = 0, sweep_cnt = 0;
    bool auto_sweep = true;
    int mod_type = 0, mod_depth = 0, mod_range = 1, mod_speed = 16, mod_delay = 0, mod_delay_cnt = 0;
    u16 mod_counter = 0;
    // direct (stream) channels: set by commands
    bool direct = false;
    int reg_volume = 127, reg_shift = 0, reg_pan = 64;
    // mixer
    float gain_l = 0, gain_r = 0;
    double step = 0;  // source samples per output sample
};

struct Track {
    bool active = false;
    Player* player = nullptr;
    u32 base = 0, pos = 0;
    int wait = 0;
    bool note_wait = true, tie = false, porta = false, muted = false, cmp = true;
    int prg = 0, volume = 127, expression = 127, pan = 0, transpose = 0;
    int bend = 0, bend_range = 2, prio = 64;
    int attack = 0xFF, decay = 0xFF, sustain = 0xFF, release = 0xFF;
    int porta_key = 60, porta_time = 0, sweep_pitch = 0;
    int mod_type = 0, mod_depth = 0, mod_range = 1, mod_speed = 16, mod_delay = 0;
    u32 call_stack[3] = {};
    int loop_count[3] = {};
    int stack_depth = 0;
    u16 alloc_channels = 0xFFFF;
    Channel* last = nullptr;  // tie mode: the note being held
};

struct Player {
    bool active = false, prepared = false, paused = false;
    int no = 0;
    u8 prio = 64, volume = 127;
    s16 ext_fader = 0;
    u16 tempo = 120, tempo_ratio = 256, tempo_counter = 240;
    u32 seq = 0, bank = 0;
    int tracks[16];
    u8 raw[0x24] = {};  // SNDPlayer as the game's PLAYER_PARAM writes see it
};

struct Alarm {
    bool active = false;
    u32 tick = 0, period = 0, id = 0;
    double next = 0;  // seconds
};

Channel g_ch[16];
Track g_tracks[32];
Player g_players[16];
Alarm g_alarms[8];
u32 g_shared = 0;  // the game's SNDSharedWork
u16 g_locked = 0;
u16 g_alloc[16];  // per player: the channels its tracks may use (the SDK sets it per track; DQV sets all at once)
double g_time = 0, g_frame_time = 0;
u32 g_rng = 0x12345678;
u8 g_master_volume = 127;

// SNDSharedWork
constexpr u32 SW_FINISH = 0x00, SW_PLAYER_STATUS = 0x04, SW_CHANNEL_STATUS = 0x08, SW_PLAYERS = 0x20,
              SW_PLAYER_SIZE = 0x24, SW_GLOBALS = 0x260;

s16 get_var(Player* p, int n) {
    if (!g_shared) return -1;
    if (n < 16) return static_cast<s16>(rd16(g_shared + SW_PLAYERS + p->no * SW_PLAYER_SIZE + n * 2));
    return static_cast<s16>(rd16(g_shared + SW_GLOBALS + (n - 16) * 2));
}
void set_var(Player* p, int n, s16 v) {
    if (!g_shared) return;
    if (n < 16) wr16(g_shared + SW_PLAYERS + p->no * SW_PLAYER_SIZE + n * 2, static_cast<u16>(v));
    else wr16(g_shared + SW_GLOBALS + (n - 16) * 2, static_cast<u16>(v));
}

u16 rng() {
    g_rng = g_rng * 1664525u + 1013904223u;
    return static_cast<u16>(g_rng >> 16);
}

// ---- banks and waves ----
u32 wave_address(u32 bank, int arc_no, int wave_no) {
    if (arc_no < 0 || arc_no > 3) return 0;
    u32 arc = rd32(bank + 0x18 + arc_no * 8);  // SNDWaveArcLink: waveArc, next
    if (!in_ram(arc, 0x40)) return 0;
    if (static_cast<u32>(wave_no) >= rd32(arc + 0x38)) return 0;
    u32 off = rd32(arc + 0x3C + wave_no * 4);
    if (off == 0) return 0;
    return off < mem::MAIN ? arc + off : off;
}

bool read_inst(u32 bank, int prg, int key, Inst& out) {
    if (!in_ram(bank, 0x3C)) return false;
    u32 count = rd32(bank + 0x38);
    if (prg < 0 || static_cast<u32>(prg) >= count) return false;
    u32 entry = rd32(bank + 0x3C + prg * 4);
    int type = entry & 0xFF;
    u32 data = bank + (entry >> 8);
    u32 param;
    switch (type) {
    case INST_PCM:
    case INST_PSG:
    case INST_NOISE:
    case INST_DIRECT:
        param = data;
        break;
    case 16: {  // drum set
        int lo = rd8(data), hi = rd8(data + 1);
        if (key < lo || key > hi) return false;
        u32 e = data + 2 + (key - lo) * 12;
        type = rd16(e) & 0xFF;
        param = e + 2;
        break;
    }
    case 17: {  // key split
        int i = 0;
        for (; i < 8; i++) {
            int k = rd8(data + i);
            if (k == 0) return false;
            if (key <= k) break;
        }
        if (i == 8) return false;
        u32 e = data + 8 + i * 12;
        type = rd16(e) & 0xFF;
        param = e + 2;
        break;
    }
    default:
        return false;
    }
    out.type = type;
    if (type == INST_PCM) {
        out.wave = wave_address(bank, rd16(param + 2), rd16(param));
        if (!out.wave) return false;
    } else if (type == INST_DIRECT) {
        out.wave = rd32(param);
        out.type = INST_PCM;
    } else if (type == INST_PSG) {
        out.wave = rd16(param);  // duty
    } else if (type != INST_NOISE) {
        return false;
    }
    out.key = rd8(param + 4);
    out.attack = rd8(param + 5);
    out.decay = rd8(param + 6);
    out.sustain = rd8(param + 7);
    out.release = rd8(param + 8);
    out.pan = rd8(param + 9);
    return true;
}

// ---- channels ----
const u8 kChannelOrder[16] = {4, 5, 6, 7, 2, 0, 3, 1, 8, 9, 10, 11, 14, 12, 15, 13};

void channel_kill(Channel& c) {
    if (c.track && c.track->last == &c) c.track->last = nullptr;
    c.active = false;
    c.track = nullptr;
    c.player = nullptr;
    c.prio = 0;
}

Channel* alloc_channel(int kind, u16 mask, int prio) {
    if (kind == INST_PSG) mask &= 0x3F00;
    else if (kind == INST_NOISE) mask &= 0xC000;
    mask &= static_cast<u16>(~g_locked);
    Channel* best = nullptr;
    for (int k = 0; k < 16; k++) {
        int n = kChannelOrder[k];
        if (!(mask & (1 << n))) continue;
        Channel& c = g_ch[n];
        if (!c.active) return &c;
        if (!best || c.prio < best->prio || (c.prio == best->prio && c.ampl < best->ampl)) best = &c;
    }
    if (!best || best->prio > prio) return nullptr;
    channel_kill(*best);
    return best;
}

void channel_release(Channel& c) {
    if (!c.active || c.direct) return;
    c.env = 3;
    c.prio = 1;
    c.note_length = -1;
}

void start_sound(Channel& c, const Inst& in) {
    c.kind = in.type;
    c.pos = 0;
    c.decoded = 0;
    c.loop_saved = false;
    if (in.type == INST_PCM) {
        u32 w = in.wave;
        c.format = rd8(w);
        c.loop = rd8(w + 1) != 0;
        u16 timer = rd16(w + 4);
        u32 loop_start = rd16(w + 6), loop_len = rd32(w + 8);  // in words
        c.data = w + 12;
        int per_word = c.format == FMT_PCM8 ? 4 : c.format == FMT_PCM16 ? 2 : 8;
        if (c.format == FMT_ADPCM) {
            // the first word is the decoder's start state
            c.adpcm_pred = static_cast<s16>(rd16(c.data));
            c.adpcm_index = std::min(88, static_cast<int>(rd8(c.data + 2)));
            c.loop_start = loop_start ? (loop_start - 1) * per_word : 0;
            c.length = (loop_start + loop_len - 1) * per_word;
        } else {
            c.loop_start = loop_start * per_word;
            c.length = (loop_start + loop_len) * per_word;
        }
        c.base_rate = timer ? TIMER_CLOCK / timer : 0;
    } else if (in.type == INST_PSG) {
        c.format = FMT_PSG;
        c.duty = static_cast<int>(in.wave) & 7;
    } else {
        c.format = FMT_PSG;
        c.lfsr = 0x7FFF;
    }
}

// ---- sequences ----
Track* track_of(Player& p, int n) { return p.tracks[n] >= 0 ? &g_tracks[p.tracks[n]] : nullptr; }

void track_init(Track& t, Player* p, u32 base, u32 pos) {
    t = Track();
    t.active = true;
    t.player = p;
    t.base = base;
    t.pos = pos;
}

int alloc_track() {
    for (int i = 0; i < 32; i++)
        if (!g_tracks[i].active) return i;
    return -1;
}

void player_stop(Player& p) {
    for (auto& c : g_ch)
        if (c.active && c.player == &p) channel_kill(c);
    for (int i = 0; i < 16; i++) {
        if (p.tracks[i] >= 0) g_tracks[p.tracks[i]].active = false;
        p.tracks[i] = -1;
    }
    p.active = p.prepared = false;
}

void player_prepare(int no, u32 seq, u32 offset, u32 bank) {
    Player& p = g_players[no];
    player_stop(p);
    p.no = no;
    p.seq = seq;
    p.bank = bank;
    p.tempo = 120;
    p.tempo_ratio = 256;
    p.tempo_counter = 240;
    p.volume = 127;
    p.paused = false;
    int t = alloc_track();
    if (t < 0) return;
    track_init(g_tracks[t], &p, seq, seq + offset);
    p.tracks[0] = t;
    // a leading "allocate tracks" (0xFE mask): skipped, tracks come with 0x93
    if (rd8(g_tracks[t].pos) == 0xFE) g_tracks[t].pos += 3;
    p.prepared = true;
    if (g_shared) wr32(g_shared + SW_PLAYERS + no * SW_PLAYER_SIZE + 0x20, 0);  // tick counter
}

u32 read_var_len(Track& t) {
    u32 v = 0;
    for (int i = 0; i < 4; i++) {
        u8 b = rd8(t.pos++);
        v = (v << 7) | (b & 0x7F);
        if (!(b & 0x80)) break;
    }
    return v;
}

void note_on(Track& t, int key, int velocity, int length) {
    Player& p = *t.player;
    Inst in;
    if (!read_inst(p.bank, t.prg, key, in)) return;
    Channel* c = nullptr;
    bool reuse = t.tie && t.last && t.last->active && t.last->track == &t;
    if (reuse) {
        c = t.last;
    } else {
        int prio = std::min(255, p.prio + t.prio);
        c = alloc_channel(in.type, t.alloc_channels & g_alloc[p.no], prio);
        if (!c) return;
        *c = Channel();
        c->active = true;
        c->prio = prio;
        start_sound(*c, in);
        c->attack = attack_level(t.attack != 0xFF ? t.attack : in.attack);
        c->decay = decay_rate(t.decay != 0xFF ? t.decay : in.decay);
        c->sustain = g_db_square[t.sustain != 0xFF ? t.sustain : in.sustain] << 7;
        c->release = decay_rate(t.release != 0xFF ? t.release : in.release);
        c->ampl = AMPL_MIN;
        c->env = 0;
    }
    c->track = &t;
    c->player = &p;
    c->key = key;
    c->orig_key = in.key;
    c->velocity = velocity;
    c->inst_pan = in.pan;
    c->note_length = t.tie ? -1 : length;
    // portamento and sweep
    int sweep = t.sweep_pitch;
    if (t.porta) sweep += (t.porta_key - key) << 6;
    c->sweep_pitch = sweep;
    c->sweep_cnt = 0;
    if (t.porta_time == 0) {
        c->sweep_len = length;
        c->auto_sweep = false;
    } else {
        c->sweep_len = static_cast<int>((static_cast<long>(t.porta_time) * t.porta_time * std::abs(sweep)) >> 11);
        c->auto_sweep = true;
    }
    t.porta_key = key;
    c->mod_type = t.mod_type;
    c->mod_depth = t.mod_depth;
    c->mod_range = t.mod_range;
    c->mod_speed = t.mod_speed;
    c->mod_delay = t.mod_delay;
    c->mod_delay_cnt = 0;
    c->mod_counter = 0;
    t.last = c;
}

// Steps a track one tick; false at its end
bool track_step(Track& t) {
    Player& p = *t.player;
    if (t.wait > 0) {
        t.wait--;
        if (t.wait > 0) return true;
    }
    for (int guard = 0; guard < 10000; guard++) {
        if (t.wait > 0) return true;
        u8 cmd = rd8(t.pos++);
        bool cond = true;
        int arg_mode = 0;  // 0 normal, 1 random, 2 variable
        if (cmd == 0xA2) {
            cond = t.cmp;
            cmd = rd8(t.pos++);
        }
        if (cmd == 0xA0) {
            arg_mode = 1;
            cmd = rd8(t.pos++);
        } else if (cmd == 0xA1) {
            arg_mode = 2;
            cmd = rd8(t.pos++);
        }
        // the command's last argument, by its mode (size: 1 u8, -1 s8, 2 s16)
        auto last_arg = [&](int size) -> int {
            if (arg_mode == 1) {
                s16 lo = static_cast<s16>(rd16(t.pos)), hi = static_cast<s16>(rd16(t.pos + 2));
                t.pos += 4;
                int range = hi - lo + 1;
                return range > 0 ? lo + static_cast<int>((static_cast<u32>(rng()) * range) >> 16) : lo;
            }
            if (arg_mode == 2) return get_var(&p, rd8(t.pos++));
            int v = 0;
            if (size == 1) v = rd8(t.pos);
            else if (size == 2) v = static_cast<s16>(rd16(t.pos));
            else if (size == -1) v = static_cast<s8>(rd8(t.pos));
            t.pos += std::abs(size);
            return v;
        };
        if (cmd < 0x80) {  // note
            int velocity = rd8(t.pos++);
            int length = arg_mode ? last_arg(0) : static_cast<int>(read_var_len(t));
            if (!cond || t.muted) continue;
            int key = std::clamp(cmd + t.transpose, 0, 127);
            note_on(t, key, velocity, length);
            if (t.note_wait) t.wait = length;
            continue;
        }
        switch (cmd) {
        case 0x80: {  // rest
            int v = arg_mode ? last_arg(0) : static_cast<int>(read_var_len(t));
            if (cond) t.wait = v;
            break;
        }
        case 0x81: {  // program
            int v = arg_mode ? last_arg(0) : static_cast<int>(read_var_len(t));
            if (cond) t.prg = v;
            break;
        }
        case 0x93: {  // open track
            int n = rd8(t.pos);
            u32 off = rd8(t.pos + 1) | rd8(t.pos + 2) << 8 | rd8(t.pos + 3) << 16;
            t.pos += 4;
            if (!cond || n == 0 || n > 15) break;
            if (p.tracks[n] >= 0) g_tracks[p.tracks[n]].active = false;
            int k = alloc_track();
            if (k < 0) break;
            track_init(g_tracks[k], &p, t.base, t.base + off);
            p.tracks[n] = k;
            break;
        }
        case 0x94: {  // jump
            u32 off = rd8(t.pos) | rd8(t.pos + 1) << 8 | rd8(t.pos + 2) << 16;
            t.pos += 3;
            if (cond) t.pos = t.base + off;
            break;
        }
        case 0x95: {  // call
            u32 off = rd8(t.pos) | rd8(t.pos + 1) << 8 | rd8(t.pos + 2) << 16;
            t.pos += 3;
            if (cond && t.stack_depth < 3) {
                t.call_stack[t.stack_depth] = t.pos;
                t.loop_count[t.stack_depth] = 0;
                t.stack_depth++;
                t.pos = t.base + off;
            }
            break;
        }
        case 0xB0: case 0xB1: case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB8:
        case 0xB9: case 0xBA: case 0xBB: case 0xBC: case 0xBD: {
            int var = rd8(t.pos++);
            int v = last_arg(2);
            if (!cond) break;
            s16 cur = get_var(&p, var);
            switch (cmd) {
            case 0xB0: cur = static_cast<s16>(v); break;
            case 0xB1: cur = static_cast<s16>(cur + v); break;
            case 0xB2: cur = static_cast<s16>(cur - v); break;
            case 0xB3: cur = static_cast<s16>(cur * v); break;
            case 0xB4: if (v) cur = static_cast<s16>(cur / v); break;
            case 0xB5: cur = static_cast<s16>(v >= 0 ? cur << v : cur >> -v); break;
            case 0xB6: {
                int r = static_cast<int>((static_cast<u32>(rng()) * (std::abs(v) + 1)) >> 16);
                cur = static_cast<s16>(v < 0 ? -r : r);
                break;
            }
            case 0xB8: t.cmp = cur == v; break;
            case 0xB9: t.cmp = cur >= v; break;
            case 0xBA: t.cmp = cur > v; break;
            case 0xBB: t.cmp = cur <= v; break;
            case 0xBC: t.cmp = cur < v; break;
            case 0xBD: t.cmp = cur != v; break;
            }
            if (cmd <= 0xB6) set_var(&p, var, cur);
            break;
        }
        case 0xC0: { int v = last_arg(1); if (cond) t.pan = v - 64; break; }
        case 0xC1: { int v = last_arg(1); if (cond) t.volume = v; break; }
        case 0xC2: { int v = last_arg(1); if (cond) p.volume = static_cast<u8>(v); break; }
        case 0xC3: { int v = last_arg(-1); if (cond) t.transpose = v; break; }
        case 0xC4: { int v = last_arg(-1); if (cond) t.bend = v; break; }
        case 0xC5: { int v = last_arg(1); if (cond) t.bend_range = v; break; }
        case 0xC6: { int v = last_arg(1); if (cond) t.prio = v; break; }
        case 0xC7: { int v = last_arg(1); if (cond) t.note_wait = v != 0; break; }
        case 0xC8: {
            int v = last_arg(1);
            if (!cond) break;
            t.tie = v != 0;
            if (t.last && t.last->active && t.last->track == &t) channel_release(*t.last);
            t.last = nullptr;
            break;
        }
        case 0xC9: {
            int v = last_arg(1);
            if (cond) t.porta_key = std::clamp(v + t.transpose, 0, 127), t.porta = true;
            break;
        }
        case 0xCA: { int v = last_arg(1); if (cond) t.mod_depth = v; break; }
        case 0xCB: { int v = last_arg(1); if (cond) t.mod_speed = v; break; }
        case 0xCC: { int v = last_arg(1); if (cond) t.mod_type = v; break; }
        case 0xCD: { int v = last_arg(1); if (cond) t.mod_range = v; break; }
        case 0xCE: { int v = last_arg(1); if (cond) t.porta = v != 0; break; }
        case 0xCF: { int v = last_arg(1); if (cond) t.porta_time = v; break; }
        case 0xD0: { int v = last_arg(1); if (cond) t.attack = v; break; }
        case 0xD1: { int v = last_arg(1); if (cond) t.decay = v; break; }
        case 0xD2: { int v = last_arg(1); if (cond) t.sustain = v; break; }
        case 0xD3: { int v = last_arg(1); if (cond) t.release = v; break; }
        case 0xD4: {  // loop start
            int v = last_arg(1);
            if (cond && t.stack_depth < 3) {
                t.call_stack[t.stack_depth] = t.pos;
                t.loop_count[t.stack_depth] = v;
                t.stack_depth++;
            }
            break;
        }
        case 0xD5: { int v = last_arg(1); if (cond) t.expression = v; break; }
        case 0xD6: last_arg(1); break;  // print a variable
        case 0xD7: { int v = last_arg(1); if (cond) t.muted = v != 0; break; }
        case 0xE0: { int v = last_arg(2); if (cond) t.mod_delay = v; break; }
        case 0xE1: { int v = last_arg(2); if (cond) p.tempo = static_cast<u16>(v); break; }
        case 0xE3: { int v = last_arg(2); if (cond) t.sweep_pitch = v; break; }
        case 0xFC: {  // loop end
            if (!cond || t.stack_depth == 0) break;
            int& n = t.loop_count[t.stack_depth - 1];
            if (n != 0 && --n == 0) {
                t.stack_depth--;
                break;
            }
            t.pos = t.call_stack[t.stack_depth - 1];
            break;
        }
        case 0xFD:  // return
            if (cond && t.stack_depth > 0) t.pos = t.call_stack[--t.stack_depth];
            break;
        case 0xFE:
            t.pos += 2;
            break;
        case 0xFF:  // end
            if (!cond) break;
            return false;
        default:
            rt_log("snd: unknown sequence command %02x at %08x", cmd, t.pos - 1);
            return false;
        }
    }
    return true;
}

// A tick of the player's sequence; false when it has ended
bool player_tick(Player& p) {
    bool any = false;
    for (int i = 0; i < 16; i++) {
        Track* t = track_of(p, i);
        if (!t) continue;
        if (!t->active) {
            p.tracks[i] = -1;
            continue;
        }
        if (!track_step(*t)) {
            t->active = false;
            for (auto& c : g_ch)
                if (c.active && c.track == t) {
                    channel_release(c);
                    c.track = nullptr;
                }
            t->last = nullptr;
            p.tracks[i] = -1;
            continue;
        }
        any = true;
    }
    // note lengths count in ticks
    for (auto& c : g_ch) {
        if (!c.active || c.player != &p || c.env == 3) continue;
        if (c.note_length > 0 && --c.note_length == 0) channel_release(c);
        if (!c.auto_sweep && c.sweep_cnt < c.sweep_len) c.sweep_cnt++;
    }
    if (!any) {
        for (auto& c : g_ch)
            if (c.active && c.player == &p) return true;  // releasing
        return false;
    }
    return true;
}

// ---- the driver's frame ----
void channel_frame(Channel& c) {
    if (!c.active) return;
    if (c.direct) {
        static const int kShiftDiv[4] = {1, 2, 4, 16};
        float a = c.reg_volume / 127.0f / static_cast<float>(kShiftDiv[c.reg_shift & 3]);
        c.gain_l = a * (127 - c.reg_pan) / 127.0f;
        c.gain_r = a * c.reg_pan / 127.0f;
        c.step = c.base_rate / OUT_RATE;
        return;
    }
    // envelope
    switch (c.env) {
    case 0:
        c.ampl = -((-c.ampl * c.attack) >> 8);
        if (c.ampl == 0) c.env = 1;
        break;
    case 1:
        c.ampl -= c.decay;
        if (c.ampl <= c.sustain) c.ampl = c.sustain, c.env = 2;
        break;
    case 2:
        break;
    case 3:
        c.ampl -= c.release;
        if (c.ampl <= AMPL_MIN) {
            channel_kill(c);
            return;
        }
        break;
    }
    Track* t = c.track;
    Player* p = c.player;
    int vol = g_db_square[c.velocity] + (c.ampl >> 7);
    int pitch = (c.key - c.orig_key) * 64;
    int pan = c.inst_pan - 64;
    if (t) {
        vol += g_db_square[t->volume] + g_db_square[t->expression];
        pitch += (t->bend * t->bend_range) >> 1;
        pan += t->pan;
    }
    if (p) vol += g_db_square[p->volume] + p->ext_fader;
    // sweep (portamento)
    if (c.sweep_pitch && c.sweep_len > 0 && c.sweep_cnt <= c.sweep_len)
        pitch += static_cast<int>(static_cast<long>(c.sweep_pitch) * (c.sweep_len - c.sweep_cnt) / c.sweep_len);
    if (c.auto_sweep && c.sweep_cnt < c.sweep_len) c.sweep_cnt++;
    // modulation (LFO)
    if (c.mod_depth) {
        if (c.mod_delay_cnt < c.mod_delay) {
            c.mod_delay_cnt++;
        } else {
            c.mod_counter = static_cast<u16>((c.mod_counter + (c.mod_speed << 6)) % 0x8000);
            long m = static_cast<long>(sine(c.mod_counter >> 8)) * c.mod_range * c.mod_depth;
            if (c.mod_type == 1) vol += static_cast<int>((m * 60) >> 14);
            else if (c.mod_type == 2) pan += static_cast<int>(m >> 8);
            else pitch += static_cast<int>(m >> 8);
        }
    }
    pan = std::clamp(pan, -64, 63) + 64;
    float amp = vol <= -723 ? 0.0f : static_cast<float>(std::pow(10.0, vol / 200.0));
    c.gain_l = amp * (127 - pan) / 127.0f;
    c.gain_r = amp * pan / 127.0f;
    double ratio = std::pow(2.0, pitch / 768.0);
    if (c.kind == INST_PSG || c.kind == INST_NOISE) {
        // eight steps a cycle; the instrument's key at 440 Hz * 2^((key - 69) / 12)
        double f = 440.0 * std::pow(2.0, (c.orig_key - 69) / 12.0) * 8.0;
        c.step = f * ratio / OUT_RATE;
    } else {
        c.step = c.base_rate * ratio / OUT_RATE;
    }
}

void update_shared() {
    if (!g_shared) return;
    u32 players = 0;
    for (int i = 0; i < 16; i++)
        if (g_players[i].active) players |= 1u << i;
    u16 chans = 0;
    for (int i = 0; i < 16; i++)
        if (g_ch[i].active) chans |= static_cast<u16>(1 << i);
    wr32(g_shared + SW_PLAYER_STATUS, players);
    wr16(g_shared + SW_CHANNEL_STATUS, chans);
}

void driver_frame() {
    for (auto& p : g_players) {
        if (!p.active || p.paused) continue;
        int ticks = 0;
        while (p.tempo_counter >= 240) {
            p.tempo_counter -= 240;
            ticks++;
        }
        for (int i = 0; i < ticks; i++) {
            if (!player_tick(p)) {
                player_stop(p);
                break;
            }
            if (g_shared) {
                u32 a = g_shared + SW_PLAYERS + p.no * SW_PLAYER_SIZE + 0x20;
                wr32(a, rd32(a) + 1);
            }
        }
        if (p.active) p.tempo_counter = static_cast<u16>(p.tempo_counter + ((p.tempo * p.tempo_ratio) >> 8));
    }
    for (auto& c : g_ch) channel_frame(c);
    update_shared();
}

// ---- mixing ----
s16 adpcm_step(Channel& c, u8 nibble) {
    static const s16 kSteps[89] = {
        7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
        31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
        130,   143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
        544,   598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
        2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
        9493,  10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};
    static const int kIndex[8] = {-1, -1, -1, -1, 2, 4, 6, 8};
    int step = kSteps[c.adpcm_index];
    int diff = step >> 3;
    if (nibble & 1) diff += step >> 2;
    if (nibble & 2) diff += step >> 1;
    if (nibble & 4) diff += step;
    if (nibble & 8) c.adpcm_pred = std::max(-0x7FFF, c.adpcm_pred - diff);
    else c.adpcm_pred = std::min(0x7FFF, c.adpcm_pred + diff);
    c.adpcm_index = std::clamp(c.adpcm_index + kIndex[nibble & 7], 0, 88);
    return static_cast<s16>(c.adpcm_pred);
}

// The channel's next source sample; false when it has ended
bool next_sample(Channel& c, s16& out) {
    if (c.format == FMT_PSG) {
        if (c.kind == INST_NOISE) {
            bool carry = c.lfsr & 1;
            c.lfsr >>= 1;
            if (carry) c.lfsr ^= 0x6000;
            out = carry ? -0x7FFF : 0x7FFF;
        } else {
            int n = static_cast<int>(c.decoded++ & 7);
            out = n <= c.duty ? 0x7FFF : -0x7FFF;
        }
        return true;
    }
    if (c.decoded >= c.length) {
        if (!c.loop || c.length <= c.loop_start) return false;
        c.decoded = c.loop_start;
        if (c.format == FMT_ADPCM && c.loop_saved) c.adpcm_pred = c.loop_pred, c.adpcm_index = c.loop_index;
    }
    u32 i = c.decoded++;
    if (c.format == FMT_PCM8) {
        out = static_cast<s16>(static_cast<s8>(rd8(c.data + i)) * 256);
    } else if (c.format == FMT_PCM16) {
        out = static_cast<s16>(rd16(c.data + i * 2));
    } else {
        if (i == c.loop_start && !c.loop_saved) {
            c.loop_saved = true;
            c.loop_pred = c.adpcm_pred;
            c.loop_index = c.adpcm_index;
        }
        u8 b = rd8(c.data + 4 + i / 2);
        out = adpcm_step(c, (i & 1) ? b >> 4 : b & 0xF);
    }
    return true;
}

bool advance(Channel& c) {
    while (c.pos >= 1.0) {
        c.pos -= 1.0;
        s16 s;
        if (!next_sample(c, s)) {
            if (c.direct) c.active = false;
            else channel_kill(c);
            return false;
        }
        c.hist[0] = c.hist[1], c.hist[1] = c.hist[2], c.hist[2] = c.hist[3], c.hist[3] = s;
    }
    return true;
}

void mix(float* out, int frames) {
    for (auto& c : g_ch) {
        if (!c.active || c.step <= 0) continue;
        bool square = c.format == FMT_PSG;
        for (int i = 0; i < frames; i++) {
            float t = static_cast<float>(c.pos);
            float p0 = c.hist[0], p1 = c.hist[1], p2 = c.hist[2], p3 = c.hist[3];
            // cubic (Catmull-Rom) between the middle two; square waves stay square
            float v = square ? p2
                             : p1 + 0.5f * t * (p2 - p0 + t * (2 * p0 - 5 * p1 + 4 * p2 - p3 + t * (3 * (p1 - p2) + p3 - p0)));
            out[i * 2] += v * c.gain_l;
            out[i * 2 + 1] += v * c.gain_r;
            c.pos += c.step;
            if (!advance(c)) break;
        }
    }
}

// ---- commands ----
std::map<u32, u32> g_counts;

void set_player_param(int no, u32 offset, u32 value, u32 size) {
    if (no < 0 || no > 15 || offset + size > sizeof(Player::raw)) return;
    Player& p = g_players[no];
    for (u32 i = 0; i < size; i++) p.raw[offset + i] = static_cast<u8>(value >> (8 * i));
    switch (offset) {
    case 4: p.prio = p.raw[4]; break;
    case 5: p.volume = p.raw[5]; break;
    case 6: p.ext_fader = static_cast<s16>(p.raw[6] | p.raw[7] << 8); break;
    case 0x18: p.tempo = static_cast<u16>(p.raw[0x18] | p.raw[0x19] << 8); break;
    case 0x1a: p.tempo_ratio = static_cast<u16>(p.raw[0x1a] | p.raw[0x1b] << 8); break;
    default:
        if (g_counts[2000 + offset]++ == 0) rt_log("snd: player param at %u (size %u) not handled", offset, size);
        break;
    }
}

void run_command(u32 id, u32 a0, u32 a1, u32 a2, u32 a3) {
    switch (id) {
    case 0:  // start a sequence
        player_prepare(a0 & 15, a1, a2, a3);
        g_players[a0 & 15].active = true;
        break;
    case 1:  // stop
        player_stop(g_players[a0 & 15]);
        break;
    case 2:  // prepare
        player_prepare(a0 & 15, a1, a2, a3);
        break;
    case 3:  // start a prepared one
        if (g_players[a0 & 15].prepared) g_players[a0 & 15].active = true;
        break;
    case 4:  // pause
        g_players[a0 & 15].paused = a1 != 0;
        break;
    case 6:  // player parameter
        set_player_param(static_cast<int>(a0), a1, a2, a3);
        break;
    case 9:  // the channels a player's tracks may use
        g_alloc[a0 & 15] = static_cast<u16>(a2);
        break;
    case 12:  // start timers: channels, (captures), alarms
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i) && g_ch[i].direct) g_ch[i].active = true, channel_frame(g_ch[i]);
        for (int i = 0; i < 8; i++)
            if (a2 & (1u << i)) {
                Alarm& al = g_alarms[i];
                al.active = true;
                al.next = g_time + al.tick * 64.0 / ARM7_CLOCK;
            }
        break;
    case 13:  // stop timers
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i) && g_ch[i].direct) g_ch[i].active = false;
        for (int i = 0; i < 8; i++)
            if (a2 & (1u << i)) g_alarms[i].active = false;
        break;
    case 14: {  // a direct PCM channel
        int n = a0 & 0xFFFF;
        if (n > 15) break;
        Channel& c = g_ch[n];
        c = Channel();
        c.direct = true;
        c.kind = INST_PCM;
        c.format = (a3 >> 24) & 3;
        c.loop = ((a3 >> 26) & 3) == 1;
        c.data = a1;
        int per_word = c.format == FMT_PCM8 ? 4 : c.format == FMT_PCM16 ? 2 : 8;
        u32 len = a2 & 0x3FFFFF, loop_start = a3 & 0xFFFF;
        c.loop_start = loop_start * per_word;
        c.length = (loop_start + len) * per_word;
        if (c.format == FMT_ADPCM) {
            c.adpcm_pred = static_cast<s16>(rd16(c.data));
            c.adpcm_index = std::min(88, static_cast<int>(rd8(c.data + 2)));
        }
        c.reg_shift = (a2 >> 22) & 3;
        c.reg_volume = (a2 >> 24) & 0x7F;
        c.reg_pan = (a3 >> 16) & 0x7F;
        u32 timer = a0 >> 16;
        c.base_rate = timer ? TIMER_CLOCK / timer : 0;
        break;
    }
    case 18: {  // an alarm
        Alarm& al = g_alarms[a0 & 7];
        al.tick = a1;
        al.period = a2;
        al.id = a3;
        al.active = false;
        break;
    }
    case 20:  // channel volume
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i)) g_ch[i].reg_volume = static_cast<int>(a1 & 0x7F), g_ch[i].reg_shift = static_cast<int>(a2 & 3);
        break;
    case 21:  // channel pan
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i)) g_ch[i].reg_pan = static_cast<int>(a1 & 0x7F);
        break;
    case 23:  // master volume
        g_master_volume = static_cast<u8>(a0);
        break;
    case 26:  // lock channels
        g_locked |= static_cast<u16>(a0);
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i) && g_ch[i].active && !g_ch[i].direct) channel_kill(g_ch[i]);
        break;
    case 27:  // unlock
        g_locked &= static_cast<u16>(~a0);
        break;
    case 28:  // stop the unlocked channels
        for (int i = 0; i < 16; i++)
            if (a0 & (1u << i) && !(g_locked & (1 << i))) channel_kill(g_ch[i]);
        break;
    case 29:  // the shared work
        g_shared = a0;
        break;
    case 30:  // invalidate sequence data: players reading it stop
        for (auto& p : g_players)
            if ((p.active || p.prepared) && p.seq >= a0 && p.seq < a1) player_stop(p);
        break;
    case 31:  // invalidate a bank
        for (auto& p : g_players)
            if ((p.active || p.prepared) && p.bank >= a0 && p.bank < a1) player_stop(p);
        break;
    case 32:  // invalidate waves: channels playing them stop
        for (auto& c : g_ch)
            if (c.active && !c.direct && c.data >= a0 && c.data < a1) channel_kill(c);
        break;
    default:
        if (g_counts[1000 + id]++ == 0) rt_log("snd: command %u not handled", id);
        break;
    }
}

void run_list(u32 cmd) {
    for (int n = 0; cmd && n < 256 && in_ram(cmd, 0x18); n++) {
        run_command(rd32(cmd + 4), rd32(cmd + 8), rd32(cmd + 12), rd32(cmd + 16), rd32(cmd + 20));
        cmd = rd32(cmd);
    }
    if (g_shared) wr32(g_shared + SW_FINISH, rd32(g_shared + SW_FINISH) + 1);
    update_shared();
}

#if 0  // Parked 2026-11-05 (docs/REVIEW.md OLD-2): the command lists logged on their way to the
       // emulated ARM7 (files/emulated_snd.txt). Out of the build, kept for reference.
void log_list(u32 cmd) {
    for (int n = 0; cmd && n < 256 && in_ram(cmd, 0x18); n++) {
        u32 id = rd32(cmd + 4);
        if (g_counts[id]++ < 3)
            rt_log("snd: command %u args %08x %08x %08x %08x", id, rd32(cmd + 8), rd32(cmd + 12), rd32(cmd + 16),
                   rd32(cmd + 20));
        cmd = rd32(cmd);
    }
}
#endif

// alarms that came due, run in the game at the frame's end
u32 g_due[16];
int g_due_count;

}  // namespace

void init(const std::string& dir) {
    (void)dir;
    make_tables();
    for (int i = 0; i < 16; i++) {
        g_players[i].no = i;
        for (int& t : g_players[i].tracks) t = -1;
        g_alloc[i] = 0xFFFF;
    }
    rt_log("snd: native driver");
}

// PXI_SendWordByFifo(fifo, data, err)
u64 pxi_send(HookFrame* f) {
    if (f->r[0] == FIFO_SOUND) {
        if (f->r[1] != 0) run_list(f->r[1]);
        f->r[0] = 0;  // sent
        return os::resume(f->lr, false);
    }
    return os::resume(pxi_send_original, false);
}

float soft_limit(float x) {
    float a = std::fabs(x);
    if (a > 24576.0f) x = std::copysign(24576.0f + (a - 24576.0f) / (1.0f + (a - 24576.0f) / 8192.0f), x);
    return x > 32767.0f ? 32767.0f : x < -32767.0f ? -32767.0f : x;
}

// The sound of `frames` output frames (stereo floats, added to `out`): the
// driver's frames and alarms in that time
void frame(float* out, int frames) {
    int done = 0;
    while (done < frames) {
        if (g_frame_time <= g_time) {
            driver_frame();
            g_frame_time += FRAME_SECONDS;
            continue;
        }
        int n = std::min(frames - done, std::max(1, static_cast<int>(std::ceil((g_frame_time - g_time) * OUT_RATE))));
        mix(out + done * 2, n);
        done += n;
        g_time += n / OUT_RATE;
        for (int i = 0; i < 8; i++) {
            Alarm& al = g_alarms[i];
            while (al.active && al.next <= g_time) {
                if (g_due_count < 16) g_due[g_due_count++] = static_cast<u32>(i) | (al.id & 0xFF) << 8;
                if (al.period == 0) {
                    al.active = false;
                    break;
                }
                al.next += al.period * 64.0 / ARM7_CLOCK;
            }
        }
    }
    float master = g_master_volume / 127.0f;
    for (int i = 0; i < frames * 2; i++) out[i] *= master;
}

// The alarms that came due, sent to the game as the ARM7's driver does (a
// PXI word on the sound tag: the game's interrupt handler runs the alarm)
void run_alarms() {
    for (int i = 0; i < g_due_count; i++) hw::pxi_to_arm9(g_due[i] << 6 | FIFO_SOUND);
    g_due_count = 0;
}

}  // namespace snd
