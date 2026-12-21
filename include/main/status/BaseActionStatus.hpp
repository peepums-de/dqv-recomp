#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/MonsterStatus.hpp"

namespace status {
    // The action's flag word (dss::BitFlag's shape). Not volatile: check() is const and
    // reads the word as a const int, which mwcc does not merge with the plain read of
    // set()/reset(), so a test followed by a change loads the word twice (DQV's code).
    // Test with check() and change with set()/reset(): a direct flag_ & bit followed by
    // flag_ &= ~bit shares one load and does not match.
    struct BaseActionFlag {
        int flag_;
        BaseActionFlag() { flag_ = 0; }
        bool check(int flag) const { return (flag_ & flag) ? true : false; }
        void set(int flag) { flag_ |= flag; }
        void reset(int flag) { flag_ &= ~flag; }
        void clear() { flag_ = 0; }
    };
    struct BaseActionStatus {
        enum MonsterDrop {
            GoldExp = 0x1,
            Gold    = 0x2,
        };
        static int baikirutoMessFlag_;
        static int kingSlimeFlag_;              // DQV: King Slime formed (action 0x9E); BattleRound lets it join the turns
        static int sleepMessFlag_;
        static int confusionMessFlag_;
        static int mahokantaMessFlag_;
        static int execCallFriend_;
        static int eventBattle_;
        static int work_;
        static BaseActionFlag flag_;
        static int monsterEffectValue_;
        static int playerEffectValue_;
        static int effectValue_;
        static int actionIndex_;
        // DQV's (0x020A30B0-0x020A30C8, named by offset from effectValue_ until known)
        static int manusaMessFlag_;             // DQV: Manusa was on already
        static int spazzMessFlag_;              // DQV: paralysed already
        static int mahotonMessFlag_;            // DQV
        static int dragoramMessFlag_;           // DQV
        static int unk_dqv_18_;                 // DQV: a seed's stat was at its maximum
        static int poisonMessFlag_;             // DQV: badly poisoned already
        static int unk_dqv_0c_;                 // 1: a self-destruct left its target alive
        static void clearWork();                // DQV
        static void setEffectValue(int effect, int player, int monster);
        static int getEffectValue(status::CharacterStatus *target);
        static int actionTypeDamage(status::CharacterStatus *actor, status::CharacterStatus *target);   // DQV: the actor too
        static void actionTypeInstantDeath(status::CharacterStatus *target);
        static void unkfunc_dqv_020208e4(status::CharacterStatus *target);
        static int actionTypeCallFriend(status::CharacterStatus *target);           // DQV
        static int unkfunc_dqv_0201fa1c(status::CharacterStatus *target);
        static void unkfunc_dqv_0201fab0();
        static int unkfunc_dqv_0201fb04(status::CharacterStatus *target);
        static int actionTypeAddStrength(status::CharacterStatus *target);          // DQV: the seeds
        static int actionTypeAddAgility(status::CharacterStatus *target);
        static int actionTypeAddProtection(status::CharacterStatus *target);
        static int actionTypeAddWisdom(status::CharacterStatus *target);
        static int actionTypeAddHpMax(status::CharacterStatus *target);
        static int actionTypeAddMpMax(status::CharacterStatus *target);
        static int actionTypeRecovery(status::CharacterStatus *target);
        static int actionTypeAddMP(status::CharacterStatus *target);
        static int actionTypeSubMP(status::CharacterStatus *actor,status::CharacterStatus *target);
        static void actionTypeMahokanta(status::CharacterStatus *target);
        static void actionTypeMahosute(status::CharacterStatus *target);
        static void actionTypeMahoton(status::CharacterStatus *target);
        static void unkfunc_dqv_020201e8(status::CharacterStatus *target);         // DQV
        static void unkfunc_dqv_020202ec(status::CharacterStatus *target);         // DQV
        static void unkfunc_dqv_02020444(status::CharacterStatus *target);
        static void unkfunc_dqv_0202053c(status::CharacterStatus *target);
        static int actionTypeCurse1(status::CharacterStatus *target);
        static int actionTypeCurse2(status::CharacterStatus *target);
        static int actionTypeCurse3(status::CharacterStatus *target);
        static int unkfunc_dqv_02020640(status::CharacterStatus *target);
        static int unkfunc_dqv_02020684(status::CharacterStatus *target);
        static void unkfunc_dqv_020206c8(status::CharacterStatus *target);
        static void unkfunc_dqv_020206f8(status::CharacterStatus *target);
        static void actionTypeFizzleZone(status::CharacterStatus *target);
        static void unkfunc_dqv_02020748(status::CharacterStatus *target);
        static void unkfunc_dqv_02020784(int flag);
        static int unkfunc_dqv_02020790(status::CharacterStatus *target);
        static int unkfunc_dqv_020207c4(status::CharacterStatus *target);
        static int unkfunc_dqv_02020800(status::CharacterStatus *target);
        static int unkfunc_dqv_02020850(status::CharacterStatus *target);
        static int unkfunc_dqv_020208dc();      // DQV: 1 (its caller passes no target)
        static int unkfunc_dqv_020208e0();      // DQV: 0
        static int unkfunc_dqv_020212a4(int actionIndex);                           // DQV: 0x47
        static int unkfunc_dqv_020212b0(int actionIndex);                           // DQV: 0x47, 0x191, 0x192, 0x1F3
        static int actionTypeSleep(status::CharacterStatus *target);
        static void actionTypePoison(status::CharacterStatus *target);
        static int actionTypeSpazz(status::CharacterStatus *target);
        static int actionTypeDefenceChange(status::CharacterStatus *target);
        static int actionTypeBaikiruto(status::CharacterStatus *target);           // DQV: returns
        static int abs(short value);           // DQV: in ActionBase.cpp
        static int actionTypeStatusClear(status::CharacterStatus *target);
        static int actionTypeAgilityChange(status::CharacterStatus *target);
        static void actionTypeAstoron(status::CharacterStatus *target);
        static void actionTypeConfusion(status::CharacterStatus *target);
        static void actionTypeDragoram(status::CharacterStatus *target);
        static void actionTypeManusa(status::CharacterStatus *target);
        static void actionTypeFubaha(status::CharacterStatus *target);
        static void actionTypeFeather(status::CharacterStatus *target);
        static int actionTypeLight(status::CharacterStatus *target);
        static void actionTypeDefence(status::CharacterStatus *target);
        static void actionTypePowerSave(status::CharacterStatus *target);
        static int  actionTypeRebirth(status::CharacterStatus *target);
        static int actionTypeMosyas(status::CharacterStatus *actor,status::CharacterStatus *target);
        static int actionTypeNone(status::CharacterStatus *actor, status::CharacterStatus *target);
        static void characterClearOut(status::CharacterStatus *chara, MonsterDrop drop);
        static void setMonsterChange(int flag);
        static bool isMonsterChange();
         
    };
}

namespace btl {
    struct BattleMonster;
    struct BattleMonsterDraw2;
}
struct BattleMonsterDrawParam {
    int unk_00;        // +0
    int unk_04;        // +4
    fx32 vz_;     // +8
    fx32 vy_;     // +0xC
    fx32 vx_;     // +0x10
    int unk_14;        // +0x14
};
extern BattleMonsterDrawParam g_BattleMonsterDrawParam;

