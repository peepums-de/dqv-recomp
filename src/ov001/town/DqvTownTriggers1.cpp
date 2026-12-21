// Dragon Quest V: not in DQIV. Thirteen of the town's triggers (part 1's list
// checks them each frame; include/ov000/town/DqvTownTriggers.hpp): the field menu
// requests, a map change, event-locked characters, the town map and shop list (Y),
// g_cmnPartyInfo's requests 6 and 7, a part change, the first frames, B (the
// menu), the leader's status messages, A (search, talk). The world map has the
// same in ov005's DqvFieldTriggers1.cpp. check says whether the event happens
// now, start opens what it leads to, isEnd tells the list when the next may run.
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/part/DqvPartManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MapControl.hpp"
#include "main/window/MenuControl.hpp"
#include "main/window/MessageControl.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "nitro/pad.h"

THUMB DqvTownTrigger0212fdcc::DqvTownTrigger0212fdcc()
{
    count_ = 0;
    opened_ = 1;
    partOn_ = 0;
}

THUMB int DqvTownTrigger0212fdcc::check()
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
        opened_ = 0;
        if (count_ > 30) {
            opened_ = 1;
            partOn_ = 0;
            data_020d9af0.menuType_ = 0;
            data_020d9af0.state_ = 7;
            count_ = 0;
            break;
        }
        if (count_ == 0) {
            partOn_ = 1;
        }
        count_++;
        return 1;
    case 5:
        data_020d9af0.menuType_ = 0x1a;
        data_020d9af0.state_ = 7;
        break;
    case 9:
        opened_ = 0;
        if (count_ > 30) {
            opened_ = 1;
            data_020d9af0.menuType_ = 0x26;
            data_020d9af0.state_ = 7;
            break;
        }
        count_++;
        return 1;
    case 10:
        opened_ = 0;
        if (count_ > 30) {
            opened_ = 1;
            data_020d9af0.menuType_ = 0x28;
            data_020d9af0.state_ = 7;
            break;
        }
        count_++;
        return 1;
    case 6:
        data_020d9af0.menuType_ = 0x17;
        data_020d9af0.state_ = 7;
        break;
    case 7:
        data_020d9af0.menuType_ = 0x15;
        data_020d9af0.state_ = 7;
        break;
    case 8:
        data_020d9af0.menuType_ = 0x16;
        data_020d9af0.state_ = 7;
        break;
    case 11:
        data_020d9af0.menuType_ = 0x13;
        data_020d9af0.state_ = 7;
        break;
    case 12:
        data_020d9af0.menuType_ = 0x11;
        data_020d9af0.state_ = 7;
        break;
    case 13:
        if (count_ == 0) {
            cmn::GameManager::getSingleton()->playerManager_->setLock(1);
            cmn::GameManager::getSingleton()->playerManager_->charaColl_ = 0;
            BillboardCharacter::setAllCharaAnim(0);
            count_++;
            opened_ = 0;
            return 1;
        }
        if (g_SpriteFade.count_ == g_SpriteFade.frames_) {
            opened_ = 1;
            data_020d9af0.menuType_ = 1;
            data_020d9af0.state_ = 7;
            break;
        }
        return 1;
    }
    data_020ef2f0.unk_18 = 1;
    data_020d9af0.setup();
    return 1;
}

THUMB void DqvTownTrigger0212fdcc::start()
{
    unkfunc_dqv_020449d4();
    if (opened_ == 0) {
        DqvPartManager::getSingleton()->setExecEnable(5, 0);
    }
    if (partOn_ == 1) {
        DqvPartManager::getSingleton()->setExecEnable(0xb, 1);
    } else {
        DqvPartManager::getSingleton()->setExecEnable(0xb, 0);
    }
}

THUMB int DqvTownTrigger0212fdcc::isEnd()
{
    if (opened_ == 0) {
        return 1;
    }
    if (data_020d9af0.state_ == 8) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger0212ff94::check()
{
    if (TownPlayerManager::getSingleton()->mapLinkStarted_) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0212ff94::start()
{
    unkfunc_dqv_020449c0();
}

ARM int DqvTownTrigger0212ff94::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger0212ffc0::check()
{
    return TownSystem::getSingleton()->eventCount_.isActive();
}

THUMB void DqvTownTrigger0212ffc0::start()
{
    unkfunc_dqv_0204493c();
}

THUMB int DqvTownTrigger0212ffc0::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger0212ffe0::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_Y) {
        if (!g_Stage.isMapIcon()) {
            return 0;
        }
        if (!g_GlobalFade.isFadeEnd()) {
            return 0;
        }
        data_020dc02c.setup();
        closing_ = 0;
        count_ = 0;
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger0212ffe0::isEnd()
{
    if (++count_ < 30) {
        return 0;
    }
    if (closing_ == 0) {
        if (dss::g_Pad.edge() & PAD_BUTTON_Y) {
            data_020dc02c.closeMap();
            data_020dc048.unk_08 = 1;
            closing_ = 1;
        } else if ((dss::g_Pad.edge() & PAD_BUTTON_A) || (dss::g_Pad.edge() & PAD_BUTTON_B)) {
            data_020dc02c.closeMap();
            closing_ = 1;
        }
    }
    if (data_020dc02c.isClosed() == 1) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0212ffe0::start()
{
    unkfunc_dqv_02044710();
}

THUMB int DqvTownTrigger021300b4::check()
{
    if (g_cmnPartyInfo.unk_a0 == 6) {
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger021300b4::start()
{
    unkfunc_dqv_02044880();
}

THUMB int DqvTownTrigger021300b4::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger021300e4::check()
{
    return data_0209d6cc.partChangeFlag_;
}

THUMB void DqvTownTrigger021300e4::start()
{
    DqvPartManager::getSingleton()->setExecEnable(1, 1);
    DqvPartManager::getSingleton()->setExecEnable(6, 0);
    DqvPartManager::getSingleton()->setExecEnable(4, 0);
    DqvPartManager::getSingleton()->setExecEnable(5, 0);
    DqvPartManager::getSingleton()->setExecEnable(7, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x15, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xc, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x11, 1);
    DqvPartManager::getSingleton()->setExecEnable(8, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xa, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xb, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xe, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xd, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x10, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x13, 0);
    DqvPartManager::getSingleton()->setExecEnable(3, 1);
    if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_FALL) {
        unkfunc_dqv_020445d0();
    } else {
        unkfunc_dqv_020445b0();
    }
}

THUMB int DqvTownTrigger021300e4::isEnd()
{
    return 1;
}

THUMB DqvTownTrigger021301f0::DqvTownTrigger021301f0()
{
    count_ = 0xf;
    active_ = 1;
}

THUMB int DqvTownTrigger021301f0::check()
{
    return active_;
}

THUMB void DqvTownTrigger021301f0::start()
{
    unkfunc_dqv_02044838();
}

THUMB int DqvTownTrigger021301f0::isEnd()
{
    if (--count_ == 0) {
        active_ = 0;
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130210::check()
{
    if (g_cmnPartyInfo.unk_a0 == 7) {
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        script_ = 0;
        found_ = 0;
        link_ = 0;
        if (TownPlayerManager::getSingleton()->unkVirtual_40() == 1) {
            script_ = 1;
            TownSystem::getSingleton()->eventCount_.unk0c_ = 1;
            return 1;
        }
        if (TownPlayerManager::getSingleton()->unkfunc_dqv_0213e81c(1) == 1) {
            found_ = 1;
            return 1;
        }
        if (TownPlayerManager::getSingleton()->unkfunc_dqv_0213e93c()) {
            TownWindowSystem::getSingleton()->openCommonMessage();
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44a8);
            link_ = 1;
            return 1;
        }
        if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_SHIP
            || TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_IKADA) {
            TownWindowSystem::getSingleton()->openCommonMessage();
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44ab);
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44b3);
        } else {
            TownWindowSystem::getSingleton()->openCommonMessage();
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44a2);
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44b1);
        }
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02130210::start()
{
    if (found_ == 1) {
        unkfunc_dqv_020448b4();
    } else if (script_ == 1) {
        unkfunc_dqv_020448f4();
    } else {
        unkfunc_dqv_020448a0();
    }
}

THUMB int DqvTownTrigger02130210::isEnd()
{
    if (link_ == 1) {
        return 1;
    }
    if (script_ == 0 && found_ == 0) {
        return 1;
    }
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        window::g_MessageControl.unkfunc_dqv_0201918c();
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148e04(0);
    }
    if (!TownFurnitureManager::getSingleton()->unkfunc_dqv_02147770() && window::g_MessageControl.state_ == 2) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130378::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_B) {
        if (!g_GlobalFade.isFadeEnd()) {
            return 0;
        }
        window::MenuControl::menu_ = 4;
        data_020ef2f0.unk_18 = 4;
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02130378::start()
{
    unkfunc_dqv_02044998();
}

THUMB int DqvTownTrigger02130378::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger021303c4::check()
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
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(message, 1);
        change.unkfunc_dqv_02012c60(status::StatusChange::StatusUnk2B);
    }
    if (change.getExecMessage1(status::StatusChange::StatusUnk2C)) {
        message = change.unkfunc_dqv_020130b4(status::StatusChange::StatusUnk2C);
        ui_MsgSndSet(0x30);
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(message, 1);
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
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(message, 1);
        change.unkfunc_dqv_02012c60(status::StatusChange::StatusUnk2F);
    }
    return 0;
}

THUMB int DqvTownTrigger021303c4::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger021303c4::start()
{
    unkfunc_dqv_020449ac();
}

THUMB int DqvTownTrigger021304f0::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_A) {
        found_ = 0;
        link_ = 0;
        script_ = 0;
        if (TownPlayerManager::getSingleton()->unkVirtual_40() == 1) {
            TownSystem::getSingleton()->eventCount_.unk0c_ = 1;
            script_ = 1;
            return 1;
        }
        if (TownPlayerManager::getSingleton()->unkfunc_dqv_0213e81c(0) == 1) {
            found_ = 1;
            return 1;
        }
        if (TownPlayerManager::getSingleton()->unkfunc_dqv_0213e93c()) {
            TownWindowSystem::getSingleton()->openCommonMessage();
            TownWindowSystem::getSingleton()->addCommonMessage(0xc44a8);
            link_ = 1;
            return 1;
        }
    }
    return 0;
}

THUMB void DqvTownTrigger021304f0::start()
{
    if (found_ == 1) {
        unkfunc_dqv_020448b4();
    } else if (script_ == 1) {
        unkfunc_dqv_020448f4();
    } else {
        unkfunc_dqv_020448a0();
    }
}

THUMB int DqvTownTrigger021304f0::isEnd()
{
    if (link_ == 1) {
        return 1;
    }
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        window::g_MessageControl.unkfunc_dqv_0201918c();
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148e04(0);
    }
    if (!TownFurnitureManager::getSingleton()->unkfunc_dqv_02147770() && window::g_MessageControl.state_ == 2) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger021305d4::check()
{
    if ((dss::g_Pad.edge() & PAD_BUTTON_A) && TownPlayerManager::getSingleton()->unkfunc_dqv_0213e9e8() == 1) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger021305d4::start()
{
    unkfunc_dqv_02044818();
}

ARM int DqvTownTrigger021305d4::isEnd()
{
    return 1;
}

THUMB int DqvTownTrigger0213060c::check()
{
    if (data_020dc048.unk_08 == 1) {
        if (!g_Stage.isShopIcon()) {
            data_020dc048.unk_08 = 0;
            return 0;
        }
        if (g_Stage.unk_dqv_a4 == -1) {
            data_020dc048.unk_08 = 0;
            return 0;
        }
        if (g_Stage.unkfunc_dqv_02039470() == 1) {
            data_020dc048.unk_08 = 0;
            return 0;
        }
        data_020dc048.setup();
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger0213060c::isEnd()
{
    if (!data_020dc02c.isClosed()) {
        return 0;
    }
    if (data_020dc048.state_ == 6) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0213060c::start()
{
    unkfunc_dqv_020446b0();
}
