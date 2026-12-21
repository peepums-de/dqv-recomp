// Dragon Quest V: from DQIV-DECOMP's src/main/window/WorldMapBase.cpp, changed to DQV's
#include "main/window/WorldMapBase.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/HaveEquipment.hpp"

THUMB window::WorldMapBase::WorldMapBase()
{
}

THUMB window::WorldMapBase::~WorldMapBase()
{
}

THUMB void window::WorldMapBase::drawSymbols(int world)
{
    for (unsigned int i = 0; i < FieldSymbolData::s_table.count_; i++) {
        if (world == FieldSymbolData::get(i)->getWorld()) {
            if (FieldSymbolData::get(i)->getSymbol() != 0 && data_020d4478.getSymbolFlag(i)) {
                symbolSprite_.setPosition(FieldSymbolData::get(i)->getDispX() - 1, FieldSymbolData::get(i)->getDispY() - 3);
                symbolSprite_.setColor(0x1f, status::HaveEquipment::getAbsoluteValue(blinkCounter_ / 4), 0);
                symbolSprite_.draw();
            }
        }
    }
    blinkCounter_++;
    if (blinkCounter_ >= 0x80) {
        blinkCounter_ = -0x7f;
    }
}
