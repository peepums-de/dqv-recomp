// Dragon Quest V: two town objects that switch between two looks together (each
// toggle plays the change animation and the new state's loop); DQV's, not in DQIV
#include "main/cmn/DqvTownObjectPair.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB void DqvTownObjectPair::setup(int unk, int uidA, int stateA, int uidB, int stateB)
{
    unk_00 = unk;
    uidA_ = uidA;
    stateA_ = stateA;
    uidB_ = uidB;
    stateB_ = stateB;
    if (g_GlobalDQ4.isPartId(4)) {
        TownStageManager::getSingleton()->setObjectDraw(uidA_, stateA_, 1);
        TownStageManager::getSingleton()->setObjectDraw(uidB_, stateB_, 1);
    }
}

THUMB void DqvTownObjectPair::toggle()
{
    if (stateA_ == 1) {
        TownStageManager::getSingleton()->pushAnimQueue(uidA_, 2);
        TownStageManager::getSingleton()->pushAnimQueue(uidA_, 3);
        stateA_ = 3;
    } else {
        TownStageManager::getSingleton()->pushAnimQueue(uidA_, 4);
        TownStageManager::getSingleton()->pushAnimQueue(uidA_, 1);
        stateA_ = 1;
    }
    if (stateB_ == 1) {
        TownStageManager::getSingleton()->pushAnimQueue(uidB_, 2);
        TownStageManager::getSingleton()->pushAnimQueue(uidB_, 3);
        stateB_ = 3;
    } else {
        TownStageManager::getSingleton()->pushAnimQueue(uidB_, 4);
        TownStageManager::getSingleton()->pushAnimQueue(uidB_, 1);
        stateB_ = 1;
    }
    TownStageManager::getSingleton()->restartAnimQueue(uidA_);
    TownStageManager::getSingleton()->restartAnimQueue(uidB_);
}
