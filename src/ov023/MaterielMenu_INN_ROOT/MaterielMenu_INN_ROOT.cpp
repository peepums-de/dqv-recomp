// Dragon Quest V: from DQIV-DECOMP's src/ov024/MaterielMenu_INN_ROOT/MaterielMenu_INN_ROOT.cpp, changed to DQV's
#include "ov023/MaterielMenu_INN_ROOT/MaterielMenu_INN_ROOT.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyGold();        // DQV: the party's gold
extern "C" void setPartyGold(unsigned int);    // DQV: sets the party's gold
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int isPartyMemberInState(int index, int);   // DQV: 1 if the member is alive
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" void drawPartyStatusWindows();                // DQV: after the money window

THUMB void MaterielMenu_INN_ROOT::menuSetup()
{
    setPartyMode(2);
    mode_ = 1;
    fadeMode_ = 0;
    innCharge_ = 0;
    showMoney_ = 0;
    int count = getPartyMemberCount(0);
    int stayCount = 0;
    for (signed char i = 0; i < count; i++) {
        if (isPartyMemberInState(i, 0) == 1) {
            stayCount++;
        }
    }
    int price;
    if (MaterielMenu_WINDOW_MANAGER::getSingleton()->menuType_ == 7) {
        price = status::g_Shop.getHotelPrice(1);
    } else {
        price = status::g_Shop.getHotelPrice(0);
    }
    innCharge_ = stayCount * price;
    extraInnType_ = MaterielMenu_WINDOW_MANAGER::getSingleton()->extraInnType_;
}

THUMB void MaterielMenu_INN_ROOT::menuDraw()
{
    if (showMoney_ != 0) {
        setPartyMode(2);
        drawMoneyWindow(-1, -1, 0);
        drawPartyStatusWindows();
    }
}

THUMB void MaterielMenu_INN_ROOT::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            showMessage(7, 0);
            data_020ef2f0.unk_0c = 0x30;
            mode_ = 3;
        }
        return;
    }
    if (mode_ == 0) {
        fadeEffect();
        return;
    }
    if (mode_ == 3) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020ef2f0.unk_30 = 0;
        return;
    }
    int message1;
    int message2 = 0;
    int yesNo = 0;
    if (data_020ef2f0.unk_18 == 1) {
        data_020d4274.setChangeDay();
        ui_MsgSndSet(data_020ef2f0.unk_0c);
        message1 = 5;
        mode_ = 2;
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_0c = 0x30;
    } else if (data_020d4478.unkfunc_dqv_02031f2c() == 2) {
        TextAPI::setMACRO0(0x33, 0xf0000000, innCharge_);
        yesNo = 1;
        message1 = 2;
        message2 = 3;
        showMoney_ = 1;
    } else {
        TextAPI::setMACRO0(0x33, 0xf0000000, innCharge_);
        message1 = 1;
        message2 = 3;
        showMoney_ = 1;
        yesNo = 1;
    }
    showMessage(message1, message2);
    if (yesNo == 1) {
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void MaterielMenu_INN_ROOT::selectYes()
{
    switch (mode_) {
    case 1:
        checkMoney();
        break;
    case 0:
        fadeEffect();
        break;
    case 3:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020ef2f0.unk_30 = 0;
        break;
    case 2:
        data_020ef2f0.unk_18 = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020ef2f0.unk_30 = 0;
        break;
    }
}

THUMB void MaterielMenu_INN_ROOT::checkMoney()
{
    int message1;
    int message2 = 0;
    if (getPartyGold() >= innCharge_) {
        setPartyGold(getPartyGold() - innCharge_);
        int count = getPartyMemberCount(2);
        int stayCount = 0;
        for (int i = 0; i < count; i++) {
            if (isPartyMemberInState(i, 0) == 1) {
                stayCount++;
            }
        }
        data_020ef2f0.unk_40.unk_16 = stayCount;
        message1 = 4;
        mode_ = 0;
        unkfunc_dqv_02034660();
    } else {
        message2 = 7;
        message1 = 6;
        mode_ = 3;
    }
    showMessage(message1, message2);
}

THUMB void MaterielMenu_INN_ROOT::fadeEffect()
{
    if (extraInnType_ == 1) {
        data_020d4478.unkfunc_dqv_02031ed8(2);
        data_020d4274.setChangeDay();
        data_020ef2f0.unk_18 = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        data_020ef2f0.unk_30 = 1;
        data_020ef2f0.unk_0c = 0x30;
        data_020d4478.unkfunc_dqv_02031e58();
        return;
    }
    if (extraInnType_ == 2) {
        switch (fadeMode_) {
        case 0:
            data_020d4478.unkfunc_dqv_02031ed8(2);
            data_0209d6cc.fadeOutBlack(0x3c, 1);
            data_020c3d30.unkfunc_dqv_02030944(0x12, 0);
            fadeMode_ = 1;
            break;
        case 1:
            if (data_020c3d30.unk_20 == 1) {
                data_020c3d30.unkfunc_dqv_02030a84();
                return;
            }
            data_0209d6cc.fadeInBlack(0x3c);
            fadeMode_ = 2;
            revivalParty();
            redraw_ = 1;
            break;
        case 2:
            if (g_GlobalFade.isFadeEnd()) {
                data_020d4274.setChangeDay();
                showMessage(5, 0);
                data_020ef2f0.unk_0c = 0x30;
                mode_ = 3;
            }
            break;
        }
    } else {
        switch (fadeMode_) {
        case 0:
            data_020d4478.unkfunc_dqv_02031ed8(2);
            data_0209d6cc.fadeOutBlack(0x3c, 1);
            data_020c3d30.unkfunc_dqv_02030944(4, 0);
            fadeMode_ = 1;
            break;
        case 1:
            if (data_020c3d30.unk_20 == 1) {
                data_020c3d30.unkfunc_dqv_02030a84();
                return;
            }
            revivalParty();
            data_020d4478.unkfunc_dqv_02031e58();
            data_020a10f8.setTownINN();
            data_020ef2f0.unk_18 = 2;
            mode_ = 3;
            break;
        }
    }
}

THUMB void MaterielMenu_INN_ROOT::showMessage(int message1, int message2)
{
    InnMessageRecord* record1 = InnMessageData::get(message1);
    InnMessageRecord* record2 = InnMessageData::get(message2);
    int id1 = 0;
    int id2 = 0;
    g_TownMenuMessage.openMessageForTALK();
    switch (unk_1c) {
    case 0:
        id1 = record1->message_[0];
        id2 = record2->message_[0];
        break;
    case 1:
        id1 = record1->message_[1];
        id2 = record2->message_[1];
        break;
    case 2:
        id1 = record1->message_[2];
        id2 = record2->message_[2];
        break;
    }
    g_TownMenuMessage.addMessage(id1);
    if (id2 != 0) {
        g_TownMenuMessage.addMessage(id2);
    }
}

// the living members wake up healed
THUMB void MaterielMenu_INN_ROOT::revivalParty()
{
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        if (isPartyMemberInState(i, 0) == 1) {
            getPartyMemberStatusInfo(i)->revival();
        }
    }
}

ARM void MaterielMenu_INN_ROOT::menuExecute()
{
}
