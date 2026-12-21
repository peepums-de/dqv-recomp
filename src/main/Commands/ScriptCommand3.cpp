// Dragon Quest V: from DQIV-DECOMP's src/main/Commands/ScriptCommand3.cpp, changed to DQV's
// (Thumb). A placement starts a town character only in the town (DqvGameEndCheck).
#pragma ipa file
// ScriptCommand's inline virtuals are Thumb here (DQV's copies are this file's)
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/global/DqvGameEndCheck.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/script/sys/PlacementParameter.hpp"
#include "ov000/town/TownCharacterManager.hpp"

THUMB int ScriptCommand::exec(CommandParameter* command)
{
    if (command->flag_ == 0) {
        execute();
    }
    if (command->flag_ & 1) {
        if (!(command->flag_ & 0x10)) {
            command->flag_ |= 0x10;
            initialize((char*)command->param_);
        }
        if (!(command->flag_ & 0x40)) {
            execute();
            if (isEnd()) {
                command->flag_ |= 0x40;
                terminate();
            }
        }
    }
    return (command->flag_ & 0x40) != 0;
}

static int ctrlId_;
static int objectCount;
static int scriptObjectCtrl[48];
static int scriptObjectEnable[48];

THUMB int StartFunction(void* startParam)
{
    Param param = *(Param*)startParam;
    int ctrl = 0;
    if (data_020efb48.isGameEndPart()) {
        TOWN_CHARACTER chara;
        chara.charaIndex = param.index_;
        chara.dir = param.dir_ << 14;
        chara.position.vx.value = param.x_;
        chara.position.vy.value = param.y_;
        chara.position.vz.value = param.z_;
        ctrl = TownCharacterManager::getSingleton()->setup(chara);
    }
    return ctrl;
}

THUMB void initializeScriptObjectEnable()
{
    for (int i = 0; i < 48; i++) {
        scriptObjectEnable[i] = 0;
    }
}

THUMB void setScriptObjectEnable(int index, bool flag)
{
    scriptObjectEnable[index] = flag;
}

THUMB int isScriptObjectEnable(int index)
{
    return scriptObjectEnable[index];
}

THUMB int getObjectCount()
{
    return objectCount;
}

THUMB void initializeScriptObjectCtrl()
{
    for (int i = 0; i < 48; i++) {
        scriptObjectCtrl[i] = 0;
    }
    objectCount = 0;
}

THUMB void setScriptObjectCtrl(int ctrl, int index)
{
    scriptObjectCtrl[ctrl] = index;
    objectCount++;
}

THUMB int getScriptObjectCtrl(int index)
{
    for (int i = 0; i < 48; i++) {
        if (scriptObjectCtrl[i] == index) {
            return i;
        }
    }
    return -1;
}

THUMB int getScriptObjectIndex(int ctrl)
{
    return scriptObjectCtrl[ctrl];
}

THUMB void setPlacementCtrlId(int ctrl)
{
    ctrlId_ = ctrl;
}

THUMB int getPlacementCtrlId()
{
    return ctrlId_;
}

THUMB int getPlacementCtrlId(int index)
{
    return getScriptObjectCtrl(index);
}

THUMB int getPlacementIndex(int ctrl)
{
    return getScriptObjectIndex(ctrl);
}
