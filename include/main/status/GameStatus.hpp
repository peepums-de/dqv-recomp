#pragma once
#include <globaldefs.h>
#include "nitro/os/os_owner.h"
#include "main/dss/Random.hpp"
#include "GameInfo.hpp"


namespace status{
    struct GameStatus {
        Language language;
        unsigned int playTime_;
        unsigned int uniqueID_;
        GameStatus();
        ~GameStatus();
        void initialize();                      // DQV: play time 0
        unsigned int getPlayTime();
        unsigned int getUniqueID();
        void resetUniqueID();
        void setPlayTime(unsigned int Playtime);
        void setUniqueID(unsigned int id);
        void addPlayTime(unsigned int time);
        void setLanguage(Language lang);        // DQV
        Language unkfunc_0216e3f0() { return language; }
    };
    extern GameStatus g_Game; //data_020d0bc0
}
