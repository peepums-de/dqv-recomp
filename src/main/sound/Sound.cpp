// Dragon Quest V: from DQIV-DECOMP's src/main/sound/Sound.cpp, changed to DQV's
// (Thumb; a pointer to the volume table, more functions)
#include "main/sound/Sound.hpp"

static unsigned char s_bgm_volume_tbl[] = {
    0x00, 0x7f, 0x5f, 0x46, 0x46, 0x5f, 0x64, 0x64, 0x5a, 0x69, 0x6e, 0x64, 0x55, 0x5f, 0x50, 0x69,
    0x6e, 0x5f, 0x5f, 0x55, 0x69, 0x55, 0x5a, 0x5f, 0x5f, 0x7f, 0x5f, 0x69, 0x64, 0x55, 0x6e, 0x6e,
    0x7f, 0x7f, 0x7f, 0x5f, 0x5a, 0x55, 0x4b, 0x7d, 0x6e, 0x5a, 0x46, 0x50, 0x5f, 0x5f, 0x69, 0x69,
    0x4b, 0x55, 0x64, 0x5f, 0x64, 0x64, 0x64,
};
unsigned char* g_bgmVolumeTbl = s_bgm_volume_tbl;

THUMB void Sound::unkfunc_0205590c(int bgm, int flag)
{
    g_SoundPlayer.setBgmVolume(g_bgmVolumeTbl[bgm]);
    g_SoundPlayer.loadBgm(bgm, flag);
    g_SoundPlayer.playBgm(0, bgm, flag);
}

THUMB void Sound::unkfunc_0205594c(int fade)
{
    g_SoundPlayer.stopBgm(0, fade);
}

THUMB void Sound::stopAll(int fade)
{
    g_SoundPlayer.stopAll(0, fade);
}

THUMB int Sound::unkfunc_02055968()
{
    return g_SoundPlayer.isBgmPlaying(0);
}

THUMB int Sound::isStopped()
{
    return g_SoundPlayer.isStopped(0);
}

THUMB void Sound::setPause(int flag)
{
    g_SoundPlayer.setPause(0, flag);
}

THUMB void Sound::unkfunc_02055980(int value)
{
    g_SoundPlayer.playStream(value);
}

THUMB void Sound::unkfunc_02055998(int value)
{
    g_SoundPlayer.stopStream(value);
}

THUMB int Sound::isStreamPlaying()
{
    return g_SoundPlayer.isStreamPlaying();
}

THUMB int Sound::sePlay(int se)
{
    return g_SoundPlayer.playSe(0, se);
}

THUMB int Sound::playSub(int bgm)
{
    g_SoundPlayer.setBgmVolume(0x6e);
    g_SoundPlayer.loadBgm(bgm, 0);
    g_SoundPlayer.playBgm(2, bgm, 0);
    return 0;
}

THUMB void Sound::stopSub(int fade)
{
    g_SoundPlayer.stopBgm(2, fade);
}

THUMB void Sound::stopSe0(int fade)
{
    g_SoundPlayer.stopSeIndex(0, fade);
}

THUMB void Sound::unkfunc_020559cc(int se, int index)
{
    g_SoundPlayer.stopSe(0, se, index);
}

THUMB void Sound::unkfunc_020559ec(int value)
{
    g_SoundPlayer.stopAllSe(value);
}

THUMB int Sound::sePlayDirect(int se)
{
    int ret = g_SoundPlayer.playSe(0, se);
    g_SoundSystem.unkfunc_020866d8();
    return ret;
}

THUMB void Sound::setBgmVolume(int volume)
{
    g_SoundPlayer.setBgmVolume(volume);
}

THUMB int Sound::getBgmVolume()
{
    return g_SoundPlayer.getBgmVolume();
}

THUMB void Sound::setBgmVolumeSys(int volume)
{
    g_SoundPlayer.setBgmVolumeSys(volume);
}

THUMB void Sound::setSeVolumeSys(int volume)
{
    g_SoundPlayer.setSeVolumeSys(volume);
}
