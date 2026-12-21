#pragma once
#include <globaldefs.h>
#include "main/status/PlayerStatus.hpp"
#include "main/status/HaveItemSack.hpp"

// DQV (moved from main/global/DqvSaveTargets.hpp so a file that sees
// status::g_Party as a PartyStatus can use these too)
// the party's places (g_Party.slots_, 0x0209DC8C):
// ten players, then which member is in each and three more lists
// (src/main/status/DqvPartySlots.cpp). A member's index counts through the
// walking party (unk_3340), the wagon (unk_3350) and unk_336c, the lists of
// slots; slots 8 and 9 take the type-4 members, unk_336c's.
struct DqvPartySlots {
    status::PlayerStatus player_[10];           // 0x0000
    dss::Flag member_[10];                      // 0x3318  bit 1: the slot is used
    int unk_3340[4];                            // 0x3340  the walking party's slots
    int unk_3350[7];                            // 0x3350  the wagon's
    int unk_336c[2];                            // 0x336C  a slot (-1: none)

    DqvPartySlots();
    ~DqvPartySlots();
    void clear();
    int add(int charaNo, int front);            // a free slot (0-7, or 8-9): 0 if none
    void remove(int index);
    void store(int index);                      // the member's player back into its record
    void place(int slot);                       // the slot into the first list with room
    void compact(int index);                    // drops the member, closes the gaps
    int getSlot(int index);
    void setOrder(int a, int b, int c, int d);  // the walking party (-1: none), the rest in the wagon
    int getCount();
    int getPartyCount();                        // walking party and wagon
    int getCount3340();
    int getCount3350();
    int getCount336c();
    int isIn3340(int slot);
    int isIn3350(int slot);
    int isIn336c(int slot);
    int isGrowType(int slot);
    int isType3(int slot);
    int isType4(int slot);
    void unkfunc_dqv_020377ac(int index, int charaNo);  // sets up the slot's player
    int unkfunc_dqv_02037a14(int index);        // unk_3340[index]
    int unkfunc_dqv_02037a20(int index);        // unk_3350[index]
    int unkfunc_dqv_02037a30(int index);        // unk_336c[index]
    status::PlayerStatus* getPlayer(int index); // 0x02037CA0
    void unkfunc_dqv_02037cac(int index, int v);   // unk_3340[index] = v
    void unkfunc_dqv_02037cb8(int index, int v);   // unk_3350[index] = v
    void unkfunc_dqv_02037cc8(int index, int v);   // unk_336c[index] = v
};

