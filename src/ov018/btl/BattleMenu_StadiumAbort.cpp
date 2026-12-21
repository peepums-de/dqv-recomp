// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_StadiumAbort.cpp, changed to DQV's
// (DQV's menu step call in place of setBattleMode)
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

ARM void BattleMenu_StadiumAbort::menuSetup()
{
}

ARM void BattleMenu_StadiumAbort::menuExecute()
{
}

ARM void BattleMenu_StadiumAbort::menuDraw()
{
    setPartyMode(2);
    drawPartyHpPercents();
}

ARM void BattleMenu_StadiumAbort::menuUpdate()
{
}
