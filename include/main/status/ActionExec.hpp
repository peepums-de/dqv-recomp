#pragma once

struct TownFurnitureManager;
#include <globaldefs.h>
#include "main/global/GlobalDQ4.hpp"
#include "GameInfo.hpp"
#include "main/status/CharacterStatus.hpp"
#include "ov003/status/MonsterParty.hpp"

// Dragon Quest V: src/main/status/ActionExec.cpp (main 0x020212E0-0x02021B4A)
namespace status {
    // DQV: 0x020A30F4 (DQIV's had the metal slime and Mosyas fields too)
    struct CallMonsterInfo {
        int unk_00;                       // 0x00
        int callMonsterFlag_;             // 0x04 — isCallMonster, setCallMonster
        int unk_08;                       // 0x08
        int callMonsterCount_;            // 0x0c — addCallMonster, initCallMonster
        int callMonsterIndex_;            // 0x10 — callDifferentMonster
    };
    int unkfunc_dqv_020212e0(status::CharacterStatus* actor, int actionIndex);  // DQV: an attack with a weapon of 0x11, 0x34, 0x102 or 0x103
    int unkfunc_dqv_02021348(status::CharacterStatus* actor);  // DQV: the weapon held hits more than one (eleven items)
    int unkfunc_dqv_0202142c(status::CharacterStatus* actor);  // DQV: the weapon held hits a group (five items)
    int unkfunc_dqv_02021498(status::CharacterStatus* actor);  // DQV: the weapon held hits all (five items)
    int getUsuallyAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target);
    int unkfunc_dqv_0202163c(status::CharacterStatus* actor, status::CharacterStatus* target);  // DQV: the same without the random part
    int getKaishinAttackEffectValue(status::CharacterStatus* actor, status::CharacterStatus* target);
    int getTsukon1AttackEffectValue(status::CharacterStatus* actor);
    int getTsukon2AttackEffectValue(status::CharacterStatus* actor);
    int getRandomVariation(int value, int under, int over);   // DQV: main 0x020129CC (ActionExecRandom.cpp)
    int execRula();
    int execRiremito();
    int execImpas();                           // DQV: int (DQIV bool)
    int execLanaruta();
    int unkfunc_dqv_020218ac();                // DQV: 1 unless parts 5 or 6 run
    int unkfunc_dqv_020218e0();                // DQV: g_Stage.isEncount()
    void initCallMonster();
    void addCallMonster(CharacterStatus* status);   // DQV: the called monster's HP is 76-100% of its max
    int getCallMonsterCount();
    status::CharacterStatus* getCallMonsterStatus(int index);
    void setCallMonster(int flag);
    int isCallMonster();
    int callDifferentMonster(int index, int monsterIndex);
    void unkfunc_dqv_02021b14(status::CharacterStatus* actor);  // DQV: ends status 0x23 when HaveStatusInfo says so
}

extern status::CallMonsterInfo CallMonster; // DQV 0x020A30F4 (DQIV data_020d06c8)
extern status::CharacterStatus* callMonsterStatus_[12];  // DQV 0x020A3108 (DQIV data_020d06e8)

struct TownPlayerManager;
namespace btl { struct BattleMonsterDraw2; }
