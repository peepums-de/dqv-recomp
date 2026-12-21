// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MaterielMenu_SlotEnter.cpp, changed to DQV's
// (the question names the machine's coin, the minigame is DQV's global's; the inline menuDraw and
// menuExecute are emitted here in ARM)
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/text/TextAPI.hpp"
#include "ov000/town/TownPlayerManager.hpp"

int MaterielMenu_SlotEnter::machineSelect_;

THUMB void MaterielMenu_SlotEnter::menuSetup()
{
    enableFlag_ = 1;
    machine_ = machineSelect_;
}

THUMB void MaterielMenu_SlotEnter::setSlotType(int type)
{
    machineSelect_ = type;
    machine_ = type;
}

THUMB void MaterielMenu_SlotEnter::menuUpdate()
{
    enableUpdate();
}

THUMB void MaterielMenu_SlotEnter::enableUpdate()
{
    if (g_TownMenuMessage.isOpen() != 0) {
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            TownPlayerManager::getSingleton()->setLock(1);
            g_cmnPartyInfo.unk_dqv_9c = 1;
            data_0209d6cc.setMinigame(unkfunc_dqv_02029f78());
            data_0209d6cc.setGameStatus(machineSelect_);
            data_0209d6cc.unkfunc_dqv_02009c3c();
        } else if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        }
    } else {
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(0x6b, 0xf0000000, unkfunc_dqv_02029f78());
        g_TownMenuMessage.addMessage(0xc96aa);
        g_TownMenuMessage.setYesNo();
    }
}

THUMB int MaterielMenu_SlotEnter::unkfunc_dqv_02029f78()
{
    int coin;
    if (machineSelect_ < 5) {
        coin = 1;
    } else if (machineSelect_ < 9) {
        coin = 10;
    } else {
        coin = 100;
    }
    if (machineSelect_ == 0) {
        coin = 100;
    }
    return coin;
}
