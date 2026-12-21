// Dragon Quest V: the tag mode envoy's object (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void DqvEnvoyObjectMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(6, 2, 0x40);
    mode_ = 0;
    again_ = 1;
    byTalk_ = 0;
    data_020f0ed8.unkfunc_dqv_020424f0();
}

THUMB void DqvEnvoyObjectMenu::menuExecute()
{
    int active = menuItem_.active_;
    MenuTemplate_materiel::surechigaiSelectObject(&menuItem_, active, cursor_.getCountInPage());
}

THUMB void DqvEnvoyObjectMenu::menuDraw()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isMessageWAITPROG()) {
        int active = menuItem_.active_;
        drawTagModeAmbassadorScreen(mode_, active, cursor_.getPageNo(), cursor_.getPageMaxCount());
        menuItem_.drawActive();
    }
    if (mode_ == 1) {
        drawTagModeAmbassadorScreen(mode_, SurechigaiData::getModel(data_020f0ed8.myEnvoy_.unk_0c),
                                    cursor_.getPageNo(), cursor_.getPageMaxCount());
    }
}

THUMB void DqvEnvoyObjectMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (again_ == 1) {
                redraw_ = 1;
                again_ = 0;
                return;
            }
            cursor_.setup(6, 2, 0x40);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
            if (result == 0) {
                return;
            }
            if (result == 2) {
                int index = cursor_.getIndex(menuItem_.active_);
                if (data_020f0ed8.unk_14b8[index] == 1) {
                    g_TownMenuMessage.clearMessageWAITPROG();
                    g_TownMenuMessage.close();
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(0xcc5a8);
                    data_020f0ed8.myEnvoy_.unk_0c = index + 1;
                    mode_ = 1;
                }
            }
            if (result == 3 && byTalk_ == 1) {
                g_TownMenuMessage.close();
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc631);
                mode_ = 2;
                return;
            }
            redraw_ = 1;
            return;
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (mode_ == 2) {
                close();
                data_ov019_02184d4c.open();
                data_020f0ed8.unkfunc_dqv_02042568();
                data_020f0ed8.unkfunc_dqv_020425e0();
                return;
            }
            if (again_ == 0) {
                close();
                data_ov019_0218616c.kind_ = 0;
                data_ov019_0218616c.open();
            }
        }
        return;
    }
    if (again_ == 1) {
        g_TownMenuMessage.openMessageForTALK();
        if (byTalk_ == 1) {
            g_TownMenuMessage.addMessage(0xcc63c);
        } else {
            g_TownMenuMessage.addMessage(0xcc5a3, 0xcc5a4);
        }
        g_TownMenuMessage.addMessageWAITKEY();
    }
}
