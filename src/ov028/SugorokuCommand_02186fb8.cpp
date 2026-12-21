// Dragon Quest V: the sugoroku (T 'n' T board) panel commands, overlay 28
// 0x02186FB8-0x02188D8C (DQV's own; the names are ours): gold, the board's
// points, moves forward and back, battles, HP and MP lost, a die-rolled stat
// change, treasures and prizes (with a YES/NO), and their messages
// (SugorokuPanelData's records, by the panel's number). Thumb, the
// commands' inline functions too.
// TownFurniture.hpp first: its FLDObject.hpp has an ARM asm inline
#pragma ipa file
#include "ov000/town/TownFurniture.hpp"
#pragma thumb on
#include "ov028/SugorokuCommand_02186fb8.hpp"
#include "ov028/SugorokuCommand.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/ShopMenuControl.hpp"

THUMB int __cmd_dqv_02188d88::isEnd()
{
    SoundManager::playSe(0x131, 0);
    return 10;
}

THUMB int __cmd_dqv_02188d80::isEnd()
{
    SoundManager::playSe(0x131, 0);
    return 10;
}

THUMB void __cmd_dqv_02186fe0::initialize()
{
    findGold(50);
}

THUMB int __cmd_dqv_02186fe0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02186ff0::initialize()
{
    findGold(100);
}

THUMB int __cmd_dqv_02186ff0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187000::initialize()
{
    findGold(200);
}

THUMB int __cmd_dqv_02187000::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187010::initialize()
{
    findGold(300);
}

THUMB int __cmd_dqv_02187010::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187020::initialize()
{
    findGold(500);
}

THUMB int __cmd_dqv_02187020::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187030::initialize()
{
    findGold(1000);
}

THUMB int __cmd_dqv_02187030::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187040::initialize()
{
    findGold(2000);
}

THUMB int __cmd_dqv_02187040::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187050::initialize()
{
    findGold(3000);
}

THUMB int __cmd_dqv_02187050::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187064::initialize()
{
    findGold(5000);
}

THUMB int __cmd_dqv_02187064::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02187078::initialize()
{
    lost_ = loseGold(50);
}

THUMB int __cmd_dqv_02187078::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_02187098::initialize()
{
    lost_ = loseGold(100);
}

THUMB int __cmd_dqv_02187098::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_021870b8::initialize()
{
    lost_ = loseGold(200);
}

THUMB int __cmd_dqv_021870b8::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_021870d8::initialize()
{
    lost_ = loseGold(300);
}

THUMB int __cmd_dqv_021870d8::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_021870f8::initialize()
{
    lost_ = loseGold(500);
}

THUMB int __cmd_dqv_021870f8::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_02187118::initialize()
{
    lost_ = loseGold(1000);
}

THUMB int __cmd_dqv_02187118::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_02187138::initialize()
{
    lost_ = loseGold(2000);
}

THUMB int __cmd_dqv_02187138::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_02187158::initialize()
{
    lost_ = loseGold(3000);
}

THUMB int __cmd_dqv_02187158::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_0218717c::initialize()
{
    lost_ = loseGold(5000);
}

THUMB int __cmd_dqv_0218717c::isEnd()
{
    if (lost_ == 0) {
        return 8;
    }
    return 3;
}

THUMB void __cmd_dqv_021871a0::initialize()
{
    addPoints(1);
}

THUMB int __cmd_dqv_021871a0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021871b0::initialize()
{
    addPoints(2);
}

THUMB int __cmd_dqv_021871b0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021871c0::initialize()
{
    addPoints(3);
}

THUMB int __cmd_dqv_021871c0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021871d0::initialize()
{
    addPoints(5);
}

THUMB int __cmd_dqv_021871d0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021871e0::initialize()
{
    subPoints(1);
}

THUMB int __cmd_dqv_021871e0::isEnd()
{
    return moveIsEnd(0);
}

THUMB void __cmd_dqv_021871f8::initialize()
{
    subPoints(2);
}

THUMB int __cmd_dqv_021871f8::isEnd()
{
    return moveIsEnd(0);
}

THUMB void __cmd_dqv_02187210::initialize()
{
    subPoints(3);
}

THUMB int __cmd_dqv_02187210::isEnd()
{
    return moveIsEnd(0);
}

THUMB void __cmd_dqv_02187228::initialize()
{
    subPoints(5);
}

THUMB int __cmd_dqv_02187228::isEnd()
{
    return moveIsEnd(0);
}

THUMB void __cmd_dqv_02187240::initialize()
{
    moveForward(1);
}

THUMB int __cmd_dqv_02187240::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187258::initialize()
{
    moveForward(2);
}

THUMB int __cmd_dqv_02187258::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187270::initialize()
{
    moveForward(3);
}

THUMB int __cmd_dqv_02187270::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187288::initialize()
{
    moveForward(4);
}

THUMB int __cmd_dqv_02187288::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_021872a0::initialize()
{
    moveForward(5);
}

THUMB int __cmd_dqv_021872a0::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_021872b8::initialize()
{
    moveForward(6);
}

THUMB int __cmd_dqv_021872b8::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_021872d0::initialize()
{
    moveBack(1);
}

THUMB int __cmd_dqv_021872d0::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_021872e8::initialize()
{
    moveBack(2);
}

THUMB int __cmd_dqv_021872e8::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187300::initialize()
{
    moveBack(3);
}

THUMB int __cmd_dqv_02187300::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187318::initialize()
{
    moveBack(4);
}

THUMB int __cmd_dqv_02187318::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187330::initialize()
{
    moveBack(5);
}

THUMB int __cmd_dqv_02187330::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187348::initialize()
{
    moveBack(6);
}

THUMB int __cmd_dqv_02187348::isEnd()
{
    return moveIsEnd(1);
}

THUMB void __cmd_dqv_02187360::initialize()
{
    startBoardBattle(0);
}

THUMB int __cmd_dqv_02187360::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_02187370::initialize()
{
    startBoardBattle(1);
}

THUMB int __cmd_dqv_02187370::isEnd()
{
    return 0;
}

// HP lost: a third of the maximum
THUMB void __cmd_dqv_02187380::initialize()
{
    end_ = 0;
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_;
    int damage = info->getHpMax() / 3;
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(0x2d, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    TextAPI::setMACRO0(0x2b, 0xf0000000, damage);
    TownWindowSystem::getSingleton()->openCommonMessage();
    TownWindowSystem::getSingleton()->serialCommonMessage(message);
    damage = -damage;
    info->addBaseHp(damage);
}

THUMB int __cmd_dqv_02187380::isEnd()
{
    return 3;
}

// MP lost: half (all of one)
THUMB void __cmd_dqv_021873fc::initialize()
{
    int lost;
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_;
    int mp = info->getMp();
    int left = 0;
    lost = left;
    int message;
    if (mp == 0) {
        message = ((DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(0, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg))->unk_08;
    } else {
        if (mp != 1) {
            left = mp / 2;
        }
        lost = mp - left;
        info->setMp(left);
        message = ((DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(0, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg))->unk_04;
    }
    TextAPI::setMACRO0(0x51, 0xf0000000, lost);
    TownWindowSystem::getSingleton()->openCommonMessage();
    TownWindowSystem::getSingleton()->serialCommonMessage(message);
}

THUMB int __cmd_dqv_021873fc::isEnd()
{
    return 3;
}

// a stat changed by a die roll, as the chance square's (the panel's
// messages): the stat rolled (1-6), then even up, odd down
THUMB void __cmd_dqv_02187498::initialize()
{
    end_ = 0;
    phase_ = 0;
    stat_ = dssrand::rand(6) + 1;
    roll_ = 0;
    openPanelMessage();
}

THUMB void __cmd_dqv_02187498::execute()
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() == 1) {
        return;
    }
    if (unkfunc_dqv_0214baa8()->isDiceIdle() == 1) {
    switch (phase_) {
    case 0:
        unkfunc_dqv_0214baa8()->rollDice(stat_);
        phase_ = 1;
        break;
    case 1: {
        int stat = stat_;
        unkfunc_dqv_0214baa8()->die_ = stat;
        int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
        setStatNameMessage(stat_ - 1);
        TownWindowSystem::getSingleton()->openMessage(message + 1, 1);
        roll_ = dssrand::rand(6) + 1;
        phase_ = 2;
        break;
    }
    case 2:
        unkfunc_dqv_0214baa8()->die_ = 0;
        unkfunc_dqv_0214baa8()->rollDice(roll_);
        phase_ = 3;
        break;
    case 3: {
        int roll = roll_;
        unkfunc_dqv_0214baa8()->die_ = roll;
        DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(1, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
        int message;
        if (roll_ % 2 == 0) {
            message = special->unk_04;
        } else {
            message = special->unk_08;
        }
        setStatNameMessage(stat_ - 1);
        TownWindowSystem::getSingleton()->openMessage(message, 1);
        if (roll_ % 2 == 0) {
            if (isStatBlocked(1) == 1) {
                DqvSugorokuChangeRecord* change = (DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(2, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg);
                TownWindowSystem::getSingleton()->addCommonMessage(change->unk_04);
            }
        } else {
            if (isStatBlocked(0) == 1) {
                DqvSugorokuChangeRecord* change = (DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(3, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg);
                TownWindowSystem::getSingleton()->addCommonMessage(change->unk_04);
            }
        }
        phase_ = 4;
        break;
    }
    case 4:
        unkfunc_dqv_0214baa8()->die_ = 0;
        rollStatChange();
        end_ = 1;
        break;
    }
    }
}

THUMB int __cmd_dqv_02187498::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// 1: the stat rolled (1-6) cannot go that way
THUMB int __cmd_dqv_02187498::isStatBlocked(int up)
{
    int limit = 0;
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(limit)->haveStatusInfo_;
    if (up == 1) {
        switch (stat_) {
        case 1:
            if (info->getStrength(1) == 255) {
                limit = 1;
            }
            break;
        case 2:
            if (info->getAgility(1) == 255) {
                limit = 1;
            }
            break;
        case 3:
            if (info->getProtection(1) == 255) {
                limit = 1;
            }
            break;
        case 4:
            if (info->getWisdom(1) == 255) {
                limit = 1;
            }
            break;
        case 5:
            if (info->getLuck(1) == 255) {
                limit = 1;
            }
            break;
        case 6:
            if (info->getHpMax() == 999) {
                limit = 1;
            }
            break;
        }
    } else {
        switch (stat_) {
        case 1:
            if (info->getStrength(1) == 0) {
                limit = 1;
            }
            break;
        case 2:
            if (info->getAgility(1) == 0) {
                limit = 1;
            }
            break;
        case 3:
            if (info->getProtection(1) == 0) {
                limit = 1;
            }
            break;
        case 4:
            if (info->getWisdom(1) == 0) {
                limit = 1;
            }
            break;
        case 5:
            if (info->getLuck(1) == 0) {
                limit = 1;
            }
            break;
        case 6:
            if (info->getHpMax() == 1) {
                limit = 1;
            }
            break;
        }
    }
    return limit;
}

// the change: one up (even roll) or down (odd), unless at the limit
THUMB void __cmd_dqv_02187498::rollStatChange()
{
    char amount;
    status::HaveStatus* status = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_;
    amount = 1;
    if (roll_ % 2 != 0) {
        amount *= -1;
        if (isStatBlocked(0) == 1) {
            return;
        }
    } else {
        if (isStatBlocked(amount) == 1) {
            return;
        }
    }
    switch (stat_) {
    case 1:
        status->addStrength(amount);
        break;
    case 2:
        status->AddAgility(amount);
        break;
    case 3:
        status->addProtection(amount);
        break;
    case 4:
        status->addWisdom(amount);
        break;
    case 5:
        status->addLuck(amount);
        break;
    case 6:
        status->addHpMax(amount);
        if (status->getHpMax() < status->getHp()) {
            status->setHp(status->getHpMax());
        }
        break;
    }
}

// a square picked at random (1-38) that the chance table allows
THUMB void __cmd_dqv_02187850::initialize()
{
    openPanelMessage();
    int chance = dssrand::rand(38) + 1;
    DqvUnk020de3bc* state = &data_020de3bc;
    if (state->chance_ == 0) {
        state->chance_ = chance;
    } else {
        chance = state->chance_;
    }
    if (isChanceAllowed(chance) == 0) {
        do {
            chance = dssrand::rand(38) + 1;
        } while (isChanceAllowed(chance) == 0);
    }
    state->chance_ = chance;
}

THUMB int __cmd_dqv_02187850::isEnd()
{
    return data_020de3bc.chance_ + 0x60;
}

THUMB void __cmd_dqv_021878a0::initialize()
{
    openPanelMessage();
}

THUMB int __cmd_dqv_021878a0::isEnd()
{
    return 10;
}

THUMB void __cmd_dqv_021878ac::initialize()
{
    openPanelMessage();
    data_020de27c.unk_7c->panel_ = 0x44;
}

THUMB int __cmd_dqv_021878ac::isEnd()
{
    return 10;
}

THUMB void __cmd_dqv_021878c4::initialize()
{
}

THUMB int __cmd_dqv_021878c4::isEnd()
{
    return 10;
}

// a treasure (SugorokuSpecialData 2) after a YES/NO
THUMB void __cmd_dqv_021878cc::initialize()
{
    end_ = 0;
    asking_ = 1;
    item_ = 0;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_021878cc::execute()
{
    int answer = 0;
    if (asking_ == 1) {
        answer = g_TownMenuMessage.stat_;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        item_ = getTreasure(2, &prize_);
        asking_ = 0;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
    if (asking_ == 1) {
        return;
    }
    if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
        return;
    }
    if (item_ == 1) {
        data_020d9af0.menuType_ = 0x22;
        data_020d9af0.state_ = 7;
        MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
    } else {
        TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
        TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
        if (prize_.message2_ != 0) {
            TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
            TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
        }
    }
    end_ = 1;
}

THUMB int __cmd_dqv_021878cc::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// a treasure (SugorokuSpecialData 3) after a YES/NO
THUMB void __cmd_dqv_021879a0::initialize()
{
    end_ = 0;
    asking_ = 1;
    item_ = 0;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_021879a0::execute()
{
    int answer = 0;
    if (asking_ == 1) {
        answer = g_TownMenuMessage.stat_;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        item_ = getTreasure(3, &prize_);
        asking_ = 0;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
    if (asking_ == 1) {
        return;
    }
    if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
        return;
    }
    if (item_ == 1) {
        data_020d9af0.menuType_ = 0x22;
        data_020d9af0.state_ = 7;
        MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
    } else {
        TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
        TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
        if (prize_.message2_ != 0) {
            TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
            TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
        }
    }
    end_ = 1;
}

THUMB int __cmd_dqv_021879a0::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// a treasure (SugorokuSpecialData 4) after a YES/NO
THUMB void __cmd_dqv_02187a74::initialize()
{
    end_ = 0;
    asking_ = 1;
    item_ = 0;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02187a74::execute()
{
    int answer = 0;
    if (asking_ == 1) {
        answer = g_TownMenuMessage.stat_;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        item_ = getTreasure(4, &prize_);
        asking_ = 0;
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
    if (asking_ == 1) {
        return;
    }
    if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
        return;
    }
    if (item_ == 1) {
        data_020d9af0.menuType_ = 0x22;
        data_020d9af0.state_ = 7;
        MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
    } else {
        TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
        TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
        if (prize_.message2_ != 0) {
            TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
            TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
        }
    }
    end_ = 1;
}

THUMB int __cmd_dqv_02187a74::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_02187b48::initialize()
{
}

THUMB int __cmd_dqv_02187b48::isEnd()
{
    return 13;
}

THUMB void __cmd_dqv_02187b50::initialize()
{
}

THUMB int __cmd_dqv_02187b50::isEnd()
{
    return 13;
}

// a battle at once (1 in 16 and so on: == 0), or a YES/NO and a prize drawn;
// a drawn battle (kind 1) is kind 2
THUMB void __cmd_dqv_02187b58::initialize()
{
    end_ = 0;
    asking_ = 1;
    battle_ = 0;
    kind_ = -1;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    if (dssrand::rand(16) == 0 && data_020de2fc.unk_4c == 0) {
        startBoardBattle(2);
        end_ = 1;
        battle_ = 1;
    } else {
        openPanelMessage();
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void __cmd_dqv_02187b58::execute()
{
    if (end_ == 1 || battle_ == 1) {
        return;
    }
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            if (kind_ == 0 || kind_ == 1 || kind_ == 5) {
                end_ = 1;
                return;
            }
            if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
                return;
            }
            if (kind_ == 4) {
                data_020d9af0.menuType_ = 0x22;
                data_020d9af0.state_ = 7;
                MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
            } else {
                TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
                TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
                if (prize_.message2_ != 0) {
                    TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
                    TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
                }
            }
            end_ = 1;
        } else {
            asking_ = 0;
            kind_ = drawPrize(&prize_);
        }
    } else if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02187b58::isEnd()
{
    if (battle_ == 1) {
        return 0;
    }
    if (end_ == 1) {
        if (kind_ == 4) {
            if (data_020d9af0.state_ == 8) {
                return 3;
            }
            return 0;
        }
        if (kind_ == 0) {
            return 10;
        }
        if (kind_ == 1) {
            startBoardBattle(2);
            battle_ = 1;
            return 0;
        }
        return 3;
    }
    return 0;
}

// a battle at once (1 in 16 and so on: < 7), or a YES/NO and a prize drawn;
// a drawn battle (kind 1) is kind 3
THUMB void __cmd_dqv_02187cb0::initialize()
{
    end_ = 0;
    asking_ = 1;
    battle_ = 0;
    kind_ = -1;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    if (dssrand::rand(16) < 7 && data_020de2fc.unk_4c == 0) {
        startBoardBattle(3);
        end_ = 1;
        battle_ = 1;
    } else {
        openPanelMessage();
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void __cmd_dqv_02187cb0::execute()
{
    if (end_ == 1 || battle_ == 1) {
        return;
    }
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            if (kind_ == 0 || kind_ == 1 || kind_ == 5) {
                end_ = 1;
                return;
            }
            if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
                return;
            }
            if (kind_ == 4) {
                data_020d9af0.menuType_ = 0x22;
                data_020d9af0.state_ = 7;
                MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
            } else {
                TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
                TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
                if (prize_.message2_ != 0) {
                    TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
                    TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
                }
            }
            end_ = 1;
        } else {
            asking_ = 0;
            kind_ = drawPrize(&prize_);
        }
    } else if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02187cb0::isEnd()
{
    if (battle_ == 1) {
        return 0;
    }
    if (end_ == 1) {
        if (kind_ == 4) {
            if (data_020d9af0.state_ == 8) {
                return 3;
            }
            return 0;
        }
        if (kind_ == 0) {
            return 10;
        }
        if (kind_ == 1) {
            startBoardBattle(3);
            battle_ = 1;
            return 0;
        }
        return 3;
    }
    return 0;
}

// a battle at once (1 in 16 and so on: < 13), or a YES/NO and a prize drawn;
// a drawn battle (kind 1) is kind 4
THUMB void __cmd_dqv_02187e08::initialize()
{
    end_ = 0;
    asking_ = 1;
    battle_ = 0;
    kind_ = -1;
    prize_.riseup_ = 0;
    prize_.value_ = 0;
    prize_.room_ = 0;
    prize_.message_ = 0;
    prize_.message2_ = 0;
    if (dssrand::rand(16) < 13 && data_020de2fc.unk_4c == 0) {
        startBoardBattle(4);
        end_ = 1;
        battle_ = 1;
    } else {
        openPanelMessage();
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void __cmd_dqv_02187e08::execute()
{
    if (end_ == 1 || battle_ == 1) {
        return;
    }
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            if (kind_ == 0 || kind_ == 1 || kind_ == 5) {
                end_ = 1;
                return;
            }
            if (TownRiseupManager::getSingleton()->isUsed(prize_.riseup_) != 0) {
                return;
            }
            if (kind_ == 4) {
                data_020d9af0.menuType_ = 0x22;
                data_020d9af0.state_ = 7;
                MaterielMenu_WINDOW_MANAGER::setChangeTaishi(prize_.value_);
            } else {
                TextAPI::setMACRO0(0x32, 0xf0000000, prize_.value_);
                TownWindowSystem::getSingleton()->openMessage(prize_.message_, 1);
                if (prize_.message2_ != 0) {
                    TextAPI::setMACRO0(0x32, 0xf0000000, prize_.room_);
                    TownWindowSystem::getSingleton()->addCommonMessage(prize_.message2_);
                }
            }
            end_ = 1;
        } else {
            asking_ = 0;
            kind_ = drawPrize(&prize_);
        }
    } else if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02187e08::isEnd()
{
    if (battle_ == 1) {
        return 0;
    }
    if (end_ == 1) {
        if (kind_ == 4) {
            if (data_020d9af0.state_ == 8) {
                return 3;
            }
            return 0;
        }
        if (kind_ == 0) {
            return 10;
        }
        if (kind_ == 1) {
            startBoardBattle(4);
            battle_ = 1;
            return 0;
        }
        return 3;
    }
    return 0;
}

// a YES/NO; YES shows SugorokuSpecialData 6's message first
THUMB void __cmd_dqv_02187f60::initialize()
{
    end_ = 0;
    asking_ = 1;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02187f60::execute()
{
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
        } else {
            DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(6, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
            TownWindowSystem::getSingleton()->openMessage(special->unk_04, 1);
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02187f60::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// a YES/NO; YES shows SugorokuSpecialData 6's message first
THUMB void __cmd_dqv_02187ff0::initialize()
{
    end_ = 0;
    asking_ = 1;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02187ff0::execute()
{
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
        } else {
            DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(6, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
            TownWindowSystem::getSingleton()->openMessage(special->unk_04, 1);
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02187ff0::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// a YES/NO; YES shows SugorokuSpecialData 6's message first
THUMB void __cmd_dqv_02188080::initialize()
{
    end_ = 0;
    asking_ = 1;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02188080::execute()
{
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
        } else {
            DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(6, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
            TownWindowSystem::getSingleton()->openMessage(special->unk_04, 1);
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02188080::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// a YES/NO; YES shows SugorokuSpecialData 6's message first
THUMB void __cmd_dqv_02188110::initialize()
{
    end_ = 0;
    asking_ = 1;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02188110::execute()
{
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
        } else {
            DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(6, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
            TownWindowSystem::getSingleton()->openMessage(special->unk_04, 1);
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02188110::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_021881a0::initialize()
{
}

THUMB int __cmd_dqv_021881a0::isEnd()
{
    return 3;
}

// only with five or fewer: a YES/NO
THUMB void __cmd_dqv_021881a8::initialize()
{
    end_ = 0;
    asking_ = 1;
    yes_ = 0;
    if (unkfunc_dqv_0214baa8()->unk_1450 <= 5) {
        openPanelMessage();
        g_TownMenuMessage.setYesNo();
    }
}

THUMB void __cmd_dqv_021881a8::execute()
{
    if (unkfunc_dqv_0214baa8()->unk_1450 > 5) {
        return;
    }
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
            yes_ = 1;
        } else {
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_021881a8::isEnd()
{
    if (unkfunc_dqv_0214baa8()->unk_1450 > 5) {
        SoundManager::playSe(0x131, 0);
        return 10;
    }
    if (end_ == 1) {
        if (yes_ == 1) {
            SoundManager::playSe(0x131, 0);
            return 10;
        }
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_02188254::initialize()
{
    end_ = 0;
    asking_ = 1;
    openPanelMessage();
    g_TownMenuMessage.setYesNo();
}

THUMB void __cmd_dqv_02188254::execute()
{
    int answer = g_TownMenuMessage.stat_;
    yes_ = 0;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (asking_ == 0) {
            end_ = 1;
            yes_ = 1;
        } else {
            asking_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_02188254::isEnd()
{
    if (end_ == 1) {
        if (yes_ == 1) {
            SoundManager::playSe(0x131, 0);
            return 10;
        }
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_021882c4::initialize()
{
    openPanelMessage();
    status::g_Party.getPlayerStatus(0)->haveStatusInfo_.recovery();
}

THUMB int __cmd_dqv_021882c4::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021882e4::initialize()
{
    TownWindowSystem::getSingleton()->openMessage(0xca6ad, 1);
    data_020de2fc.unk_58 = 1;
}

THUMB int __cmd_dqv_021882e4::isEnd()
{
    return 3;
}

// gold found on a panel: as much as fits under 999999, with the change
// table's message for all of it or part of it
THUMB void findGold(int gold)
{
    int room = 999999 - status::g_Party.gold_;
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    int extra = 0;
    status::g_Party.addGold(gold);
    TextAPI::setMACRO0(0x32, 0xf0000000, gold);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
    if (room == 0) {
        extra = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(extra, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_04;
    } else if (room < gold) {
        TextAPI::setMACRO0(0x32, 0xf0000000, room);
        extra = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(extra, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_08;
    }
    if (extra != 0) {
        TownWindowSystem::getSingleton()->addCommonMessage(extra);
    }
}

// gold lost (not below 0)
THUMB int loseGold(int gold)
{
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    int left = status::g_Party.gold_ - gold;
    if (left < 0) {
        left = 0;
    }
    status::g_Party.setGold(left);
    TextAPI::setMACRO0(0x64, 0xf0000000, gold);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
    return 1;
}

// the board's points (data_020de3be) up, to 999
THUMB void addPoints(int n)
{
    int total;
    unsigned short* points = &data_020de3be;
    total = *points + n;
    if (total > 999) {
        total = 999;
    }
    *points = total;
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    TextAPI::setMACRO0(0x65, 0xf0000000, n);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
}

// and down, to 0
THUMB void subPoints(int n)
{
    int total;
    unsigned short* points = &data_020de3be;
    total = *points - n;
    if (total < 0) {
        total = 0;
    }
    *points = total;
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    TextAPI::setMACRO0(0x66, 0xf0000000, n);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
}

// a forward move of n squares
THUMB void moveForward(int n)
{
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    data_020de3bc.unk_05 = n;
    TextAPI::setMACRO0(0x67, 0xf0000000, n);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
}

// a backward move of n squares
THUMB void moveBack(signed char n)
{
    int message = ((DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg))->message_;
    signed char size = absSteps(n);
    data_020de3bc.unk_05 = size;
    data_020dc07c.unk_00 = 1;
    TextAPI::setMACRO0(0x68, 0xf0000000, size);
    TownWindowSystem::getSingleton()->openMessage(message, 1);
}

THUMB signed char absSteps(signed char n)
{
    if (n < 0) {
        n = -n;
    }
    return n;
}

// 1: the chance record allows the board (the board's 0x1450: 1-14, a bit
// of the record's two flag bytes)
THUMB int isChanceAllowed(int chance)
{
    signed char allowed = 0;
    DqvSugorokuChanceRecord* record = (DqvSugorokuChanceRecord*)SugorokuChanceData::s_table.get(chance, SugorokuChanceData::s_buffer, SugorokuChanceData::s_file, SugorokuChanceData::s_arg);
    switch (unkfunc_dqv_0214baa8()->unk_1450) {
    case 1:
        allowed = TYPE_BIT(record->boards_[0], 0);
        break;
    case 2:
        allowed = TYPE_BIT(record->boards_[0], 1);
        break;
    case 3:
        allowed = TYPE_BIT(record->boards_[0], 2);
        break;
    case 4:
        allowed = TYPE_BIT(record->boards_[0], 3);
        break;
    case 5:
        allowed = TYPE_BIT(record->boards_[0], 4);
        break;
    case 6:
        allowed = TYPE_BIT(record->boards_[0], 5);
        break;
    case 7:
        allowed = TYPE_BIT(record->boards_[0], 6);
        break;
    case 8:
        allowed = TYPE_BIT(record->boards_[0], 7);
        break;
    case 9:
        allowed = TYPE_BIT(record->boards_[1], 0);
        break;
    case 10:
        allowed = TYPE_BIT(record->boards_[1], 1);
        break;
    case 11:
        allowed = TYPE_BIT(record->boards_[1], 2);
        break;
    case 12:
        allowed = TYPE_BIT(record->boards_[1], 3);
        break;
    case 13:
        allowed = TYPE_BIT(record->boards_[1], 4);
        break;
    case 14:
        allowed = TYPE_BIT(record->boards_[1], 5);
        break;
    }
    return allowed;
}

// the panel's message
THUMB void openPanelMessage()
{
    DqvSugorokuChanceRecord* panel = (DqvSugorokuChanceRecord*)SugorokuPanelData::s_table.get(data_020de27c.unk_7c->panel_ + 1, SugorokuPanelData::s_buffer, SugorokuPanelData::s_file, SugorokuPanelData::s_arg);
    TownWindowSystem::getSingleton()->openMessage(panel->message_, 1);
}

// a treasure square: the furniture record of the square's object gives gold
// or an item, once (its flag); SugorokuSpecialData's record the messages
THUMB int getTreasure(int index, DqvSugorokuPrize* prize)
{
    DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(index, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
    int item = 0;
    int type = 0;
    int furniture = TownFurnitureManager::getSingleton()->getFurnitureIndex(data_020de27c.unk_7c->id_);
    DqvFurnitureRecord* treasure = (DqvFurnitureRecord*)FurnitureData::s_table.get(furniture, FurnitureData::s_buffer, FurnitureData::s_file, FurnitureData::s_arg);
    if (data_020d4478.getFurnFlag(treasure->flag_) == 0) {
        int found = 0;
        int gold = treasure->gold_;
        if (gold != 0) {
            found = 1;
            int room = 999999 - status::g_Party.gold_;
            type = 1000;
            status::g_Party.addGold(gold);
            prize->message_ = special->unk_08;
            if (room == 0) {
                prize->message2_ = special->unk_0c;
            } else if (room < gold) {
                prize->message2_ = special->unk_10;
            }
            prize->value_ = gold;
            prize->room_ = room;
            data_020d4478.setFurnFlag(treasure->flag_);
        } else {
            int itemType = treasure->item_;
            if (itemType != 0) {
                found = 1;
                prize->value_ = itemType;
                type = itemType;
                data_020d4478.setFurnFlag(treasure->flag_);
                item = 1;
            } else {
                prize->message_ = special->unk_14;
            }
        }
        if (found == 1) {
            dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
            if (type == 0xd1) {
                prize->riseup_ = TownRiseupManager::getSingleton()->setupMedal(pos);
            } else {
                prize->riseup_ = TownRiseupManager::getSingleton()->setup(type, pos);
            }
        }
    } else {
        prize->message_ = special->unk_14;
    }
    return item;
}

// a prize drawn by the square's weights: 0 and 1 nothing (a message), 2 and 3
// gold (the square's range), 4 an item from the square's group, 5 a message
THUMB int drawPrize(DqvSugorokuPrize* prize)
{
    int first = unkfunc_dqv_0214baa8()->square_;
    DqvSugorokuSpecialRecord* special = (DqvSugorokuSpecialRecord*)SugorokuSpecialData::s_table.get(5, SugorokuSpecialData::s_buffer, SugorokuSpecialData::s_file, SugorokuSpecialData::s_arg);
    int message = 0;
    unsigned char weights[6];
    int i;
    for (i = 0; i < 6; i++) {
        weights[i] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + i, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_0a << 3;
    }
    int kind = unkfunc_dqv_020506ac(weights, 6);
    if (isChanceAllowed(0x17) == 0 && kind == 0) {
        do {
            kind = unkfunc_dqv_020506ac(weights, 6);
        } while (kind == 0);
    }
    switch (kind) {
    case 0:
        message = special->unk_04;
        prize->value_ = -1;
        break;
    case 1:
        message = special->unk_0c;
        prize->value_ = -1;
        break;
    case 2:
    case 3: {
        DqvSugorokuSquareRecord* gold = (DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + kind, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg);
        int room = 999999 - status::g_Party.gold_;
        int lo = gold->goldLo_;
        prize->value_ = lo + dssrand::rand(gold->goldHi_ - lo);
        prize->room_ = room;
        status::g_Party.addGold(prize->value_);
        prize->message_ = special->unk_10;
        if (room == 0) {
            prize->message2_ = special->unk_14;
        } else if (room < prize->value_) {
            prize->message2_ = special->unk_18;
        }
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        prize->riseup_ = TownRiseupManager::getSingleton()->setup(1000, pos);
        return kind;
    }
    case 4: {
        unsigned char count = 0;
        int next;
        do {
            if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_04 == 0) {
                break;
            }
            count++;
            next = first + count;
            if (next == SugorokuData::s_table.count_) {
                break;
            }
        } while (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(next, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->last_ == 0);
        unsigned char itemWeights[12] = {0};
        for (int i = 0; i < 12; i++) {
            itemWeights[i] = 0;
        }
        for (int i = 0; i < count; i++) {
            itemWeights[i] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + i, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->weight_;
        }
        int pick = unkfunc_dqv_020506ac(itemWeights, count);
        prize->value_ = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + pick, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_04;
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        if (prize->value_ == 0xd1) {
            prize->riseup_ = TownRiseupManager::getSingleton()->setupMedal(pos);
        } else {
            prize->riseup_ = TownRiseupManager::getSingleton()->setup(prize->value_, pos);
        }
        return kind;
    }
    case 5:
        message = special->unk_1c;
        prize->value_ = -1;
        break;
    }
    TownWindowSystem::getSingleton()->openMessage(message, 1);
    return kind;
}

// a board battle: kinds 0, 3 and 4 by the hero's level, 1 group 0x81, 2 groups 1-4
THUMB void startBoardBattle(int kind)
{
    int level = status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_.level_;
    int lo = 0;
    int hi = lo;
    int group;
    switch (kind) {
    case 0:
        lo = dss::clamp<int>(7, level - 6, 45);
        hi = dss::clamp<int>(7, level - 3, 45);
        break;
    case 2:
        lo = 1;
        hi = 4;
        break;
    case 3:
        lo = dss::clamp<int>(4, level - 8, 15);
        hi = dss::clamp<int>(4, level - 5, 15);
        break;
    case 4:
        lo = dss::clamp<int>(5, level - 5, 25);
        hi = dss::clamp<int>(5, level - 3, 25);
        break;
    }
    if (kind == 1) {
        group = 0x81;
    } else {
        group = encount::Encount::getSingleton()->tile_.unkfunc_dqv_02035854(lo, hi);
    }
    g_Stage.updateBattleMap();
    encount::Encount::getSingleton()->forceEventBrew(group);
    data_020dc07c.unk_0c = 4;
    data_020dc07c.unk_10 = data_020de27c.unk_7c->id_;
    encount::Encount::getSingleton()->tile_.unk_08 = 0;
    encount::Encount::getSingleton()->tile_.eventEncount_ = 1;
}

// isEnd of the move commands: 3, or 5 for a move; 0 while a message is open
THUMB int moveIsEnd(int move)
{
    int result = 3;
    if (move == 1) {
        result = 5;
    }
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() == 1) {
        result = 0;
    }
    return result;
}
