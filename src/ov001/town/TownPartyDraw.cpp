// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownPartyDraw.cpp, changed to DQV's
// DQV takes the characters' numbers from the members' icons (0x59 when
// dead; the wagon is 0x12D and its horse 0x12C), sizes their sprites from
// the character data and loads them from CharaData's archive. It also draws
// the members left behind on a map and a character on map 10, gives each
// member its own pose file, and keeps character 0xE3 half seen on map types
// 10 and 30. draw is its own (DQIV's render list drew the members).
#pragma ipa file
#include "ov000/town/TownPartyDraw.hpp"
#include "main/dss/Display.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "nitro/os.hpp"
#include "ov000/town/TownCharacterManager.hpp"

extern int data_02096a2c[];                     // DQV: the members left behind (-1: none)

static dss::Fix32Vector3 defaultPosition(0, 0, 0);

THUMB TownPartyDraw::TownPartyDraw()
{
    for (int i = 0; i < 8; i++) {
        partyDispAlpha_[i] = 31;
        partyCharacter_[i].unkfunc_dqv_02057998(true);
    }
}

THUMB TownPartyDraw::~TownPartyDraw()
{
}

THUMB void TownPartyDraw::setupWagonMembers()
{
    char path[128];
    for (int i = 0; i < count_; i++) {
        switch (i) {
        case 0: {
            status::PlayerStatus* player = status::g_Party.getPlayerStatus(i);
            charaIndex_[i] = player->haveStatusInfo_.getIconIndex();
            if (player->haveStatusInfo_.isDeath()) {
                charaIndex_[i] = 0x59;
            }
            break;
        }
        case 1:
            charaIndex_[i] = 0x12d;
            break;
        case 2:
            charaIndex_[i] = 0x12c;
            break;
        default: {
            status::PlayerStatus* player = status::g_Party.getPlayerStatus(i - 2);
            charaIndex_[i] = player->haveStatusInfo_.getIconIndex();
            if (player->haveStatusInfo_.isDeath()) {
                charaIndex_[i] = 0x59;
            }
            break;
        }
        }
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", charaIndex_[i]);
        BillboardCharacter::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
        setSpriteSize(i, charaIndex_[i]);
        partyCharacter_[i].setup(path, CharaData::s_arg);
        partyCharacter_[i].setPosition(defaultPosition);
        partyCharacter_[i].setRotate(0);
        partyCharacter_[i].enable_ = 0;
        partyCharacter_[i].setStaticShadowType(0);
        partyCharacter_[i].exec();
    }
    count_ = dss::clamp<int>(count_, 0, 7);
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].enable_ = 1;
    }
}

THUMB void TownPartyDraw::setup()
{
    char path[128];
    for (int i = 0; i < 8; i++) {
        charaIndex_[i] = 0;
    }
    status::g_Party.setDisplayMode();
    countReal_ = count_ = status::g_Party.getCount();
    unk_dqv_2594 = 0;
    unk_dqv_2590 = 0;
    unk_dqv_22bc = 0;
    if (data_0209d6cc.mapNo_ == 10) {
        int chara = g_charaData.find(0x8b);
        if (CharaData::get(chara)->unk03 < 0x20) {
            CharaData::get(chara)->unk03 = 0x20;
        }
        BillboardCharacter::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
        int height = CharaData::get(chara)->unk02;
        unk_dqv_22c0.setSize(CharaData::get(chara)->unk03, height);
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", 0x8b);
        unk_dqv_22c0.setup(path, CharaData::s_arg);
        unk_dqv_22c0.setPosition(defaultPosition);
        unk_dqv_22c0.setRotate(0);
        unk_dqv_22c0.setStaticShadowType(0);
        unk_dqv_22c0.exec();
        unk_dqv_2594 = 1;
    }
    if (data_020d473c == 1 && g_cmnPartyInfo.unk_a4 == data_0209d6cc.mapNo_) {
        setupLeftMembers();
    }
    if (status::g_Party.unkfunc_dqv_02033008()) {
        count_ += 2;
        countReal_ = count_;
        setupWagonMembers();
    } else {
        for (int i = 0; i < count_; i++) {
            status::PlayerStatus* player = status::g_Party.getPlayerStatus(i);
            charaIndex_[i] = player->haveStatusInfo_.getIconIndex();
            if (player->haveStatusInfo_.isDeath()) {
                charaIndex_[i] = 0x59;
            }
            dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", charaIndex_[i]);
            BillboardCharacter::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
            int chara = g_charaData.find(charaIndex_[i]);
            if (CharaData::get(chara)->unk03 < 0x20) {
                CharaData::get(chara)->unk03 = 0x20;
            }
            int height = CharaData::get(chara)->unk02;
            partyCharacter_[i].setSize(CharaData::get(chara)->unk03, height);
            partyCharacter_[i].setup(path, CharaData::s_arg);
            partyCharacter_[i].setPosition(defaultPosition);
            partyCharacter_[i].setRotate(0);
            partyCharacter_[i].setStaticShadowType(0);
            partyCharacter_[i].exec();
        }
    }
    if (data_020d46f8[1] != 0) {
        for (int i = 0; i < countReal_; i++) {
            partyCharacter_[i].unkfunc_dqv_020579e8(1, 1);
        }
    }
    for (int i = 0; i < count_; i++) {
        if (charaIndex_[i] == 0xe3) {
            if (data_0209d6cc.mapType_ == 10 || data_0209d6cc.mapType_ == 30) {
                setAlpha(i, 16);
            } else {
                setAlpha(i, 31);
            }
        } else {
            setAlpha(i, 31);
        }
    }
}

THUMB void TownPartyDraw::setupLeftMembers()
{
    char path[128];
    int count = 0;
    for (int i = 1; i < 5; i++) {
        int no = data_02096a2c[i];
        if (no == -1) {
            continue;
        }
        int chara = g_MemberStore[no].getIconIndex();
        if (g_MemberStore[no].status_.hp_ == 0) {
            chara = 0x59;
        }
        dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", chara);
        BillboardCharacter::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
        int index = g_charaData.find(chara);
        if (CharaData::get(index)->unk03 < 0x20) {
            CharaData::get(index)->unk03 = 0x20;
        }
        int height = CharaData::get(index)->unk02;
        unk_dqv_1560[count].setSize(CharaData::get(index)->unk03, height);
        unk_dqv_1560[count].setup(path, CharaData::s_arg);
        dss::Fix32Vector3 pos = g_cmnPartyInfo.unk_18[count];
        pos.vy.value += 0x808;
        unk_dqv_1560[count].setPosition(pos);
        unk_dqv_1560[count].setRotate(g_cmnPartyInfo.unk_54[count]);
        unk_dqv_1560[count].setStaticShadowType(0);
        unk_dqv_1560[count].exec();
        unk_dqv_22bc++;
        count++;
    }
}

THUMB void TownPartyDraw::storeMemberPositions()
{
    for (int i = 1; i < count_; i++) {
        g_cmnPartyInfo.unk_18[i - 1] = *partyCharacter_[i].getPosition();
        g_cmnPartyInfo.unk_54[i - 1] = partyCharacter_[i].getDirection();
    }
}

THUMB void TownPartyDraw::cleanup()
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].cleanup();
        if (dataObject_[i].getAddr()) {
            dataObject_[i].cleanup();
        }
    }
    for (int i = 0; i < unk_dqv_22bc; i++) {
        unk_dqv_1560[i].cleanup();
    }
    if (unk_dqv_2594 == 1) {
        unk_dqv_22c0.cleanup();
    }
    unk_dqv_22bc = 0;
}

THUMB void TownPartyDraw::drawMembers()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].draw();
    }
    if (data_020d473c == 1 && data_0209d6cc.mapNo_ == g_cmnPartyInfo.unk_a4) {
        for (int i = 0; i < unk_dqv_22bc; i++) {
            unk_dqv_1560[i].draw();
        }
    }
    if (unk_dqv_2590 == 1 && unk_dqv_2594 == 1) {
        dss::Fix32Vector3 pos = *partyCharacter_[0].getPosition();
        dss::Fix32Vector3 dir;
        TownActionCalculate::getDirByIdx((short)partyCharacter_[0].getDirection(), dir);
        pos += dir * dss::Fix32(0.01f);
        unk_dqv_22c0.setPosition(pos);
        unk_dqv_22c0.setRotate(partyCharacter_[0].getDirection());
        unk_dqv_22c0.draw();
    }
}

THUMB void TownPartyDraw::setPosition(int index, const dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 position = pos;
    position.vy.value += 0xc0;
    partyCharacter_[index].setPosition(position);
}

THUMB void TownPartyDraw::setRotate(int index, int dirIdx)
{
    partyCharacter_[index].setRotate(dirIdx);
}

THUMB void TownPartyDraw::resetAlpha()
{
    for (int i = 0; i < count_; i++) {
        if (charaIndex_[i] == 0xe3) {
            if (data_0209d6cc.mapType_ == 10 || data_0209d6cc.mapType_ == 30) {
                setAlpha(i, 16);
            } else {
                setAlpha(i, 31);
            }
        } else {
            setAlpha(i, 31);
        }
    }
}

THUMB void TownPartyDraw::resetDrawPartyCount()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(1);
    }
}

THUMB void TownPartyDraw::setDrawPartyOne()
{
    for (int i = 1; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
        setAlpha(i, 0);
    }
}

THUMB int TownPartyDraw::isNoMemberShown()
{
    for (int i = 0; i < count_; i++) {
        if (partyCharacter_[i].isDisplayEnable()) {
            return 0;
        }
    }
    return 1;
}

THUMB void TownPartyDraw::setDrawPartyNone()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setDisplayEnable(0);
        setAlpha(i, 0);
    }
}

THUMB void TownPartyDraw::setAnimationOne(int anim)
{
    partyCharacter_[0].setAnimFlag(anim);
}

THUMB void TownPartyDraw::setAnimation(int anim)
{
    for (int i = 0; i < 8; i++) {
        if (BillboardCharacter::isAllAnimation() == 0) {
            partyCharacter_[i].setAnimFlag(anim);
        } else if (anim == 1) {
            partyCharacter_[i].setAnimFlag(2);
        } else {
            partyCharacter_[i].setAnimFlag(anim);
        }
    }
}

THUMB void TownPartyDraw::setWriggleCharacter(int flag)
{
    partyCharacter_[0].setWriggleFlag(flag);
}

THUMB void TownPartyDraw::setWriggleCharaAll(int flag)
{
    for (int i = 0; i < countReal_; i++) {
        partyCharacter_[i].setWriggleFlag(flag);
    }
}

THUMB void TownPartyDraw::setAlpha(int index, char alpha)
{
    partyDispAlpha_[index] = alpha;
    partyCharacter_[index].setAlpha((unsigned char)alpha);
}

THUMB void TownPartyDraw::addAlpha(int index, char alpha)
{
    int max = 31;
    if (charaIndex_[index] == 0xe3) {
        if (data_0209d6cc.mapType_ == 10 || data_0209d6cc.mapType_ == 30) {
            max = 16;
        }
    }
    partyDispAlpha_[index] += alpha;
    partyDispAlpha_[index] = getMax(0, partyDispAlpha_[index]);
    partyDispAlpha_[index] = getMin(max, partyDispAlpha_[index]);
    partyCharacter_[index].setAlpha((unsigned char)partyDispAlpha_[index]);
}

THUMB int TownPartyDraw::getMin(int a, int b)
{
    return a < b ? a : b;
}

THUMB int TownPartyDraw::getMax(int a, int b)
{
    return a > b ? a : b;
}

THUMB void TownPartyDraw::execute()
{
    if (exe_ == 0) {
        return;
    }
    if (getDisplayFrame() & 1) {
        for (int i = 0; i < 8; i++) {
            partyCharacter_[i].setDisplay(1);
            partyCharacter_[i].unkfunc_dqv_02057998(true);
        }
    } else {
        for (int i = 0; i < 8; i++) {
            partyCharacter_[i].setDisplay(0);
            partyCharacter_[i].execute();
        }
    }
}

THUMB void TownPartyDraw::setExcute(int flag)
{
    exe_ = flag;
    if (exe_ == 0) {
        for (int i = 0; i < 8; i++) {
            partyCharacter_[i].setDisplay(1);
            partyCharacter_[i].unkfunc_dqv_02057998(true);
        }
    }
}

THUMB void TownPartyDraw::changePose(int member, int pose)
{
    char path[128];
    int index = -1;
    for (int i = 0; i < count_; i++) {
        if (member == status::g_Party.getPlayerStatus(i)->index_) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return;
    }
    charaIndex_[index] = pose;
    partyCharacter_[index].freeTexture();
    if (dataObject_[index].getAddr()) {
        dataObject_[index].cleanup();
    }
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.pack", pose);
    OS_Wait();
    dataObject_[index].setup(path, CharaData::s_arg, 0);
    partyCharacter_[index].setTexture(dataObject_[index].getAddr());
    setSpriteSize(index, pose);
}

THUMB void TownPartyDraw::setSpriteSize(int index, int chara)
{
    int i = g_charaData.find(chara);
    if (CharaData::get(i)->unk03 < 0x20) {
        CharaData::get(i)->unk03 = 0x20;
    }
    int height = CharaData::get(i)->unk02;
    partyCharacter_[index].setSize(CharaData::get(i)->unk03, height);
}

THUMB void TownPartyDraw::setSleep(int sleep)
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].setSleep(sleep);
    }
}

THUMB void TownPartyDraw::requestCharacterReload()
{
    for (int i = 0; i < count_; i++) {
        partyCharacter_[i].reload();
    }
}

THUMB void TownPartyDraw::setVanAndBasha()
{
    cleanup();
    status::g_Party.setDisplayMode();
    countReal_ = count_ = 3;
    setupWagonMembers();
}
