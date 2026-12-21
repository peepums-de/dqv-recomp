#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status{

    // DQV: a character's resistances, reworked from DQIV's. A monster's come
    // from its record (the monster data, 2 bits each in bytes 0x2A-0x31); a
    // player's are all 0 but two. The kinds (exec's switch) are DQV's own:
    // 0-11 read value_[kind], 12-14 value_[kind + 1], 15-21 value_[kind + 2],
    // 31 value_[12], 32 value_[16]; 22-29 fixed chances, 30 none.
    struct ActionDefence {
        int unk00_;                             // 0x00  set: players resist everything, a monster's chances are evened
        CharacterType characterType_;           // 0x04
        // DQV: 0 (no resistance) to 3, one byte each (DQIV's names where the
        // setup order matches; the five DQV adds are named by offset)
        unsigned char mera_;                  // 0x08
        unsigned char gira_;                  // 0x09
        unsigned char io_;                    // 0x0A
        unsigned char hyado_;                 // 0x0B
        unsigned char bagi_;                  // 0x0C
        unsigned char dein_;                  // 0x0D
        unsigned char nifram_;                // 0x0E
        unsigned char metal_;                 // 0x0F
        unsigned char mahotora_;              // 0x10
        unsigned char manusa_;                // 0x11
        unsigned char rukani_;                // 0x12
        unsigned char rariho_;                // 0x13
        unsigned char zaki_;                  // 0x14
        unsigned char medapani_;              // 0x15
        unsigned char mahotone_;              // 0x16
        unsigned char megante_;               // 0x17
        unsigned char dragon_;                // 0x18
        unsigned char unk_19;                 // 0x19
        unsigned char zombi_;                 // 0x1A
        unsigned char air_;                   // 0x1B
        unsigned char slime_;                 // 0x1C
        unsigned char poison_;                // 0x1D
        unsigned char antidance_;             // 0x1E
        unsigned char rest_;                  // 0x1F
        unsigned char fire_;                  // 0x20
        unsigned char blizzard_;              // 0x21
        unsigned char clap_;                  // 0x22
        unsigned char spazz_;                 // 0x23
        unsigned char unk_24;                 // 0x24
        unsigned char army_;                  // 0x25
        unsigned char unk_26;                 // 0x26
        unsigned char unk_27;                 // 0x27
        unsigned char unk_28;                 // 0x28

        ActionDefence();
        ~ActionDefence();
        void setup(int index, CharacterType type);
        void setupPlayer();
        void setupMonster(int index);
        int getEffect(int type, unsigned char value);
        int exec(int kind, int type, int actionIndex);
        int getEffectAI(int type, unsigned char value);
        int execAI(int kind, int type, int actionIndex);
        // DQV: the chance an action (dq5ds_action data) works on this character, 0-1000
        int execAction(int actionIndex);
        int execActionAI(int actionIndex);
    };

}
