// Dragon Quest V: viewing the members the monster keeper has (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size (with unk_10 1: the members kept)
extern "C" int partyMemberHasSpells(int member);       // DQV: 1 if the member has details to show
void unkfunc_dqv_ov019_0217c380(int mode, int page, int maxPage, int a);   // draws the members

THUMB void DqvJisanViewMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 1;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    cursor_.setupBase();
    cursor_.setup(5, 1, getPartyMemberCount(0));
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    mode_ = 0;
    updateSE();
}

THUMB void DqvJisanViewMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, cursor_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvJisanViewMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        int maxPage = cursor_.getPageMaxCount() - 1;
        unkfunc_dqv_ov019_0217c380(mode_, cursor_.getPageNo(), maxPage, 2);
        menuItem_.drawActive();
    }
}

THUMB void DqvJisanViewMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 0) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
                g_TownMenuMessage.addMessageWAITKEY();
                close();
                data_ov019_021850c4.command_ = 2;
                data_ov019_021850c4.open();
            } else {
                mode_ = 0;
            }
        }
        return;
    }
    cursor_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
    if (result != 0) {
        int active = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->setMember(cursor_.getIndex(active));
        if (result == 3) {
            g_TownMenuMessage.openMessageForTALK();
            if (mode_ == 0) {
                g_TownMenuMessage.addMessage(getMessage(0x47));
            } else {
                g_TownMenuMessage.addMessage(getMessage(0x1e));
            }
        }
        if (result == 2) {
            if (mode_ == 0) {
                if (partyMemberHasSpells(cursor_.getIndex(active)) == 1) {
                    mode_ = 1;
                }
            } else {
                mode_ = 0;
            }
        }
        updateSE();
        redraw_ = 1;
    }
}

THUMB int DqvJisanViewMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}

// the cursor sounds only on a member with details
THUMB void DqvJisanViewMenu::updateSE()
{
    int enable = 0;
    if (partyMemberHasSpells(unkfunc_dqv_ov019_0217c5ac()->member_) == 1) {
        enable = 1;
    }
    menuItem_.enableSE_ = enable;
}
