// Dragon Quest V: the tag mode envoy's look and number (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/GameStatus.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/MemberStore.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
void unkfunc_dqv_ov019_0217c4a4(int mode, int envoy, int page, int number);     // draws the envoy
void unkfunc_dqv_ov019_0217d7ac(menu::MenuItem* menuitem, int active);  // the number's digits

THUMB void DqvEnvoyLookMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(2, 4, 20);
    mode_ = 0;
    number_ = 0;
    shifted_ = 0;
    envoy_ = data_020f0ed8.myEnvoy_.unk_0c;
    envoy_ = SurechigaiData::get(envoy_)->unk_00;
    TextAPI::setUserString(0, (char*)data_020f0ed8.myEnvoy_.name_);
}

THUMB void DqvEnvoyLookMenu::menuExecute()
{
    switch (mode_) {
    case 0: {
        int active = menuItem_.active_;
        MenuTemplate_materiel::suretigaiSelectChiaus(&menuItem_, active, cursor_.getCountInPage());
        break;
    }
    case 1:
        unkfunc_dqv_ov019_0217d7ac(&menuItem_, menuItem_.active_);
        break;
    }
}

THUMB void DqvEnvoyLookMenu::menuDraw()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c4a4(mode_, envoy_, cursor_.getPageNo(), number_);
    if (mode_ <= 1) {
        menuItem_.drawActive();
    }
}

THUMB void DqvEnvoyLookMenu::menuUpdate()
{
    setPartyMode(1);
    if (shifted_ == 1) {
        setCaptureOffset(-4, 0);
        shifted_ = 0;
    }
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            switch (mode_) {
            case 2:
                TextAPI::setMACRO0(0x8f, 0xd0000000, 0);
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc5ae);
                mode_ = 3;
                break;
            case 3:
                close();
                data_ov019_0218616c.kind_ = 1;
                data_ov019_0218616c.open();
                resetCaptureOffset();
                break;
            case 4:
                data_020f0ed8.unkfunc_dqv_02042568();
                close();
                data_ov019_021854d4.open();
                if (byTalk_ == 1) {
                    data_ov019_021854d4.byTalk_ = 1;
                }
                resetCaptureOffset();
                break;
            }
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            switch (mode_) {
            case 2:
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc5b1);
                mode_ = 4;
                break;
            case 3:
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc5ba);
                mode_ = 4;
                break;
            }
        }
        return;
    }
    int step = 0;
    switch (mode_) {
    case 0:
        cursor_.setup(2, 4, 0x40);
        break;
    case 1:
        switch (menuItem_.active_) {
        case 0:
            step = 100000;
            break;
        case 1:
            step = 10000;
            break;
        case 2:
            step = 1000;
            break;
        case 3:
            step = 100;
            break;
        case 4:
            step = 10;
            break;
        case 5:
            step = 1;
            break;
        }
        cursor_.setup(6, 1, 6);
        break;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        select();
    }
    if (result == 3) {
        mode_--;
        if (mode_ < 0) {
            close();
            data_ov019_0218616c.kind_ = 0;
            data_ov019_0218616c.open();
        }
        if (mode_ == 0) {
            int look = data_020f0ed8.myEnvoy_.unk_0d - 1;
            int page = look / 8;
            look -= page * 8;                   // the place on the page
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            menuItem_.active_ = look;
            cursor_.setPageNo(page);
        }
        if (mode_ == 1) {
            menuItem_.active_ = 5;
        }
    }
    if (mode_ == 1) {
        if (result == 4) {
            number_ += step;
        }
        if (result == 5) {
            number_ -= step;
        }
        number_ = dss::clamp<int>(0, number_, 999999);
    }
    redraw_ = 1;
}

THUMB void DqvEnvoyLookMenu::select()
{
    switch (mode_) {
    case 0:
        mode_ = 1;
        data_020f0ed8.myEnvoy_.unk_0d = cursor_.getIndex(menuItem_.active_) + 1;
        menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_UP);
        menuItem_.active_ = 5;
        break;
    case 1:
        data_020f0ed8.myEnvoy_.setTitle(g_MemberStore[1].name_);  // DQV: the envoy's title
        data_020f0ed8.myEnvoy_.unk_08 = number_;
        data_020f0ed8.myEnvoy_.unk_04 = status::g_Game.getUniqueID();
        menuItem_.active_ = 0;
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xcc5ad);
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        shifted_ = 1;
        break;
    }
}
