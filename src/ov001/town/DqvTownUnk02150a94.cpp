// Dragon Quest V: not in DQIV. One of DQV's action 20's map object handlers
// (TownPlayerAction's action20_.unk_1e0, map uids 0x56B8-0x56D2 by surface
// 0x15): done, the object is drawn in its second state. The file also emits
// the handlers' base's two inline virtuals (DQV keeps these copies).
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB void DqvTownUnk02150a94::unkVirtual_00(int uid)
{
    TownStageManager::getSingleton()->setObjectDraw(uid, 2, 1);
}

THUMB void DqvTownUnk02150a94::unkVirtual_0c(int uid)
{
}
