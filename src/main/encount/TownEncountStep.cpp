// Dragon Quest V: the town's encounter trigger (DQV's, not in DQIV;
// include/main/encount/TownEncountStep.hpp)
#include "main/encount/TownEncountStep.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/StageStatus.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownPlayerManager.hpp"

void unkfunc_dqv_02044804();

THUMB int TownEncountStep::check()
{
    TownDamageFloor::getSingleton()->execute();
    if (!g_Stage.isEncount()) {
        return 0;
    }
    if (encount::Encount::getSingleton()->enable_ == 0) {
        return 0;
    }
    if (encount::Encount::getSingleton()->isEncounted()) {
        TownPlayerManager::getSingleton()->setLock(1);
        return 1;
    }
    return 0;
}

THUMB int TownEncountStep::isEnd()
{
    return 1;
}

THUMB void TownEncountStep::start()
{
    if (g_Stage.isEncount() && encount::Encount::getSingleton()->enable_ != 0) {
        encount::Encount::getSingleton()->execDungeon();
        unkfunc_dqv_02044804();
    }
}

