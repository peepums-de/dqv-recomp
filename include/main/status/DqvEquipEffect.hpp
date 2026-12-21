#pragma once
#include <globaldefs.h>

namespace status { struct CharacterStatus; struct UseActionParam; }

// DQV: what equipment and items do in battle (src/main/status/DqvEquipEffect.cpp,
// main 0x0203F3F4-0x0203F83E)
int unkfunc_dqv_0203f3f4(status::UseActionParam* param);    // a weapon that kills at once (0: the target died)
void unkfunc_dqv_0203f558(status::UseActionParam* param);   // the target's and the actor's equipment after an action
int unkfunc_dqv_0203f7d4(int action, status::CharacterStatus* actor, status::CharacterStatus* target);  // item 0xBB saves its holder (1)
