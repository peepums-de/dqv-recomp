// Dragon Quest V: from DQIV-DECOMP's src/ov027/MaterielMenu_CHURCH/MaterielMenu_CHURCH_ROOT.cpp, changed to DQV's
#include "ov026/MaterielMenu_CHURCH.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_SAVE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/ShopList.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"

namespace MenuTemplate_materiel {
    void MATERIEL_CHURCH_ROOT(menu::MenuItem* menuitem, int maxCommand, int active);
}
void drawChurchScreen(int activeCommand, int firstFlag);

extern MaterielMenu_SAVE data_ov019_02185c48;
extern menu::MenuBase data_ov019_02183f3c;      // DQV: not named yet (the church's second command)

int MaterielMenu_CHURCH_ROOT::s_priest = 1;
int MaterielMenu_CHURCH_ROOT::s_sisterVoice;

THUMB void MaterielMenu_CHURCH_ROOT::menuSetup()
{
    status::g_Party.setBattleMode();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    activeCommand_ = -1;
    firstFlag_ = 1;
    listPending_ = 1;
    churchType_ = status::g_Shop.getChurchType(0);
    navigator_.setupBase();
    menuItem_.active_ = 0;
    setupChurch();
    timeType_ = data_020d4478.getTimeZone();
    if (data_020ef2f0.unk_18 == 1) {
        activeCommand_ = 7;
    }
}

THUMB void MaterielMenu_CHURCH_ROOT::setupChurch()
{
    int sister = false;
    s_sisterVoice = 0;
    MapChurchData::load();
    for (int i = 0; i < MapChurchData::s_table.count_; i++) {
        int mapNo = MapChurchData::get(i)->mapNo_;
        if (mapNo == data_0209d6cc.mapNo_) {
            int month = (char)((MapChurchData::get(i)->flags_ & 0xe0) >> 5);
            if (month == 0 || month == data_020d4718.unk_04) {
                int time = (char)((MapChurchData::get(i)->flags_ & 0x1c) >> 2);
                if (time != 0) {
                    if (time == 4) {
                        time = 2;
                    } else {
                        time = 1;
                    }
                }
                if (time == 0 || time == data_020d4478.unkfunc_dqv_02031f2c()) {
                    sister = (char)(MapChurchData::get(i)->flags_ & 1);
                    break;
                }
            }
        }
    }
    MapChurchData::unload();
    s_priest = sister == 0 ? 1 : 0;
    if (data_0209d6cc.mapNo_ == 0x27c) {
        s_sisterVoice = 1;
    }
    setVoice();
}

THUMB void MaterielMenu_CHURCH_ROOT::menuExecute()
{
    commandNum_ = churchType_ == 1 ? 6 : 5;
    int commandNum = commandNum_;
    unkfunc_dqv_ov019_0217c5ac()->churchCommandNum_ = commandNum;
    MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(&menuItem_, commandNum_, menuItem_.active_);
}

THUMB void MaterielMenu_CHURCH_ROOT::menuDraw()
{
    if (activeCommand_ != 7) {
        drawChurchScreen(activeCommand_, firstFlag_);
        if (activeCommand_ == -1 && firstFlag_ == 0 && g_TownMenuMessage.isMessageWAITPROG()) {
            menuItem_.drawActive();
        }
    }
}

THUMB void MaterielMenu_CHURCH_ROOT::menuUpdate()
{
    if (firstFlag_) {
        firstFlag_ = 0;
        firstMessage();
    }
    if (rootUpdate() == false) {
        commandUpdate();
    }
}

THUMB bool MaterielMenu_CHURCH_ROOT::rootUpdate()
{
    int stat = g_TownMenuMessage.stat_;
    switch (activeCommand_) {
    case -1:
        if (stat == 1 || stat == 2) {
            g_TownMenuMessage.close();
            redraw_ = 1;
            return true;
        }
        break;
    case 7:
        return true;
    case 6:
        if (stat == 1) {
            g_TownMenuMessage.close();
            activeCommand_ = -1;
            redraw_ = 1;
        } else if (stat == 2) {
            g_TownMenuMessage.close();
            selectEnd();
        }
        break;
    case 5:
        if (stat == 1 || stat == 2) {
            g_TownMenuMessage.close();
            activeCommand_ = -1;
            data_020ef2f0.unk_18 = 0;
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        }
        break;
    }
    return false;
}

THUMB bool MaterielMenu_CHURCH_ROOT::commandUpdate()
{
    if (g_TownMenuMessage.isOpen() && g_TownMenuMessage.isMessageWAITPROG()) {
        if (listPending_) {
            listPending_ = 0;
            redraw_ = 1;
            return false;
        }
        int offset = 6 - commandNum_;
        navigator_.setup(2, 3, commandNum_);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            if (result == 2) {
                int cmd = offset + menuItem_.active_;
                switch (cmd) {
                case 0:
                    close();
                    g_TownMenuMessage.close();
                    data_ov019_02185c48.open();
                    data_ov019_02185c48.saveType_ = MaterielMenu_SAVE::TYPE_CHURCH;
                    redraw_ = 1;
                    break;
                case 1:
                    close();
                    g_TownMenuMessage.clearMessageWAITPROG();
                    g_TownMenuMessage.close();
                    data_ov019_02183f3c.open();
                    break;
                case 2:
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(getMessage(0x13));
                    g_TownMenuMessage.addMessageWAITKEY();
                    close();
                    data_ov019_0218605c.open();
                    data_ov019_0218605c.menuItem_.active_ = 0;
                    data_ov019_0218605c.miracle_ = MIRACLE_ORDER_REVIVAL;
                    break;
                case 3:
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(getMessage(0x19));
                    g_TownMenuMessage.addMessageWAITKEY();
                    close();
                    data_ov019_0218605c.open();
                    data_ov019_0218605c.menuItem_.active_ = 0;
                    data_ov019_0218605c.miracle_ = MIRACLE_ORDER_ANTIDOTE;
                    break;
                case 4:
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(getMessage(0x1d));
                    g_TownMenuMessage.addMessageWAITKEY();
                    close();
                    data_ov019_0218605c.open();
                    data_ov019_0218605c.menuItem_.active_ = 0;
                    data_ov019_0218605c.miracle_ = MIRACLE_ORDER_ANTICURSE;
                    break;
                case 5:
                    redraw_ = 1;
                    activeCommand_ = 5;
                    selectEnd();
                    return true;
                }
                redraw_ = 1;
                return true;
            }
            if (result == 3) {
                redraw_ = 1;
                if (activeCommand_ == -1) {
                    selectEnd();
                    return true;
                }
            }
        }
    }
    return false;
}

THUMB void MaterielMenu_CHURCH_ROOT::selectEnd()
{
    oneMessage(0x27);
    activeCommand_ = 5;
}

THUMB void MaterielMenu_CHURCH_ROOT::firstMessage()
{
    g_TownMenuMessage.openMessageForTALK();
    if (activeCommand_ != 7) {
        if (data_020d4478.unkfunc_dqv_02031f2c() == 2) {
            g_TownMenuMessage.addMessageNOWAIT(getMessage(2));
            g_TownMenuMessage.addMessageWAITKEY();
        } else {
            g_TownMenuMessage.addMessageNOWAIT(getMessage(1));
            g_TownMenuMessage.addMessageWAITKEY();
        }
        return;
    }
    ui_MsgSndSet(0x30);
    g_TownMenuMessage.addMessageNOWAIT(getMessage(0xf));
    g_TownMenuMessage.addMessageWAITKEY();
}

THUMB void MaterielMenu_CHURCH_ROOT::oneMessage(int mess)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(mess));
}

THUMB int MaterielMenu_CHURCH_ROOT::getMessage(int index)
{
    if (s_priest == 1) {
        return ChurchMessageData::get(index)->priest_;
    }
    return ChurchMessageData::get(index)->sister_;
}

THUMB void MaterielMenu_CHURCH_ROOT::setVoice()
{
    int type = 0x32;
    if (s_sisterVoice == 1) {
        type = 0x31;
    }
    ui_MsgSndSet(type);
}
