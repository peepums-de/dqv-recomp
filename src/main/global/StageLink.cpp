// Dragon Quest V: from DQIV-DECOMP's src/main/global/StageLink.cpp, changed to DQV's
// (maps by number, 999 the world; DQV's MapLink)
#include "main/global/StageLink.hpp"
#include "main/fld/MapLink.hpp"

#define MAPNO_WORLD 999

static MapLink g_mapLink_;
int StageLink::townExitIndex_ = -1;
int StageLink::fieldSymbolIndex_ = -1;
DataObject StageLink::mapLinkData_;

THUMB void StageLink::initialize()
{
    mapLinkData_.setup("data/map/map_link.bin", 1, 0);
    func_02061a8c(&g_mapLink_, (const Chunk*)mapLinkData_.getAddr());
}

// DQV: the linked map's number (DQIV: its name); TownPlayerManager compares it
// with 999 and starts the town by it
THUMB int StageLink::getName(int mapNo, int index)
{
    if (mapNo == MAPNO_WORLD) {
        return func_02061b08(&g_mapLink_, mapNo, index | 0x70000);
    }
    return func_02061b08(&g_mapLink_, mapNo, index);
}

THUMB int StageLink::getSymbolIndex()
{
    return g_mapLink_.exitId;
}

THUMB void StageLink::setTownExitIndex(int index)
{
    townExitIndex_ = index;
}

THUMB void StageLink::resetTownExitIndex()
{
    townExitIndex_ = -1;
}

THUMB int StageLink::getTownExitIndex()
{
    return townExitIndex_;
}

THUMB void StageLink::setFieldSymbolIndex(int index)
{
    fieldSymbolIndex_ = index;
}

THUMB int StageLink::getFieldSymbolIndex()
{
    return fieldSymbolIndex_;
}
