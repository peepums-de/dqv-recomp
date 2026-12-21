// Dragon Quest V: from DQIV-DECOMP's src/main/sound/SoundSystem.cpp, changed to DQV's
// (Thumb; the handles have two players, the system three sound heaps)
#include "main/sound/SoundPlayer.hpp"
#include "main/data/DataObject.hpp"
#include "nnsys/snd.hpp"

int g_seqStartVolume = 0x7f;

THUMB SoundSeqHandle::SoundSeqHandle()
{
    volumeSys_ = 0x7f;
    volume_ = 0x7f;
    unk_28 = 0;
    seNo_ = 0;
    justStarted_ = 0;
    seqNo_[0] = 0;
    seqNo_[1] = 0;
    playing_[0] = 0;
    playing_[1] = 0;
}

THUMB SoundSeqHandle::~SoundSeqHandle()
{
}

THUMB void SoundSeqHandle::setup(int a)
{
    cur_ = 0;
    pause_ = 0;
    func_0207344c(&handle_[0]);
    func_0207344c(&handle_[1]);
    unk_14 = a;
}

THUMB void SoundSeqHandle::play(int bgm, int pause)
{
    if (pause_ && pause == 0) {
        if (playing_[0] == 0) {
            seqNo_[0] = -1;
        }
        if (playing_[1] == 0) {
            seqNo_[1] = -1;
        }
        if (bgm != seqNo_[0]) {
            stopAll(15);
            func_020731e4();
        }
    }
    prev_ = cur_;
    if (pause == 0) {
        cur_ = 0;
        if (pause_) {
            setPause(0);
            applyVolume();
            return;
        }
        func_0207581c(&handle_[cur_], bgm);
    } else {
        if (pause) {
            setPause(1);
        }
        cur_ = 1;
        func_0207581c(&handle_[cur_], bgm);
    }
    seqNo_[cur_] = bgm;
    playing_[cur_] = 1;
    func_020734e0(&handle_[cur_], g_seqStartVolume);
    applyVolume();
}

THUMB void SoundSeqHandle::stop(int fade)
{
    if (cur_ == 0) {
        pause_ = 0;
    }
    func_0207343c(&handle_[cur_], fade);
    playing_[cur_] = 0;
}

THUMB int SoundSeqHandle::isPlaying()
{
    if (isPause()) {
        if (func_02073478(seqNo_[1])) {
            return 1;
        }
    } else {
        int a = func_02073478(seqNo_[0]);
        int b = func_02073478(seqNo_[1]);
        if (a || b) {
            return 1;
        }
    }
    return 0;
}

THUMB int SoundSeqHandle::isStopped()
{
    if (isPause() && func_02073478(seqNo_[1]) == 0) {
        return 1;
    }
    if (func_02073478(seqNo_[0]) == 0 && func_02073478(seqNo_[1]) == 0) {
        return 1;
    }
    return 0;
}

THUMB void SoundSeqHandle::setPause(int flag)
{
    pause_ = flag;
    func_0207b510(&handle_[cur_], flag);
}

THUMB int SoundSeqHandle::isPause()
{
    return pause_;
}

THUMB void SoundSeqHandle::stopAll(int fade)
{
    func_0207343c(&handle_[0], 0);
    func_0207343c(&handle_[1], 0);
    playing_[0] = 0;
    playing_[1] = 0;
    pause_ = 0;
    cur_ = 0;
}

THUMB void SoundSeqHandle::playSe(int a, int se)
{
    int playerNo;
    int pan;
    int mode;
    int prio;
    func_0207343c(&handle_[cur_], 0);
    pan = 0xff00;
    mode = 0;
    playerNo = 9;
    prio = -1;
    if (se == 0x12c) {
        mode = 1;
        prio = 0x32;
    }
    if (se == 0x192) {
        playerNo = 9;
        mode = 1;
        prio = 0x7f;
        pan = 0xc000;
    }
    if (se == 0x194) {
        playerNo = 9;
        mode = 1;
        prio = 0x64;
    }
    if (se == 0x195) {
        playerNo = 9;
        mode = 1;
        prio = 0x64;
    }
    if (se == 0x196) {
        playerNo = 9;
        mode = 1;
        prio = 0x78;
    }
    if (se == 0x197) {
        playerNo = 9;
        mode = 1;
        prio = 0x78;
    }
    if (se == 0x208) {
        playerNo = 9;
        mode = 1;
        prio = 0x78;
    }
    if (se == 0x209) {
        playerNo = 9;
        mode = 1;
        prio = 0x78;
    }
    if (se == 0x132) {
        playerNo = 9;
        mode = 1;
        prio = 0x7f;
    }
    if (se == 0x1f5) {
        playerNo = 9;
        mode = 1;
        prio = 0x7f;
    }
    if (se == 0x44c) {
        playerNo = 10;
        mode = 2;
        prio = 0x7f;
    }
    if (mode == 0) {
        func_02075864(&handle_[cur_], a, se);
    }
    if (mode == 1) {
        func_0207cf2c(&handle_[cur_], playerNo, -1, prio, a, se);
        func_0207b59c(&handle_[cur_], 0xffff, pan);
    }
    if (mode == 2) {
        func_0207cf2c(&handle_[cur_], playerNo, -1, prio, a, se);
    }
    unk_28 = a;
    seNo_ = se;
    justStarted_ = 1;
}

THUMB int SoundSeqHandle::isSe(int a, int se)
{
    if (unk_28 != a) {
        return 0;
    }
    return seNo_ == se;
}

THUMB void SoundSeqHandle::stopSe(int fade)
{
    func_0207343c(&handle_[cur_], fade);
    unk_28 = -1;
    seNo_ = -1;
    justStarted_ = 0;
}

THUMB int SoundSeqHandle::isSeActive()
{
    if (func_02073564(&handle_[cur_]) != 0) {
        return 1;
    }
    return justStarted_ == 1;
}

THUMB void SoundSeqHandle::setVolume(int volume)
{
    volume_ = volume;
    func_020734cc(&handle_[cur_], volume);
}

THUMB PC_HOOKABLE void SoundSeqHandle::applyVolume()
{
    func_020734cc(&handle_[cur_], volumeSys_ * volume_ / 127);
}

THUMB DsSoundSystem::DsSoundSystem()
{
    unk_a8 = 0;
}

THUMB DsSoundSystem::~DsSoundSystem()
{
}

THUMB void DsSoundSystem::setup(void* file, void* memory, unsigned int size, int flag)
{
    restore_ = 0;
    bgm_ = 0;
    bgm2_ = -1;
    arcFileName_ = file;
    useStream_ = flag;
    heapMemory_ = memory;
    heapSize_ = size - 0x3e800;
    heap_[0] = func_02074bd8(heapMemory_, heapSize_);
    heap_[1] = func_02074bd8((unsigned char*)heapMemory_ + heapSize_, 0xc800);
    heap_[2] = func_02074bd8((unsigned char*)heapMemory_ + (heapSize_ + 0xc800), 0x32000);
    load();
}

THUMB void DsSoundSystem::load()
{
    func_02074c60(heap_[0]);
    func_02074c60(heap_[1]);
    func_02074c60(heap_[2]);
    func_02074550(arc_, arcFileName_, heap_[0], 0);
    func_02075780(0);
    if (useStream_ != 0) {
        func_02075aa4(0x14, heap_[0]);
    }
    func_020741d0(3);
    func_02073370(0, 5);
    func_02073370(1, 5);
    func_02073370(2, 1);
    func_02073370(3, 1);
    func_02073370(4, 5);
    func_02073370(5, 5);
    func_02073370(6, 5);
    func_02073370(7, 2);
    func_02073370(8, 5);
    func_02073370(9, 2);
    func_02073390(9, 0xff00);
    func_02073370(10, 1);
    func_02073390(10, 0x3c00);
    saved_ = 0;
}

THUMB void DsSoundSystem::unkfunc_020866d8()
{
    func_020731e4();
}

THUMB void DsSoundSystem::loadBgm(int bgm, int flag)
{
    if (!saved_) {
        state_[0] = func_0207c70c(heap_[0]);
        state_[1] = func_0207c70c(heap_[1]);
        state_[2] = func_0207c70c(heap_[2]);
        saved_ = 1;
    }
    if (flag == 0) {
        if (bgm != bgm_) {
            restore_ = 0;
        }
        if (restore_) {
            func_0207c740(heap_[0], bgmState_);
            func_0207c740(heap_[2], state_[2]);
            loadBank(bgm, heap_[0]);
            loadWave(bgm, heap_[2]);
            restore_ = 0;
            bgm_ = bgm;
            return;
        }
        int keep = (bgm < 0x65 || bgm > 0x78) ? 1 : 0;   // DQV: music 0x65-0x78 goes in its own heap
        if (keep) {
            func_0207c740(heap_[0], state_[0]);
            func_0207c740(heap_[2], state_[2]);
            loadSeq(bgm, heap_[0]);
            loadBank(bgm, heap_[0]);
            bgmState_ = func_0207c70c(heap_[0]);
            loadWave(bgm, heap_[2]);
            restore_ = 0;
            bgm_ = bgm;
            return;
        }
        loadSeq(bgm, heap_[1]);
        loadBank(bgm, heap_[1]);
        loadWave(bgm, heap_[1]);
        bgm2_ = bgm;
        return;
    }
    func_0207c740(heap_[1], state_[1]);
    func_0207c740(heap_[2], state_[2]);
    loadSeq(bgm, heap_[1]);
    loadBank(bgm, heap_[1]);
    bgmState_ = func_0207c70c(heap_[1]);
    loadWave(bgm, heap_[2]);
    restore_ = 1;
    bgm2_ = -1;
}

THUMB void DsSoundSystem::unkfunc_02086720(int a, int b)
{
    func_02074e50(a, heap_[0]);
    func_02074e7c(b, heap_[0]);
}

THUMB void DsSoundSystem::loadSeq(int bgm, void* heap)
{
    func_0207c87c(bgm, 1, heap);
}

THUMB void DsSoundSystem::loadBank(int bgm, void* heap)
{
    func_0207c87c(bgm, 2, heap);
}

THUMB void DsSoundSystem::loadWave(int bgm, void* heap)
{
    func_0207c87c(bgm, 4, heap);
}

THUMB SoundStreamHandle::SoundStreamHandle()
{
}

THUMB SoundStreamHandle::~SoundStreamHandle()
{
}

THUMB void SoundStreamHandle::setup()
{
    func_02075d44(this);
}

THUMB void SoundStreamHandle::play(int value)
{
    func_02075cec(this, value, 0);
    func_02075d30(this, g_strmStartVolume);
}

THUMB void SoundStreamHandle::stop(int value)
{
    func_02075d14(this, value);
}

THUMB int SoundStreamHandle::isPlaying()
{
    if (func_0207d29c(this)) {
        return 1;
    }
    return 0;
}

DsSoundSystem g_SoundSystem;
int g_strmStartVolume = 0x7f;
