// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldPartyDraw.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005). The sprites are loaded one member at a
// time (loadMemberSprite, the frame size from the member's CharaData record),
// draw picks the lowest sprite left each round instead of sorting, and setRotate
// no longer checks for the ship. setup takes the characters' icon numbers (the
// carriage 0x12D and 0x12C, a dead member 0x59) and no longer knows the
// transformation staff; DQIV's setHengeDrawNone is not in DQV. setup copies
// a PlayerStatus by value: the compiler's PlayerStatus::operator= follows it
// in .text (0x02132374, 0x912 bytes: DQV's byte members of ActionDefence,
// HaveStatus and BaseStatus copied one by one).
#pragma ipa file
#pragma thumb on
#include "ov005/fld/FieldPartyDraw.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

THUMB FieldPartyDraw::FieldPartyDraw()
{
}

THUMB FieldPartyDraw::~FieldPartyDraw()
{
}

// setup calls its inline helpers out of line (their copies follow it in .text)
#pragma dont_inline on
THUMB void FieldPartyDraw::setup()
{
    status::PlayerStatus playerStatus;
    int charaIndex;
    status::g_Party.setDisplayMode();
    countReal_ = count_ = status::g_Party.getCount();
    if (status::g_Party.isBasha()) {
        count_ += 2;
        countReal_ = count_;
        for (int i = 0; i < count_; i++) {
            switch (i) {
            case 0:
                playerStatus = *status::g_Party.getPlayerStatus(i);
                charaIndex = playerStatus.getHaveStatusInfo().getIconIndex();
                break;
            case 1:
                charaIndex = 0x12d;
                break;
            case 2:
                charaIndex = 0x12c;
                break;
            default:
                playerStatus = *status::g_Party.getPlayerStatus(i - 2);
                charaIndex = playerStatus.getHaveStatusInfo().getIconIndex();
                break;
            }
            // DQV tests 0x12D twice (DQIV: the two carriage numbers, 0x88 and 0x89)
            if (charaIndex != 0x12d && charaIndex != 0x12d) {
                if (playerStatus.getHaveStatusInfo().isDeath()) {
                    charaIndex = 0x59;
                }
            }
            loadMemberSprite(i, charaIndex);
        }
    } else {
        for (int i = 0; i < count_; i++) {
            playerStatus = *status::g_Party.getPlayerStatus(i);
            charaIndex = playerStatus.getHaveStatusInfo().getIconIndex();
            if (playerStatus.getHaveStatusInfo().isDeath()) {
                charaIndex = 0x59;
            }
            loadMemberSprite(i, charaIndex);
        }
    }
}

#pragma dont_inline reset

THUMB void FieldPartyDraw::reloadSprites()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setReload();
    }
    SpriteCharacter::unkfunc_dqv_02058754();
}

THUMB void FieldPartyDraw::loadMemberSprite(int index, int charaIndex)
{
    char name[128];
    charaIndex_[index] = charaIndex;
    int charaData = g_charaData.find(charaIndex);
    if (CharaData::get(charaData)->unk03 < 0x20) {
        CharaData::get(charaData)->unk03 = 0x20;
    }
    unsigned char width = CharaData::get(charaData)->unk03;
    unsigned char height = CharaData::get(charaData)->unk02;
    dss::sprintf_s(name, sizeof(name), "data/chr/h%03d.pack", charaIndex);
    partyCharacter_[index].setup(name, width, height, CharaData::s_arg);
    partyCharacter_[index].setDepth(index - 6);
    partyCharacter_[index].setDirection(4);
}

THUMB void FieldPartyDraw::cleanup()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].cleanup();
    }
}

THUMB void FieldPartyDraw::draw()
{
    SpriteCharacter* tempDraw[8];
    for (int i = 0; i < countReal_; i++) {
        tempDraw[i] = &partyCharacter_[i];
    }
    int no = 0;
    for (int n = 0; n < countReal_; n++) {
        int value = -1000000;
        for (int i = 0; i < countReal_; i++) {
            if (tempDraw[i] != NULL && value < valueY_[i]) {
                no = i;
                value = valueY_[i];
            }
        }
        SpriteCharacter* chara = &partyCharacter_[no];
        chara->setDepth(10 - n);
        chara->draw();
        tempDraw[no] = NULL;
    }
}

THUMB void FieldPartyDraw::setPosition(int index, dss::Vector2<int> pos)
{
    partyCharacter_[index].setPosition(pos);
}

THUMB void FieldPartyDraw::setDepth(int index, int value)
{
    valueY_[index] = value;
}

THUMB void FieldPartyDraw::setRotate(int index, int dirIdx)
{
    partyCharacter_[index].setDirection(dirIdx);
}

THUMB void FieldPartyDraw::setDrawNone()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
    }
}

THUMB void FieldPartyDraw::resetDrawCount()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setDisplayEnable(1);
        partyCharacter_[i].setAlpha(0x1f);
    }
}

THUMB void FieldPartyDraw::hideFollowers()
{
    for (int i = 1; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
    }
}

THUMB void FieldPartyDraw::changeMemberSprite(int index, int charaIndex)
{
    int member = -1;
    for (int i = 0; i < count_; i++) {
        if (index == status::g_Party.getPlayerStatus(i)->index_) {
            member = i;
            break;
        }
    }
    if (member >= 0) {
        partyCharacter_[member].cleanup();
        loadMemberSprite(member, charaIndex);
    }
}
