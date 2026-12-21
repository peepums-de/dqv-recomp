#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "ov003/btl/BattleActor2.hpp"

namespace btl {
    struct BattleActorManager2 {
        enum EventType
            {                                      
            EventNone    = 0x0,
            Velorinman   = 0x1,
            EvilPriest   = 0x2,
            DeathPissaro = 0x3,
            End          = 0x4,
        };
        // DQV: 0x1A800 bytes (the constructor at 0x02133F1C)
        BattleActor2 actor_[20];                // 0x00000
        int actorCount_;                        // 0x1A7C0
        int turnCount_;                         // 0x1A7C4
        int escape_;                            // 0x1A7C8
        int escapeSuccess_;                     // 0x1A7CC
        int escapeCount_;                       // 0x1A7D0
        int eventFlag_;                         // 0x1A7D4
        EventType eventType_;                   // 0x1A7D8
        int unk_dqv_1a7dc;                      // 0x1A7DC
        int eventTile_;                         // 0x1A7E0 (setEventBattle)
        int eventEnd_;                          // 0x1A7E4
        FirstAttack firstAttack_;               // 0x1A7E8
        int monsterDeathCount_;                 // 0x1A7EC
        int monsterEscapeCount_;                // 0x1A7F0
        int monsterDisappearCount_;             // 0x1A7F4
        int winningStatus_;                     // 0x1A7F8
        short deathLog_;                        // 0x1A7FC
        BattleActorManager2();
        ~BattleActorManager2();
        static BattleActorManager2* getSingleton();
        void initialize();
        void selectActor();
        void selectActorPlayer();
        void selectActorMonster();
        BattleActor2* add(status::CharacterStatus* chara);
        void setActorOrder(int first);          // DQV: first: actions 0x49 and 0x4A go first
        void setupExplodeActors();            // DQV: the actors under status 0x22 (they explode: action 0x1DE)
        void setActorAction();
        int getActorCount();
        BattleActor2*  getBattleActor(int index);
        void execStartOfRound();
        void execEndOfRound();
        void retireActor();
        void checkDeathMonster();
        void clearDeadMonster(int all);
        void execStartOfBattle();
        void execEndOfBattle();
        int isBattleEnd(int demolition);        // DQV: a fallen party (or demolition) ends it as a wipeout
        void execMonsterDeath(int index);
        void execMonsterDeathForItem();
        int isActionEnable();
        void setFirstAttack(FirstAttack firstAttack);
        FirstAttack getFirstAttack();
        void clearFirstAttack();
        void setEscape(int flag);
        void setEventBattle(int flag, int tile);
        int isImpEventBattle();
        void addMonsterDeathCount(int count);
        int getMonsterDeathCount();
        void addMonsterEscapeCount(int count);
        int getMonsterEscapeCount();
        void addMonsterDisappearCount(int count);
        int getMonsterDisappearCount();
        void setMegazaruRing(status::UseActionParam* useActionParam);
        void unkfunc_dqv_02134ff4();            // DQV: after each turn (BattleTurn::cleanup)
        int isMonsterJoinable();             // DQV: after the spoils (GameFlag 0x8A, the encounter): another end step
    };
}
extern status::PlayerStatus dummyPlayer_;

