#pragma once
#include <globaldefs.h>
#include "main/sound/SoundPlayer.hpp"

struct Sound {
    static void unkfunc_0205590c(int bgm, int flag);   // play bgm (DQV: flag)
    static void unkfunc_0205594c(int fade);         // stop bgm
    static void stopAll(int fade);                  // DQV
    static int unkfunc_02055968();                  // bgm playing
    static int isStopped();                         // DQV
    static void setPause(int flag);                 // DQV
    static void unkfunc_02055980(int value);        // start the stream
    static void unkfunc_02055998(int value);        // stop the stream
    static int isStreamPlaying();                   // DQV
    static int sePlay(int se);
    static int playSub(int bgm);                    // DQV: music on the third player
    static void stopSub(int fade);                  // DQV
    static void stopSe0(int fade);                  // DQV: stops the first sound effect player
    static void unkfunc_020559cc(int se, int index);
    static void unkfunc_020559ec(int value);
    static int sePlayDirect(int se);
    static void setBgmVolume(int volume);
    static int getBgmVolume();
    static void setBgmVolumeSys(int volume);
    static void setSeVolumeSys(int volume);
};

extern unsigned char* g_bgmVolumeTbl;               // DQV: the music volumes (can be replaced)
