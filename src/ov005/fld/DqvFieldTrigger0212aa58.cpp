// Dragon Quest V: not in DQIV. The world map's Y trigger (Thumb, ov005): the large
// map with ov019's caption, closed again by Y, B, A or X.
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

THUMB int DqvFieldTrigger0212aa58::check()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_Y) {
        if (!g_GlobalFade.isFadeEnd()) {
            return 0;
        }
        if (data_0209d6cc.getFieldType() != 0) {
            return 0;
        }
        FieldSystem::getSingleton()->part10_.open();
        data_ov019_02182f0c.unkfunc_02178aa8(1);
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger0212aa58::isEnd()
{
    if ((dss::g_Pad.edge() & PAD_BUTTON_Y)
     || (dss::g_Pad.edge() & PAD_BUTTON_B)
     || (dss::g_Pad.edge() & PAD_BUTTON_A)
     || (dss::g_Pad.edge() & PAD_BUTTON_X)) {
        if (FieldSystem::getSingleton()->part10_.isOpen()) {
            FieldSystem::getSingleton()->part10_.close();
            data_ov019_02182f0c.close();
        }
    }
    return FieldSystem::getSingleton()->part10_.isClose();
}

THUMB void DqvFieldTrigger0212aa58::start()
{
    unkfunc_dqv_020444b0();
}
