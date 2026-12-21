#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/param/Param.hpp"
#include "main/status/UseActionMessage.hpp"
#include "main/status/CharacterStatus.hpp"
#include "ov003/status/MonsterParty.hpp"

extern "C" void func_0202d014();  // empty, called every frame by GameApplication::vf08

struct ActionDataRecord;
struct SplitMessageRecord;

namespace status {
    // DQV: at 0x020DE718; the action and split message last read
    // (src/main/status/BaseActionMessage.cpp)
    struct BaseActionMessageData {
        int splitFlag_;                         // 0x0  a split message was taken
        int actionIndex_;                       // 0x4
        SplitMessageRecord* split_;             // 0x8  the record last read
    };
    // DQV: at 0x020DE710
    struct DqvActionMessageData {
        ActionDataRecord* action_;              // 0x0  the record last read
        int unk_04;                             // 0x4  (set elsewhere: then fallen members' messages)
    };
    struct BaseActionMessage {
        unsigned int actionIndex_;     // 0x0
        int instantDeath_;    // 0x4
        int splitFlag_;       // 0x8
        // DQV: static, by the action index (its tables are LevelData files)
        static void setExecMessage(int actionIndex, status::UseActionMessage* message);
        static void setResultMessage(int actionIndex, status::CharacterStatus* target, status::UseActionMessage* message, int success);
        static int getExecMessage(int actionIndex, int index);
        static int getResultMessage(int actionIndex, int type, int success);
        static int getResultSuccessMessage(int actionIndex, int type);
        static int getResultFailedMessage(int actionIndex, int type);
        static int unkfunc_dqv_0203b9ec(int actionIndex);   // the record's unk_14
        static void setExecMessage(UseActionMessage *useActionMessage,int mes0,int mes1,int mes2,int mes3);
        static void setResultMessage(status::UseActionMessage* message, int result0, int result1);
        static void setAddMessage(status::UseActionMessage* message, int msg0, int msg1);
        static void setMessageNotEnoughMp(int actionIndex, status::UseActionMessage* message);
        static void setExecMessageAdd(int actionIndex, status::UseActionMessage* message);
        static void unkfunc_dqv_0203ba80(status::UseActionParam* param);
        static void unkfunc_dqv_0203bacc(int splitIndex);   // reads the split message's record
        static int setSplitMessage(status::CharacterStatus* actor, status::CharacterStatus* target, status::UseActionMessage* message, int actionIndex);
        static int setSplitMessage(status::CharacterStatus* actor, status::CharacterStatus* target, int message);
        static int getMessagePlayerOne(status::CharacterStatus* target, int splitIndex);
        static int getMessagePlayerMany(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203bec4(int splitIndex);
        static int unkfunc_dqv_0203bf04(int splitIndex);
        static int unkfunc_dqv_0203bf40(status::UseActionParam* param, int splitIndex);
        static int unkfunc_dqv_0203bf70(status::UseActionParam* param, int splitIndex);
        static int getMessageMonster1G(status::CharacterStatus* target, int splitIndex);
        static int getMessageMonster2G(status::CharacterStatus* target, int splitIndex);
        static int getMessageMonsterD(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c048(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c090(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c0d4(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c114(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c158(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c188(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetAlive(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetDead(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetAstoron(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetNoMosyasu(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetNoSplitNoJouk(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetSplit(status::CharacterStatus* target, int splitIndex);
        static int getMessageTargetJouk(status::CharacterStatus* target, int splitIndex);
        static int getMessageWeaponEquipment(status::CharacterStatus* actor, int splitIndex);
        static int getMessageNoWeaponEquipment(status::CharacterStatus* actor, int splitIndex);
        static int getMessageActorMale(status::CharacterStatus* actor, int splitIndex);
        static int getMessageActorFemale(status::CharacterStatus* actor, int splitIndex);
        static int unkfunc_dqv_0203c44c(status::CharacterStatus* actor, int splitIndex);
        static int unkfunc_dqv_0203c490(status::CharacterStatus* actor, int splitIndex);
        static int unkfunc_dqv_0203c4e4(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c51c(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c554(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c598(status::CharacterStatus* target, int splitIndex);
        static int unkfunc_dqv_0203c5ec(int splitIndex);
        static int unkfunc_dqv_0203c64c(int splitIndex);
        static int getMessageNoUse(status::CharacterStatus* actor, int splitIndex);
        static int getMessageRulaOff(int splitIndex);
        static int getMessageRiremitoOff(int splitIndex);
        static int unkfunc_dqv_0203c8c0(int splitIndex);
        static int unkfunc_dqv_0203c8f4(int splitIndex);
        static int unkfunc_dqv_0203c960(int splitIndex);
        static int unkfunc_dqv_0203c9cc(int splitIndex);
        static int unkfunc_dqv_0203ca38(int splitIndex);
        static int unkfunc_dqv_0203cab0(int splitIndex);
        static int unkfunc_dqv_0203cb1c(int splitIndex);
        static int unkfunc_dqv_0203cb88(int splitIndex);
        static int unkfunc_dqv_0203cbf4(int splitIndex);
        static int unkfunc_dqv_0203cc6c(int splitIndex);
        static int unkfunc_dqv_0203cc9c(int splitIndex);
        static int getMessageZero(int splitIndex);
        static int unkfunc_dqv_0203cdd4(int splitIndex);
    };
    extern BaseActionMessageData messageData_;  // DQV 0x020DE718
    extern status::UseActionParam* messageParam_;   // DQV 0x020DE724: the param whose messages are set (DqvActionExecute)
    extern DqvActionMessageData data_020de710;  // DQV 0x020DE710 (the file before BaseActionMessage.cpp)
    void loadActionMessageData(int actionIndex); // DQV: reads the action's record into data_020de710 (that file's)

}
