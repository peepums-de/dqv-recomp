// The game's sound, from the decompiled sound player (src/main/sound):
// every sound effect it starts goes to a queue the app reads (haptics), and
// the music and effect volumes get the app's own scale on top of the game's
// options (music quieter or off while fast-forwarding).
#include "rt.h"
#include "dqv_eur.h"

#include <atomic>

namespace sound {

std::atomic<int> music_percent{100}, effects_percent{100}, fast_music_percent{100};
std::atomic<bool> fast{false};
bool log_effects;

namespace {

// Sound effects started, for the app (one reader, one writer)
constexpr u32 QUEUE = 64;
u16 g_queue[QUEUE];
std::atomic<u32> g_head{0}, g_tail{0};

// The scale last applied to each handle kind, to notice a change
int g_applied[2] = {100, 100};

// DsSoundPlayer (SoundPlayer.hpp): bgmHandle_[3] at +0x10, seHandle_[8] at
// +0xC4, unkHandle_ at +0x2A4; SoundSeqHandle is 0x3C bytes
constexpr u32 SEQ_HANDLE_SIZE = 0x3C, BGM_HANDLES = 0x10, SE_HANDLES = 0xC4;
constexpr u32 H_CUR = 0x08, H_VOLUME_SYS = 0x18, H_VOLUME = 0x1C;

int music_scale() { return fast ? music_percent * fast_music_percent / 100 : music_percent.load(); }

// The app's scale for a handle: music, effects, or none (the extra handle)
int scale_of(u32 handle) {
    u32 p = dqv::g_SoundPlayer;
    if (handle >= p + BGM_HANDLES && handle < p + SE_HANDLES) return music_scale();
    if (handle >= p + SE_HANDLES && handle < p + SE_HANDLES + 8 * SEQ_HANDLE_SIZE) return effects_percent;
    return 100;
}

// NNS_SndPlayerSetVolume on the handle's current NNS handle
void set_nns_volume(u32 handle, int volume) {
    if (log_effects) rt_log("volume %08x: %d", handle, volume);
    u32 args[4] = {handle + 4 * mem::at<u32>(handle + H_CUR), static_cast<u32>(volume), 0, 0};
    dq_call_game(dqv::NNS_SndPlayerSetVolume | 1, os::game_sp(), args);
}

void apply(u32 handle) {
    int v = mem::at<s32>(handle + H_VOLUME_SYS) * mem::at<s32>(handle + H_VOLUME) / 127;
    set_nns_volume(handle, v * scale_of(handle) / 100);
}

}  // namespace

// DsSoundPlayer::playSe(a, se): r2 = the effect (SEQ_SE index)
u32 play_se_original;
u64 play_se(HookFrame* f) {
    u32 se = f->r[2], h = g_head.load(std::memory_order_relaxed);
    if (h - g_tail.load(std::memory_order_acquire) < QUEUE) {
        g_queue[h % QUEUE] = static_cast<u16>(se);
        g_head.store(h + 1, std::memory_order_release);
    }
    if (log_effects) rt_log("se %#x (lr %08x)", se, f->lr);
    return os::resume(play_se_original, false);
}

// SoundSeqHandle::setVolume(volume) (unkfunc_020865a4), replaced:
// volume_ = volume, then the NNS volume with the app's scale
u64 set_volume(HookFrame* f) {
    u32 handle = f->r[0];
    mem::at<s32>(handle + H_VOLUME) = static_cast<s32>(f->r[1]);
    set_nns_volume(handle, static_cast<s32>(f->r[1]) * scale_of(handle) / 100);
    return os::resume(f->lr, false);
}

// SoundSeqHandle::applyVolume() (unkfunc_020865b4), replaced: the same with the scale
u64 apply_volume(HookFrame* f) {
    apply(f->r[0]);
    return os::resume(f->lr, false);
}

// DsSoundPlayer::update() (unkfunc_0205caa0, every frame): a changed scale
// is applied to the handles playing, then the game's own update
u32 update_original;
u64 update(HookFrame* f) {
    int m = music_scale(), e = effects_percent;
    u32 p = f->r[0];
    if (m != g_applied[0]) {
        g_applied[0] = m;
        for (u32 k = 0; k < 3; k++) apply(p + BGM_HANDLES + k * SEQ_HANDLE_SIZE);
    }
    if (e != g_applied[1]) {
        g_applied[1] = e;
        for (u32 k = 0; k < 8; k++) apply(p + SE_HANDLES + k * SEQ_HANDLE_SIZE);
    }
    return os::resume(update_original, false);
}

int effects(u16* out, int max) {
    int n = 0;
    u32 t = g_tail.load(std::memory_order_relaxed), h = g_head.load(std::memory_order_acquire);
    while (t != h && n < max) out[n++] = g_queue[t++ % QUEUE];
    g_tail.store(t, std::memory_order_release);
    return n;
}

}  // namespace sound
