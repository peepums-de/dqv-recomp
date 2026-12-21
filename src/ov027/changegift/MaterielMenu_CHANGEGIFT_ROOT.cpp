// Dragon Quest V: from DQIV-DECOMP's src/ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT_ROOT.cpp, changed to DQV's
// (the messages come from GiftMessageData; selectNo is in menuUpdate)
#include "ov028/MaterielMenu_CHANGEGIFT/MaterielMenu_CHANGEGIFT.hpp"
#include "main/dss/Display.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/data/LevelData.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" unsigned int getPartyCasinoCoins();        // DQV: the party's casino coins

THUMB void MaterielMenu_CHANGEGIFT_ROOT::menuSetup()
{
    setPartyMode(1);
    unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
    mode_ = 0;
}

THUMB void MaterielMenu_CHANGEGIFT_ROOT::menuDraw()
{
    setPartyMode(1);
    drawChangeGiftScreen();
}

THUMB void MaterielMenu_CHANGEGIFT_ROOT::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            selectYes();
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (mode_ == 2 || mode_ == 3) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(getMessage(20));
                mode_ = 5;
            }
        }
    } else if (mode_ == 0) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(1));
        checkCoin();
        resetCaptureOffset();
    }
}

THUMB int MaterielMenu_CHANGEGIFT_ROOT::getMessage(int index)
{
    return GiftMessageData::get(index)->message;
}

THUMB void MaterielMenu_CHANGEGIFT_ROOT::selectYes()
{
    g_TownMenuMessage.close();
    switch (mode_) {
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        checkCoin();
        break;
    case 2:
    case 3:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(3));
        mode_ = 4;
        break;
    case 4:
        close();
        gMaterielMenu_CHANGEGIFT_SELECTGIFT.open();
        break;
    case 5:
        resetCaptureOffset();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void MaterielMenu_CHANGEGIFT_ROOT::checkCoin()
{
    if (getPartyCasinoCoins() == 0) {
        g_TownMenuMessage.addMessage(getMessage(21), getMessage(22));
        mode_ = 5;
        return;
    }
    TextAPI::setMACRO0(0x2a, 0xf0000000, getPartyCasinoCoins());
    g_TownMenuMessage.addMessage(getMessage(2));
    g_TownMenuMessage.setYesNo();
    mode_ = 2;
}

ARM void MaterielMenu_CHANGEGIFT_ROOT::menuExecute()
{
}
