#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/data/LevelData.hpp"

// DQV: at 0x020A163C, the records last selected (DqvStatusChangeRecords.cpp)
struct DqvStatusChangeRecords {
    ActionTypeRecord* type_;                 // 0x00 unkfunc_dqv_020164f8's
    EffectMessageRecord* message_;           // 0x04 unkfunc_dqv_0201652c's
};
extern DqvStatusChangeRecords data_020a163c;
void unkfunc_dqv_020164f8(int status);          // DQV: selects the kind's record
int unkfunc_dqv_0201652c(int status, int actionIndex);   // DQV: selects its messages (the record's index)

namespace status{
    // DQV's (0x0C bytes; 0x020166a4-0x02016ad0): the kind and the action that set
    // it, a count against a number of turns
    struct StatusChangeOne{
        dss::BitFlaguint flag_;                 // 0x00 bit 0 enabled, bit 1 released
        short actionIndex_;                     // 0x04
        unsigned char status_;                  // 0x06 the kind
        unsigned char count_;                   // 0x07
        unsigned char turn_;                    // 0x08 (0xFF: lasts)
        signed char pattern_;                   // 0x09
        signed char astron_;                    // 0x0A counts at the end of turn too (Astoron, time stop)
        StatusChangeOne();
        ~StatusChangeOne();
        void setup(int status, int actionIndex, int flag);
        void cleanup();
        void clear();
        int addTurn();
        int isCancel();
        void execStartOfTurn();
        void execEndOfTurn();
        void execEndOfRound();
        void unkfunc_dqv_020168bc();            // DQV: StatusChange's step on the field
        void setEnable(int enable);
        int isEnable();
        void setRelease(bool release);
        int isRelease();
        static bool isValidOnAstron(int status);
        static bool isValidOnSpazz(int status);
        static bool isAfterOnSleep(int status);
        static bool isAfterOnPath1(int status);    // DQV: for rest (0x20)
        static bool isAfterOnConfuze(int status);
        static bool unkfunc_dqv_020169e4(int status);  // DQV: for the charge (0x1C)
        int getExecMessage();
        int getResultMessage();
        int getResultPlayerMessage();
        int getResultMonsterMessage();
        int getAgainEnableMessage();
        int getAgainDisableMessage();
        int getReleaseMessage();
    };
}
