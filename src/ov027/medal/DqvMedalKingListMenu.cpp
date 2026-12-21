// Dragon Quest V: the medal king's prizes (overlay 27, DQV's own; the names are ours)
#include "ov027/DqvMedalKing.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void DqvMedalKingListMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    mode_ = 0;
    setCaptureOffset(-4, 0);
}

THUMB void DqvMedalKingListMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CELECT_BUY(&menuItem_, menuItem_.active_, 6);
}

THUMB void DqvMedalKingListMenu::menuDraw()
{
    if (!g_TownMenuMessage.isOpen()) {
        setPartyMode(1);
        drawShopBuyScreen(2);
        menuItem_.drawActive();
    }
}

THUMB void DqvMedalKingListMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            switch (mode_) {
            case 0:
                break;
            case 1:
                DqvMedalKing::showMessage(5, 0, 0);
                mode_ = 0;
                break;
            case 2:
                resetCaptureOffset();
                close();
                data_ov019_0218444c.open();
                break;
            case 3:
                resetCaptureOffset();
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                break;
            }
        }
        if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            DqvMedalKing::showMessage(19, 0, 0);
            mode_ = 3;
        }
        return;
    }
    navigator_.setup(1, 6, 6);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        unkfunc_dqv_ov019_0217c5ac()->setIndex((signed char)menuItem_.active_);
        if (result == 3) {
            DqvMedalKing::showMessage(18, 0, 0);
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
        }
        if (result == 2) {
            if (DqvMedalKing::canAfford() == true) {
                TextAPI::setMACRO0(0xa, 0x40000000, DqvMedalKing::getPrizeItem());
                DqvMedalKing::showMessage(7, 8, 0);
                g_TownMenuMessage.setMessageLastCursor(true);
                mode_ = 2;
            } else {
                DqvMedalKing::showMessage(6, 18, 0);
                g_TownMenuMessage.setYesNo();
                mode_ = 1;
            }
        }
        redraw_ = 1;
    }
}
