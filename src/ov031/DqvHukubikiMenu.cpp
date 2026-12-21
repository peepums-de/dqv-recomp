// Dragon Quest V: the lottery (overlay 31, DQV's own; the names are ours)
#include "ov031/DqvHukubikiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownStageManager.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int getPartyMemberItem(int member, int slot); // DQV: the member's item
extern "C" void throwPartyMemberItem(int member, int slot);    // DQV: takes the member's item
extern "C" int getSackItemTotal(int item);         // DQV: how many the bag holds
extern "C" void throwSackItem(int item);        // DQV: takes one from the bag

THUMB void DqvHukubikiMenu::menuSetup()
{
    setPartyMode(1);
    mode_ = 0;
    prize_ = data_020ef2f0.unk_40.unk_17;
    tickets_ = countTickets(0);
    unk_1c = 0;
    data_020c3d30.reset();
}

THUMB void DqvHukubikiMenu::menuUpdate()
{
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    execMode();
}

THUMB void DqvHukubikiMenu::selectYes()
{
    switch (mode_) {
    case 0:
        showMessage(4, 0, 0);
        mode_ = 1;
        break;
    case 1:
        drawLottery();
        data_020ef2f0.unk_18 = 6;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 4:
        if (prize_ == 5 || prize_ == 6) {
            showMessage(4, 0, 0);
            mode_ = 1;
        } else {
            short item = HukubikiPrizeData::get(prize_ + 1)->item_;
            close();
            data_ov019_02185030.item_ = item;
            data_ov019_02185030.open();
            unkfunc_dqv_ov019_0217c5ac()->member_ = 0;
            unk_1c = 0;
        }
        break;
    case 5:
        data_020ef2f0.unk_18 = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvHukubikiMenu::selectNo()
{
    switch (mode_) {
    case 0:
    case 4:
        showMessage(0x1d, 0, 0);
        mode_ = 5;
        break;
    case 1:
    case 2:
    case 3:
        break;
    case 5:
        data_020ef2f0.unk_18 = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
}

THUMB void DqvHukubikiMenu::execMode()
{
    char text[0x200];
    switch (mode_) {
    case 0:
        if (unk_1c == 1) {
            showMessage(4, 0, 0);
            data_020ef2f0.unk_18 = 6;
            mode_ = 1;
            return;
        }
        if (data_020ef2f0.unk_18 == 1) {
            data_020ef2f0.unk_18 = 0;
            if (data_020ef2f0.unk_40.unk_17 == 0) {
                data_020c3d30.unkfunc_dqv_02030944(10, 0);
            }
            mode_ = 3;
            return;
        }
        if (tickets_ == 0) {
            showMessage(1, 0x1c, 0x1d);
            mode_ = 5;
            return;
        }
        TextAPI::setMACRO0(0x72, 0xf0000000, tickets_);
        showMessage(1, 2, 3);
        g_TownMenuMessage.setYesNo();
        break;
    case 1:
    case 2:
        break;
    case 3:
        mode_ = 4;
        if (prize_ == 6) {
            tickets_ = countTickets(1);
            if (tickets_ == 0) {
                showMessage(5, 0x1c, 0x1d);
                mode_ = 5;
                return;
            }
            TextAPI::setMACRO0(0x72, 0xf0000000, tickets_);
            showMessage(5, 0x1b, 0);
            g_TownMenuMessage.setYesNo();
            return;
        }
        if (prize_ == 0) {
            showMessage(6, 7, 0xb);
            return;
        }
        if (prize_ == 5) {
            TextAPI::setMACRO0(0x72, 0xf0000000, tickets_);
            showMessage(8, 9, 0x1b);
            g_TownMenuMessage.setYesNo();
            return;
        }
        if (prize_ == 1) {
            TextAPI::extractText(text, sizeof(text), 0xe0000000, 0x3d7);
        }
        if (prize_ == 2) {
            TextAPI::extractText(text, sizeof(text), 0xe0000000, 0x3d8);
        }
        if (prize_ == 3) {
            TextAPI::extractText(text, sizeof(text), 0xe0000000, 0x3d9);
        }
        if (prize_ == 4) {
            TextAPI::extractText(text, sizeof(text), 0xe0000000, 0x3da);
        }
        TextAPI::setUserString(0, text);
        TextAPI::setMACRO0(0x85, 0xd0000000, 0);
        TextAPI::setMACRO0(0x73, 0xf0000000, prize_);
        TextAPI::setMACRO0(10, 0x40000000, HukubikiPrizeData::get(prize_ + 1)->item_);
        showMessage(10, 11, 0);
        break;
    case 4:
    case 5:
        break;
    }
}

// the party's lottery tickets, the bag's included
THUMB short DqvHukubikiMenu::countTickets(int take)
{
    short count = 0;
    for (int i = 0; i < getPartyMemberCount(0); i++) {
        for (int j = 0; j < getPartyMemberItemCount(i); j++) {
            if (getPartyMemberItem(i, j) == 0xb3) {
                if (take == 1) {
                    throwPartyMemberItem(i, j);
                    take = 0;
                    j = 0;
                } else {
                    count++;
                }
            }
        }
    }
    count += getSackItemTotal(0xb3);
    if (take == 1) {
        throwSackItem(0xb3);
        count--;
    }
    return count;
}

THUMB void DqvHukubikiMenu::drawLottery()
{
    if (dssrand::rand(0x100) == 0) {
        prize_ = 0;
    } else if (dssrand::rand(0x80) == 0) {
        prize_ = 1;
    } else if (dssrand::rand(0x24) == 0) {
        prize_ = 2;
    } else if (dssrand::rand(0x10) == 0) {
        prize_ = 3;
    } else if (dssrand::rand(8) == 0) {
        prize_ = 4;
    } else if (dssrand::rand(2) == 0) {
        prize_ = 5;
    } else {
        prize_ = 6;
    }
    unkfunc_dqv_0214e56c()->start(prize_);
    data_020ef2f0.unk_40.unk_17 = prize_;
}

THUMB void DqvHukubikiMenu::showMessage(int message1, int message2, int message3)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(HukubikiMessageData::get(message1)->message_);
    if (message2 != 0) {
        g_TownMenuMessage.addMessage(HukubikiMessageData::get(message2)->message_);
    }
    if (message3 != 0) {
        g_TownMenuMessage.addMessage(HukubikiMessageData::get(message3)->message_);
    }
}

ARM void DqvHukubikiMenu::menuDraw()
{
}

ARM void DqvHukubikiMenu::menuExecute()
{
}
