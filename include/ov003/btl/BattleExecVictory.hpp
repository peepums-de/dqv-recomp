#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/task/ExecTask.hpp"

namespace btl {
    struct BattleExecEncount : ExecTask {
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecStatus : ExecTask {
        int monsterCount_;                              // 0x08
        int index_;                                     // 0x0C
        int group_;                                     // 0x10  DQV: the next group to tell
        int allAsleepTold_;                             // 0x14  DQV
        virtual void setup();
        virtual bool isEnd();
        void setupLast();
        int isNext();
    };

    struct BattleExecFirstAttack : ExecTask {
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory00 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory01 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory02 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory03 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory20 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory30 : ExecTask {
        int monsterIndex_;                              // 0x08
        int itemIndex_;                                 // 0x0C  DQV
        virtual void setup();
    };

    struct BattleExecVictory31 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory31a : ExecTask {
        int itemIndex_;
        virtual void setup();
    };

    struct BattleExecVictory32 : ExecTask {
        int itemIndex_;
        virtual void setup();
    };

    struct BattleExecVictory33 : ExecTask {
        int playerIndex_;
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory34 : ExecTask {
        int playerIndex_;
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory35 : ExecTask {
        int playerIndex_;
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory36 : ExecTask {
        int playerIndex_;
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory37 : ExecTask {
        virtual void setup();
        virtual void cleanup();
    };

    struct BattleExecVictory38 : ExecTask {
        int counter_;
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecVictory39 : ExecTask {
        virtual void setup();
    };

    struct BattleExecVictory40 : ExecTask {
        int counter_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
    };

    // DQIV's event battle steps. DQV's source still has them: nothing refers to them and the
    // link removes them, but their vtables take part in the file's data sort, and DQV's .data
    // and .bss orders come out only with four 24-byte vtables created here, between V40 and the
    // join steps (docs/DECOMP.md, the battle victory file). Known: four step classes at this
    // place. Chosen: which four of DQIV's ten (the Velorinman pair, whose statics DQV keeps,
    // and the two shortest of the others).
    struct BattleExecEvent00 : ExecTask {
        int counter_;
        static int getRealVelorinman();
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        int setupMonster(int index);
    };

    struct BattleExecEvent00b : ExecTask {
        int counter_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
        void move();
    };

    struct BattleExecEvent01 : ExecTask {
        int counter_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
    };

    struct BattleExecEvent11 : ExecTask {
        int counter_;
        virtual void setup();
        virtual void cleanup();
        virtual bool isEnd();
    };

    // DQV only (names ours): a monster asks to join after the battle
    struct BattleExecMonsterJoin00 : ExecTask {         // the join scene (a battle menu of overlay 18)
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecMonsterJoin01 : ExecTask {         // the yes/no question
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecMonsterJoin02 : ExecTask {         // turned away
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecMonsterJoin03 : ExecTask {         // taken in
        virtual void setup();
        virtual bool isEnd();
    };

    struct BattleExecMonsterEscape : ExecTaskManager {
        BattleExecVictory02 battleExecVictory02;        // 0x4C
        virtual void initialize();
        void terminate();
    };

    struct BattleExecMonsterDisappear : ExecTaskManager {
        BattleExecVictory03 battleExecVictory03;        // 0x4C
        virtual void initialize();
        void terminate();
    };

    struct BattleExecDefeatMonster : ExecTaskManager {
        BattleExecVictory00 battleExecVictory00;        // 0x4C
        BattleExecVictory01 battleExecVictory01;        // 0x54  DQV: BattleExecExp's runs
        virtual void initialize();
        void terminate();
    };

    // DQV only (name ours): the party's battle EXP, a step of its own
    struct BattleExecExp : ExecTaskManager {
        BattleExecVictory01 battleExecVictory01;        // 0x4C
        virtual void initialize();
        void terminate();
    };

    struct BattleExecGold : ExecTaskManager {
        BattleExecVictory20 battleExecVictory20;        // 0x4C
        virtual void initialize();
        void terminate();
    };

    struct BattleExecItem : ExecTaskManager {
        BattleExecVictory30 battleExecVictory30;        // 0x4C
        BattleExecVictory31 battleExecVictory31;        // 0x5C
        BattleExecVictory31a battleExecVictory31a;      // 0x64
        BattleExecVictory32 battleExecVictory32;        // 0x70
        virtual void initialize();
        void terminate();
    };

    // DQV only (name ours): after the spoils, when BattleActorManager2::isMonsterJoinable
    struct BattleExecMonsterJoin : ExecTaskManager {
        BattleExecMonsterJoin00 battleExecMonsterJoin00;    // 0x4C
        BattleExecMonsterJoin01 battleExecMonsterJoin01;    // 0x54
        BattleExecMonsterJoin02 battleExecMonsterJoin02;    // 0x5C
        BattleExecMonsterJoin03 battleExecMonsterJoin03;    // 0x64
        virtual void initialize();
        void terminate();
    };

    struct BattleExecReorder : ExecTaskManager {
        BattleExecVictory33 battleExecVictory33;        // 0x4C
        BattleExecVictory34 battleExecVictory34;        // 0x58
        BattleExecVictory35 battleExecVictory35;        // 0x64
        BattleExecVictory36 battleExecVictory36;        // 0x70
        virtual void initialize();
    };

    struct BattleExecDemolition : ExecTaskManager {
        BattleExecVictory37 battleExecVictory37;        // 0x4C
        BattleExecVictory38 battleExecVictory38;        // 0x54
        BattleExecVictory39 battleExecVictory39;        // 0x60
        BattleExecVictory40 battleExecVictory40;        // 0x68
        virtual void initialize();
        void terminate();
    };

    struct BattleExecEscape : ExecTask {
        virtual void setup();
        virtual bool isEnd();
    };

    extern BattleExecEncount g_BattleExecEncount;
    extern BattleExecStatus g_BattleExecStatus;
    extern BattleExecFirstAttack g_BattleExecFirstAttack;
    extern BattleExecMonsterEscape g_BattleExecMonsterEscape;
    extern BattleExecMonsterDisappear g_BattleExecMonsterDisappear;
    extern BattleExecDefeatMonster g_BattleExecDefeatMonster;
    extern BattleExecExp g_BattleExecExp;
    extern BattleExecGold g_BattleExecGold;
    extern BattleExecItem g_BattleExecItem;
    extern BattleExecMonsterJoin g_BattleExecMonsterJoin;
    extern BattleExecReorder g_BattleExecReorder;
    extern BattleExecDemolition g_BattleExecDemolition;
    extern BattleExecEscape g_BattleExecEscape;
}
