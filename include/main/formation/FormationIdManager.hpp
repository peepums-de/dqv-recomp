#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/formation/FormationId.hpp"
#include "main/dss/Random.hpp"

namespace formation {

struct EncountGroup {
    EncountType type;
    int count;
};

struct FormationIdManager {
    // DQV: Encount +0x7C; the first 12 bytes are shorts (DQIV: id_, chapter_, partyCount_)
    short unk_00;                       // 0x00
    short unk_02;                       // 0x02
    short unk_04;                       // 0x04 (Encount +0x80) not 0: a monster may join after the battle
    short unk_06;                       // 0x06 (Encount +0x82) the battle's event type (BattleActorManager2::eventType_)
    short unk_08;                       // 0x08 (Encount +0x84)
    short unk_0a;                       // 0x0A
    TIME_ZONE timeZone_;
    FormationId formationId_;
    EncountGroup group_[4];
    int none_group_[14];
    FormationIdManager();
    ~FormationIdManager();
    void clear();
    void select();
    void selectA_E();
    void selectF_J(EncountType type);
    void selectK();
    void selectL();
    void selectM_N();
    void setFormationId(int id);
    void setChapter(int chp);
    void setPartyCount(int cnt);
    void setTimeZone(TIME_ZONE time);
    void setMonsterNone(EncountType type);
};

}  // namespace formation
