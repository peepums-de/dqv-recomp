
#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveBattleStatus.hpp"
#include "main/dss/DssUtils.hpp"

namespace status{
    
    struct CharacterStatus {
        enum DamageAnimation {
            NoAnim = 0,
            Damage = 1,
            Death = 2,
            Disappear = 3,
            MultiDamage = 4
        };

        enum DamageSound {
            NoSe = 0,
            KaishinSe = 1,
            TsukonSe = 2
        };

        CharacterType characterType_;
        HaveStatusInfo haveStatusInfo_;
        HaveBattleStatus haveBattleStatus_;
        int characterIndex_;
        int characterGroup_;
        int arrayIndex_;
        dss::BitFlaguint menuStatusFlag_;
        DamageAnimation damageAnimation_;
        DamageAnimation damageAnimationMulti_;
        DamageSound damageSound_;
        dss::BitFlaguint damageAnimationFlag_;
        dss::BitFlaguint type_;
        CharacterStatus();
        ~CharacterStatus();
        HaveStatusInfo& getHaveStatusInfo() { return haveStatusInfo_; }
        HaveBattleStatus& getHaveBattleStatus() { return haveBattleStatus_; }   // inline (no copy in the ROM): MonsterStatus's copy
        int getCharacterIndex() { return characterIndex_; }
        int getIconIndex() { return haveStatusInfo_.haveStatus_.getIconIndex(); }   // DQV
        // DQV: HaveStatus::isGrowType read from here (TextHook::checkPlayer)
        bool isGrowType() {
            if (haveStatusInfo_.haveStatus_.isGrowType()) {
                return true;
            }
            return false;
        }
        void setIconIndex(int icon) { haveStatusInfo_.haveStatus_.setIconIndex(icon); }   // DQV
        int isActionEnable();
        int isAttackEnable();                   // DQV: HaveStatusInfo's
        void setup(CharacterType type, int group, int index);
        void setMenuStatusFlag(status::HaveStatusInfo::DiffStatus status);
        void setNoneAnimation();
        void setDamageAnimation();
        void clearDamageAnimation();
        bool isDamageAnimation();
        void setAddDamageAnimation();
        void clearAddDamageAnimation();         // DQV
        void setDeathAnimation();
        void clearDeathAnimation();
        bool isDeathAnimation();
        void setDisappearAnimation();
        void clearDisappearAnimation();
        bool isDisappearAnimation();
        void setEscapeAnimation();
        void clearEscapeAnimation();
        bool isEscapeAnimation();
        void setRebirthAnimation();
        void clearRebirthAnimation();
        bool isRebirthAnimation();
 
       
        inline virtual void setMosyasChange(int monsterIndex);
        inline virtual void unkfunc_dqv_0200bb30(CharacterStatus* target);  // DQV: a sixth virtual (empty in PlayerStatus; a monster's Mosyas into a party member)
        inline virtual void setMosyasRelease();
        inline virtual bool isDeathDisable();
        virtual void print();    
        virtual void printAction();        
    };
}
