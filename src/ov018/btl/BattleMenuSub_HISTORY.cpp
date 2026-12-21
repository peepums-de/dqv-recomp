// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenuSub_HISTORY.cpp, changed to DQV's
// (the party's size through DQV's accessor, read once; the history starts shown and updating)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size

THUMB void BattleMenuSub_HISTORY::menuSetup()
{
    setPartyMode(6);
    commandChara_ = -1;
    update_ = 1;
    history_ = 1;
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        Ov018Singleton_02173f9c::getSingleton()->flashStatus(i);
    }
}

THUMB void BattleMenuSub_HISTORY::menuExecute()
{
}

THUMB void BattleMenuSub_HISTORY::menuDraw()
{
    if (history_ != 0) {
        setPartyMode(2);
        drawBattleHistory(commandChara_);
    }
}

THUMB void BattleMenuSub_HISTORY::menuUpdate()
{
    setPartyMode(2);
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        if (Ov018Singleton_02173f9c::getSingleton()->flashStatus(i)) {
            redraw_ = 1;
        }
    }
    if (update_ != 0) {
        int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
        for (int i = 0; i < count; i++) {
            if (i == chara) {
                if (Ov018Singleton_02173f9c::getSingleton()->makePlayerHistory()) {
                    redraw_ = 1;
                }
            } else if (Ov018Singleton_02173f9c::getSingleton()->resetPlayerHistory(i)) {
                redraw_ = 1;
            }
        }
        if (isRedraw_ != 0) {
            redraw_ = 1;
            isRedraw_ = 0;
        }
    }
}
