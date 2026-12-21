// Dragon Quest V: not in DQIV. One of DQV's action 20's map object handlers
// (TownPlayerAction's action20_.unk_b4, map uids 0x5208-0x5243 by surface
// 0x11): it plays the object's two animations and sound 0x1A4.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/sound/SoundManager.hpp"

THUMB void DqvTownUnk02150adc::unkVirtual_0c(int uid)
{
    TownStageManager::getSingleton()->pushAnimQueue(uid, 1);
    TownStageManager::getSingleton()->pushAnimQueue(uid, 2);
    TownStageManager::getSingleton()->restartAnimQueue(uid);
    SoundManager::playSe(0x1a4, 0);
}
