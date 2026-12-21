// Dragon Quest V: the tag mode menus (overlay 24, DQV's own; the names are ours)
#include "ov024/DqvTagModeMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/dss/Pad.hpp"
#include "main/text/TextAPI.hpp"

void unkfunc_dqv_ov019_0217d660(menu::MenuItem* item);     // the tag mode menu's buttons
void unkfunc_dqv_ov019_0217c2cc();                         // draws the tag mode menu
void unkfunc_dqv_ov019_0217c2f4();                         // draws the tag mode report
extern "C" void addSackItems(int item, int count);        // DQV: puts an item in the bag

// tag mode's state
struct DqvUnk020f33c8 {
    unsigned char unk_00[0x5c];
    int unk_5c;                                 // 0x5C  people met
    int unk_60;                                 // 0x60  their number
};
extern DqvUnk020f33c8 data_020f33c8;

extern menu::MenuBase data_ov019_0218410c;      // the menu shown after the results

THUMB void DqvTagModeMenu::menuSetup()
{
    item_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    item_.active_ = 0;
    mode_ = 0;
}

THUMB void DqvTagModeMenu::menuExecute()
{
    unkfunc_dqv_ov019_0217d660(&item_);
}

THUMB void DqvTagModeMenu::menuDraw()
{
    if (mode_ == 2) {
        unkfunc_dqv_ov019_0217c2cc();
        item_.drawActive();
    }
    if (mode_ == 5) {
        unkfunc_dqv_ov019_0217c2f4();
    }
}

THUMB void DqvTagModeMenu::menuUpdate()
{
    if (checkMessage()) {
        execMode();
    }
}

// shows the mode's message; 1 when the menu takes input
THUMB int DqvTagModeMenu::checkMessage()
{
    if (g_TownMenuMessage.isOpen() && !g_TownMenuMessage.isMessageWAITPROG()) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            redraw_ = 1;
        }
        return 0;
    }
    switch (mode_) {
    case 0:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessageNOWAIT(0xccd5a);
        g_TownMenuMessage.addMessageWAITKEY();
        mode_ = 2;
        break;
    case 2:
    case 5:
        return 1;
    case 4:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xccd5f);
        mode_ = 0;
        break;
    case 3:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessageCount(0xccd63, 9);
        mode_ = 0;
        break;
    }
    return 0;
}

THUMB void DqvTagModeMenu::execMode()
{
    switch (mode_) {
    case 2:
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            execInput();
        }
        break;
    case 5:
        if (dss::g_Pad.edge() == 1 || dss::g_Pad.edge() == 2 || dss::g_Pad.edge() == 0x800) {
            mode_ = 0;
            redraw_ = 1;
        }
        break;
    }
}

THUMB void DqvTagModeMenu::execInput()
{
    switch (item_.execInput()) {
    case menu::MenuItem::MENUITEM_RESULT_OK:
        selectCommand();
        g_TownMenuMessage.clearMessageWAITPROG();
        g_TownMenuMessage.close();
        redraw_ = 1;
        break;
    case menu::MenuItem::MENUITEM_RESULT_CANCEL:
    case menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL:
        g_TownMenuMessage.clearMessageWAITPROG();
        g_TownMenuMessage.close();
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case menu::MenuItem::MENUITEM_RESULT_UP:
        if (item_.active_ == 0) {
            item_.active_ = 3;
        }
        break;
    case menu::MenuItem::MENUITEM_RESULT_DOWN:
        if (item_.active_ == 3) {
            item_.active_ = 0;
        }
        break;
    }
    item_.result_ = 0;
    item_.lastresult_ = 0;
}

THUMB void DqvTagModeMenu::selectCommand()
{
    switch (item_.active_) {
    case 0:     // start tag mode
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020f3348.unkfunc_dqv_02043a4c();
        data_0209d6cc.unkfunc_dqv_02009cac();
        break;
    case 1:     // the report
        if (data_020f3348.record_[0].unk_04 == 0) {
            mode_ = 4;
        } else {
            mode_ = 5;
        }
        break;
    case 2:     // the explanation
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0);
        mode_ = 3;
        break;
    case 3:     // quit
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvTagModeResultMenu::menuSetup()
{
    index_ = 0;
    unk_20 = 0;
    hasItems_ = 0;
    data_020ef2f0.unk_18 = 0;
    mode_ = 0;
}

THUMB void DqvTagModeResultMenu::menuExecute()
{
}

THUMB void DqvTagModeResultMenu::menuDraw()
{
}

THUMB void DqvTagModeResultMenu::menuUpdate()
{
    if (checkMessage()) {
        execMode();
    }
}

THUMB void DqvTagModeResultMenu::execMode()
{
    int i;
    switch (mode_) {
    case 0:
        unk_20 = 0;
        hasItems_ = 0;
        if (data_020f33c8.unk_5c != 0) {
            mode_ = 1;
            unk_20 = 1;
        } else {
            mode_ = 2;
        }
        for (i = 0; i < 17; i++) {
            if (data_020f3348.entry_[i].unk_04 > 0 && data_020f3348.entry_[i].unk_00 != 0) {
                hasItems_ = 1;
            }
        }
        break;
    case 4:
        for (; index_ < 17; index_++) {
            if (data_020f3348.getEntry(index_)->unk_04 > 0 && data_020f3348.getEntry(index_)->unk_00 != 0) {
                break;
            }
        }
        mode_ = 3;
        break;
    case 5:
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_ov019_0218410c.open();
        break;
    }
}

// shows the mode's message; 1 when it waits
THUMB int DqvTagModeResultMenu::checkMessage()
{
    int i;
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            redraw_ = 1;
        }
        return 0;
    }
    switch (mode_) {
    case 0:
    case 4:
    case 5:
        return 1;
    case 1:
        TextAPI::setMACRO0(0x95, 0xf0000000, data_020f33c8.unk_60);
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xccd6f);
        mode_ = 5;
        if (hasItems_) {
            g_TownMenuMessage.addMessage(0xccd70);
            mode_ = 4;
        }
        break;
    case 2:
        TextAPI::setMACRO0(0x95, 0xf0000000, data_020f33c8.unk_60);
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xccd75);
        mode_ = 5;
        if (hasItems_) {
            g_TownMenuMessage.addMessage(0xccd76);
            mode_ = 4;
        }
        break;
    case 3:
        g_TownMenuMessage.openMessageForMENU();
        if (index_ >= 17) {
            g_TownMenuMessage.addMessage(0xccd85);
            mode_ = 5;
            break;
        }
        TextAPI::setMACRO0(10, 0x40000000, data_020f3348.getEntry(index_)->unk_00);
        TextAPI::setMACRO0(0x54, 0xf0000000, data_020f3348.getEntry(index_)->unk_04);
        if (data_020f3348.getEntry(index_)->unk_04 > 1) {
            g_TownMenuMessage.addMessage(0xccd83);
            for (i = 0; i < data_020f3348.getEntry(index_)->unk_04; i++) {
                addSackItems(data_020f3348.getEntry(index_)->unk_00, 1);
            }
        } else {
            g_TownMenuMessage.addMessage(0xccd84);
            addSackItems(data_020f3348.getEntry(index_)->unk_00, 1);
        }
        index_++;
        mode_ = 4;
        break;
    }
    return 0;
}
