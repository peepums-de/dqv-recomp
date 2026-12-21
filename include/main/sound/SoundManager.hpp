#pragma once
#include "nitro/os.hpp"
#include <globaldefs.h>
#include "main/sound/Sound.hpp"

namespace param {
    struct FloorParam;
}


// DQV: ARM; music changes fade out over a number of frames; a second "sub"
// music player; the town, field and battle music given by the caller
struct SoundManager {
    static void initialize(void* file, void* memory, unsigned int size, int a, int b, int c,
                           unsigned char* volumeTable);
    static void update();
    static void updateFade();                       // DQV
    static void startFade(int frames);              // DQV
    static void play(int bgm, int frames);
    static void stop(int fade);
    static void playRestart(int bgm, int frames);
    static void townPlay(int bgm);
    static void setTownPlayDisable();
    static void fieldPlay(int bgm);
    static void battlePlay(int bgm);
    static void battleStop();
    static void playBgm(int bgm, int frames);
    static void stopBgm(int fade);
    static void stopAll(int fade);                  // DQV
    static int playSe(int seId, int param);
    static void stopSe0(int fade, int param);       // DQV (param not used; callers pass 0)
    static void stopSeWithIndex(int seId, int index);
    static void playSub(int bgm, int param);        // DQV
    static void stopSub(int fade);                  // DQV
    static void setBgmVolumeSys(int volume);        // DQV
    static void setBgmVolume(int volume);           // DQV
    static void setSeVolumeSys(int volume);         // DQV

    static int restart_;        // data_0211d0c4  the music after a fade starts paused (battle)
    static int unk_04_;         // data_0211d0c8
    static int subBgmIndex_;    // data_0211d0cc
    static int bgmIndex_;       // data_0211d0d0
    static int fadeFrames_;     // data_0211d0d4
    static int fadeCount_;      // data_0211d0d8
    static int nextBgmIndex_;   // data_0211d0dc
    static int prevBgmIndex_;   // data_0211d0e0
    static int townBgmEnable_;  // data_0209c208
};
