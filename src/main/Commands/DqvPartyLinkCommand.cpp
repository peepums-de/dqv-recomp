// Dragon Quest V: script commands of main (0x0202F910-0x0203092C), DQV's own:
// the party's members (in and out of the party, the carriage, the order,
// their spells, items and equipment, their looks and shadows), the
// vehicles, the links of DqvGameStart (data_020a10f8) a script sets, a
// map change by script, the ending's petals. Named by address
// (cmd_dqv_<address>) but for DQIV's cmd_is_doorway and
// cmd_field_symbol_disp.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/StageLink.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "ov000/town/TownCharacter.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPartyDraw.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov004/Opening.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
extern "C" int func_0206c904(const char* text);

THUMB int cmd_dqv_0202f910(int* param)
{
    status::g_Party.setBattleMode();
    int type5;
    if (status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_.type_ == 5) {
        type5 = 1;
    } else {
        type5 = 0;
    }
    if (param[0] == 1) {
        return type5;
    }
    if (type5 == 0) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202f948(int* param)
{
    int ride;
    switch (param[0]) {
    case 0:
        ride = 0;
        if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54()->player_.setMoveType(ride);
        }
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        break;
    case 1:
        ride = 2;
        if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54()->player_.ship_.rideShip();
        }
        break;
    case 2:
        ride = 0;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0x11);
        break;
    case 3:
        ride = 0;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0x10);
        break;
    case 4:
        break;
    default:
        ride = 0;
        break;
    }
    g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)ride;
    return 1;
}

THUMB int cmd_dqv_0202f9d0(int* param)
{
    int index = param[1];
    if (index == 0) {
        for (int i = 0; i < TownPlayerManager::getSingleton()->partyDraw_.countReal_; i++) {
            TownPlayerManager::getSingleton()->partyDraw_.setShadowFlag(i, param[0]);
        }
    } else {
        TownPlayerManager::getSingleton()->partyDraw_.setShadowFlag(index, param[0]);
    }
    return 1;
}

THUMB int cmd_dqv_0202fa30(int* param)
{
    for (int i = 0; i < unkfunc_dqv_ov005_02130e54()->partyDraw_.countReal_; i++) {
        unkfunc_dqv_ov005_02130e54()->partyDraw_.setShadowFlag(i, param[0]);
    }
    return 1;
}

THUMB int cmd_dqv_0202fa70(int* param)
{
    int index;
    status::g_Party.setAllPlayerMode();
    if (param[0] > 0x10) {
        index = getMemberStoreBase(param[0]);
        setMemberStoreInUse(index, 0);
    } else {
        index = status::g_Party.getSortIndex(param[0]);
    }
    if (index != -1) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_);
        status::g_Party.del(index);
        if (param[1] == 1) {
            int out = status::g_Party.getCarriageOutCount();
            int count = status::g_Party.getCount();
            if (out < 4 && count > 4) {
                status::g_Party.reorder(0, 1, 2, 3);
            }
        }
        cmn::GameManager::getSingleton()->resetParty();
    }
    return 1;
}

THUMB int cmd_dqv_0202fafc(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCount();
    int out = status::g_Party.getCarriageOutCount();
    int member = param[0];
    int slot = param[1] - 1;
    if (member > 0x10) {
        member = getMemberStoreBase(member);
    } else {
        for (int i = 0; i < count; i++) {
            if (member == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
                return 1;
            }
        }
        setMemberStoreAtLuida(member, 0);
    }
    status::g_Party.add(member, 1);
    if (slot != -1 && slot < out) {
        int value = 0;
        int order[4] = { -1 };
        for (int i = 0; i < 4; i++) {
            order[i] = -1;
        }
        order[slot] = out;
        out++;
        for (int k = 0; k < out; k++) {
            if (order[k] != -1) {
                k++;
            }
            order[k] = value;
            value++;
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    }
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f64(param[0]);
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

THUMB int cmd_dqv_0202fbe8(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (param[0] == 1) {
            info->revival();
            info->statusChange_.unkfunc_dqv_02012c98();
        } else if (!info->isDeath()) {
            info->revival();
        }
    }
    if (param[0] == 1) {
        cmn::GameManager::getSingleton()->resetParty();
    }
    return 1;
}

THUMB int cmd_dqv_0202fc58(int* param)
{
    status::g_Party.setNormalMode();
    if (param[0] == status::g_Party.getSortIndex(param[1])) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202fc7c(int* param)
{
    status::g_Party.setDisplayMode();
    if (param[0] == status::g_Party.getSortIndex(param[1])) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202fca0(int* param)
{
    if (param[1] == 0) {
        int alive;
        if (!status::g_Party.getPlayerStatusForPlayerIndex(param[0])->haveStatusInfo_.isDeath()) {
            alive = 1;
        } else {
            alive = 0;
        }
        if (alive == 1) {
            return 1;
        }
        return 0;
    }
    if (status::g_Party.getPlayerStatusForPlayerIndex(param[0])->haveStatusInfo_.isDeath() == 1) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202fcec()
{
    status::g_Party.basha_ = 1;
    cmn::GameManager::getSingleton()->resetParty();
    return 1;
}

THUMB int cmd_dqv_0202fd04(int* param)
{
    g_cmnPartyInfo.callCarriage();
    return 1;
}

THUMB int cmd_dqv_0202fd14(int* param)
{
    status::g_Party.setBattleMode();
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatusForPlayerIndex(param[0])->haveStatusInfo_;
    if (param[1] == 0) {
        if (info->isDeath()) {
            return 1;
        }
        info->recovery();
    } else {
        info->rebirth();
        status::g_Party.getPlayerStatusForPlayerIndex(param[0])->setBestCondition();
        if (!g_GlobalDQ4.isPartId(5)) {
            info->statusChange_.unkfunc_dqv_02012c98();
            cmn::GameManager::getSingleton()->playerManager_->resetParty();
        }
    }
    return 1;
}

THUMB int cmd_dqv_0202fd88(int* param)
{
    if (status::g_Party.basha_ == 0) {
        return 1;
    }
    status::g_Party.setDisplayMode();
    int order[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int out = status::g_Party.getCarriageOutCount();
    int member = param[0];
    for (int j = 0; j < out; j++) {
        order[j] = j;
    }
    if (member > 0x10) {
        member = getMemberStoreBase(member);
        setMemberStoreInUse(member, 1);
    }
    status::g_Party.add(member, 1);
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton()->resetParty();
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f64(param[0]);
    return 1;
}

THUMB int cmd_dqv_0202fe20(int* param)
{
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        return 1;
    }
    int skill = 0;
    int spell = 0;
    if (status::UseAction::func_02021be0(param[1]) == 1) {
        skill = param[1];
    } else {
        spell = param[1];
    }
    status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveAction_.add(spell, skill, 0);
    return 1;
}

THUMB int cmd_dqv_0202fe74(int* param)
{
    status::g_Party.setPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        return 1;
    }
    status::g_Party.getPlayerStatus(index);
    if (param[1]) {
        unkfunc_dqv_0202feec(index, 0, param[1]);
    }
    if (param[2]) {
        unkfunc_dqv_0202feec(index, 1, param[2]);
    }
    if (param[3]) {
        unkfunc_dqv_0202feec(index, 2, param[3]);
    }
    if (param[4]) {
        unkfunc_dqv_0202feec(index, 3, param[4]);
    }
    if (param[5]) {
        unkfunc_dqv_0202feec(index, 4, param[5]);
    }
    return 1;
}

// DQV: a member equips an item of a kind (a full bag sends the last one
// to the party's sack)
THUMB void unkfunc_dqv_0202feec(int index, int type, int item)
{
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_;
    if (type == status::UseItem::getItemType(item) && info->isEquipEnable(item)) {
        int n = 0;
        int count = info->haveItem_.getCount();
        int equip;
        if (type != 4) {
            equip = info->haveItem_.getEquipItem(type, n);
        } else {
            for (int i = 0; i < 5; i++) {
                if (info->haveItem_.getEquipItem(4, i)) {
                    n++;
                }
            }
            equip = info->haveItem_.getEquipItem(4, n - 1);
        }
        if (equip && n == 5) {
            status::g_Party.getHaveItemSack()->add(equip);
            for (int i = 0; i < count; i++) {
                int have = info->haveItem_.getItem(i);
                if (have == equip) {
                    data_020ef2f0.unk_40.unk_14 = have;
                    info->execThrow(i);
                    break;
                }
            }
        }
        if (info->haveItem_.getCount() == 12) {
            int last = info->haveItem_.getItem(11);
            status::g_Party.getHaveItemSack()->add(last);
            data_020ef2f0.unk_40.unk_14 = last;
            info->execThrow(11);
        }
        info->haveItem_.add(item);
        info->setEquipment(info->haveItem_.getCount() - 1);
    }
}

THUMB int cmd_dqv_0202fffc(int* param)
{
    data_020ef2f0.unk_40.unk_1c = param[0];
    return 1;
}

// DQV: the names of members 16 and 17 by data_020ef2f0.unk_40's unk_1c
THUMB int cmd_dqv_0203000c(int* param)
{
    const int size = 0x200;
    char name[size];
    for (int i = 0; i < size; i++) {
        name[i] = 0;
    }
    switch (data_020ef2f0.unk_40.unk_1c) {
    case 0:
        TextAPI::extractText(name, size, 0x50000000, 0x259);
        break;
    case 1:
        TextAPI::extractText(name, size, 0x50000000, 0x25a);
        break;
    case 2:
        TextAPI::extractText(name, size, 0x50000000, 0x25b);
        break;
    case 3:
        TextAPI::extractText(name, size, 0x50000000, 0x25c);
        break;
    case 4:
        TextAPI::extractText(name, size, 0x50000000, 0x25d);
        break;
    case 5:
        TextAPI::extractText(name, size, 0x50000000, 0x25e);
        break;
    case 6:
        TextAPI::extractText(name, size, 0x50000000, 0x25f);
        break;
    case 7:
        TextAPI::extractText(name, size, 0x50000000, 0x260);
        break;
    case 8:
        TextAPI::extractText(name, size, 0x50000000, 0x261);
        break;
    case 9:
        TextAPI::extractText(name, size, 0x50000000, 0x262);
        break;
    }
    int a = getMemberStoreBase(0x10);
    int b = getMemberStoreBase(0x11);
    g_MemberStore[a].setName(name);
    g_MemberStore[b].setName(name);
    return 1;
}

#pragma opt_propagation off
THUMB int cmd_dqv_02030158(int* param)
{
    if (g_GlobalDQ4.isPartId(6) == 1) {
        int pose = param[1];
        int member = param[0];
        unkfunc_dqv_ov005_02130e54()->partyDraw_.changeMemberSprite(member, pose);
    } else {
        int pose = param[1];
        int member = param[0];
        TownPlayerManager::getSingleton()->partyDraw_.changePose(member, pose);
    }
    return 1;
}
#pragma opt_propagation reset

THUMB int cmd_dqv_02030198(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[2];
    pos.vy.value = param[3];
    pos.vz.value = 0;
    switch (param[0]) {
    case 1:
        data_020d4718.unkfunc_dqv_0203262c(0, param[1] == 0);
        data_020d4608[0] = pos;
        break;
    case 2:
        data_020d4718.unkfunc_dqv_0203262c(1, param[1] == 0);
        data_020d4608[1] = pos;
        break;
    case 3:
        data_020d4718.unkfunc_dqv_0203262c(3, param[1] == 0);
        data_020d4620 = pos;
        break;
    }
    return 1;
}

THUMB int cmd_dqv_02030224(int* param)
{
    if (g_GlobalDQ4.isPartId(4)) {
        TownPlayerManager::getSingleton()->unkfunc_dqv_0201420c(param[0]);
        if (TownSystem::getSingleton()->eventCount_.unk0c_ != 0
            && param[0] == TownPlayerManager::getSingleton()->searchMapUid_) {
            cmn::PartyTalk::getSingleton()->resetPartyTalk();
            return 1;
        }
        return 0;
    }
    unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_0201420c(param[0]);
    if (FieldSystem::getSingleton()->part9_.unk_08 != 0
        && param[0] == unkfunc_dqv_ov005_02130e54()->unk_1000) {
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_020302ac(int* param)
{
    status::HaveItem* items;
    status::g_Party.setAllPlayerMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index == -1) {
        unsigned int member = param[0];
        if (member > 0xf) {
            member = getMemberStoreBase(member);
        }
        items = &g_MemberStore[member].haveItem_;
    } else {
        items = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveItem_;
    }
    while (items->getCount() > 0) {
        status::g_Party.getHaveItemSack()->add(items->getItem(0));
        items->del(0);
    }
    return 1;
}

THUMB int cmd_dqv_02030330(int* param)
{
    if ((unsigned int)param[0] > 0xf) {
        setMemberStoreInUse(getMemberStoreBase(param[0]), 1);
    } else {
        setMemberStoreAtLuida(param[0], 1);
    }
    return 1;
}

THUMB int cmd_dqv_02030350(int* param)
{
    if (param[0] == func_0206c904(g_MemberStore[1].name_)) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0203036c(int* param)
{
    if (g_GlobalDQ4.isPartId(4)) {
        if (param[0] == 1) {
            TownPlayerManager::getSingleton()->unkVirtual_14();
            TownPlayerManager::getSingleton()->unkVirtual_18();
        } else {
            TownPlayerManager::getSingleton()->unkVirtual_28();
        }
    } else {
        if (param[0] == 1) {
            unkfunc_dqv_ov005_02130e54()->unkVirtual_14();
        } else {
            unkfunc_dqv_ov005_02130e54()->unkVirtual_28();
        }
    }
    return 1;
}

THUMB int cmd_dqv_020303e0(int* param)
{
    if (g_GlobalDQ4.isPartId(4)) {
        if (param[0] == 0) {
            TownPlayerManager::getSingleton()->unkVirtual_24();
        } else {
            dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
            TownPlayerManager::getSingleton()->setPartyToFirst(pos);
            TownPlayerManager::getSingleton()->unkVirtual_14();
            TownPlayerManager::getSingleton()->unkVirtual_18();
        }
    } else {
        if (param[0] == 0) {
            unkfunc_dqv_ov005_02130e54()->unkVirtual_24();
        } else {
            dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
            unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
            unkfunc_dqv_ov005_02130e54()->unkVirtual_14();
        }
    }
    return 1;
}

THUMB int cmd_dqv_020304b0(int* param)
{
    if (g_GlobalDQ4.isPartId(4)) {
        TownPlayerManager::getSingleton()->unkVirtual_14();
        TownPlayerManager::getSingleton()->unkVirtual_18();
    } else {
        unkfunc_dqv_ov005_02130e54()->unkVirtual_14();
    }
    return 1;
}

THUMB int cmd_dqv_020304e8(int* param)
{
    status::g_Party.setDisplayMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index != -1) {
        if (g_GlobalDQ4.isPartId(4)) {
            short dir = cmn::CommonCalculate::getIdxByParam(param[1]);
            TownPlayerManager::getSingleton()->party_.s_member[index].unk_24 |= 1;
            TownPlayerManager::getSingleton()->party_.setMemberDirIdx(index, dir);
        } else {
            short dir = FieldActionCalculate::getIdxByParam4(param[1]);
            unkfunc_dqv_ov005_02130e54()->party_.s_member[index].unk_24 |= 1;
            unkfunc_dqv_ov005_02130e54()->party_.setMemberDirIdx(index, dir);
        }
    }
    return 1;
}

THUMB int cmd_dqv_02030598(int* param)
{
    status::g_Party.setDisplayMode();
    int index = status::g_Party.getSortIndex(param[0]);
    if (index != -1) {
        if (g_GlobalDQ4.isPartId(4)) {
            TownPlayerManager::getSingleton()->party_.s_member[index].unk_24 &= ~1;
        } else {
            unkfunc_dqv_ov005_02130e54()->party_.s_member[index].unk_24 &= ~1;
        }
    }
    return 1;
}

THUMB int cmd_dqv_020305fc(int* param)
{
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param[1], param[2], param[3]);
    short dir = cmn::CommonCalculate::getIdxByParam(param[4]);
    data_020a10f8.setExtraLinkTown(param[0], &pos, dir);
    ScriptSystem::getSingleton()->executeEnable_ = 0;
    if (g_GlobalDQ4.isPartId(4)) {
        TownCharacterBase::allEventLock_ = 0;
        BillboardCharacter::setAllCharaAnim(1);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        TownPlayerManager::getSingleton()->partyDraw_.setAnimation(2);
        if (param[5] == 1) {
            TownPlayerManager::getSingleton()->unk_3ef0 = 1;
        }
    } else if (param[5] == 1) {
        FieldSystem::getSingleton()->exitSound_ = 1;
    }
    return 1;
}

THUMB int cmd_dqv_0203069c(int* param)
{
    data_020a10f8.setExtraExitTown(param[0], param[1]);
    ScriptSystem::getSingleton()->executeEnable_ = 0;
    if (g_GlobalDQ4.isPartId(4)) {
        TownCharacterBase::allEventLock_ = 0;
        BillboardCharacter::setAllCharaAnim(1);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        TownPlayerManager::getSingleton()->partyDraw_.setAnimation(2);
        if (param[2] == 1) {
            TownPlayerManager::getSingleton()->unk_3ef0 = 1;
        }
    } else if (param[2] == 1) {
        FieldSystem::getSingleton()->exitSound_ = 1;
    }
    return 1;
}

THUMB int cmd_dqv_02030720(int* param)
{
    int type;
    if (param[1] == 0) {
        type = 4;
    } else {
        type = 0;
    }
    if (g_GlobalDQ4.isPartId(6)) {
        data_020a10f8.setLinkData(param[0], -1, type, 0, 0);
    }
    if (g_GlobalDQ4.isPartId(4)) {
        data_020a10f8.setLinkData(param[0], -1, type, data_0209d6cc.mapNo_, 0);
    }
    return 1;
}

THUMB int cmd_dqv_02030784(int* param)
{
    data_020a10f8.setLinkData(param[2], param[1], 1, data_0209d6cc.mapNo_, param[0]);
    return 1;
}

THUMB int cmd_dqv_020307b0(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz = 0L;
    data_020a10f8.setExtraExitField(param[0], &pos);
    if (g_GlobalDQ4.isPartId(4)) {
        TownCharacterBase::allEventLock_ = 0;
        BillboardCharacter::setAllCharaAnim(1);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        TownPlayerManager::getSingleton()->partyDraw_.setAnimation(2);
        if (param[3] == 1) {
            TownPlayerManager::getSingleton()->unk_3ef0 = 1;
        }
    } else if (param[3] == 1) {
        FieldSystem::getSingleton()->exitSound_ = 1;
    }
    return 1;
}

THUMB int cmd_is_doorway(int* param)
{
    int doorway = StageLink::getTownExitIndex();
    if (doorway == param[0]) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_02030858(int* param)
{
    dss::Fix32Vector3 offset;
    offset.set(param[1], param[2], 0);
    data_020a10f8.setLinkDataOffset(param[4], param[0], 2, data_0209d6cc.mapNo_, 0, offset);
    return 1;
}

THUMB int cmd_dqv_02030898(int* param)
{
    data_020a10f8.setLinkData(param[2], param[1], 3, 0, param[0]);
    return 1;
}

THUMB int cmd_dqv_020308bc(int* param)
{
    fld::FieldStage::getSingleton()->eraseSymbol(param[0]);
    return 1;
}

THUMB int cmd_field_symbol_disp(int* param)
{
    fld::FieldStage::getSingleton()->setDispSymbol(param[0], param[1]);
    return 1;
}

THUMB int cmd_dqv_020308e8(int* param)
{
    int a = param[0];
    unkfunc_dqv_02043afc()->unk08_ = a;
    dss::Fix32Vector3 pos;
    pos.set(param[1], param[2], param[3]);
    unkfunc_dqv_02043afc()->unk0c_ = pos;
    int b = param[4];
    unkfunc_dqv_02043afc()->unk04_ = b;
    data_0209d6cc.startEndingPetals();
    return 1;
}
