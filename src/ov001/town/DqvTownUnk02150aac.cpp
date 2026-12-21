// Dragon Quest V: not in DQIV. One of DQV's action 20's map object handlers
// (TownPlayerAction's action20_.unk_148, map uids 0x55F0-0x560A by surface
// 0x15): it plays the object's two animations and sound 0x456 and is done
// after 15 frames; done, the object is drawn in its third state.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/sound/SoundManager.hpp"

THUMB void DqvTownUnk02150aac::unkVirtual_00(int uid)
{
    TownStageManager::getSingleton()->setObjectDraw(uid, 3, 1);
}

THUMB void DqvTownUnk02150aac::unkVirtual_0c(int uid)
{
    TownStageManager::getSingleton()->pushAnimQueue(uid, 1);
    TownStageManager::getSingleton()->pushAnimQueue(uid, 2);
    TownStageManager::getSingleton()->restartAnimQueue(uid);
    SoundManager::playSe(0x456, 0);
    unk_94 = 0;
}

THUMB int DqvTownUnk02150aac::unkVirtual_08()
{
    unk_94++;
    if (unk_94 >= 15) {
        return 1;
    }
    return 0;
}
