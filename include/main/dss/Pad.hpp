#pragma once
#include <globaldefs.h>

namespace dss {
    // DQV: 0xE4 bytes (DQIV 0x54): the keys passed through while playing, and playing a record from a file
    struct Pad {
        unsigned short liveKeys_;               // 0x00 DQV: keys that stay live while a record plays
        unsigned short wait_;                   // 0x02 frames before the record/play starts
        unsigned short playCount_;              // 0x04
        unsigned short mode_;                   // 0x06 0: none, 1: record, 2: play
        unsigned short recordCount_;            // 0x08
        unsigned short playIndex_;              // 0x0A
        int unk_0c;                             // 0x0C DQV: a full record calls unkfunc_dqv_0204bc44
        int filePlay_;                          // 0x10 DQV: the record plays from a file, block by block
        int fileBlock_;                         // 0x14 DQV: the next block of the file
        char fileName_[0x80];                   // 0x18 DQV: the file
        int unk_98;                             // 0x98 DQV: 0: read the block
        unsigned short trig_;                   // 0x9C
        unsigned short cont_;                   // 0x9E
        unsigned short repeat_;                 // 0xA0
        unsigned short release_;                // 0xA2
        unsigned short unk_a4;                  // 0xA4
        unsigned short dir_;                    // 0xA6
        int unk_a8;                             // 0xA8
        unsigned int repeatTimer_[12];          // 0xAC
        unsigned short mask_;                   // 0xDC
        int maskL_;                             // 0xE0

        Pad() { init(); }
        void init();                // init
        void readKeys();                // read the keys
        void update();                // update
        int pad();                              // held keys & enable mask
        int padDir();                           // direction
        int edge();                             // triggered keys & enable mask
        int repeat();                 // repeat keys & enable mask
        int isResetComboHeld();                 // L+R+SELECT+START held
        void setMaskL(int flag);        // flag != 0: mask out the L (and R) buttons
        void startRecord();                // start recording (DQV: does nothing)
        void stopRecord();                // stop recording
        int loadPlayBlock();                // DQV: read the next block of the played file
        void startPlay(unsigned short liveKeys);  // DQV: start playing, these keys stay live
        void startPlay();                // start playing
        void restartPlay();                // play again
        unsigned short getPlayKeys();      // next played keys
        void recordKeys(unsigned short keys);     // record keys
        void stopPlay();                // stop playing
        void clearRecord();                // clear the record
        void addRecordKeys(unsigned short keys, int count);  // record keys count times
        void addRecordPresses(unsigned short keys, int count);  // record count presses of keys
    };

    extern Pad g_Pad;
}

void unkfunc_dqv_0204b5fc(int flag);            // DQV: flag != 0: turns the keys off
int unkfunc_dqv_0204b61c();                     // DQV: the keys are off
