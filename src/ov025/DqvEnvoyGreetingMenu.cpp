// Dragon Quest V: a tag mode envoy's greeting in town (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Display.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDraw.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step

THUMB void DqvEnvoyGreetingMenu::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    town_ = data_020f0ed8.unkfunc_dqv_020425f0(TownPlayerManager::getSingleton()->searchMapUid_);
    DqvUnk020f2490::Entry* entry = data_020f2490.getEntry(town_);
    place_ = entry->unk_00;
    item_ = entry->unk_04;
    g_TownMenuMessage.openMessageForMENU();
    if (item_ == 0) {
        if (place_ == 0x27c) {
            g_TownMenuMessage.addMessage(0xcc5c6);
        } else {
            g_TownMenuMessage.addMessage(0xcc643);
        }
    } else if (place_ == 0x27c) {
        setGreeting(-1);
        g_TownMenuMessage.addMessageNOWAIT(0xcc5c6);
        g_TownMenuMessage.addMessageWAITKEY();
    } else {
        setGreeting(town_ - 27);
        g_TownMenuMessage.addMessageNOWAIT(0xcc63f);
        g_TownMenuMessage.addMessageWAITKEY();
    }
    setCaptureOffset(-4, 0);
}

THUMB void DqvEnvoyGreetingMenu::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME(&menuItem_);
}

THUMB void DqvEnvoyGreetingMenu::menuDraw()
{
    setPartyMode(1);
    if (item_ != 0) {
        if (place_ == 0x27c) {
            drawEnvoyCard(town_, 1, 1);
        } else {
            drawEnvoyCard(town_ - 27, 0, 1);
        }
    }
}

THUMB void DqvEnvoyGreetingMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
            cursor_.setup(1, 1, 1);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
            if (result == 0) {
                return;
            }
            if (result == 2 || result == 3) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
                resetCaptureOffset();
            }
            redraw_ = 1;
            return;
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
            resetCaptureOffset();
        }
    }
}

// the greeting's three lines for the message (-1: your own envoy)
THUMB void DqvEnvoyGreetingMenu::setGreeting(int envoy)
{
    char line1[0x40];
    char line2[0x40];
    char line3[0x40];
    DqvEnvoy* record;
    if (envoy == -1) {
        record = &data_020f0ed8.myEnvoy_;
    } else {
        record = data_020f0ed8.getEnvoy(envoy);
    }
    splitCommentLines(line1, line2, line3, (char*)record->comment_);
    TextAPI::setUserString(0, line1);
    TextAPI::setUserString(1, line2);
    TextAPI::setUserString(2, line3);
    if (envoy == -1) {
        TextAPI::setMACRO1(0x90, 0xd0000000, 0);
        TextAPI::setMACRO2(0x90, 0xd0000000, 1);
        TextAPI::setMACRO3(0x90, 0xd0000000, 2);
    } else {
        TextAPI::setMACRO1(0x94, 0xd0000000, 0);
        TextAPI::setMACRO2(0x94, 0xd0000000, 1);
        TextAPI::setMACRO3(0x94, 0xd0000000, 2);
    }
}
