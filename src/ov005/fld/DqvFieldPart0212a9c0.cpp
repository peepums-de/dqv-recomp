// Dragon Quest V: not in DQIV. The world map's part 10 (Thumb, ov005): the upper
// screen's maps (FieldImageMap, set up with FieldSystem's render).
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

THUMB DqvFieldPart0212a9c0::DqvFieldPart0212a9c0()
{
}

THUMB DqvFieldPart0212a9c0::~DqvFieldPart0212a9c0()
{
}

THUMB void DqvFieldPart0212a9c0::initialize()
{
    imageMap_.setup(&FieldSystem::getSingleton()->render_);
}

THUMB void DqvFieldPart0212a9c0::terminate()
{
    imageMap_.cleanup();
}

THUMB void DqvFieldPart0212a9c0::execute()
{
    imageMap_.execute();
}

THUMB void DqvFieldPart0212a9c0::draw()
{
    imageMap_.draw();
}

THUMB void DqvFieldPart0212a9c0::open()
{
    imageMap_.open();
}

THUMB void DqvFieldPart0212a9c0::close()
{
    imageMap_.close();
}

THUMB int DqvFieldPart0212a9c0::isOpen()
{
    return imageMap_.isOpen();
}

THUMB int DqvFieldPart0212a9c0::isClose()
{
    return imageMap_.isClose();
}
