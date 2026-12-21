#pragma once
#include "GameInfo.hpp"
#include <globaldefs.h>
#include "main/profile/Profile.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/ActionDefence.hpp"
#include "main/status/StatusChange.hpp"
#include "main/dss/DssUtils.hpp"

struct HaveBattleStatus;
struct UseItem;

namespace status{
    struct HaveStatusInfo {
        enum Condition {
            ALIVE = 0,
            DEAD = 1,
            SLEEP = 2,
            CONFUSION = 3,
            SPAZZ = 4,
            SPELL = 5,
            POISON = 6
        };
        enum DiffStatus {
            BeforeAction = 0,
            ExecuteAction = 1,
            ResultAction = 2,
            SpecialAction = 3,
            MaxAction = 3
        };
        enum MenuStatusChange {
            Manusa = 0,
            Mahoton = 1,
            Sleep = 2,
            Confusion = 3,
            Spazz = 4,
            Poison = 5,
            MaxStatus = 6
        };
        struct StatusFlag {
            unsigned int flag_;
            StatusFlag() { flag_ = 0; }
        };
        // DQV's layout (0x42C bytes; 0x0200ded0-0x020105d0): the battle values come
        // before haveStatus_, actionDefence_ moved up, two more status words, a third
        // flag word; DQIV's battleCommand_, mahokantaEffectValue_, addDamage_,
        // rebirthFlag_ not found. The flag accessors are named after DQIV's where the
        // word and bit agree, else by address
        int hp_[4];                             // 0x000
        int mp_[4];                             // 0x010
        StatusFlag status_[8];                  // 0x020 DQV: 8
        CharacterType characterType_;           // 0x040
        int index_;                             // 0x044
        HaveBattleStatus* haveBattleStatus_;    // 0x048
        ActionDefence actionDefence_;           // 0x04C
        int effectValue_;                       // 0x078
        int effectValueMax_;                    // 0x07C
        int effectValueMin_;                    // 0x080 (the debug page: damage min)
        int effectCount_;                       // 0x084 (setUseActionEffectValue counts the damage)
        int specialTargetDamage_;               // 0x088
        int spTargetCount_;                     // 0x08C DQV: "SPTARGET CNT" on the debug page (0x0200f408 adds one)
        int unk_dqv_90;                         // 0x090
        int drawCtrlId_;                        // 0x094 (BattleMonsterMask)
        int noDamage_;                          // 0x098 (setHp checks it)
        int unk_dqv_9c;                         // 0x09C (zeroed by the constructor; set: setEquipment equips an equipped item again)
        int unk_dqv_a0;                         // 0x0A0
        short defenceChange_;                   // 0x0A4
        short agilityChange_;                   // 0x0A6
        short attackChange_;                    // 0x0A8
        dss::BitFlag<unsigned int> flag_;       // 0x0AC
        dss::BitFlag<unsigned int> flag2_;      // 0x0B0
        dss::BitFlag<unsigned int> flag3_;      // 0x0B4 DQV
        dss::BitFlag<unsigned int> battleFlag_; // 0x0B8
        HaveStatus haveStatus_;                 // 0x0BC
        HaveItem haveItem_;                     // 0x0F4
        HaveAction haveAction_;                 // 0x130
        HaveEquipment haveEquipment_;           // 0x1A4
        StatusChange statusChange_;             // 0x1C4
        int unk_dqv_428;                        // 0x428 (zeroed by the constructor)
        static dss::Flag globalFlag_;          // data_020A1030 (execStartOfBattle clears it)
        // DQV: HaveStatus::isGrowType read from here (BattleMenu_ARRAYMENU::judgeArray)
        HaveStatus& getHaveStatus() { return haveStatus_; }       // inline (no copy in the ROM): MonsterStatus's copies
        HaveAction& getHaveAction() { return haveAction_; }
        StatusChange& getStatusChange() { return statusChange_; }
        int getDrawCtrlId() { return drawCtrlId_; }
        bool isGrowType() {
            int can = 0;
            unsigned char t = (unsigned char)haveStatus_.type_ + 0xff;
            if (t <= 4 && (0x13 & (1 << t))) {
                can = 1;
            }
            return can;
        }
        HaveStatusInfo();
        ~HaveStatusInfo();
        void setup(int index, int flag);
        void setupMonster(int index);
        void store();
        void setupStatus(int index, bool flag);
        void setupActionDefencePlayer();
        void setupActionDefence(int index, int flag);
        int getIconIndex();
        int getUnk12();
        static int unkfunc_dqv_0200e26c();
        static int unkfunc_dqv_0200e2ac();
        static int unkfunc_dqv_0200e2ec();
        static int unkfunc_dqv_0200e32c();
        void levelup(int level);
        unsigned short getStrength(int effect);
        unsigned char getAgility(int effect);
        short getAgilityChange();
        void clearAgilityChange();
        unsigned int getProtection(int effect);
        unsigned int getWisdom(int effect);
        unsigned char getLuck(int effect);
        int getExp();
        void addExp(int exp);
        int getLevelupExp();
        int getGold();
        void setHp(unsigned short hp);
        short getHp();
        void addBaseHp(int hp);
        void execDeath();
        void setHpMax(unsigned short hp);
        unsigned short getHpMax();
        void addHpMax(int hp);
        void setMp(unsigned short mp);
        unsigned short getMp();
        void addMp(int mp);
        void setMpMax(unsigned short mp);
        unsigned short getMpMax();
        void clearHpInBattle();
        void addHpInBattle(DiffStatus status, int hp);
        void clearMpInBattle();
        void addMpInBattle(DiffStatus status, int mp);
        void clearStatusChangeInBattle();
        void setStatusChangeInBattle(DiffStatus status);
        unsigned short getAttack(int effect);
        unsigned int getBaseAttack();
        unsigned int setAttackChange();
        short getAttackChange();
        unsigned short getBaseDefence();
        unsigned short getDefence(int effect);
        short setDefenceChange(int actionIndex);
        short getDefenceChange();
        void clearDefenceChange();
        unsigned char getChangeStrength(int itemIndex);
        unsigned char getChangeAgility(int itemIndex);
        unsigned char getChangeWisdom(int itemIndex);
        unsigned char getChangeLuck(int itemIndex);
        short getChangeAttack(int itemIndex);
        short getChangeDefence(int itemIndex);
        int setNearDeath();
        bool isDeath();
        void setDeath();
        void rebirth();
        bool isPoison();
        void setPoison();
        void detoxPoison();
        bool isSpell();
        void unkfunc_dqv_0200f148();
        void setEquipment(int index);
        void resetEquipment1(int index);
        void resetEquipment2(ItemType itemType);
        void clearAllItem();
        int setItemEquipment(int itemId);
        bool isEquipEnable(int itemIndex);
        void execThrow(int index);
        void recovery();
        void revival();
        void setUseActionEffectValue(int value);
        void setSpecialTargetDamage(int value);
        int getSpecialTargetDamage();
        void addSpTargetCount();
        int getSpTargetCount();
        void setFubahaFlag(bool flag);
        bool isFubahaFlag();
        void setDisappearFlag(bool flag);
        bool isDisappearFlag();
        void setMosyasExec(bool flag);
        bool isMosyasExec();
        void setMosyasRelease(bool flag);
        bool isMosyasRelease();
        void unkfunc_dqv_0200f4f8(bool flag);
        bool unkfunc_dqv_0200f524();
        void setSleepAttack(bool flag);
        bool isSleepAttack();
        void setMultiAttack(bool flag);
        bool isMultiAttack();
        void setCallFriend(bool flag);
        bool isCallFriend();
        void setWeaponAddDamage(bool flag);
        bool isWeaponAddDamage();
        void setConfuseMissAttack(bool flag);
        bool isConfuseMissAttack();
        void setAddEffectSleep(bool flag);
        void setAddEffectSpazz(bool flag);
        void setAddEffectPoison(bool flag);
        void setAddEffectRecovery(bool flag);
        bool isAddEffectRecovery();
        void setAddEffectMahotora(bool flag);
        bool isAddEffectMahotora();
        void setAddEffectDamage(bool flag);
        bool isAddEffectDamage();
        void setTargetJouk(bool flag);
        bool isTargetJouk();
        void unkfunc_dqv_0200f7fc(bool flag);
        void setKillMyself(bool flag);
        bool isKillMyself();
        void setMonsterChange(bool flag);
        bool isMonsterChange();
        void setBaikirutoDisable(bool flag);
        void setFirstMosyas(bool flag);
        bool isFirstMosyas();
        void setMahokantaCounter(bool flag);
        bool isMahokantaCounter();
        void setCounterDamage(bool flag);
        void setDamage(bool flag);
        bool isDamage();
        void setLastActor(bool flag);
        void setAddMahotoraExecute(bool flag);
        bool isAddMahotoraExecute();
        void setDamageMyself(bool flag);
        bool isDamageMyself();
        void setSelfImmolation(bool flag);
        bool isSelfImmolation();
        void setFirstKaishin(bool flag);
        void setSecondKaishin(bool flag);
        bool isSecondKaishin();
        void setStatusChangeRelease(bool flag);
        bool isStatusChangeRelease();
        void setAstoron(bool flag);
        bool isAstoron();
        void setMpFailure(bool flag);
        bool isMpFailure();
        void setMahotoneFailure(bool flag);
        void setMegazaruRebirth(bool flag);
        bool isMegazaruRebirth();
        void setMegazaruRecovery(bool flag);
        void setZaorikuRebirth(bool flag);
        void setImmidiateDeath(bool flag);
        bool isImmidiateDeath();
        void setExecuteMeganteRing(bool flag);
        bool isExecuteMeganteRing();
        void setMeganteRing(bool flag);
        void setDisableTextureCache(bool flag);
        bool isDisableTextureCache();
        bool unkfunc_dqv_0200fd34();
        bool unkfunc_dqv_0200fd48();
        void unkfunc_dqv_0200fd5c(bool flag);
        bool unkfunc_dqv_0200fd88();
        void unkfunc_dqv_0200fd9c(bool flag);
        bool unkfunc_dqv_0200fdc8();
        void unkfunc_dqv_0200fddc(bool flag);
        bool unkfunc_dqv_0200fe08();
        void unkfunc_dqv_0200fe1c(bool flag);
        bool unkfunc_dqv_0200fe48();
        void unkfunc_dqv_0200fe5c(bool flag);
        bool unkfunc_dqv_0200fe88();
        void unkfunc_dqv_0200fe9c(bool flag);
        bool unkfunc_dqv_0200fec8();
        void unkfunc_dqv_0200fedc(bool flag);
        bool unkfunc_dqv_0200ff08();
        void unkfunc_dqv_0200ff1c(bool flag);
        bool unkfunc_dqv_0200ff48();
        void unkfunc_dqv_0200ff5c(bool flag);
        bool unkfunc_dqv_0200ff88();
        void unkfunc_dqv_0200ff9c(bool flag);
        bool unkfunc_dqv_0200ffc8();
        void unkfunc_dqv_0200ffdc(bool flag);
        bool unkfunc_dqv_02010008();
        void setMosyasTarget(bool flag);
        bool isMosyasTarget();
        void unkfunc_dqv_02010050(bool flag);
        void unkfunc_dqv_0201007c(bool flag);
        bool unkfunc_dqv_020100a8();
        void unkfunc_dqv_020100bc(bool flag);
        bool unkfunc_dqv_020100e8();
        void setAllKaishin(bool flag);
        bool isAllKaishin();
        void unkfunc_dqv_02010130(bool flag);
        bool unkfunc_dqv_02010154();
        void unkfunc_dqv_02010168(bool flag);
        bool unkfunc_dqv_0201018c();
        void unkfunc_dqv_020101a0(bool flag);
        bool unkfunc_dqv_020101c4();
        void unkfunc_dqv_020101d8(bool flag);
        bool unkfunc_dqv_020101fc();
        void unkfunc_dqv_02010210(bool flag);
        void unkfunc_dqv_02010234(bool flag);
        bool unkfunc_dqv_02010260();
        void unkfunc_dqv_02010274(bool flag);
        bool unkfunc_dqv_02010298();
        void unkfunc_dqv_020102ac(bool flag);
        bool unkfunc_dqv_020102d8();
        void unkfunc_dqv_020102ec(bool flag);
        bool unkfunc_dqv_02010318();
        static void setGlbMeganteRing(bool flag);
        static bool isGlbMeganteRing();
        static void setGlbMegazaruRing(bool flag);   // DQV 0x0203CF10
        static void unkfunc_dqv_02010360(bool flag);
        static bool unkfunc_dqv_02010380();
        void setDrawCtrlId(int id);
        void releaseMosyas();
        void execStartOfBattle();
        int isActionEnable();
        int isAttackEnable();
        int unkfunc_dqv_02010514();
        int unkfunc_dqv_0201056c();
    };
}
