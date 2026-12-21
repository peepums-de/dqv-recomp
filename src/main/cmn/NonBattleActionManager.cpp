// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/NonBattleActionManager.cpp, changed to DQV's
// (execute is empty and the field map's name is gone; setAction pauses the town or
// the field as ScreenEffect does)
#include "main/cmn/NonBattleActionManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "ov000/town/TownStageManager.hpp"

cmn::NonBattleActionManager cmn::g_NonBattleActionManager;

THUMB cmn::NonBattleActionManager* cmn::NonBattleActionManager::getSingleton()
{
    return &g_NonBattleActionManager;
}

THUMB void cmn::NonBattleActionManager::execute()
{
}

THUMB void cmn::NonBattleActionManager::setAction(ACTION_EFFECT action)
{
    waitTurn_ = 0;
    if (g_GlobalDQ4.isPartId(4)) {
        TownStageManager::getSingleton()->unkfunc_dqv_02141be0(1);
        BillboardCharacter::setAllCharaAnim(0);
    } else if (g_GlobalDQ4.isPartId(6)) {
        fld::FieldStage::getSingleton()->fieldData.pause_ = 1;
        unkfunc_dqv_02045638()->unk_08 = 1;
        SpriteCharacter::setAllCharaAnim(0);
    }
    status_ = action;
    startFlag_ = 0;
}
