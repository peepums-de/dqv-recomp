// Dragon Quest V: not in DQIV. Five of the world map's parts (Thumb, ov005): the
// screen change (data_020d9af0), the menus, the messages, the player manager and
// the stage with its symbols.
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

THUMB DqvFieldPart0212ab30::DqvFieldPart0212ab30()
{
}

THUMB DqvFieldPart0212ab30::~DqvFieldPart0212ab30()
{
}

THUMB void DqvFieldPart0212ab30::initialize()
{
}

THUMB void DqvFieldPart0212ab30::terminate()
{
}

THUMB void DqvFieldPart0212ab30::execute()
{
    data_020d9af0.execute();
}

THUMB void DqvFieldPart0212ab30::draw()
{
}

THUMB DqvFieldPart0212ab6c::DqvFieldPart0212ab6c()
{
}

THUMB DqvFieldPart0212ab6c::~DqvFieldPart0212ab6c()
{
}

THUMB void DqvFieldPart0212ab6c::initialize()
{
}

THUMB void DqvFieldPart0212ab6c::terminate()
{
}

THUMB void DqvFieldPart0212ab6c::execute()
{
    window::g_MenuControl.execute();
}

THUMB void DqvFieldPart0212ab6c::draw()
{
}

THUMB DqvFieldPart0212aba8::DqvFieldPart0212aba8()
{
}

THUMB DqvFieldPart0212aba8::~DqvFieldPart0212aba8()
{
}

THUMB void DqvFieldPart0212aba8::initialize()
{
}

THUMB void DqvFieldPart0212aba8::terminate()
{
}

THUMB void DqvFieldPart0212aba8::execute()
{
    window::g_MessageControl.execute();
}

THUMB void DqvFieldPart0212aba8::draw()
{
}

THUMB DqvFieldPart0212abe4::DqvFieldPart0212abe4()
{
}

THUMB DqvFieldPart0212abe4::~DqvFieldPart0212abe4()
{
}

THUMB void DqvFieldPart0212abe4::initialize()
{
    unkfunc_dqv_ov005_02130e54()->initialize();
    unkfunc_dqv_ov005_02130e54()->setup();
}

THUMB void DqvFieldPart0212abe4::terminate()
{
    unkfunc_dqv_ov005_02130e54()->terminate();
    unkfunc_dqv_ov005_02130e54()->cleanup();
}

THUMB void DqvFieldPart0212abe4::execute()
{
    window::g_NormalControl.execute();
    unkfunc_dqv_ov005_02130e54()->execute();
}

THUMB void DqvFieldPart0212abe4::draw()
{
    unkfunc_dqv_ov005_02130e54()->draw();
}

THUMB DqvFieldPart0212ac50::DqvFieldPart0212ac50()
{
}

THUMB DqvFieldPart0212ac50::~DqvFieldPart0212ac50()
{
}

THUMB void DqvFieldPart0212ac50::initialize()
{
    fld::FieldStage::getSingleton()->initialize();
    data_020a10f8.setup();
    fld::FieldStage::getSingleton()->ChangeTime(1);
    FieldSymbolManager::getSingleton()->initialize();
}

THUMB void DqvFieldPart0212ac50::terminate()
{
    FieldSymbolManager::getSingleton()->terminate();
    fld::FieldStage::getSingleton()->terminate();
}

THUMB void DqvFieldPart0212ac50::execute()
{
    fld::FieldStage::getSingleton()->execute();
}

THUMB void DqvFieldPart0212ac50::draw()
{
    fld::FieldStage::getSingleton()->draw();
    fld::FieldStage::getSingleton()->drawPlayer();
}
