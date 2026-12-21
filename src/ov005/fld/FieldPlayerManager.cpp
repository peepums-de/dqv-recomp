// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldPlayerManager.cpp, changed to
// DQV's (Thumb, ov005). The world map's player manager (DqvFieldUnk02130e54, a
// singleton): the player, the party and its sprites, the two ships and the three
// other carriers. DQV's player runs its move types itself (FieldPlayer.cpp); the
// manager keeps the script move, the party's draw positions and the per-frame
// bookkeeping (the time of day, the walk counter of the party talk).
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/fld/FieldSymbolManager.hpp"
#include "ov001/fld/FieldPlayerDoku.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/WorldLocation.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/global/StageLink.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/StageStatus.hpp"

#ifndef NONMATCHING
extern "C" void _ZN13DqvStageFlags20unkfunc_dqv_02031c90Eiii();
extern "C" void _ZN14DqvFieldAction5SpeedE();
extern "C" void _ZN14DqvFieldPlayer11getMoveTypeEv();
extern "C" void _ZN14DqvFieldPlayer7executeEv();
extern "C" void _ZN18FieldSymbolManager12getSingletonEv();
extern "C" void _ZN20FieldActionCalculate16getDir8ByVector3ERN3dss12Fix32Vector3E();
extern "C" void _ZN3cmn13PlayerManager6isLockEv();
extern "C" void _ZN3cmn13WorldLocation12calcWorldPosEPiS1_();
extern "C" void _ZN3cmn18DqvPartyActionBase12s_stepLengthE();
extern "C" void _ZN3cmn8MoveBase10moveUpdateEv();
extern "C" void _ZN3cmn8MoveBase8execMoveERN3dss12Fix32Vector3E();
extern "C" void _ZN3cmn9PartyTalk12getSingletonEv();
extern "C" void _ZN3cmn9PartyTalk20unkfunc_dqv_02016ea8Ev();
extern "C" void _ZN3dss12Fix32Vector3aSERKS0_();
extern "C" void _ZN3dss5Fix32C1ERKS0_();
extern "C" void _ZN3dss5Fix32aSERKS0_();
extern "C" void _ZN3fld10FieldStage10ChangeTimeEi();
extern "C" void _ZN3fld10FieldStage12getSingletonEv();
extern "C" void _ZN9DqvGlobal12getFieldTypeEv();
extern "C" void _ZNK3dss12Fix32Vector3miERKS0_();
extern "C" void _ZNK3dss12Fix32Vector3neERKS0_();
#endif

THUMB DqvFieldUnk02130e54::DqvFieldUnk02130e54()
    : position_(&g_cmnPartyInfo.position_), dirIdx_(&g_cmnPartyInfo.dirIdx_)
{
}

THUMB DqvFieldUnk02130e54* unkfunc_dqv_ov005_02130e54()
{
    static DqvFieldUnk02130e54 s_manager;
    return &s_manager;
}

THUMB DqvFieldUnk02130e54::~DqvFieldUnk02130e54()
{
}

THUMB void DqvFieldUnk02130e54::initialize()
{
    locked_ = 0;
    unk_1018 = 0;
    unk_1014 = 0;
    int symbol = StageLink::getFieldSymbolIndex();
    dss::Fix32Vector3 pos;
    if (symbol != -1) {
        pos = fld::FieldStage::getSingleton()->getSymbolPosition(symbol);
    }
    if (*dirIdx_ > 7 || *dirIdx_ < 0) {
        *dirIdx_ = 0;
        position_->set(0, 0, 0);
    }
    partyDraw_.setup();
    carrier2_.setup();
    FieldShipDraw::setupNami();
    ship_[0].setup();
    ship_[1].setup();
    castle_.setup();
    carrier4_.setup();
    carrier4_.setDisplayEnable(0);
    ship_[0].setPosition(data_020d4608[0]);
    ship_[1].setPosition(data_020d4608[1]);
    castle_.setPosition(data_020d4620);
    scriptMoveFlag_ = 0;
    SpriteCharacter::setAllCharaAnim(1);
    g_cmnPartyInfo.unk_c0[1] = 1;
    data_020d45f8.unk_70 = 999;
    unk_1020 = 0;
}

THUMB void DqvFieldUnk02130e54::cleanup()
{
    if (g_cmnPartyInfo.unk_a0 != 3 && g_cmnPartyInfo.unk_a0 != 10) {
        data_020d4608[0] = *ship_[0].getPosition();
        data_020d4608[1] = *ship_[1].getPosition();
        data_020d4620 = *castle_.getPosition();
    }
    partyDraw_.cleanup();
    ship_[0].cleanup();
    ship_[1].cleanup();
    castle_.cleanup();
    carrier4_.cleanup();
    FieldShipDraw::cleanupNami();
    carrier2_.cleanup();
}

THUMB void DqvFieldUnk02130e54::execute()
{
    g_cmnPartyInfo.prev_position_ = g_cmnPartyInfo.position_;
    unk_1000 = 0;
    dss::Fix32Vector3 oldPos(*position_);
    unkfunc_dqv_021314fc();
    unkfunc_dqv_021314f8();
    cmn::WorldLocation::calcWorldPos(&position_->vx.value, &position_->vy.value);
    party_.unkVirtual_04();
    if (unk_1018 == 1) {
        *position_ = unk_ff4;
    }
}

THUMB void DqvFieldUnk02130e54::draw()
{
    for (int i = 0; i < partyDraw_.countReal_; i++) {
        dss::Vector2<int> pos = fld::FieldStage::getSingleton()->calcDrawPosition(party_.getMemberPosition(i));
        if (i > 0) {
            // the members' sub-pixels against the leader's, so they do not jitter
            if (party_.getMemberPosition(0).vx.value < party_.getMemberPosition(i).vx.value) {
                if (party_.getMemberPosition(i).vx.value % 0x1000 + (0x1000 - party_.getMemberPosition(0).vx.value % 0x1000) >= 0x1000) {
                    pos.vx++;
                }
            } else if (party_.getMemberPosition(i).vx.value < party_.getMemberPosition(0).vx.value) {
                if (party_.getMemberPosition(0).vx.value % 0x1000 + (0x1000 - party_.getMemberPosition(i).vx.value % 0x1000) >= 0x1000) {
                    pos.vx--;
                }
            }
            if (party_.getMemberPosition(0).vy.value < party_.getMemberPosition(i).vy.value) {
                if (party_.getMemberPosition(i).vy.value % 0x1000 + (0x1000 - party_.getMemberPosition(0).vy.value % 0x1000) >= 0x1000) {
                    pos.vy++;
                }
            } else if (party_.getMemberPosition(i).vy.value < party_.getMemberPosition(0).vy.value) {
                if (party_.getMemberPosition(0).vy.value % 0x1000 + (0x1000 - party_.getMemberPosition(i).vy.value % 0x1000) >= 0x1000) {
                    pos.vy--;
                }
            }
        }
        pos.vy -= unk_1020;
        partyDraw_.setPosition(i, pos);
        partyDraw_.setDepth(i, party_.getMemberPosition(i).vy.value);
        partyDraw_.setRotate(i, (unsigned short)party_.getMemberDirIdx(i));
    }
    partyDraw_.draw();
    fld::FieldStage::getSingleton()->fieldData.drawRulemoon();
}

THUMB void DqvFieldUnk02130e54::setup()
{
    flagMapLink_ = 0;
    int symbol = StageLink::getFieldSymbolIndex();
    if (symbol != -1 && data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0) {
        dss::Fix32Vector3 pos;
        pos = fld::FieldStage::getSingleton()->getSymbolPosition(symbol);
        symbol &= 0xfff;
        fld::FieldStage::getSingleton()->setSymbolFlag(symbol);
        switch (symbol) {
        case 0x1a:
            pos.vy += 0x20;
            break;
        case 0x2e:
        case 0x2f:
            pos.vy.value += 0x9000;
            break;
        case 0x5c:
            pos.vx.value += 0x7000;
            pos.vy.value += 0x10000;
            break;
        }
        *dirIdx_ = 4;
        position_->vx = pos.vx;
        position_->vy = pos.vy;
    }
    flagMapLink_ = 1;
    data_020a10f8.setExtraFieldPos(position_, dirIdx_);
    dss::Fix32Vector3 unk_0c;
    player_.setup();
    party_.setup();
    unkfunc_dqv_02132004();
    if (g_cmnPartyInfo.rideOnType_ == cmn::RIDE_ON_SHIP_IKADA) {
        unkfunc_dqv_ov005_02130e54()->partyDraw_.setDrawNone();
    }
    if (data_020d4678.unk_44 != 1) {
        FieldPlayerDoku::getSingleton()->setup();
    }
    data_020d4678.shipEncount_ = 0;
    data_020d4678.unk_44 = 0;
    g_cmnPartyInfo.unk_dqv_9c = 0;
    if (data_0209d6cc.isAreaChange() == 1) {
        g_cmnPartyInfo.unkfunc_dqv_02015470();
    }
}

THUMB void DqvFieldUnk02130e54::terminate()
{
    player_.cleanup();
    party_.cleanup();
}

THUMB void DqvFieldUnk02130e54::unkfunc_dqv_021314f8()
{
}

// not original: without it the locked branch builds position_'s offset in r0
// instead of r1 before the stage flags' call (DQIV turned opt_common_subs off
// around two functions for the same kind of thing)
#pragma push
#pragma opt_common_subs off
THUMB void DqvFieldUnk02130e54::unkfunc_dqv_021314fc()
{
    if (isLock()) {
        if (scriptMoveFlag_ == 1) {
            dss::Fix32Vector3 pos(*position_);
            scriptMove_.execMove(pos);
            if (scriptMove_.moveUpdate() == 1) {
                scriptMoveFlag_ = 0;
                party_.setStepLength(DqvFieldAction::Speed);
            }
            if (*position_ != pos) {
                dss::Fix32Vector3 vec = pos - *position_;
                *dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
                if (g_Stage.unk_dqv_ac != 1 && data_020d4718.unk_04 != 1 && data_0209d6cc.getFieldType() == 0) {
                    fld::FieldStage::getSingleton()->ChangeTime(0);
                }
            }
            *position_ = pos;
            cmn::WorldLocation::calcWorldPos(&position_->vx.value, &position_->vy.value);
            data_020d4478.unkfunc_dqv_02031c90(position_->vx.value / 16 / 4096, position_->vy.value / 16 / 4096, 0);
        }
        switch (player_.getMoveType()) {
        case 1:
        case 5:
        case 7:
            player_.execute();
            break;
        }
        return;
    }
    dss::Fix32Vector3 oldPos(*position_);
    player_.execute();
    cmn::WorldLocation::calcWorldPos(&position_->vx.value, &position_->vy.value);
    if (oldPos != *position_) {
        FieldSymbolManager::getSingleton()->resetFlag_ = 1;
    }
    if (data_0209d6cc.getFieldType() == 0) {
        int x = position_->vx.value / 16 / 4096;
        int y = position_->vy.value / 16 / 4096;
        if (player_.getMoveType() != 2) {
            data_020d4478.unkfunc_dqv_02031c90(x, y, 0);
        }
    }
    if (oldPos != *position_ && unk_101c == 0) {
        unk_a0++;
        if (unk_a0 >= 0xf0) {
            unk_a0 = 0;
            cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016ea8();
        }
        if (g_Stage.unk_dqv_ac != 1 && data_020d4718.unk_04 != 1 && data_0209d6cc.getFieldType() == 0) {
            fld::FieldStage::getSingleton()->ChangeTime(0);
        }
        player_.getMoveType();
    }
}
#pragma pop

THUMB int DqvFieldUnk02130e54::isNearCastle()
{
    if (data_0209d6cc.getFieldType() != 0) {
        return 0;
    }
    if (data_020d4718.unkfunc_dqv_0203268c(3) == 0) {
        return 0;
    }
    dss::Fix32Vector3 vec = g_cmnPartyInfo.position_ - *castle_.getPosition();
    vec.vz = 0L;
    if (absInt(vec.vx.value) <= 0x30000 && absInt(vec.vy.value) <= 0x30000) {
        if (vec.lengthsq() <= dss::Fix32(0x100L)) {
            return 1;
        }
    }
    return 0;
}

THUMB int DqvFieldUnk02130e54::wasNearCastle()
{
    if (data_0209d6cc.getFieldType() != 0) {
        return 0;
    }
    if (data_020d4718.unkfunc_dqv_0203268c(3) == 0) {
        return 0;
    }
    dss::Fix32Vector3 vec = g_cmnPartyInfo.prev_position_ - *castle_.getPosition();
    vec.vz = 0L;
    if (absInt(vec.vx.value) <= 0x30000 && absInt(vec.vy.value) <= 0x30000) {
        if (vec.lengthsq() > dss::Fix32(0x100L)) {
            vec = g_cmnPartyInfo.position_ - *castle_.getPosition();
            vec.vz = 0L;
            if (absInt(vec.vx.value) <= 0x30000 && absInt(vec.vy.value) <= 0x30000) {
                if (vec.lengthsq() <= dss::Fix32(0x100L)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

THUMB void DqvFieldUnk02130e54::execMapLink()
{
    dss::Fix32Vector3 pos(getPosition());
    int index = fld::FieldStage::getSingleton()->getSearchSymbolAttach(pos, NULL);
    if (index == -1) {
        if (flagMapLink_ == 1) {
            if (data_020a10f8.checkFieldRectLinkNo(pos) == -1) {
                flagMapLink_ = 0;
            }
        } else {
            int link = data_020a10f8.checkFieldRectLinkByType(pos, 7);
            if (link != 0) {
                FieldSystem::getSingleton()->exitSound_ = 1;
                data_020d45f8.unk_6c = link;
                flagMapLink_ = 1;
            }
        }
        if (player_.getMoveType() == 0 && wasNearCastle() == 1) {
            FieldSystem::getSingleton()->exitSound_ = 1;
            data_020a10f8.setExtraExitTown(0x51, 0x70001);
        }
        return;
    }
    if (flagMapLink_ != 0) {
        return;
    }
    if (player_.getMoveType() == 5 || player_.getMoveType() == 6) {
        return;
    }
    if (player_.getMoveType() == 7 && index != 0x27) {
        return;
    }
    if (player_.getMoveType() == 1 && index != 0x1a && index != 0x2e && index != 0x2f) {
        flagMapLink_ = 1;
        return;
    }
    if (data_020a10f8.unkfunc_dqv_020140f8(index) != 0) {
        flagMapLink_ = 1;
        player_.setMoveType(4);
        player_.door_.start(index, 0);
        data_020d45f8.unk_70 = 999;
        data_020d45f8.unk_6c = index;
        return;
    }
    int link = data_020a10f8.checkFieldLink(index);
    if (link == 4) {
        return;
    }
    if (link == 3) {
        FieldSystem::getSingleton()->exitSound_ = 1;
        StageLink::setTownExitIndex(StageLink::getSymbolIndex());
        data_020d45f8.unk_6c = index;
        flagMapLink_ = 1;
        return;
    }
    int mapNo = StageLink::getName(999, index);
    if (mapNo != 0) {
        fld::FieldStage::getSingleton()->setSymbolFlag(index);
        StageLink::setTownExitIndex(StageLink::getSymbolIndex());
        data_020d45f8.unk_6c = index;
        data_0209d6cc.startTown(mapNo);
        setLock(1);
        FieldSystem::getSingleton()->exitSound_ = 1;
        flagMapLink_ = 1;
    }
}

THUMB void DqvFieldUnk02130e54::setPosition(dss::Fix32Vector3& pos)
{
    *position_ = pos;
}

THUMB void DqvFieldUnk02130e54::inputPad(int padDir)
{
    player_.inputPad(padDir);
}

THUMB void DqvFieldUnk02130e54::inputClear()
{
    player_.inputClear();
}

THUMB void DqvFieldUnk02130e54::resetParty()
{
    if (partyDraw_.countReal_ != 0) {
        partyDraw_.cleanup();
        partyDraw_.setup();
        int count = partyDraw_.countReal_;
        for (int i = 0; i < count; i++) {
            dss::Fix32Vector3 pos = party_.getMemberPosition(i);
            fld::FieldStage::getSingleton()->calcDrawPosition(pos);
            partyDraw_.setDepth(0, pos.vy.value);
            partyDraw_.setPosition(0, fld::FieldStage::getSingleton()->calcDrawPosition(pos));
            partyDraw_.setRotate(0, party_.getMemberDirIdx(i));
        }
    }
    unkfunc_dqv_02132004();
    if (player_.getMoveType() == 1) {
        partyDraw_.setDrawNone();
    }
}

THUMB LandType DqvFieldUnk02130e54::getLandType()
{
    switch (getAttr()) {
    case 0:
        return LandType_dqv_8;
    case 1:
        return Field;
    case 2:
        return Bush;
    case 3:
        return Sea;
    case 4:
        return Forest;
    case 5:
        return Desert;
    case 6:
        return Mountain;
    case 7:
        return Field;
    case 8:
        return Floor;
    case 9:
        return Floor;
    case 10:
        return Pond;
    }
    return LandType_dqv_8;
}

THUMB int DqvFieldUnk02130e54::getAttr()
{
    fld::FieldStage* stage = fld::FieldStage::getSingleton();
    return stage->getBlockAttr2(position_->vx.value / 0x10000, position_->vy.value / 0x10000);
}

THUMB FieldCarrirerDraw* DqvFieldUnk02130e54::getCarrier(int type)
{
    switch (type) {
    case 0:
        return &ship_[0];
    case 1:
        return &ship_[1];
    case 2:
        return &carrier2_;
    case 3:
        return &castle_;
    case 4:
        return &carrier4_;
    }
    return NULL;
}

THUMB void DqvFieldUnk02130e54::unkfunc_dqv_02131c70()
{
}

THUMB void DqvFieldUnk02130e54::setRanarutaEffect(int flag)
{
    if (flag == 1) {
        FieldPlayerDoku::getSingleton()->unkfunc_dqv_02015b08();
    }
    unk_101c = flag;
}

THUMB int DqvFieldUnk02130e54::getDamageColor(int type)
{
    switch (type) {
    case 1:
        return colorDoku;
    case 0:
        return colorBarrier;
    case 3:
        return 0x7fff;
    }
    return 0x7fff;
}

THUMB void DqvFieldUnk02130e54::setSimpleMove(dss::Fix32Vector3 target, dss::Fix32 rate, int flag)
{
    target = (flag == 1) ? target + *position_ : target;
    scriptMove_.setActionMove(*position_, target);
    dss::Fix32 speed = rate * DqvFieldAction::Speed;
    party_.setStepLength(speed);
    scriptMove_.setMoveSpeed(speed);
    scriptMove_.setStepMove(1);
    scriptMoveFlag_ = 1;
}

THUMB void DqvFieldUnk02130e54::setDirectionMove(dss::Fix32 target, int dir)
{
    scriptMoveFlag_ = 1;
    dss::Fix32 speed(0x1800);
    scriptMove_.setDirMove(target, dir, DqvFieldAction::balSpeed * speed);
}

THUMB void DqvFieldUnk02130e54::setScriptGetDownShip(int dir)
{
}

THUMB int DqvFieldUnk02130e54::isEndScriptGetDownShip()
{
    return player_.getMoveType() == 0;
}

THUMB void DqvFieldUnk02130e54::resetLockByEventEncount()
{
    if (unk_1014 == 1) {
        setLock(0);
        unk_1014 = 0;
    }
}

THUMB void DqvFieldUnk02130e54::unkVirtual_1c()
{
    party_.s_moveType = 2;
}

THUMB int DqvFieldUnk02130e54::unkVirtual_20()
{
    if (party_.s_moveType == 2) {
        return 1;
    }
    return 0;
}

THUMB void DqvFieldUnk02130e54::unkVirtual_14()
{
    partyDraw_.resetDrawCount();
}

THUMB void DqvFieldUnk02130e54::unkVirtual_24()
{
    partyDraw_.hideFollowers();
}

THUMB void DqvFieldUnk02130e54::unkVirtual_28()
{
    partyDraw_.setDrawNone();
}

THUMB int DqvFieldUnk02130e54::getPartyCount()
{
    return partyDraw_.countReal_;
}

THUMB int DqvFieldUnk02130e54::unkVirtual_30(int index)
{
    return 1;
}

THUMB int DqvFieldUnk02130e54::unkVirtual_34(int index)
{
    return 0x1f;
}

THUMB void DqvFieldUnk02130e54::unkVirtual_38(int index, char add)
{
}

THUMB void DqvFieldUnk02130e54::unkVirtual_3c()
{
}

THUMB void DqvFieldUnk02130e54::unkfunc_dqv_02131e24(int flag)
{
    int count = partyDraw_.countReal_;
    for (int i = 0; i < count; i++) {
        dss::Fix32Vector3 pos(party_.getMemberPosition(i));
        if (position_->vx == pos.vx) {
            partyDraw_.partyCharacter_[i].setShadowFlag(flag);
        }
    }
}

THUMB void DqvFieldUnk02130e54::unkfunc_dqv_02131e94(int a)
{
    switch (a) {
    case 1:
        player_.unk_60.unkfunc_dqv_0212c0c4(0);
        break;
    case 3:
        player_.unk_60.unkfunc_dqv_0212c0c4(1);
        break;
    case 5:
        player_.ranaruta_.start(player_.getMoveType());
        break;
    case 14:
        player_.carrier2_.start();
        break;
    case 17:
        player_.castle_.start();
        break;
    case 8:
        data_020d4478.unkfunc_dqv_02032474(data_020d45f8.unk_7c);
        player_.unk_60.unkfunc_dqv_0212c0c4(0);
        break;
    case 9:
        data_020a13f8 = 1;
        player_.unk_60.unkfunc_dqv_0212c0c4(0);
        break;
    case 10:
        player_.unk_60.unkfunc_dqv_0212c0c4(2);
        break;
    case 15:
        player_.setMoveType(7);
        player_.carrier4_.start();
        break;
    case 16:
        player_.carrier4_.start2();
        player_.setMoveType(7);
        break;
    case 12:
        setRanarutaEffect(1);
        player_.setMoveType(4);
        player_.door_.start(0, 1);
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
    case 11:
    case 13:
        return;
    default:
        return;
    }
    g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
}

THUMB int DqvFieldUnk02130e54::unkVirtual_40()
{
    for (int i = 0; i < 16; i++) {
        if (unk_60[i] != 0 && fld::FieldStage::getSingleton()->getFieldData()->unkfunc_dqv_0212f6d8(unk_60[i], *position_)) {
            unk_1000 = unk_60[i];
            return 1;
        }
    }
    return 0;
}

THUMB void DqvFieldUnk02130e54::unkfunc_dqv_02132004()
{
    dss::Fix32 defaultWidth(DqvFieldAction::Speed * 7);
    CharacterWidthData::load();
    int count = CharacterWidthData::s_table.count_;
    dss::Fix32 width0;
    dss::Fix32 width1;
    dss::Fix32 width2;
    dss::Fix32 width3;
    for (int i = 0; i < partyDraw_.countReal_; i++) {
        int charaNo = partyDraw_.charaIndex_[i];
        for (int j = 0; j < count; j++) {
            if (charaNo == ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->charaNo_) {
                width0 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->fieldWidth0_;
                width1 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->fieldWidth1_;
                width2 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->unk_00;
                width3 = ((CharacterWidthRecord*)CharacterWidthData::s_table.get(j, CharacterWidthData::s_buffer, CharacterWidthData::s_file, CharacterWidthData::s_arg))->fieldWidth3_;
                if (width0 == dss::Fix32(0L)) {
                    width0 = defaultWidth;
                }
                if (width1 == dss::Fix32(0L)) {
                    width1 = defaultWidth;
                }
                if (width2 == dss::Fix32(0L)) {
                    width2 = defaultWidth;
                }
                if (width3 == dss::Fix32(0L)) {
                    width3 = defaultWidth;
                }
                party_.unkfunc_dqv_020361d0(i, width0, width1, width2, width3);
                break;
            }
        }
    }
    CharacterWidthData::unload();
}

THUMB void DqvFieldUnk02130e54::setDirection(short dirIdx)
{
    *dirIdx_ = dirIdx;
}

THUMB short DqvFieldUnk02130e54::getDirection()
{
    return *dirIdx_;
}

const unsigned short DqvFieldUnk02130e54::colorDoku = 0x48f2;
const unsigned short DqvFieldUnk02130e54::colorBarrier = 0x1e52;
