// Dragon Quest V: from DQIV-DECOMP's src/main/sound/SoundPlayer.cpp, changed to DQV's
// (Thumb; three music players, stop, pause and stream checks added)
#include "main/sound/SoundPlayer.hpp"

DsSoundPlayer g_SoundPlayer;

THUMB DsSoundPlayer::DsSoundPlayer() : enable_(0)
{
    bgmVolumeSys_ = 0x7f;
    bgmVolume_ = 0x7f;
    seVolumeSys_ = 0x7f;
    seVolume_ = 0x7f;
}

THUMB DsSoundPlayer::~DsSoundPlayer()
{
}

THUMB void DsSoundPlayer::setup()
{
    enable_ = 1;
    strmHandle_.setup();
    for (int i = 0; i < 3; i++) {
        bgmHandle_[i].setup(-1);
    }
    for (int i = 0; i < 8; i++) {
        seHandle_[i].setup(-1);
    }
}

THUMB void DsSoundPlayer::loadBgm(int bgm, int flag)
{
    if (enable_) {
        g_SoundSystem.loadBgm(bgm, flag);
    }
}

THUMB void DsSoundPlayer::unkfunc_0205c78c(int a, int b)
{
    if (enable_) {
        g_SoundSystem.unkfunc_02086720(a, b);
    }
}

THUMB void DsSoundPlayer::playBgm(int player, int bgm, int pause)
{
    if (!enable_) {
        return;
    }
    if (isBgmPlaying(bgm)) {
        stopBgm(0, 30);
    }
    bgm_ = bgm;
    bgmHandle_[player].play(bgm, pause);
}

THUMB void DsSoundPlayer::stopBgm(int player, int fade)
{
    if (enable_) {
        bgmHandle_[player].stop(fade);
    }
}

THUMB void DsSoundPlayer::stopAll(int player, int fade)
{
    if (enable_) {
        bgmHandle_[player].stopAll(fade);
    }
}

THUMB int DsSoundPlayer::isBgmPlaying(int player)
{
    return bgmHandle_[player].isPlaying();
}

THUMB int DsSoundPlayer::isStopped(int player)
{
    return bgmHandle_[player].isStopped();
}

THUMB void DsSoundPlayer::setPause(int player, int flag)
{
    bgmHandle_[player].setPause(flag);
}

THUMB void DsSoundPlayer::setBgmVolumeSys(int volume)
{
    bgmVolumeSys_ = volume;
    applyBgmVolume();
}

THUMB void DsSoundPlayer::setBgmVolume(int volume)
{
    bgmVolume_ = volume;
    applyBgmVolume();
}

THUMB int DsSoundPlayer::getBgmVolume()
{
    return bgmVolume_;
}

THUMB void DsSoundPlayer::setSeVolumeSys(int volume)
{
    seVolumeSys_ = volume;
    applySeVolume();
}

THUMB void DsSoundPlayer::applyBgmVolume()
{
    int volume = bgmVolumeSys_ * bgmVolume_ / 127;
    for (int i = 0; i < 3; i++) {
        bgmHandle_[i].setVolume(volume);
    }
}

THUMB void DsSoundPlayer::applySeVolume()
{
    int volume = seVolumeSys_ * seVolume_ / 127;
    for (int i = 0; i < 8; i++) {
        seHandle_[i].setVolume(volume);
    }
}

THUMB void DsSoundPlayer::applySeVolumeIndex(int index)
{
    seHandle_[index].setVolume(seVolumeSys_ * seVolume_ / 127);
}

THUMB int DsSoundPlayer::playSe(int a, int se)
{
    if (!enable_) {
        return -1;
    }
    int ret = 0;
    for (int i = 0; i < 8; i++) {
        if (seHandle_[i].isSe(-1, -1)) {
            ret = i;
            seHandle_[i].playSe(a, se);
            applySeVolumeIndex(i);
            break;
        }
    }
    return ret;
}

THUMB void DsSoundPlayer::stopSeIndex(int index, int fade)
{
    if (enable_) {
        seHandle_[index].stopSe(fade);
    }
}

THUMB void DsSoundPlayer::stopSe(int a, int se, int fade)
{
    if (!enable_) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        if (seHandle_[i].isSe(a, se)) {
            seHandle_[i].stopSe(fade);
        }
    }
}

THUMB void DsSoundPlayer::stopAllSe(int fade)
{
    if (!enable_) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        seHandle_[i].stopSe(fade);
    }
}

THUMB void DsSoundPlayer::playStream(int value)
{
    if (enable_) {
        strmHandle_.play(value);
    }
}

THUMB void DsSoundPlayer::stopStream(int value)
{
    if (enable_) {
        strmHandle_.stop(value);
    }
}

THUMB int DsSoundPlayer::isStreamPlaying()
{
    return strmHandle_.isPlaying();
}

THUMB void DsSoundPlayer::update()
{
    for (int i = 0; i < 8; i++) {
        if (seHandle_[i].justStarted_) {
            seHandle_[i].justStarted_ = 0;
        } else if (!seHandle_[i].isSeActive()) {
            seHandle_[i].stopSe(5);
        }
    }
}
