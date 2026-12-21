#pragma once
#include <globaldefs.h>
#include "main/status/PlayerStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/global/DqvMuseum.hpp"

// DQV: the game state the save (src/main/profile/ProfileCollect.cpp and
// ProfileDeliver.cpp) reads and writes, at DQV's addresses; not named yet
// unless a name is known. DQIV had most of it in other places.

#include "main/status/DqvPartyMoney.hpp"
#include "main/status/PartyStatus.hpp"


// the surechigai envoys and the museum: main/global/DqvMuseum.hpp

// wireless (DqvWirelessPart): ten values kept by the save, then what it receives
struct DqvUnk020f3348 {
    struct Record {
        int unk_00;
        unsigned char unk_04;
    };
    // DQV: what tag mode brought: an item and how many
    struct Entry {
        int unk_00;                             // 0x00 (the item)
        signed char unk_04;                     // 0x04 (the count)
    };
    Record record_[10];                         // 0x00  the best ten (unkfunc_dqv_02043a88)
    Entry entry_[17];                           // 0x50
    int unk_d8;                                 // 0xD8  (data_020f33c8's unk_58) 1: the report has been taken
    int unk_dc;                                 // 0xDC  1: the last report made the list
    int unk_e0;                                 // 0xE0  the last report's value

    DqvUnk020f3348() { unkfunc_dqv_02043a30(); }
    void unkfunc_dqv_02043a30();                // clears the list, then the entries
    void unkfunc_dqv_02043a4c();                // the entries' items from a table
    void unkfunc_dqv_02043a88(int a, int b);    // a report: the value a (with b) goes into the list
    Entry* getEntry(int i) { return &entry_[i]; }
};
extern DqvUnk020f3348 data_020f3348;

// DqvUnk020f2490 (the towns' specialties): main/global/DqvMuseum.hpp

// DQV's g_CommonCounterInfo (the one CommonCounterInfo.cpp defines is not
// placed at DQV's address)
#include "main/cmn/CommonCounterInfo.hpp"
extern cmn::CommonCounterInfo data_020d4274;

#include "main/global/DqvUnk020d45f8.hpp"

extern unsigned char data_020df6d4[];           // per party member: kept in the save
extern unsigned char data_020ef1dc[0x58];
unsigned char unkfunc_dqv_0203fe88();           // ARM, in ProfileCollect.cpp
unsigned char unkfunc_dqv_0203fe9c();

unsigned short unkfunc_dqv_020130e8();
unsigned short unkfunc_dqv_0201313c();
unsigned short unkfunc_dqv_02013194();
void unkfunc_dqv_020130c0(unsigned short v);
void unkfunc_dqv_02013114(unsigned short v);
void unkfunc_dqv_0201316c(unsigned short v);
