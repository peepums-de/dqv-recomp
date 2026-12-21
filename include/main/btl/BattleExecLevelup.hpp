#pragma once
#include <globaldefs.h>
#include "main/task/ExecTask.hpp"

void setMessage(int mes0, int mes1, int mes2, int mes3);

// DQV: the level-up's numbers are taken once (BattleExecLevelup::initialize)
// and kept in the message tasks, which no longer ask the party.

// (declared in DQIV's order: the vtables come out in reverse of it)
struct BattleExecVictory10 : ExecTask {  // "<name>'s level increases to Lv. n!"
    int index_;                         // 0x08
    int level_;                         // 0x0C

    virtual void setup();
};

struct BattleExecVictory13 : ExecTask {  // the attributes' rises
    int strength_;                      // 0x08 DQV
    int agility_;                       // 0x0C DQV
    int protection_;                    // 0x10 DQV
    int wisdom_;                        // 0x14 DQV
    int luck_;                          // 0x18 DQV

    virtual void setup();
    void setStatus(int strength, int agility, int protection, int wisdom, int luck) {
        strength_ = strength;
        agility_ = agility;
        protection_ = protection;
        wisdom_ = wisdom;
        luck_ = luck;
    }
};

struct BattleExecVictory12a : ExecTask {  // "<name>'s attributes improve!"
    int index_;                         // 0x08

    virtual void setup();
};

struct BattleExecVictory16 : ExecTask {  // the level-up fanfare
    int counter_;                       // 0x08

    virtual void setup();
    virtual bool isEnd();
};

struct BattleExecVictory15 : ExecTask {  // the spells and skills learnt
    int playerIndex_;                   // 0x08
    int actionIndex_[5];                // 0x0C
    int index_;                         // 0x20

    virtual void setup();
    virtual void exec();
    void setActionIndex(int index, int action) { actionIndex_[index] = action; }
};

struct BattleExecVictory11 : ExecTask {  // the maximum HP's rise
    int index_;                         // 0x08 (not set in DQV)
    int hpMax_;                         // 0x0C DQV

    virtual void setup();
};

struct BattleExecVictory12 : ExecTask {  // the maximum MP's rise
    int index_;                         // 0x08 (not set in DQV)
    int mpMax_;                         // 0x0C DQV

    virtual void setup();
};

struct BattleExecLevelup : ExecTaskManager {
    BattleExecVictory10 battleExecVictory10;     // 0x4C
    BattleExecVictory11 battleExecVictory11;     // 0x5C
    BattleExecVictory12 battleExecVictory12;     // 0x6C
    BattleExecVictory12a battleExecVictory12a;   // 0x7C
    BattleExecVictory13 battleExecVictory13;     // 0x88
    BattleExecVictory15 battleExecVictory15;     // 0xA4
    BattleExecVictory16 battleExecVictory16;     // 0xC8

    ~BattleExecLevelup();
    virtual void initialize();
    void terminate();
};

extern BattleExecLevelup g_BattleExecLevelup;
