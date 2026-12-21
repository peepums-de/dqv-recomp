// Dragon Quest V: from DQIV-DECOMP's src/main/sound/SoundManager.cpp, changed to DQV's
// (ARM; music changes fade out over a number of frames, a second "sub" music
// player, the town, field and battle music given by the caller)
#include "main/sound/SoundManager.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/os.hpp"

int SoundManager::prevBgmIndex_;
int SoundManager::nextBgmIndex_;
int SoundManager::fadeCount_;
int SoundManager::fadeFrames_;
int SoundManager::bgmIndex_;
int SoundManager::subBgmIndex_;
int SoundManager::unk_04_;
int SoundManager::restart_;

int SoundManager::townBgmEnable_ = 1;

void SoundManager::initialize(void* file, void* memory, unsigned int size, int a, int b, int c,
                              unsigned char* volumeTable)
{
    g_SoundSystem.setup(file, memory, size, 1);
    g_SoundPlayer.setup();
    g_SoundPlayer.unkfunc_0205c78c(a, b);
    g_SoundPlayer.unkfunc_0205c78c(a, c);
    if (volumeTable != 0) {
        g_bgmVolumeTbl = volumeTable;
    }
    bgmIndex_ = 0;
    subBgmIndex_ = 0;
}

void SoundManager::update()
{
    if (nextBgmIndex_ != 0 && Sound::isStopped()) {
        bgmIndex_ = nextBgmIndex_;
        if (restart_ != 0) {
            Sound::unkfunc_0205590c(nextBgmIndex_, 1);
            restart_ = 0;
        } else {
            Sound::unkfunc_0205590c(nextBgmIndex_, 0);
        }
        nextBgmIndex_ = 0;
        fadeFrames_ = 0;
        fadeCount_ = 0;
        if (prevBgmIndex_ != 0) {
            nextBgmIndex_ = prevBgmIndex_;
            prevBgmIndex_ = 0;
        }
    }
    updateFade();
    if (!Sound::unkfunc_02055968()) {
        bgmIndex_ = 0;
    }
    g_SoundPlayer.update();
}

void SoundManager::updateFade()
{
    if (fadeFrames_ == 0) {
        return;
    }
    fadeCount_++;
    if (fadeFrames_ == fadeCount_) {
        if (restart_ != 0) {
            Sound::setPause(1);
        } else {
            Sound::unkfunc_0205594c(15);
        }
        fadeFrames_ = 0;
        fadeCount_ = 0;
        g_SoundSystem.unkfunc_020866d8();
    }
#ifdef DQ5_PC
    // the fade's end (fadeFrames_ just cleared) divides by zero: the DS's
    // division routine gives a result, x86 traps; volume 0 there
    setBgmVolume(fadeFrames_ ? (fadeFrames_ - fadeCount_) * 127 / fadeFrames_ : 0);
#else
    setBgmVolume((fadeFrames_ - fadeCount_) * 127 / fadeFrames_);
#endif
}

void SoundManager::startFade(int frames)
{
    fadeFrames_ = frames;
    fadeCount_ = 0;
}

void SoundManager::play(int bgm, int frames)
{
    if (bgmIndex_ == bgm) {
        return;
    }
    nextBgmIndex_ = bgm;
    startFade(frames);
}

void SoundManager::stop(int fade)
{
    Sound::unkfunc_0205594c(fade);
}

void SoundManager::playRestart(int bgm, int frames)
{
    if (bgmIndex_ != 0) {
        nextBgmIndex_ = bgm;
        prevBgmIndex_ = bgmIndex_;
        startFade(frames);
        restart_ = 1;
    } else {
        bgmIndex_ = bgm;
        Sound::unkfunc_0205590c(bgm, 0);
    }
}

void SoundManager::townPlay(int bgm)
{
    if (townBgmEnable_ != 0 && bgm != 0) {
        play(bgm, 5);
    }
    townBgmEnable_ = 1;
    for (int i = 0; i < 15; i++) {
        update();
        g_SoundSystem.unkfunc_020866d8();
        OS_Wait();
    }
}

void SoundManager::setTownPlayDisable()
{
    townBgmEnable_ = 0;
}

void SoundManager::fieldPlay(int bgm)
{
    if (townBgmEnable_ != 0) {
        play(bgm, 5);
    }
    townBgmEnable_ = 1;
    for (int i = 0; i < 15; i++) {
        update();
        g_SoundSystem.unkfunc_020866d8();
        OS_Wait();
    }
}

void SoundManager::battlePlay(int bgm)
{
    if (bgmIndex_ == bgm) {
        return;
    }
    restart_ = 1;
    play(bgm, 5);
}

void SoundManager::battleStop()
{
    stop(15);
}

void SoundManager::playBgm(int bgm, int frames)
{
    play(bgm, frames);
}

void SoundManager::stopBgm(int fade)
{
    stop(fade);
}

void SoundManager::stopAll(int fade)
{
    Sound::stopAll(fade);
}

int SoundManager::playSe(int seId, int param)
{
    return Sound::sePlay(seId);
}

void SoundManager::stopSe0(int fade, int param)
{
    Sound::stopSe0(fade);
}

void SoundManager::stopSeWithIndex(int seId, int index)
{
    Sound::unkfunc_020559cc(seId, index);
}

void SoundManager::playSub(int bgm, int param)
{
    Sound::playSub(bgm);
    subBgmIndex_ = bgm;
}

void SoundManager::stopSub(int fade)
{
    Sound::stopSub(fade);
    subBgmIndex_ = 0;
}

void SoundManager::setBgmVolumeSys(int volume)
{
    Sound::setBgmVolumeSys(volume);
}

void SoundManager::setBgmVolume(int volume)
{
    Sound::setBgmVolume(volume);
}

void SoundManager::setSeVolumeSys(int volume)
{
    Sound::setSeVolumeSys(volume);
}
