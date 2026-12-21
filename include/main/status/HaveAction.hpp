#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/Action.hpp"


namespace status {
    // DQV's: 18 actions, learned by level from the level table (HaveStatus::getLevelupInfo);
    // kept in the member store (g_MemberStore[].haveAction_)
    struct HaveAction {
        enum ActionMode 
        {
            TownMode   = 0,
            BattleMode = 1,
        };

        Action newAction_[18];                  // 0x00
        unsigned short index_;                  // 0x6C  the party member's index
        unsigned short charaIndex_;             // 0x6E  its level table (the record's byte 1)
        unsigned short level_;                  // 0x70  the level learned up to
        // the levels at which member 1 learned actions 0x81 and 0x42 (they come with the save)
        static int learnedLevel81_;
        static int mode_;
        static int learnedLevel42_;
        HaveAction();
        ~HaveAction();
        static void setBattleMode();
        static int isBattleMode();
        static void setTownMode();
        static int isTownMode();
        static ActionMode getActionMode();
        static void setActionMode(ActionMode md);
        void setup(int index, int flag);                  // DQV: from the member store
        void store(int index);                  // DQV: into the member store
        void clear();
        void levelup(int level, int flag);      // DQV: flag: learned quietly (not remembered as new)
        void levelup(int level);
        void unkfunc_dqv_0200da4c(int level, int learnedLevel81, int learnedLevel42);  // DQV: from the save
        void unkfunc_dqv_0200da78(int index, int level, int flag);  // DQV: DQIV's levelup arguments, but quiet
        void add(int battleAction, int usuallyAction, int flag);
        int getAction(int index);
        int getCount();
        int getAllCount();
        int getHaveAction(int index);
        int isAction(int actionIndex);
        int getRememberingAction();
        void unkfunc_dqv_0200dca8();            // DQV: every action's remembering cleared
    };
}