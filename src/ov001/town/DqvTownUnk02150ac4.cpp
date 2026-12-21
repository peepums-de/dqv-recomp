// Dragon Quest V: not in DQIV. One of DQV's action 20's map object handlers
// (TownPlayerAction's action20_.unk_20, map uid 0x59D8 by surface 0x14): it
// plays the object's two animations.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB void DqvTownUnk02150ac4::unkVirtual_0c(int uid)
{
    TownStageManager::getSingleton()->pushAnimQueue(uid, 1);
    TownStageManager::getSingleton()->pushAnimQueue(uid, 2);
    TownStageManager::getSingleton()->restartAnimQueue(uid);
}
