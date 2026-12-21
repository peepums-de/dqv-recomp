#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DisplayCharacter.hpp"

// DQV's layout (0x2618 long; DQIV's 0x12E4): each member keeps its own pose
// file and character number, and two more kinds of characters are drawn: up
// to four members left behind on a map (at CommonPartyInfo's saved places)
// and one on map 10 beside the leader
extern int data_020d473c;                       // DQV: 1 while members are left behind (on CommonPartyInfo's unk_a4)

struct TownPartyDraw {
    DisplayCharacter partyCharacter_[8];        // 0x0000
    DisplayCharacter unk_dqv_1560[5];           // 0x1560  DQV: the members left behind
    int unk_dqv_22bc;                           // 0x22BC  DQV: how many of them are set up
    DisplayCharacter unk_dqv_22c0;              // 0x22C0  DQV: character 0x8B on map 10
    int count_;                                 // 0x256C
    int countReal_;                             // 0x2570
    char partyDispAlpha_[8];                    // 0x2574
    short charaIndex_[8];                       // 0x257C  DQV: each member's character number
    int exe_;                                   // 0x258C
    int unk_dqv_2590;                           // 0x2590  DQV: 1 draws unk_dqv_22c0 (when set up)
    int unk_dqv_2594;                           // 0x2594  DQV: unk_dqv_22c0 is set up
    DataObject dataObject_[8];                  // 0x2598  DQV: one per member

    // in TownPartyDraw.cpp's .rodata (0x0214EE08), read by TownPlayerManager::getDamageColor
    static const unsigned short colorDoku;
    static const unsigned short colorBarrier;
    static const unsigned short color_dqv_0214ee08;      // DQV: damage type 2

    TownPartyDraw();
    ~TownPartyDraw();
    void setupWagonMembers();                // DQV: the members with the wagon (DQIV: inside setup)
    void setup();
    void setupLeftMembers();                // DQV: sets up the members left behind
    void storeMemberPositions();                // DQV: keeps the members' places (CommonPartyInfo::unkfunc_dqv_020154fc)
    void cleanup();
    void drawMembers();                // DQV: draws the members and the extra characters
    void setPosition(int index, const dss::Fix32Vector3& pos);
    void setRotate(int index, int dirIdx);
    void resetAlpha();
    void resetDrawPartyCount();
    void setDrawPartyOne();
    int isNoMemberShown();                 // DQV: no member is shown
    void setDrawPartyNone();
    void setShadowFlag(int index, int flag) { partyCharacter_[index].setShadowFlag(flag); }
    void setAnimationOne(int anim);
    void setAnimation(int anim);
    void setWriggleCharacter(int flag);
    void setWriggleCharaAll(int flag);
    void setAlpha(int index, char alpha);
    void addAlpha(int index, char alpha);
    static int getMin(int a, int b);
    static int getMax(int a, int b);
    void execute();
    void setExcute(int flag);
    void changePose(int member, int pose);      // DQV: the member with this index
    void setSpriteSize(int index, int chara);    // DQV: the sprite's size from the character data
    void setSleep(int sleep);
    void requestCharacterReload();
    void setVanAndBasha();
};
