#pragma once
#include <globaldefs.h>
#include "main/status/BaseStatus.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveEquipment.hpp"

// DQV: a party member's saved record (g_MemberStore[], 0x114 bytes each).
// HaveStatus::setupPlayer reads it and HaveStatus::store writes it back.
// src/main/status/MemberStore.cpp (main 0x02032718-0x02032FEC).

struct MemberStore {
    unsigned char unk_00;                       // 0x00  the record's index (HaveAction::setup's)
    unsigned char charaIndex_;                  // 0x01
    unsigned short unk_02;                      // 0x02  the name's text (0x1F4 + it, a copy's 0x258 + it)
    char name_[0x1c];                           // 0x04
    int unk_20;                                 // 0x20
    unsigned char unk_24;                       // 0x24  HaveStatus 0x20
    unsigned char unk_25;                       // 0x25  HaveStatus 0x21
    unsigned char unk_26;                       // 0x26  bits 0-3 curses and poisons, 4-7 which copy
    unsigned char unk_27;
    status::BaseStatus status_;                 // 0x28  the stats as saved, the level in its last byte
    status::HaveItem haveItem_;                 // 0x3c
    status::HaveAction haveAction_;             // 0x78
    int unk_ec;                                 // 0xEC
    status::HaveEquipment haveEquipment_;       // 0xF0
    int unk_110;                                // 0x110

    MemberStore();                              // 0x02032718
    ~MemberStore();                             // 0x02032748
    // DQV: the record from the character's init data (name: its name text too;
    // copy: the name text's offset for the copies of a monster)
    void setup(int name, int kind, int index, int copy);
    void setCopyName(int kind, int copy);       // a monster copy's name (not the 0x3A, 0x3B, 0x52 ones)
    void setName(const char* name);             // 0x02032A84
    // DQV: the menus' values, the equipment counted (HaveStatusInfo's rules)
    int getAttack();
    int getDefence();
    int getStrength();
    int getAgility();
    int getProtection();
    int getWisdom();
    int getLuck();

    // 0x02032c04-: what the record says, some of it from the character data
    int getIconIndex();                     // HaveStatus 0x04
    int unkfunc_02032c7c();                     // HaveStatus 0x12
    int unkfunc_02032ccc();                     // HaveStatus 0x1c
    int getType();                     // the type (1-5)
    unsigned char getLevelMax();           // the highest level
    unsigned short getMonsterID();          // HaveStatus 0x06
    unsigned short unkfunc_02032d94();          // HaveStatus 0x0e
    int unkfunc_02032dc4();                     // HaveStatus 0x1b
    unsigned short unkfunc_02032df4();          // HaveStatus 0x10
    void setCurse1(int flag);            // StatusChange: curse 4 (0x2D)
    int isCurse1();
    void setCurse2(int flag);            // curse 5 (0x2E)
    int isCurse2();
    void setPoison(int flag);            // poison (0x21)
    int isPoison();
    void setPoison2(int flag);            // strong poison (0x22)
    int isPoison2();
    void setCopy(int copy, int flag);           // bits 4-7 of unk_26 (flag 0 clears the one set)
    int getCopy();
    status::HaveAction* getHaveAction() { return &haveAction_; }   // inline (no copy in the ROM): HaveAction::setup
};

extern MemberStore g_MemberStore[];
inline MemberStore* getMemberStore(int index) { return &g_MemberStore[index]; }   // inline (no copy in the ROM): HaveAction::setup

// DQV (ARM, 0x0203F064): a member record's unk_20 as a text macro bit
// (0: 1, 1: 2, else 0; 0 outside 1-0xE7)
int unkfunc_dqv_0203f064(int playerIndex);

// DqvMemberStore.cpp's record functions (DQV's own; C linkage, as the overlays call them)
extern "C" {
    int getMemberStoreBase(int kind);                   // the first of a kind's three records
    int getMemberStoreNextCopy(int kind);
    int getMemberStoreUsedCopies(int kind);
    void setMemberStoreCounter(int kind, int next, int used);
    int peekMemberStoreRecord(int kind);                // the record a monster of this kind would join in (-1: none free)
    unsigned int wrapInRange(unsigned int value, unsigned int min, unsigned int max);
    int takeMemberStoreRecord(int kind);                // a monster of this kind joins: its record (-1: none free)
    void freeMemberStoreRecord(int index);              // the member leaves for good
    int getMemberStoreInUse(int n);                     // the n-th record in use (-1: none)
    int countMemberStoreKindInUse(int kind);
    void resetMemberStoreRecord(int index);
    int countMemberStoreAtJisan();                      // the monster keeper's
    int getMemberStoreAtJisan(int n);
    int countMemberStoreAtLuida();                      // Luida's bar's
    int getMemberStoreAtLuida(int n);
    void setMemberStoreInUse(int index, int flag);
    int isMemberStoreInUse(int index);
    void setMemberStoreAtLuida(int index, int flag);
    void setMemberStoreAtJisan(int index, int flag);
}
int countMemberStoreInUse();                            // the records in use
int countMemberStoreInUseExceptStory();                 // the same but for kinds 0x10, 0x11, 0x52, 0x3A and 0x3B
int isMemberStoreAtLuida(int index);
int isMemberStoreAtJisan(int index);
