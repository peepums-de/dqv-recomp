// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/furniture/TownFurnitureEncount.cpp, changed to DQV's
#include "ov000/town/TownFurniture.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB TownFurnitureEncount::TownFurnitureEncount()
{
}

THUMB TownFurnitureEncount::~TownFurnitureEncount()
{
}

THUMB void TownFurnitureEncount::setupExtend(int data)
{
    monster_ = data;
}

THUMB void TownFurnitureEncount::setSecondMessage()
{
    TextAPI::setMACRO0(0x13, 0x60000000, monster_);
    addMessage(common_->MonsterMsg, true);
}

THUMB void TownFurnitureEncount::cleanup()
{
    TownFurnitureObject::cleanup();
    encount::Encount::getSingleton()->forceBrew(data_);
    data_020d4678.encountMapUid_ = uid_;
}
