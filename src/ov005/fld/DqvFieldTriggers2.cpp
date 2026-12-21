// Dragon Quest V: not in DQIV. Eight of the world map's triggers (Thumb, ov005):
// part 9's, a screen change, X (the field menu), a message, data_020ef2f0's, a
// part change, B (the menu) and the player's move requests.
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "ov005/fld/FieldAction.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSymbolManager.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "ov016/TownMenuMapCaption/TownMenuMapCaption.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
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
#include "main/window/ShopMenuControl.hpp"

THUMB int DqvFieldTrigger0212accc::check()
{
    return FieldSystem::getSingleton()->part9_.isLocked();
}

THUMB void DqvFieldTrigger0212accc::start()
{
    unkfunc_dqv_02044484();
}

THUMB int DqvFieldTrigger0212accc::isEnd()
{
    return 1;
}

THUMB int DqvFieldTrigger0212acec::check()
{
    if (data_020d9af0.state_ == 7) {
        data_020d9af0.setup();
        return 1;
    }
    return 0;
}

THUMB void DqvFieldTrigger0212acec::start()
{
    unkfunc_dqv_02044450();
}

THUMB int DqvFieldTrigger0212acec::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212ad24::check()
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

THUMB void DqvFieldTrigger0212ad24::start()
{
    unkfunc_dqv_020444f4();
}

THUMB int DqvFieldTrigger0212ad24::isEnd()
{
    if (window::g_MenuControl.state_ == 7) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212ad78::check()
{
    if (FieldWindowSystem::getSingleton()->message_enable_) {
        window::g_MessageControl.unkfunc_dqv_0201918c();
        FieldWindowSystem::getSingleton()->message_enable_ = 0;
        return 1;
    }
    return 0;
}

THUMB void DqvFieldTrigger0212ad78::start()
{
    unkfunc_dqv_020443f4();
}

THUMB int DqvFieldTrigger0212ad78::isEnd()
{
    if (window::g_MessageControl.state_ == window::MessageControl::CLOSED) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212adbc::check()
{
    data_020ef2f0.unkfunc_dqv_0203f1a0();
    return 1;
}

THUMB void DqvFieldTrigger0212adbc::start()
{
    unkfunc_dqv_02044520();
}

THUMB int DqvFieldTrigger0212adbc::isEnd()
{
    return 1;
}

THUMB int DqvFieldTrigger0212add8::check()
{
    return data_0209d6cc.partChangeFlag_;
}

THUMB void DqvFieldTrigger0212add8::start()
{
    unkfunc_dqv_020443c0();
}

THUMB int DqvFieldTrigger0212add8::isEnd()
{
    return 1;
}

THUMB int DqvFieldTrigger0212adf0::check()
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

THUMB void DqvFieldTrigger0212adf0::start()
{
    unkfunc_dqv_02044514();
}

THUMB int DqvFieldTrigger0212adf0::isEnd()
{
    return 1;
}

THUMB int DqvFieldTrigger0212ae3c::check()
{
    int move = g_cmnPartyInfo.unk_a0;
    if (move != 0) {
        unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_02131e94(move);
        return 1;
    }
    unkfunc_dqv_ov005_02130e54()->player_.updateMoveType();
    unkfunc_dqv_ov005_02130e54()->execMapLink();
    return unkfunc_dqv_ov005_02130e54()->unk_101c;
}

THUMB void DqvFieldTrigger0212ae3c::start()
{
    unkfunc_dqv_02044464();
}

THUMB int DqvFieldTrigger0212ae3c::isEnd()
{
    return 1;
}
