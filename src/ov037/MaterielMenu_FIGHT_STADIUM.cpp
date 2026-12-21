// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MaterielMenu_FIGHT_STADIUM.cpp, changed to DQV's
#include "main/menu/MaterielMenu_FIGHT_STADIUM.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov016/casino/FightStadiumManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/DqvUnk020efb2c.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/UiMsg.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDrawExtra.hpp"
#include "main/menu/MenuCommonDraw.hpp"


static inline void setCasinoCoin(unsigned int coins)
{
    status::g_Party.setCasinoCoin(coins);
}

// where the arena's camera goes back to (defined in this order for DQV's
// layout: objects before the first function are reordered by size)
static float s_cameraZ = 4.35f;
static float s_cameraX = -3.0f;
static float s_cameraY = 0.375f;

THUMB void MaterielMenu_FIGHT_STADIUM::menuSetup()
{
    status::g_Party.setPlayerMode();
    betItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_UP);
    monsterItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    betItem_.active_ = 1;
    status_ = FIGHT_STADIUM_START;
    messageCount_ = -1;
    haveCoin_ = status::g_Party.unk_24;
    if (g_Global.fightStadiumResult_ != 0) {
        data_020ef2f0.unk_18 = 0;
        playBackMenu(g_Global.fightStadiumResult_);
        g_Global.fightStadiumResult_ = 0;
        g_Global.fightStadiumFlag_ = 0;
    }
    choosing_ = 0;
    betting_ = 0;
    blink_ = 0;
    blinkCount_ = 0;
    ui_MsgSndSet(0x32);
}

THUMB void MaterielMenu_FIGHT_STADIUM::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_MONSTER_LIST(&monsterItem_, monsterItem_.active_, g_FightStadiumManager.cardCount_);
    MenuTemplate_materiel::MATERIEL_BET_COIN(&betItem_, betItem_.active_, 2, 0xf0, 0x2e);
}

THUMB void MaterielMenu_FIGHT_STADIUM::menuDraw()
{
    int flag = 0;
    drawFightStadiumBetDigits(haveCoin_, flag, flag, flag);
    if (betting_ != 0 || (status_ == FIGHT_STADIUM_RESULT && result_ < RESULT_DRAW) || (status_ == FIGHT_STADIUM_RETRY && messageCount_ != 0)
        || (choosing_ != 0 && g_Global.doubleUpFlag_ != 0)) {
        flag = 1;
        drawFightStadiumBetDigits(g_Global.betCoin_, 0, 0x18, flag);
        drawFightStadiumPanels(status_ == FIGHT_STADIUM_BET || choosing_ != 0);
        if (betting_ != 0) {
            if (blink_ != 0) {
                if (blinkCount_ > 15) {
                    betItem_.drawActive();
                }
                if (blinkCount_ == 0 || blinkCount_ == 16) {
                    redraw_ = 1;
                }
                blinkCount_++;
                if (blinkCount_ > 30) {
                    blinkCount_ = 0;
                }
            } else {
                betItem_.drawActive();
            }
        }
        if (betting_ != 0) {
            drawMenuFrame(0xb8, 0, 0x48, 0x48, -1);
        } else {
            drawMenuFrame(0xb8, 0, 0x48, 0x40, -1);
        }
    } else {
        drawMenuFrame(0xb8, 0, 0x48, 0x28, -1);
    }
    if (choosing_ != 0) {
        int count = g_FightStadiumManager.cardCount_;
        monsterItem_.drawActive();
        for (int i = 0; i < count; i++) {
            int monsterID = g_FightStadiumManager.getMonsterID(i);
            int diameter = g_FightStadiumManager.getDiameter(i);
            drawFightStadiumEntry(monsterID, diameter, i, g_FightStadiumManager.getOrderCount(i));
        }
        drawMenuFrame(0, 0, 0xb8, count * 16 + 0x30, -1);
        drawFightStadiumLayout(flag);
    }
    if (status_ == FIGHT_STADIUM_BET) {
        drawFightStadiumCursor(g_Global.betOnIndex_);
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::menuUpdate()
{
    if (data_020c3d30.unk_20 != 0) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    if (!messageUpdate()) {
        statusUpdate();
    }
}

THUMB bool MaterielMenu_FIGHT_STADIUM::messageUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return false;
    }
    int stat = g_TownMenuMessage.stat_;
    switch (status_) {
    case FIGHT_STADIUM_START:
    case FIGHT_STADIUM_BATTLE:
    case FIGHT_STADIUM_END:
        closeMessage();
        break;
    case FIGHT_STADIUM_CHOICE:
    case FIGHT_STADIUM_BET:
        if ((unsigned int)(stat - 1) <= 1) {
            g_TownMenuMessage.close();
            g_TownMenuMessage.setMessageLastCursor(false);
        }
        return false;
    case FIGHT_STADIUM_CHOSEN:
        if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            status_ = FIGHT_STADIUM_BET;
            messageCount_ = -1;
            messageCount_++;
            g_TownMenuMessage.close();
            showMessage(0xc8ee6);
            g_TownMenuMessage.addMessageWAITKEY();
            g_TownMenuMessage.setMessageLastCursor(true);
            betItem_.active_ = 1;
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            status_ = FIGHT_STADIUM_START;
            messageCount_ = -1;
            messageCount_ = 0;
            redraw_ = 1;
            return true;
        }
        break;
    case FIGHT_STADIUM_RESULT:
        if (messageCount_ == 1) {
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                g_Global.doubleUpFlag_ = 1;
                status_ = FIGHT_STADIUM_START;
                messageCount_ = -1;
                messageCount_++;
            } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                g_Global.doubleUpFlag_ = 0;
                status_ = FIGHT_STADIUM_RETRY;
                messageCount_ = -1;
                return true;
            }
        } else {
            closeMessage();
        }
        break;
    case FIGHT_STADIUM_RETRY:
        if (messageCount_ != 0) {
            if (g_Global.betCoin_ != 0) {
                if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
                    SoundManager::playSe(0x154, 0);
                    haveCoin_ += g_Global.betCoin_;
                    g_Global.betCoin_ = 0;
                } else {
                    SoundManager::playSe(0x154, 0);
                    haveCoin_++;
                    g_Global.betCoin_--;
                }
                if (haveCoin_ > 9999999) {
                    haveCoin_ = 9999999;
                }
                setCasinoCoin(haveCoin_);
                redraw_ = 1;
            } else {
                g_TownMenuMessage.clearMessageWAITPROG();
                closeMessage();
                redraw_ = 1;
            }
        } else if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            status_ = FIGHT_STADIUM_START;
            messageCount_ = -1;
            messageCount_++;
        } else if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            showMessage(0xc8f0e);
            status_ = FIGHT_STADIUM_END;
            messageCount_ = -1;
            return true;
        }
        break;
    }
    return true;
}

THUMB void MaterielMenu_FIGHT_STADIUM::statusUpdate()
{
    switch (status_) {
    case FIGHT_STADIUM_START:
        if (messageCount_ == -1) {
            g_FightStadiumManager.setup();
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xc8eda);
            g_TownMenuMessage.addMessage(0xc8edb);
            messageCount_++;
            g_Global.betOnIndex_ = 0;
            g_Global.betCoin_ = 0;
            result_ = RESULT_NONE;
        } else {
            g_Global.initialize();
            showMessage(0xc8edd);
            g_TownMenuMessage.addMessageWAITKEY();
            monsterItem_.active_ = 0;
            monsterItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_INACTIVE);
            status_ = FIGHT_STADIUM_CHOICE;
            messageCount_ = -1;
        }
        break;
    case FIGHT_STADIUM_CHOICE:
        monsterListUpdate();
        break;
    case FIGHT_STADIUM_BET:
        coinUpdate();
        break;
    case FIGHT_STADIUM_BATTLE:
        battleStart();
        break;
    case FIGHT_STADIUM_RESULT:
        resultUpdate();
        break;
    case FIGHT_STADIUM_RETRY:
        if (status::g_Party.unk_24 == 9999999) {
            showMessage(0xc8ef0);
        } else {
            showMessage(0xc8ef3);
        }
        g_TownMenuMessage.setYesNo();
        messageCount_++;
        break;
    case FIGHT_STADIUM_END: {
        data_020ef2f0.unk_18 = 0;
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        dss::Fix32Vector3 pos;
        pos.vx = dss::Fix32(s_cameraX);
        pos.vy = dss::Fix32(s_cameraY);
        pos.vz = dss::Fix32(s_cameraZ);
        data_020d462c = pos;
        data_020d4638 = pos;
        break;
    }
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::monsterListUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return;
    }
    int oldWaitProg = waitProg_;
    waitProg_ = g_TownMenuMessage.isMessageWAITPROG();
    if (waitProg_ == 0) {
        return;
    }
    if (oldWaitProg == 0 && waitProg_ != 0) {
        int active = monsterItem_.active_;
        monsterItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        monsterItem_.active_ = active;
        choosing_ = 1;
        redraw_ = 1;
    }
    monsterItem_.execInput();
    switch (monsterItem_.result_) {
    case 3:
    case 4:
        g_TownMenuMessage.close();
        monsterItem_.result_ = 0;
        monsterItem_.lastresult_ = 0;
        choosing_ = 0;
        if (g_Global.doubleUpFlag_ != 0) {
            showMessage(0xc8f13);
            g_TownMenuMessage.addMessageWAITKEY();
        } else {
            showMessage(0xc8f0e);
            status_ = FIGHT_STADIUM_END;
            messageCount_ = -1;
        }
        redraw_ = 1;
        break;
    case 2:
        monsterItem_.result_ = 0;
        monsterItem_.lastresult_ = 0;
        g_Global.betOnIndex_ = monsterItem_.active_;
        g_Global.betMonsterID_ = (unsigned char)g_FightStadiumManager.getMonsterID(g_Global.betOnIndex_);
        g_Global.betMonsterSymbol_ = g_FightStadiumManager.getOrderCount(g_Global.betOnIndex_);
        monsterItem_.active_ = -1;
        status_ = FIGHT_STADIUM_CHOSEN;
        messageCount_ = -1;
        if (g_Global.doubleUpFlag_ != 0) {
            g_FightStadiumManager.setMonsterMacro();
            TextAPI::setMACRO0(0x47, 0xf0000000, g_Global.betCoin_);
            showMessage(0xc8ee9);
            status_ = FIGHT_STADIUM_BATTLE;
            messageCount_ = -1;
            break;
        }
        if (status::g_Party.unk_24 == 0) {
            showMessage(0xc8ee0);
            status_ = FIGHT_STADIUM_END;
            messageCount_ = -1;
        } else {
            g_FightStadiumManager.setMonsterMacro();
            showMessage(0xc8ee3);
            g_TownMenuMessage.setYesNo();
            messageCount_++;
        }
        redraw_ = 1;
        break;
    case 5: {
        int count = g_FightStadiumManager.cardCount_;
        monsterItem_.result_ = 0;
        monsterItem_.lastresult_ = 0;
        monsterItem_.active_ = count - 1;
        break;
    }
    case 6:
        monsterItem_.result_ = 0;
        monsterItem_.lastresult_ = 0;
        monsterItem_.active_ = 0;
        break;
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::coinUpdate()
{
    int betCoin = g_Global.betCoin_;
    int coin = betCoin;
    if (!g_TownMenuMessage.isOpen()) {
        return;
    }
    int oldWaitProg = waitProg_;
    waitProg_ = g_TownMenuMessage.isMessageWAITPROG();
    if (waitProg_ == 0) {
        return;
    }
    if (oldWaitProg == 0 && waitProg_ != 0) {
        blink_ = 1;
        betting_ = 1;
        redraw_ = 1;
    }
    betItem_.execInput();
    int result = betItem_.result_;
    if (result != 0) {
        blink_ = 0;
    }
    switch (result) {
    case 3:
    case 4:
        g_Global.betCoin_ = 0;
        haveCoin_ = status::g_Party.unk_24;
        g_TownMenuMessage.close();
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        status_ = FIGHT_STADIUM_START;
        messageCount_ = -1;
        messageCount_ = 0;
        betting_ = 0;
        choosing_ = 0;
        redraw_ = 1;
        return;
    case 2:
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        betItem_.active_ = 1;
        status_ = FIGHT_STADIUM_BET;
        messageCount_ = -1;
        if (g_Global.betCoin_ == 0) {
            g_TownMenuMessage.close();
            betItem_.result_ = 0;
            betItem_.lastresult_ = 0;
            status_ = FIGHT_STADIUM_START;
            messageCount_ = -1;
            messageCount_ = 0;
            betting_ = 0;
            choosing_ = 0;
            redraw_ = 1;
        } else {
            g_FightStadiumManager.setMonsterMacro();
            TextAPI::setMACRO0(0x47, 0xf0000000, g_Global.betCoin_);
            showMessage(0xc8ee9);
            status_ = FIGHT_STADIUM_BATTLE;
            messageCount_ = -1;
            choosing_ = 0;
            betting_ = 0;
            setCasinoCoin(haveCoin_);
        }
        redraw_ = 1;
        return;
    case 8:
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        betItem_.active_ = 1;
        redraw_ = 1;
        break;
    case 7:
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        betItem_.active_ = 0;
        redraw_ = 1;
        break;
    case 5:
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        if (betItem_.active_ != 0) {
            coin++;
            if (coin > 50) {
                coin = 0;
            }
        } else if (betCoin == 50) {
            coin = 0;
        } else {
            coin += 10;
            if (coin > 50) {
                coin = 50;
            }
        }
        redraw_ = 1;
        break;
    case 6:
        betItem_.result_ = 0;
        betItem_.lastresult_ = 0;
        if (betItem_.active_ != 0) {
            if (--coin < 0) {
                coin = 50;
            }
        } else if (betCoin == 0) {
            coin = 50;
        } else {
            coin -= 10;
            if (coin < 0) {
                coin = 0;
            }
        }
        redraw_ = 1;
        break;
    }
    g_Global.betCoin_ = (unsigned char)coin;
    if (g_Global.betCoin_ > 50) {
        g_Global.betCoin_ = 50;
    }
    if (g_Global.betCoin_ > status::g_Party.unk_24) {
        g_Global.betCoin_ = (unsigned char)status::g_Party.unk_24;
    }
    haveCoin_ += betCoin - g_Global.betCoin_;
}

THUMB void MaterielMenu_FIGHT_STADIUM::resultUpdate()
{
    g_FightStadiumManager.setup();
    g_Global.doubleUpFlag_ = 0;
    if (result_ == RESULT_WIN) {
        g_TownMenuMessage.openMessageForTALK();
        if (messageCount_ == -1) {
            TextAPI::setMACRO0(0x48, 0xf0000000, g_Global.betCoin_);
            g_TownMenuMessage.addMessage(0xc8eed);
            playFanfare();
            messageCount_++;
        } else if (g_Global.betCoin_ > 10000) {
            status_ = FIGHT_STADIUM_RETRY;
            messageCount_ = -1;
            g_TownMenuMessage.addMessage(0xc8f15);
        } else {
            messageCount_++;
            g_TownMenuMessage.addMessage(0xc8f17);
            g_TownMenuMessage.setYesNo();
        }
    } else if (result_ == RESULT_LOSE) {
        showMessage(0xc8ef7);
        status_ = FIGHT_STADIUM_RETRY;
        messageCount_ = -1;
    } else if (result_ == RESULT_DRAW) {
        haveCoin_ += g_Global.betCoin_;
        if (haveCoin_ > 9999999) {
            haveCoin_ = 9999999;
        }
        setCasinoCoin(haveCoin_);
        g_Global.betCoin_ = 0;
        status_ = FIGHT_STADIUM_RETRY;
        messageCount_ = -1;
    } else if (result_ == RESULT_RETIRE) {
        showMessage(0xc8f05);
        status_ = FIGHT_STADIUM_END;
        messageCount_ = -1;
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::battleStart()
{
    g_Global.diameter_ = g_FightStadiumManager.getDiameter(g_Global.betOnIndex_);
    g_FightStadiumManager.battleStart();
    data_020ef2f0.unk_18 = 5;
    close();
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
}

// back from the battle: the winnings (the odds are in tenths, rounded)
THUMB void MaterielMenu_FIGHT_STADIUM::playBackMenu(int result)
{
    status_ = FIGHT_STADIUM_RESULT;
    messageCount_ = -1;
    result_ = result;
    if (result_ == RESULT_WIN) {
        unsigned int coin = g_Global.diameter_ * g_Global.betCoin_;
        if (coin % 10 > 4) {
            coin += 10;
        }
        g_Global.betCoin_ = coin / 10;
    } else if (result_ == RESULT_LOSE) {
        g_Global.betCoin_ = 0;
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::playFanfare()
{
    int coin = g_Global.betCoin_;
    if (coin >= 5000) {
        data_020c3d30.unkfunc_dqv_02030944(10, 0);
    } else if (coin >= 500) {
        data_020c3d30.unkfunc_dqv_02030944(9, 0);
    } else {
        data_020c3d30.unkfunc_dqv_02030944(8, 0);
    }
}

THUMB void MaterielMenu_FIGHT_STADIUM::showMessage(int messageID)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(messageID);
}

THUMB void MaterielMenu_FIGHT_STADIUM::closeMessage()
{
    if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
        g_TownMenuMessage.close();
    }
}
