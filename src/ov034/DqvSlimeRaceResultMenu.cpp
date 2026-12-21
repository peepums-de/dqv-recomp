// Dragon Quest V: after the slime race (overlay 34, DQV's own; the names are ours)
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Pad.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
void unkfunc_dqv_ov019_0217c0e8(int coins, int gold);   // draws the money window

THUMB void DqvSlimeRaceResultMenu::menuSetup()
{
    mode_ = 0;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    yesNo_ = 0;
    own_ = 0;
    coins_ = 0;
    gold_ = 0;
    data_020ef2f0.unk_18 = 0;
    ui_MsgSndSet(0x32);
}

THUMB void DqvSlimeRaceResultMenu::menuExecute()
{
}

THUMB void DqvSlimeRaceResultMenu::menuDraw()
{
    unkfunc_dqv_ov019_0217c0e8(status::g_Party.unk_24, status::g_Party.gold_);
}

THUMB void DqvSlimeRaceResultMenu::menuUpdate()
{
    if (g_GlobalFade.isEnd()) {
        if (data_020c3d30.unk_20 != 0) {
            data_020c3d30.unkfunc_dqv_02030a84();
            return;
        }
        if (messageUpdate()) {
            commandUpdate();
        }
    }
}

// 1 when commandUpdate takes over
THUMB int DqvSlimeRaceResultMenu::messageUpdate()
{
    setPartyMode(2);
    int open = g_TownMenuMessage.isOpen();
    int stat = g_TownMenuMessage.stat_;
    if (open && !g_TownMenuMessage.isMessageWAITPROG() && yesNo_ == 0) {
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
        }
        return 0;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, data_020f2f24.unk_50);
    TextAPI::setMACRO0(0x48, 0xf0000000, coins_);
    TextAPI::setMACRO0(0x6e, 0xf0000000, gold_);
    TextAPI::setMACRO0(0x6d, 0xf0000000, prize_);
    TextAPI::setMACRO0(0x6f, 0xf0000000, prize_);
    switch (mode_) {
    case 13:
        return 1;
    case 0:
        return 1;
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9a9f);
        yesNo_ = 1;
        mode_ = 13;
        break;
    case 1:
        showMessage(0xc9aac, -1);
        return 1;
    case 3:
        g_TownMenuMessage.openMessageForTALK();
        if (data_020f2f24.unk_40 != 0) {
            g_TownMenuMessage.addMessage(0xc9adb);
        } else if (data_020f2f24.won_ == 1) {
            g_TownMenuMessage.addMessage(0xc9aa2);
        } else if (data_020f2f24.won_ == 0) {
            g_TownMenuMessage.addMessage(0xc9aaf);
        }
        yesNo_ = 1;
        mode_ = 8;
        break;
    case 4:
        g_TownMenuMessage.openMessageForTALK();
        if (data_020f2f24.unk_40 != 0) {
            g_TownMenuMessage.addMessage(0xc9adf);
        } else if (data_020f2f24.won_ == 1) {
            g_TownMenuMessage.addMessage(0xc9aa6);
        } else if (data_020f2f24.won_ == 0) {
            g_TownMenuMessage.addMessage(0xc9ab2);
        }
        yesNo_ = 1;
        mode_ = 9;
        break;
    case 8:
    case 9:
    case 10:
        return 1;
    case 6:
        if (!open) {
            askMessage(0xc9aa9, -1);
        } else if (stat == 1) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            return 1;
        } else if (stat == 2) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            if (own_ != 0) {
                close();
                data_ov019_02184334.open();
                data_ov019_02184334.mode_ = 10;
            } else {
                mode_ = 12;
            }
        }
        break;
    case 7:
        if (!open) {
            askMessage(0xc9aa3, -1);
        } else if (stat == 1) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            return 1;
        } else if (stat == 2) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            if (status::g_Party.unk_24 == 0) {
                mode_ = 12;
            } else {
                mode_ = 6;
            }
        }
        break;
    case 5:
        if (!open) {
            askMessage(0xc9adc, -1);
        } else if (stat == 1) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            return 1;
        } else if (stat == 2) {
            g_TownMenuMessage.close();
            yesNo_ = 0;
            mode_ = 12;
        }
        break;
    case 11:
        return 1;
    case 12:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(0xc9af1);
        mode_ = 14;
        break;
    case 14:
        return 1;
    }
    return 0;
}

THUMB void DqvSlimeRaceResultMenu::commandUpdate()
{
    switch (mode_) {
    case 13:
        if (coins_ < 500) {
            data_020c3d30.unkfunc_dqv_02030944(8, 0);
        } else if (coins_ < 5000) {
            data_020c3d30.unkfunc_dqv_02030944(9, 0);
        } else {
            data_020c3d30.unkfunc_dqv_02030944(10, 0);
        }
        mode_ = 10;
        break;
    case 0:
        start();
        break;
    case 1:
    case 2:
        if (data_020f2f24.mode_ == 5) {
            if (status::g_Party.unk_24 == 0) {
                mode_ = 12;
            } else {
                mode_ = 6;
            }
        } else {
            setPrize();
        }
        break;
    case 8:
        if (gold_ > 0) {
            int gold = status::g_Party.gold_;
            countDown(&gold, &gold_, 1);
            status::g_Party.setGold(gold);
            redraw_ = 1;
        } else {
            yesNo_ = 0;
            if (data_020f2f24.unk_40 != 0) {
                mode_ = 5;
            } else {
                mode_ = 7;
            }
        }
        break;
    case 10:
        if (coins_ > 0) {
            int coins = status::g_Party.unk_24;
            countDown(&coins, &coins_, 1);
            status::g_Party.setCasinoCoin(coins);
            redraw_ = 1;
        } else {
            yesNo_ = 0;
            if (data_020f2f24.mode_ == 6) {
                setPrize();
            } else {
                mode_ = 6;
            }
        }
        break;
    case 9:
        if (gold_ > 0) {
            int gold = status::g_Party.gold_;
            countDown(&gold, &gold_, 0);
            status::g_Party.setGold(gold);
            redraw_ = 1;
        } else {
            yesNo_ = 0;
            afterFee();
        }
        break;
    case 6:
        close();
        if (own_ != 0) {
            data_020f2f24.resetMode6();
            data_ov019_02184334.open();
            data_ov019_02184334.mode_ = 11;
        } else {
            data_020f2f24.resetMode5();
            data_ov019_02184088.open();
            data_ov019_02184088.mode_ = 7;
        }
        break;
    case 7:
        data_020f2f24.resetMode6Flag();
        if (status::g_Party.unk_24 == 0) {
            close();
            data_ov019_02184334.open();
            data_ov019_02184334.mode_ = 10;
        } else {
            own_ = 1;
            mode_ = 6;
        }
        break;
    case 5:
        data_020f2f24.resetMode6Flag();
        data_ov019_02184334.open();
        close();
        data_ov019_02184334.mode_ = 11;
        break;
    case 14:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvSlimeRaceResultMenu::start()
{
    if (data_020f2f24.unk_40 != 0) {
        setPrize();
    } else if (data_020f2f24.won_ == 1) {
        mode_ = 2;
        coins_ = data_020f2f24.total_ * data_020f2f24.unk_4c / 10;
    } else {
        mode_ = 1;
    }
}

// the prize for your own slime: 400 gold for first, 150 for second, else the fee back
THUMB void DqvSlimeRaceResultMenu::setPrize()
{
    int placed = data_020f2f24.sixth_ == 1 || data_020f2f24.sixth_ == 2;
    if (placed) {
        mode_ = 3;
        gold_ = 400;
        prize_ = 1;
        if (data_020f2f24.sixth_ == 2) {
            gold_ = 150;
            prize_ = 2;
        }
    } else {
        mode_ = 4;
        gold_ = 50;
    }
}

THUMB void DqvSlimeRaceResultMenu::afterFee()
{
    if (status::g_Party.gold_ >= 50) {
        mode_ = 7;
        return;
    }
    if (data_020f2f24.unk_40 != 0 || status::g_Party.unk_24 == 0) {
        mode_ = 12;
    } else {
        mode_ = 6;
    }
}

THUMB void DqvSlimeRaceResultMenu::showMessage(int message1, int message2)
{
    g_TownMenuMessage.openMessageForTALK();
    if (message2 == -1) {
        g_TownMenuMessage.addMessage(message1);
    } else {
        g_TownMenuMessage.addMessage(message1, message2);
    }
}

THUMB void DqvSlimeRaceResultMenu::askMessage(int message1, int message2)
{
    g_TownMenuMessage.openMessageForTALK();
    if (message2 == -1) {
        g_TownMenuMessage.addMessage(message1);
    } else {
        g_TownMenuMessage.addMessage(message1, message2);
    }
    g_TownMenuMessage.setYesNo();
    yesNo_ = 1;
}

// moves one coin or gold piece a frame (all at once with A or the touch screen)
THUMB void DqvSlimeRaceResultMenu::countDown(int* value, int* rest, int add)
{
    SoundManager::playSe(0x154, 0);
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        if (add) {
            *value = *value + *rest;
        } else {
            *value = *value - *rest;
        }
        *rest = 0;
    } else {
        if (add) {
            *value = *value + 1;
        } else {
            *value = *value - 1;
        }
        *rest = *rest - 1;
    }
}
