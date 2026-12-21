// Dragon Quest V: the tag mode envoys who came (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
void drawEnvoyCard(int index, int, int);   // draws the envoy asked about
void unkfunc_dqv_ov019_0217c47c(int page, int pageMax, int index, int model, int removing);    // draws the list

THUMB void DqvEnvoyListMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    count_ = data_020f0ed8.unkfunc_dqv_020424b4();
    cursor_.setup(2, 4, count_);
    step_ = 0;
    asking_ = 0;
}

THUMB void DqvEnvoyListMenu::menuExecute()
{
    int rest = count_ - cursor_.getPageNo() * 8;    // the envoys on this page and after
    MenuTemplate_materiel::suretigaiSelectChiaus(&menuItem_, menuItem_.active_, dss::clamp<int>(0, rest, 8));
}

THUMB void DqvEnvoyListMenu::menuDraw()
{
    setPartyMode(1);
    int index = cursor_.getIndex(menuItem_.active_);
    if (asking_ == 1) {
        drawEnvoyCard(index, 0, 0);
        return;
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        return;
    }
    int model = data_020f0ed8.getEnvoy(index)->unk_0c;
    if (count_ == 0) {
        index = -1;
    } else {
        menuItem_.drawActive();
        model = SurechigaiData::getModel(model);
    }
    unkfunc_dqv_ov019_0217c47c(cursor_.getPageNo(), cursor_.getPageMaxCount(), index, model, removing_);
}

THUMB void DqvEnvoyListMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (removing_ == 1) {
                if (stat == MENUBASE_STAT_OK) {
                    selectYes();
                } else {
                    selectNo();
                }
            }
        }
        return;
    }
    cursor_.setup(2, 4, count_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xcc635);
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_02184d4c.open();
    }
    if (result == 2 && removing_ == 1 && count_ != 0) {
        int index = cursor_.getIndex(menuItem_.active_);
        TextAPI::setUserString(0, (char*)data_020f0ed8.getEnvoy(index)->name_);
        TextAPI::setMACRO0(0x93, 0xd0000000, 0);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xcc629);
        g_TownMenuMessage.setYesNo();
        step_ = 1;
        asking_ = 1;
        setCaptureOffset(-4, 0);
    }
    redraw_ = 1;
}

THUMB void DqvEnvoyListMenu::selectYes()
{
    switch (step_) {
    case 0:
        resetCaptureOffset();
        break;
    case 1:
        data_020f0ed8.unkfunc_dqv_020423b8(cursor_.getIndex(menuItem_.active_));
        asking_ = 0;
        TextAPI::setMACRO0(0x93, 0xd0000000, 0);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc62a);
        if (data_020f0ed8.unkfunc_dqv_020424b4() == 0) {
            step_ = 2;
            return;
        }
        g_TownMenuMessage.addMessage(0xcc62b);
        menuItem_.active_ = 0;
        cursor_.setPageNo(0);
        step_ = 0;
        count_ = data_020f0ed8.unkfunc_dqv_020424b4();
        break;
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xcc635);
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_02184d4c.open();
        resetCaptureOffset();
        break;
    }
}

THUMB void DqvEnvoyListMenu::selectNo()
{
    switch (step_) {
    case 0:
        break;
    case 1:
        asking_ = 0;
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc62d);
        step_ = 2;
        resetCaptureOffset();
        break;
    case 2:
        break;
    }
}
