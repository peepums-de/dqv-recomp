// Dragon Quest V: Luida's place, viewing the party (overlay 33, DQV's own; the names are ours)
#include "ov033/DqvLuidaMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate_Common.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

extern "C" int partyMemberHasSpells(int member);       // DQV: 1 if the member has details to show
void unkfunc_dqv_ov019_0217c380(int mode, int page, int maxPage, int a);   // draws the party

THUMB void DqvLuidaViewMenu::menuSetup()
{
    setPartyMode(1);
    data_020ef2f0.unk_10 = 2;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, getPartyMemberCount(0));
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    mode_ = 0;
    updateSE();
}

THUMB void DqvLuidaViewMenu::menuExecute()
{
    MenuTemplate_Common::COMMON_ITEM_ICON32_5x1(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void DqvLuidaViewMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(1);
        int maxPage = navigator_.getPageMaxCount() - 1;
        unkfunc_dqv_ov019_0217c380(mode_, navigator_.getPageNo(), maxPage, 8);
        menuItem_.drawActive();
    }
}

THUMB void DqvLuidaViewMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (mode_ == 0) {
                leave();
            } else {
                mode_ = 0;
            }
        }
        return;
    }
    navigator_.setup(5, 1, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int member = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->member_ = member;
        if (result == 3) {
            g_TownMenuMessage.openMessageForTALK();
            if (mode_ == 0) {
                leave();
            } else {
                g_TownMenuMessage.addMessage(getMessage(0x1b));
            }
        }
        if (result == 2) {
            if (mode_ == 0) {
                if (partyMemberHasSpells(member) == 1) {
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

THUMB int DqvLuidaViewMenu::getMessage(int index)
{
    return LuidaMessageData::get(index)->message_;
}

// choosing a member makes a sound only when there is something to show
THUMB void DqvLuidaViewMenu::updateSE()
{
    int enable = 0;
    if (partyMemberHasSpells(unkfunc_dqv_ov019_0217c5ac()->member_) == 1) {
        enable = 1;
    }
    menuItem_.enableSE_ = enable;
}

THUMB void DqvLuidaViewMenu::leave()
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0x1c));
    g_TownMenuMessage.addMessageWAITKEY();
    close();
    data_ov019_02184f9c.command_ = 2;
    data_ov019_02184f9c.open();
}
