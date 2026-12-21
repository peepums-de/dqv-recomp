// Dragon Quest V: the tag mode counter (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
void unkfunc_dqv_ov019_0217c458();              // draws the counter

THUMB void DqvSurechigaiRootMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    again_ = 1;
    mode_ = 5;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ = 0;
    data_020ef2f0.unk_18 = 0;
}

THUMB void DqvSurechigaiRootMenu::menuExecute()
{
    MenuTemplate_materiel::surechigaiRoot(&menuItem_, menuItem_.active_);
}

THUMB void DqvSurechigaiRootMenu::menuDraw()
{
    if (g_TownMenuMessage.isMessageWAITPROG()) {
        setPartyMode(1);
        unkfunc_dqv_ov019_0217c458();
        menuItem_.drawActive();
    }
}

THUMB void DqvSurechigaiRootMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (again_ == 1) {
                redraw_ = 1;
                again_ = 0;
                return;
            }
            cursor_.setup(1, 5, 5);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
            if (result == 0) {
                return;
            }
            if (result == 2) {
                g_TownMenuMessage.clearMessageWAITPROG();
                select();
            }
            if (result == 3) {
                g_TownMenuMessage.clearMessageWAITPROG();
                g_TownMenuMessage.close();
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc639);
                mode_ = 4;
            }
            redraw_ = 1;
            return;
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    if (again_ == 1) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xcc5d3);
        g_TownMenuMessage.addMessageWAITKEY();
    }
}

THUMB void DqvSurechigaiRootMenu::selectYes()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        if (again_ == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessageNOWAIT(0xcc635);
            g_TownMenuMessage.addMessageWAITKEY();
            mode_ = 5;
            return;
        }
        data_020ef2f0.unk_1c = 2;
        close();
        data_ov019_021854d4.open();
        data_ov019_021854d4.byTalk_ = 1;
        break;
    case 2:
        break;
    case 3:
        data_020ef2f0.unk_1c = 4;
        close();
        data_ov019_02185864.open();
        data_ov019_02185864.removing_ = 1;
        mode_ = 5;
        break;
    case 4:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvSurechigaiRootMenu::selectNo()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc631);
        again_ = 1;
        break;
    case 2:
    case 3:
        break;
    case 4:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->chapter_ = 0;
        break;
    }
}

THUMB void DqvSurechigaiRootMenu::select()
{
    g_TownMenuMessage.close();
    switch (menuItem_.active_) {
    case 0:
        mode_ = 0;
        if (data_020f0ed8.unkfunc_dqv_020424d0() == -1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc61c, 0xcc61d);
            mode_ = 1;
            again_ = 1;
            return;
        }
        data_020ef2f0.unk_1c = 1;
        data_020ef2f0.unk_18 = 12;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 1:
        mode_ = 1;
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xcc63b);
        g_TownMenuMessage.setYesNo(1);
        break;
    case 2:
        mode_ = 2;
        if (data_020f0ed8.unkfunc_dqv_020424b4() == 0) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc645);
            mode_ = 1;
            again_ = 1;
            return;
        }
        data_020ef2f0.unk_1c = 3;
        close();
        data_ov019_02185864.removing_ = 0;
        data_ov019_02185864.open();
        break;
    case 3:
        mode_ = 3;
        if (data_020f0ed8.unkfunc_dqv_020424b4() == 0) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc648);
            mode_ = 1;
            again_ = 1;
            return;
        }
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc623, 0xcc624, 0xcc625);
        break;
    case 4:
        mode_ = 4;
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc639);
        break;
    }
}
