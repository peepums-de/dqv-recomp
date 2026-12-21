// Dragon Quest V: not in DQIV. Four of the world map's triggers (Thumb, ov005; part 1
// checks them each frame): a field menu request, A (search or talk: the player
// manager or the move type's action), g_cmnPartyInfo's request 7 and the
// leader's status messages. check says whether the event happens now, start
// opens what it leads to, isEnd tells the list when the next may run.
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "ov005/fld/FieldAction.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSymbolManager.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "ov016/TownMenuMapCaption/TownMenuMapCaption.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MenuControl.hpp"
#include "main/window/MessageControl.hpp"
#include "main/window/NormalControl.hpp"
#include "nitro/pad.h"

THUMB DqvFieldTrigger0212a654::DqvFieldTrigger0212a654()
{
    count_ = 0;
}

THUMB int DqvFieldTrigger0212a654::check()
{
    if (data_020ef2f0.unk_18 == 0) {
        return 0;
    }
    switch (data_020ef2f0.unk_18) {
    case 3:
        data_020d9af0.menuType_ = 0x1d;
        data_020d9af0.state_ = 7;
        break;
    case 2:
        if (count_ == 0) {
            cmn::GameManager::getSingleton()->playerManager_->setLock(1);
            cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(0);
            count_++;
        } else if (count_ > 30) {
            data_020d9af0.menuType_ = 0;
            data_020d9af0.state_ = 7;
        } else {
            count_++;
        }
        break;
    case 5:
        data_020d9af0.menuType_ = 0x1a;
        data_020d9af0.state_ = 7;
        break;
    case 13:
        if (count_ == 0) {
            cmn::GameManager::getSingleton()->playerManager_->setLock(1);
            cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(0);
            count_++;
        }
        if (g_SpriteFade.count_ == g_SpriteFade.frames_) {
            data_020d9af0.menuType_ = 1;
            data_020d9af0.state_ = 7;
        }
        break;
    }
    return 1;
}

THUMB void DqvFieldTrigger0212a654::start()
{
    unkfunc_dqv_0204441c();
}

THUMB int DqvFieldTrigger0212a654::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212a73c::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_A) {
        found_ = 0;
        if (unkfunc_dqv_ov005_02130e54()->unkVirtual_40() == 1) {
            found_ = 1;
            FieldSystem::getSingleton()->part9_.unk_08 = 1;
            return 1;
        }
        if (unkfunc_dqv_ov005_02130e54()->getAction()->unkvirt_14() == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212a73c::isEnd()
{
    return 1;
}

THUMB void DqvFieldTrigger0212a73c::start()
{
    if (found_ == 1) {
        unkfunc_dqv_0204454c();
    } else {
        unkfunc_dqv_02044508();
    }
}

THUMB int DqvFieldTrigger0212a7b8::check()
{
    if (g_cmnPartyInfo.unk_a0 == 7) {
        found_ = 0;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        if (unkfunc_dqv_ov005_02130e54()->unkVirtual_40() == 1) {
            found_ = 1;
            FieldSystem::getSingleton()->part9_.unk_08 = 1;
            return 1;
        }
        if (unkfunc_dqv_ov005_02130e54()->getAction()->unkvirt_14() != 1) {
            ui_MsgSndSet(0x30);
            if (unkfunc_dqv_ov005_02130e54()->player_.getMoveType() == 1) {
                FieldWindowSystem::getSingleton()->openCommonMessage();
                FieldWindowSystem::getSingleton()->addCommonMessage(0xc44ab);
                FieldWindowSystem::getSingleton()->addCommonMessage(0xc44b3);
            } else {
                FieldWindowSystem::getSingleton()->openCommonMessage();
                FieldWindowSystem::getSingleton()->addCommonMessage(0xc44a2);
                FieldWindowSystem::getSingleton()->addCommonMessage(0xc44b1);
            }
        }
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212a7b8::isEnd()
{
    return 1;
}

THUMB void DqvFieldTrigger0212a7b8::start()
{
    if (found_ == 1) {
        unkfunc_dqv_0204443c();
    } else {
        unkfunc_dqv_02044430();
    }
}

THUMB int DqvFieldTrigger0212a894::check()
{
    status::g_Party.setBattleMode();
    status::PlayerStatus* player = status::g_Party.getPlayerStatus(0);
    int message;
    status::StatusChange& change = player->haveStatusInfo_.statusChange_;
    if (change.getExecMessage1(status::StatusChange::StatusUnk2B)) {
        message = 0;
        int action = change.getActionIndex(status::StatusChange::StatusUnk2B);
        switch (action) {
        case 0x13a:
            TextAPI::setMACRO0(10, 0x40000000, 0xa3);
            message = change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2B);
            break;
        case 0x83:
            message = change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2B);
            break;
        }
        ui_MsgSndSet(0x30);
        FieldWindowSystem::getSingleton()->openMessage(message, 1);
        change.unkfunc_dqv_02012c60(status::StatusChange::StatusUnk2B);
    }
    if (change.getExecMessage1(status::StatusChange::StatusUnk2C)) {
        message = change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2C);
        ui_MsgSndSet(0x30);
        FieldWindowSystem::getSingleton()->openMessage(message, 1);
        change.unkfunc_dqv_02012c60(status::StatusChange::StatusUnk2C);
    }
    if (change.getExecMessage1(status::StatusChange::StatusUnk2F)) {
        int action = change.getActionIndex(status::StatusChange::StatusUnk2F);
        switch (action) {
        case 0x14c:
            TextAPI::setMACRO0(10, 0x40000000, 0xb5);
            change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2F);
            break;
        case 0x141:
            TextAPI::setMACRO0(10, 0x40000000, 0xaa);
            change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2F);
            break;
        }
        message = change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2F);
        ui_MsgSndSet(0x30);
        FieldWindowSystem::getSingleton()->openMessage(message, 1);
        change.unkfunc_dqv_02012c60(status::StatusChange::StatusUnk2F);
    }
    return 0;
}

THUMB int DqvFieldTrigger0212a894::isEnd()
{
    return 1;
}

THUMB void DqvFieldTrigger0212a894::start()
{
    unkfunc_dqv_020444dc();
}
