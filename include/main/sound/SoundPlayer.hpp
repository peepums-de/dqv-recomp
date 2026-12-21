#pragma once
#include <globaldefs.h>

// DS-only sound handle. DQV: two players, so a new sequence can start while
// the old one fades (or waits paused)
struct SoundSeqHandle {
    int handle_[2];                             // 0x00  NNSSndHandle
    int cur_;                                   // 0x08  the handle in use
    int prev_;                                  // 0x0C
    int pause_;                                 // 0x10
    int unk_14;                                 // 0x14
    int volumeSys_;                             // 0x18  volume (sys)
    int volume_;                                // 0x1C  volume
    int seqNo_[2];                              // 0x20
    int unk_28;                                 // 0x28
    int seNo_;                                  // 0x2C
    int justStarted_;                           // 0x30
    int playing_[2];                            // 0x34

    SoundSeqHandle();
    ~SoundSeqHandle();
    void setup(int a);               // init
    void play(int bgm, int pause);  // play bgm (DQV: pause: the old one waits)
    void stop(int fade);            // stop
    int isPlaying();                     // playing
    int isStopped();                            // DQV
    void setPause(int flag);                    // DQV
    int isPause();                              // DQV
    void stopAll(int fade);                     // DQV (stops at once)
    void playSe(int a, int se);       // play se
    int isSe(int a, int se);
    void stopSe(int fade);
    int isSeActive();
    void setVolume(int volume);
    void applyVolume();                    // apply the volume
};

struct SoundStreamHandle {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04

    SoundStreamHandle();
    ~SoundStreamHandle();
    void setup();
    void play(int value);
    void stop(int value);
    int isPlaying();                            // DQV
};

// DS-only sound player. DQV: three music players and one more sequence handle
struct DsSoundPlayer {
    int enable_;                                // 0x000
    int bgm_;                                   // 0x004
    SoundStreamHandle strmHandle_;              // 0x008
    SoundSeqHandle bgmHandle_[3];               // 0x010
    SoundSeqHandle seHandle_[8];                // 0x0C4
    SoundSeqHandle unkHandle_;                  // 0x2A4  DQV
    int bgmVolumeSys_;                          // 0x2E0
    int bgmVolume_;                             // 0x2E4
    int seVolumeSys_;                           // 0x2E8
    int seVolume_;                              // 0x2EC

    DsSoundPlayer();
    ~DsSoundPlayer();
    void setup();                        // init
    void loadBgm(int bgm, int flag);       // load bgm
    void unkfunc_0205c78c(int a, int b);
    void playBgm(int player, int bgm, int pause);  // play bgm
    void stopBgm(int player, int fade);    // stop bgm
    void stopAll(int player, int fade);             // DQV
    int isBgmPlaying(int player);               // bgm playing
    int isStopped(int player);                      // DQV
    void setPause(int player, int flag);            // DQV
    void setBgmVolumeSys(int volume);              // set bgm volume (sys)
    void setBgmVolume(int volume);              // set bgm volume
    int getBgmVolume();                         // get bgm volume
    void setSeVolumeSys(int volume);              // set se volume (sys)
    void applyBgmVolume();                        // apply bgm volume
    void applySeVolume();                        // apply se volume
    void applySeVolumeIndex(int index);
    int playSe(int a, int se);            // play se
    void stopSeIndex(int index, int fade);          // DQV
    void stopSe(int a, int se, int fade); // stop se
    void stopAllSe(int fade);                // stop all se
    void playStream(int value);
    void stopStream(int value);
    int isStreamPlaying();                          // DQV
    void update();                        // update
};

// sound system: sound heaps + sound archive. DQV: three heaps (sequences
// and banks, the dungeon's music, waves) whose states are saved and restored
struct DsSoundSystem {
    void* heapMemory_;                          // 0x00 sound heap memory
    unsigned int heapSize_;                     // 0x04 the first heap's size
    void* heap_[3];                             // 0x08 sound heaps
    unsigned char arc_[0x94];                   // 0x14 sound archive
    int unk_a8;                                 // 0xA8
    void* arcFileName_;                         // 0xAC sound archive file
    int useStream_;                             // 0xB0
    int restore_;                               // 0xB4
    int bgm_;                                   // 0xB8
    int bgm2_;                                  // 0xBC
    int bgmState_;                              // 0xC0
    int saved_;                                 // 0xC4
    int state_[3];                              // 0xC8

    DsSoundSystem();
    ~DsSoundSystem();
    void setup(void* file, void* memory, unsigned int size, int flag);  // init
    void load();                        // load the sound archive
    void unkfunc_020866d8();
    void loadBgm(int bgm, int flag);       // load a sequence
    void unkfunc_02086720(int a, int b);
    void loadSeq(int bgm, void* heap);              // DQV
    void loadBank(int bgm, void* heap);             // DQV
    void loadWave(int bgm, void* heap);             // DQV
};

extern DsSoundPlayer g_SoundPlayer;
extern DsSoundSystem g_SoundSystem;
extern int g_seqStartVolume;
extern int g_strmStartVolume;
