// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenu_NGMESSAGE.cpp, changed to DQV's
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/HaveStatusInfo.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status


THUMB void BattleMenu_NGMESSAGE::menuSetup()
{
    messageID_ = 0;
    returnPos_ = 0;
}

THUMB void BattleMenu_NGMESSAGE::menuExecute()
{
}

THUMB void BattleMenu_NGMESSAGE::menuDraw()
{
}

THUMB void BattleMenu_NGMESSAGE::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            close();
            if (returnMenu_ == MENU_ACTIONMENU) {
                BattleMonsterNamePlate::getSingleton().init();
                BattleMonsterNamePlate::getSingleton().setMonster();
                gBattleMenu_ACTIONMENU.open();
                gBattleMenu_ACTIONMENU.pageItem_.active_ = returnPos_;
            } else {
                gBattleMenu_ROOT.open();
                gBattleMenu_ROOT.menuItem_.active_ = returnPos_;
            }
        }
        return;
    }
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (chara != -1) {
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberStatusInfo(chara)->haveStatus_.playerIndex_);
    }
    g_TownMenuMessage.openMessageForBATTLE();
    g_TownMenuMessage.addMessage(messageID_);
    g_TownMenuMessage.setMessageLastCursor(false);
}
