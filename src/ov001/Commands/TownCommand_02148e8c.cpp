// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (__cmd_riseup_move), changed to DQV's
// DQV keeps its town script commands in many small files (each with its
// own static initializer); this one holds the riseup's scripted move.
// The whole file is Thumb (the commands' inline virtuals too).
#pragma thumb on
#pragma ipa file
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"

THUMB void __cmd_riseup_move::initialize(char* scriptParam)
{
    PARAM_RISEUP_MOVE* param = (PARAM_RISEUP_MOVE*)scriptParam;
    dss::Fix32Vector3 startPos;
    dss::Fix32Vector3 endPos;
    startPos.vx.value = param->startX;
    startPos.vy.value = param->startY;
    startPos.vz.value = param->startZ;
    endPos.vx.value = param->endX;
    endPos.vy.value = param->endY;
    endPos.vz.value = param->endZ;
    m_index = TownRiseupManager::getSingleton()->setupScript(param->item, startPos, endPos, param->frame);
}

THUMB int __cmd_riseup_move::isEnd()
{
    return TownRiseupManager::getSingleton()->isFinish(m_index);
}

__cmd_riseup_move g_cmd_riseup_move;
