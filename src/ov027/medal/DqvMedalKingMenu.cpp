// Dragon Quest V: the medal king's greeting (overlay 27, DQV's own; the names are ours)
#include "ov027/DqvMedalKing.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int func_0201cb0c();        // DQV: the party's mini medals

THUMB void DqvMedalKingMenu::menuSetup()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    mode_ = 0;
    resetCaptureOffset();
    if (func_0201cb0c() == 0) {
        DqvMedalKing::showMessage(1, 20, 0);
        mode_ = 3;
        return;
    }
    TextAPI::setMACRO0(0x39, 0xf0000000, func_0201cb0c());
    DqvMedalKing::showMessage(1, 4, 0);
    g_TownMenuMessage.setYesNo();
    mode_ = 1;
}

THUMB void DqvMedalKingMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            switch (mode_) {
            case 1:
                DqvMedalKing::showMessage(5, 0, 0);
                g_TownMenuMessage.setMessageLastCursor(true);
                mode_ = 2;
                break;
            case 2:
                close();
                data_ov019_021848cc.open();
                break;
            case 3:
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                break;
            }
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            DqvMedalKing::showMessage(19, 0, 0);
            mode_ = 3;
        }
    }
}

ARM void DqvMedalKingMenu::menuDraw()
{
}

ARM void DqvMedalKingMenu::menuExecute()
{
}
