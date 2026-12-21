// Dragon Quest V: the slime race's counter (overlay 34, DQV's own; the names are ours)
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberCharaIndex(int member);       // DQV: the member's CharacterInitData record
void unkfunc_dqv_ov019_0217d53c(menu::MenuItem* item);  // the counter's four commands
void unkfunc_dqv_ov019_0217c12c();              // draws the commands
void unkfunc_dqv_ov019_0217c0e8(int coins, int gold);   // draws the money window

THUMB void DqvSlimeRaceCounterMenu::menuSetup()
{
    mode_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    ui_MsgSndSet(0x32);
}

THUMB void DqvSlimeRaceCounterMenu::menuExecute()
{
    if (mode_ == 2) {
        unkfunc_dqv_ov019_0217d53c(&menuItem_);
    }
}

THUMB void DqvSlimeRaceCounterMenu::menuDraw()
{
    if (mode_ == 2) {
        menuItem_.drawActive();
        unkfunc_dqv_ov019_0217c12c();
    }
    unkfunc_dqv_ov019_0217c0e8(status::g_Party.unk_24, status::g_Party.gold_);
}

THUMB void DqvSlimeRaceCounterMenu::menuUpdate()
{
    if (messageUpdate()) {
        commandUpdate();
    }
}

// 1 when the commands take input
THUMB int DqvSlimeRaceCounterMenu::messageUpdate()
{
    if (g_TownMenuMessage.isOpen() && !g_TownMenuMessage.isMessageWAITPROG()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return 0;
    }
    switch (mode_) {
    case 0:
        data_020f2f24.clear();
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xc9a92);
        g_TownMenuMessage.addMessageWAITKEY();
        mode_ = 2;
        break;
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(0xc9aee);
        g_TownMenuMessage.addMessageWAITKEY();
        mode_ = 2;
        break;
    case 7:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9a9a);
        mode_ = 8;
        break;
    case 8:
        return 1;
    case 2:
        return 1;
    case 3:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9a97);
        mode_ = 0xc;
        break;
    case 6:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9ab6, 0xc9ab7);
        mode_ = 0xc;
        break;
    case 10:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageCount(0xc9ae2, 10);
        mode_ = 1;
        break;
    case 11:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9af1);
        mode_ = 0xc;
        break;
    case 12:
        return 1;
    }
    return 0;
}

THUMB void DqvSlimeRaceCounterMenu::commandUpdate()
{
    switch (mode_) {
    case 2:
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            selectCommand();
        }
        break;
    case 8:
        startRace();
        break;
    case 12:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvSlimeRaceCounterMenu::selectCommand()
{
    int result = menuItem_.execInput();
    switch (result) {
    case 2:
        g_TownMenuMessage.clearMessageWAITPROG();
        g_TownMenuMessage.close();
        if (menuItem_.active_ == 0) {
            if (status::g_Party.unk_24 != 0) {
                data_020f2f24.resetMode5();
                mode_ = 7;
            } else {
                mode_ = 3;
            }
        }
        if (menuItem_.active_ == 1) {
            if (hasSlime()) {
                close();
                data_ov019_02184334.open();
            } else {
                mode_ = 6;
            }
        }
        if (menuItem_.active_ == 2) {
            mode_ = 10;
        }
        if (menuItem_.active_ == 3) {
            mode_ = 11;
        }
        break;
    case 3:
    case 4:
        mode_ = 11;
        break;
    case 5:
        if (menuItem_.active_ == 0) {
            menuItem_.active_ = 3;
        }
        break;
    case 6:
        if (menuItem_.active_ == 3) {
            menuItem_.active_ = 0;
        }
        break;
    }
    if (result != 0) {
        redraw_ = 1;
    }
    menuItem_.result_ = 0;
    menuItem_.lastresult_ = 0;
}

THUMB void DqvSlimeRaceCounterMenu::startRace()
{
    data_020f2f24.unk_44 = data_0209d6cc.mapNo_;
    data_0209d6cc.unkfunc_dqv_02009c70();
    close();
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
}

// 1 if a slime is in the party
THUMB int DqvSlimeRaceCounterMenu::hasSlime()
{
    setPartyMode(2);
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        if (CharacterInitData::get(getPartyMemberCharaIndex(i))->unk_38 == 0xde) {
            return 1;
        }
    }
    return 0;
}
