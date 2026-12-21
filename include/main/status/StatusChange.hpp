#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/StatusChangeOne.hpp"


namespace status{
    // DQV's (0x02012a14-0x02013354): 51 kinds, six of them kept once for all
    // characters (statics); no actionIndex_ array (each StatusChangeOne keeps its
    // action). The kinds named here are the ones StatusChange::print names.
    struct StatusChange {
        StatusChangeOne status_[51];            // 0x000

        enum Status
        {
            StatusAgilityChange = 0x0D,         // 素早さ変化
            StatusAstoron = 0x12,               // アストロン
            StatusSpazz = 0x13,                 // 麻痺
            StatusSleep = 0x14,                 // 眠り
            StatusManusa = 0x15,                // マヌーサ
            StatusBaikiruto = 0x16,             // バイキルト
            StatusDefenceChange = 0x17,         // 守備力変化
            StatusBukiminaHikari = 0x18,        // ぶきみな光
            StatusFubaha = 0x19,                // フバーハ
            StatusMahokanta = 0x1A,             // マホカンタ
            StatusMosyasu = 0x1B,               // モシャス
            StatusTame = 0x1C,                  // 溜め
            StatusMahoton = 0x1D,               // マホトーン
            StatusDragoram = 0x1E,              // ドラゴラム
            StatusConfusion = 0x1F,             // 混乱
            StatusRest = 0x20,                  // 休み
            StatusPoison = 0x21,                // 毒
            StatusPoison2 = 0x22,               // 猛毒
            StatusUnk23 = 0x23,                 // DQV: (HaveStatusInfo unkfunc_dqv_02010154)
            StatusCurse1 = 0x24,                // 呪い１
            StatusCurse2 = 0x25,                // 呪い２
            StatusCurse3 = 0x26,                // 呪い３
            StatusMahokite = 0x27,              // マホキテ
            StatusDefence = 0x28,               // 防御
            StatusFizzleZone = 0x29,            // フィズルゾーン
            StatusTimeStop = 0x2A,              // タイムストップ
            StatusUnk2B = 0x2B,                 // DQV: shown by the world map (status2b_)
            StatusUnk2C = 0x2C,                 // DQV: (status2c_)
            StatusCurse4 = 0x2D,                // 呪い４
            StatusCurse5 = 0x2E,                // 呪い５
            StatusUnk2F = 0x2F,                 // DQV: (status2f_)
            StatusMax = 0x33,
        };
        static StatusChangeOne statusFizzleZone_;
        static StatusChangeOne status23_;
        static StatusChangeOne status2b_;
        static StatusChangeOne status2c_;
        static StatusChangeOne status2f_;
        static StatusChangeOne statusTimeStop_;

        StatusChange();
        ~StatusChange();
        StatusChangeOne* getStatusChangeOne(Status status);  // DQV: the static one for six kinds
        StatusChangeOne* getTimeStop(Status status);         // DQV: statusTimeStop_ for its kind, else 0
        void setup(int index);                  // DQV: a player's curses and poison from the member store
        void store(int index);                  // DQV: back into it
        bool setup(int actionIndex, bool flag);
        void unkfunc_dqv_02012c60(Status status);
        void setup2(Status status, int flag);
        void unkfunc_dqv_02012c98();            // DQV: clears all but the five static kinds
        int canPerformAction(int status);
        void checkValidAfter(int status);
        int isEnable(Status status);
        void setTurn(Status status, char turn);
        void unkfunc_dqv_02012d9c(Status status, char count);
        int unkfunc_dqv_02012da8(Status status);    // DQV: the turns left
        void execStartOfTurn();
        void execEndOfTurn();
        void execEndOfRound();
        void unkfunc_dqv_02012eb4();            // DQV: the end of round for time stop alone
        void execEndOfBattle();
        void unkfunc_dqv_02012f48();            // DQV: a step on the field (PlayerStatus)
        int isRelease();
        int getExecMessage1(Status status);
        void release(Status status);
        int getActionIndex(Status status);
        int getExecMessage(Status status);
        int getResultMessage1(Status status);
        int getResultMessage2(Status status, CharacterType type);
        int getResultMessage3(Status status, CharacterType type);
        int getAgainEnableMessage(Status status);
        int getAgainDisableMessage(Status status);
        int getReleaseMessage();
        int unkfunc_dqv_020130b4(Status status);
        static void unkfunc_dqv_020131c0();     // DQV: status23_ cleared
        void print();
        void printStatus(Status status, const char* name);  // DQV: empty
    };
}

// DQV: three of the static kinds as the save keeps them ((action << 7) + count)
void unkfunc_dqv_020130c0(unsigned short v);
unsigned short unkfunc_dqv_020130e8();
void unkfunc_dqv_02013114(unsigned short v);
unsigned short unkfunc_dqv_0201313c();
void unkfunc_dqv_0201316c(unsigned short v);
unsigned short unkfunc_dqv_02013194();

extern int data_02093f94;                   // DQV: 1, read by 0x02020784 and 0x0203adec (StatusChange.cpp)
