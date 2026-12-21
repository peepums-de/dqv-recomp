#pragma once
#include <globaldefs.h>
#include "main/status/UseActionParam.hpp"

// Dragon Quest V: an action's run on its targets (src/main/status/DqvActionExecute.cpp,
// main 0x0201DC54-0x0201EB88): DQIV's BaseAction::exec and its parts, as
// steps the battle's tasks (ov000) call one at a time
void execAction(status::UseActionParam* param, int flag);    // DQIV's BaseAction::exec
int execActionMainRoot(status::CharacterStatus* actor, status::CharacterStatus* target);    // execMainRoot
void unkfunc_dqv_0201e0a0(status::UseActionParam* param);    // starts the action (ExecActionTask)
void unkfunc_dqv_0201e138();                    // the current target's messages
void unkfunc_dqv_0201e1f0();                    // the current target's result (AfterMessageTask)
void unkfunc_dqv_0201e238();
void unkfunc_dqv_0201e274();
int execActionMain();                     // DQIV's execMain
void unkfunc_dqv_0201e358();
void unkfunc_dqv_0201e388();                    // the target's result messages
void unkfunc_dqv_0201eb00();                    // the action's effects
void execActionAfterStep();                    // DQIV's execAfter
