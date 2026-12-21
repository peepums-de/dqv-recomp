#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/object/SpriteCharacter.hpp"

// Dragon Quest V (ov005): the party's sprites on the world map, the player
// manager's +0x214 (DQIV's FieldPartyDraw, ov001/fld/FieldPlayerManager.hpp).
// DQV keeps each member's character number and loads a sprite with the frame
// size its CharaData record gives.
struct FieldPartyDraw {
    SpriteCharacter partyCharacter_[8];                                             // 0x000
    int count_;                                                                     // 0x6E0
    int countReal_;                                                                 // 0x6E4
    int unk_6e8;                                                                    // 0x6E8
    int unk_6ec;                                                                    // 0x6EC
    int valueY_[8];                                                                 // 0x6F0  the draw order: larger first
    short charaIndex_[8];                                                           // 0x710

    FieldPartyDraw();
    ~FieldPartyDraw();
    void setup();
    void reloadSprites();                                                    // reload every sprite
    void loadMemberSprite(int index, int charaIndex);                           // load a member's sprite
    void cleanup();
    void draw();
    void setPosition(int index, dss::Vector2<int> pos);
    void setDepth(int index, int value);
    void setRotate(int index, int dirIdx);
    void setDrawNone();
    void setShadowFlag(int index, int flag) { partyCharacter_[index].setShadowFlag(flag); }
    void resetDrawCount();
    void hideFollowers();                                                    // hide all but the leader
    void changeMemberSprite(int index, int charaIndex);                           // a member's new look
};
