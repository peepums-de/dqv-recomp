// Dragon Quest V: not in DQIV (its FieldSystem::execEncount's end). The world
// map's encounter trigger (Thumb, ov005): due when encounters are on and Encount
// has drawn a battle; starting, the battle's ground is the player's land and a
// battle on the ship is marked (DQIV: shipEncount_).
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"
#include "main/data/DataObject.hpp"

THUMB int DqvFieldTrigger02134ba8::check()
{
    if (!g_Stage.isEncount()) {
        return 0;
    }
    if (!encount::Encount::getSingleton()->enable_) {
        return 0;
    }
    if (encount::Encount::getSingleton()->isEncounted()) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldTrigger02134ba8::isEnd()
{
    return 1;
}

THUMB void DqvFieldTrigger02134ba8::start()
{
    if (encount::Encount::getSingleton()->isEncounted()) {
        encount::Encount::getSingleton()->unkfunc_dqv_02023c38();
        g_Stage.setBtlMapNameOnField(unkfunc_dqv_ov005_02130e54()->getLandType());
        if (unkfunc_dqv_ov005_02130e54()->player_.getMoveType() == 1) {
            data_020d4678.shipEncount_ = 1;
        }
        unkfunc_dqv_ov005_02130e54()->unkfunc_dqv_02131c70();
    }
    unkfunc_dqv_020444e8();
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d974;
