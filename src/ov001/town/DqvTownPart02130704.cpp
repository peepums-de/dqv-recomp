// Dragon Quest V: not in DQIV. The town's part 1 (include/ov000/town/TownSystem.hpp):
// the trigger list, filled with the town's 29 triggers by priority and run each
// frame, and eight of the triggers (include/ov000/town/DqvTownTriggers.hpp). Starting,
// it lets parts 1, 3, 8, 10, 11, 13, 14, 16 and 17 run and holds 4-7, 12, 19 and 21
// (the triggers' events start them). The world map's part 1 is ov005's
// DqvFieldPart021347e4.
#pragma ipa file
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/part/DqvPartManager.hpp"
#include "main/window/MenuControl.hpp"
#include "main/window/MessageControl.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "nitro/pad.h"
#include "ov000/town/TownCharacterManager.hpp"


THUMB DqvTownPart02130704::DqvTownPart02130704()
{
}

THUMB DqvTownPart02130704::~DqvTownPart02130704()
{
}

THUMB void DqvTownPart02130704::initialize()
{
    list_.clear();
    list_.set(&screenEffect_, 1);
    list_.set(&message_, 4);
    list_.set(&buttonX_, 0x1b);
    list_.set(&buttonY_, 0x1c);
    list_.set(&fall_, 0x12);
    list_.set(&shopMenu_, 0xf);
    list_.set(&action_, 0x10);
    list_.set(&unk_130, 0x1e);
    list_.set(&encount_, 0x17);
    list_.set(&shopList_, 8);
    list_.set(&talk_, 0x18);
    list_.set(&search_, 0x19);
    list_.set(&partChange_, 0);
    list_.set(&start_, 0x14);
    list_.set(&request7_, 0xd);
    list_.set(&request6_, 0xc);
    list_.set(&eventLock_, 0x13);
    list_.set(&buttonB_, 0x1d);
    list_.set(&status_, 0x16);
    list_.set(&mapLink_, 0x11);
    list_.set(&fieldMenu_, 0xb);
    list_.set(&charaAnim_, 9);
    list_.set(&fall2_, 0x1a);
    list_.set(&menuClose_, 0xa);
    list_.set(&wipeOut_, 6);
    list_.set(&churchLoad_, 5);
    list_.set(&unk_1ac, 2);
    list_.set(&unk_1b0, 7);
    list_.set(&lock_, 0x15);
    list_.set(&soundStep_, 3);
    list_.current_ = 0x1e;
    DqvPartManager::getSingleton()->setExecEnable(3, 1);
    DqvPartManager::getSingleton()->setExecEnable(1, 1);
    DqvPartManager::getSingleton()->setExecEnable(6, 0);
    DqvPartManager::getSingleton()->setExecEnable(4, 0);
    DqvPartManager::getSingleton()->setExecEnable(5, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x15, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xc, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x11, 1);
    DqvPartManager::getSingleton()->setExecEnable(8, 1);
    DqvPartManager::getSingleton()->setExecEnable(0xa, 1);
    DqvPartManager::getSingleton()->setExecEnable(0xb, 1);
    DqvPartManager::getSingleton()->setExecEnable(0xe, 1);
    DqvPartManager::getSingleton()->setExecEnable(0xd, 1);
    DqvPartManager::getSingleton()->setExecEnable(0x10, 1);
    DqvPartManager::getSingleton()->setExecEnable(0x15, 0);
    DqvPartManager::getSingleton()->setExecEnable(7, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x13, 0);
}

THUMB void DqvTownPart02130704::terminate()
{
}

THUMB void DqvTownPart02130704::execute()
{
    list_.execute();
}

THUMB void DqvTownPart02130704::draw()
{
}

THUMB int DqvTownTrigger02130d24::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_X) {
        if (!g_GlobalFade.isFadeEnd()) {
            return 0;
        }
        window::g_MenuControl.unkfunc_dqv_02018f60();
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130d24::isEnd()
{
    if (window::g_MenuControl.state_ == 7) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02130d24::start()
{
    unkfunc_dqv_020446f0();
}

THUMB int DqvTownTrigger02130d78::check()
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        window::g_MessageControl.unkfunc_dqv_0201918c();
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148e04(0);
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130d78::isEnd()
{
    if (window::g_MessageControl.state_ == window::MessageControl::CLOSED) {
        if (data_020d46f8[0] == 1) {
            switch (g_SpriteFade.state_) {
            case GlobalFade::FADE_NONE:
                g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
                break;
            case GlobalFade::FADE_IN_BLACK:
                g_SpriteFade.state_ = GlobalFade::FADE_OUT_WHITE;
                break;
            default:
                g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
                break;
            }
            g_SpriteFade.count_ = 0;
            g_SpriteFade.frames_ = 30;
            g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
            data_020d46f8[0] = 0;
            SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
        }
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02130d78::start()
{
    unkfunc_dqv_0204463c();
}

THUMB int DqvTownTrigger02130e14::check()
{
    if (data_020d9af0.state_ == 7) {
        data_020d9af0.setup();
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130e14::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02130e14::start()
{
    unkfunc_dqv_020446d0();
}

THUMB int DqvTownTrigger02130e4c::check()
{
    if (TownPlayerManager::getSingleton()->isLock() == 1) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130e4c::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02130e4c::start()
{
    unkfunc_dqv_02044a90();
}

THUMB int DqvTownTrigger02130e70::check()
{
    return unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c584();
}

THUMB int DqvTownTrigger02130e70::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02130e70::start()
{
    unkfunc_dqv_02044730();
}

THUMB int DqvTownTrigger02130e88::check()
{
    return unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c5a4();
}

THUMB int DqvTownTrigger02130e88::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02130e88::start()
{
    unkfunc_dqv_02044a34();
}

THUMB int DqvTownTrigger02130ea0::check()
{
    int action = g_cmnPartyInfo.unk_a0;
    if (action != 0) {
        TownPlayerManager::getSingleton()->checkMenuAction(action);
        return 1;
    }
    if (data_0209d6cc.mapType_ == 0x33 && DqvTownUnk02152b9c::getSingleton()->unk_28c.unkfunc_dqv_0212d9ec() == 1) {
        return 1;
    }
    if (data_0209d6cc.mapNo_ == 0x16c) {
        if (DqvTownUnk02152b9c::getSingleton()->unk_270.isActive() == 1) {
            return 1;
        }
        if (DqvTownUnk02152b9c::getSingleton()->unk_270.checkPush()) {
            TownPlayerManager::getSingleton()->setLock(1);
            return 1;
        }
    }
    TownPlayerManager::getSingleton()->unkfunc_dqv_0213d0e8();
    TownPlayerManager::getSingleton()->execMapLink();
    if (TownPlayerManager::getSingleton()->remoteFlag_ == 1) {
        return 1;
    }
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02130ea0::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02130ea0::start()
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        unkfunc_dqv_0204463c();
    } else {
        unkfunc_dqv_02044770();
    }
}

THUMB int DqvTownTrigger02130f78::check()
{
    data_020ef2f0.unkfunc_dqv_0203f1a0();
    return 1;
}

THUMB int DqvTownTrigger02130f78::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02130f78::start()
{
    unkfunc_dqv_020447b0();
}
