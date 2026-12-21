// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldSymbolManager.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the records are FieldSymbolData's
// (kind 9: a sign); checkSymbol takes a flag (1: the two texts 0xC4C7D and
// 0xC4C7E) and shows text 0xC4C7B when data_020d4718's +4 is set. DQIV's
// searchSymbol is not in DQV.
#pragma ipa file
#include "ov001/fld/FieldSymbolManager.hpp"
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/UiMsg.hpp"

THUMB FieldSymbolManager::FieldSymbolManager()
{
}

THUMB FieldSymbolManager::~FieldSymbolManager()
{
}

THUMB FieldSymbolManager* FieldSymbolManager::getSingleton()
{
    static FieldSymbolManager fieldSymbolManager;
    return &fieldSymbolManager;
}

THUMB void FieldSymbolManager::initialize()
{
    resetFlag_ = 1;
    walkX_ = 0;
    walkX_ = 0;                                 // DQV clears walkX_ twice (walkY_ is not cleared)
}

THUMB void FieldSymbolManager::terminate()
{
}

THUMB bool FieldSymbolManager::checkSymbol(int uid, int flag)
{
    index_ = -1;
    for (int i = 0; i < SYMBOL_NUM; i++) {
        if (uid == FieldSymbolData::get(i)->uid) {
            index_ = i;
            break;
        }
    }
    if (index_ < 0) {
        return false;
    }
    if (FieldSymbolData::get(index_)->kind != 9) {
        return false;
    }
    ui_MsgSndSet(0x30);
    FieldWindowSystem::getSingleton()->openCommonMessage();
    if (flag == 1) {
        FieldWindowSystem::getSingleton()->addCommonMessage(0xc4c7d);
        FieldWindowSystem::getSingleton()->addCommonMessage(0xc4c7e);
    } else if (data_020d4718.unk_04 == 1) {
        FieldWindowSystem::getSingleton()->addCommonMessage(KANBAN_MESSAGE);
    } else {
        FieldWindowSystem::getSingleton()->addCommonMessage(FieldSymbolData::get(index_)->message);
    }
    return true;
}
