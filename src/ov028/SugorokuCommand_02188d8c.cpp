// Dragon Quest V: the sugoroku (T 'n' T board) script commands, overlay 28
// 0x02188D8C-0x02189BB0 (DQV's own; the names are ours): the chance squares'
// stat changes (up or down by one or two, or by a die roll), gold found and
// lost, board battles, the prize square, and their messages
// (SugorokuChanceData's records). Thumb, the commands' inline execute too.
#pragma ipa file
#pragma thumb on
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
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/ShopMenuControl.hpp"

THUMB void __cmd_dqv_02188d8c::initialize()
{
    changeStat(0, 1, 1);
}

THUMB int __cmd_dqv_02188d8c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188da0::initialize()
{
    changeStat(0, 2, 1);
}

THUMB int __cmd_dqv_02188da0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188db4::initialize()
{
    changeStat(1, 1, 1);
}

THUMB int __cmd_dqv_02188db4::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188dc8::initialize()
{
    changeStat(1, 2, 1);
}

THUMB int __cmd_dqv_02188dc8::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188ddc::initialize()
{
    changeStat(2, 1, 1);
}

THUMB int __cmd_dqv_02188ddc::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188df0::initialize()
{
    changeStat(2, 2, 1);
}

THUMB int __cmd_dqv_02188df0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e04::initialize()
{
    changeStat(3, 1, 1);
}

THUMB int __cmd_dqv_02188e04::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e18::initialize()
{
    changeStat(3, 1, 0);
}

THUMB int __cmd_dqv_02188e18::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e2c::initialize()
{
    changeStat(4, 1, 1);
}

THUMB int __cmd_dqv_02188e2c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e40::initialize()
{
    changeStat(4, 2, 1);
}

THUMB int __cmd_dqv_02188e40::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e54::initialize()
{
    changeStat(0, 1, 0);
}

THUMB int __cmd_dqv_02188e54::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e68::initialize()
{
    changeStat(1, 1, 0);
}

THUMB int __cmd_dqv_02188e68::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e7c::initialize()
{
    changeStat(2, 1, 0);
}

THUMB int __cmd_dqv_02188e7c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188e90::initialize()
{
    changeStat(4, 1, 0);
}

THUMB int __cmd_dqv_02188e90::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188ea4::initialize()
{
    openChanceMessage();
}

THUMB int __cmd_dqv_02188ea4::isEnd()
{
    return 10;
}

THUMB void __cmd_dqv_02188eb0::initialize()
{
    started_ = 0;
    openChanceMessage();
    group_ = getBattleGroup(0);
}

THUMB void __cmd_dqv_02188eb0::execute()
{
    if (started_ != 1) {
        started_ = startChanceBattle(group_);
    }
}

THUMB int __cmd_dqv_02188eb0::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_02188ee0::initialize()
{
    started_ = 0;
    openChanceMessage();
    group_ = getBattleGroup(1);
}

THUMB void __cmd_dqv_02188ee0::execute()
{
    if (started_ != 1) {
        started_ = startChanceBattle(group_);
    }
}

THUMB int __cmd_dqv_02188ee0::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_02188f10::initialize()
{
    started_ = 0;
    openChanceMessage();
    group_ = getBattleGroup(2);
}

THUMB void __cmd_dqv_02188f10::execute()
{
    if (started_ != 1) {
        started_ = startChanceBattle(group_);
    }
}

THUMB int __cmd_dqv_02188f10::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_02188f40::initialize()
{
    started_ = 0;
    openChanceMessage();
    group_ = getBattleGroup(3);
}

THUMB void __cmd_dqv_02188f40::execute()
{
    if (started_ != 1) {
        started_ = startChanceBattle(group_);
    }
}

THUMB int __cmd_dqv_02188f40::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_02188f70::initialize()
{
    chanceLoseGold(100);
}

THUMB int __cmd_dqv_02188f70::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188f80::initialize()
{
    chanceFindGold(100);
}

THUMB int __cmd_dqv_02188f80::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188f90::initialize()
{
    openChanceMessage();
    data_020de2fc.unk_4c = 1;
}

THUMB int __cmd_dqv_02188f90::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02188fa8::initialize()
{
    openChanceMessage();
    TownWindowSystem::getSingleton()->addCommonMessage(0xca670);
}

THUMB int __cmd_dqv_02188fa8::isEnd()
{
    return 10;
}

// a stat changed by a die roll: the stat rolled (1-6) and shown on the
// board's die, then a second roll (even: up, odd: down)
THUMB void __cmd_dqv_02188fc4::initialize()
{
    end_ = 0;
    phase_ = 0;
    stat_ = dssrand::rand(6) + 1;
    roll_ = 0;
    DqvSugorokuChanceRecord* chance = (DqvSugorokuChanceRecord*)SugorokuChanceData::s_table.get(data_020de3bc.chance_, SugorokuChanceData::s_buffer, SugorokuChanceData::s_file, SugorokuChanceData::s_arg);
    TownWindowSystem::getSingleton()->openMessage(chance->message_, 1);
}

THUMB void __cmd_dqv_02188fc4::execute()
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
        int message = ((DqvSugorokuChanceRecord*)SugorokuChanceData::s_table.get(data_020de3bc.chance_, SugorokuChanceData::s_buffer, SugorokuChanceData::s_file, SugorokuChanceData::s_arg))->message_;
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
            if (isStatChangeBlocked(stat_, 1) == 1) {
                DqvSugorokuChangeRecord* change = (DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(2, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg);
                TownWindowSystem::getSingleton()->addCommonMessage(change->unk_04);
            }
        } else {
            if (isStatChangeBlocked(stat_, 0) == 1) {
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

THUMB int __cmd_dqv_02188fc4::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

// the change: the stat one up (even roll) or down (odd), unless it is at
// its limit; HP is capped by the new maximum
THUMB void __cmd_dqv_02188fc4::rollStatChange()
{
    char amount;
    status::HaveStatus* status = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_;
    amount = 1;
    if (roll_ % 2 != 0) {
        if (isStatChangeBlocked(stat_, 0) == 1) {
            return;
        }
        amount *= -1;
    } else {
        if (isStatChangeBlocked(stat_, amount) == 1) {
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

// the prize square: a YES/NO, then a prize picked by weight from the
// square's group and shown on the board (a medal is riseup 0xD1); the shop
// menu 0x22 opens once it has been shown
THUMB void __cmd_dqv_021892a8::initialize()
{
    end_ = 0;
    phase_ = 1;
    riseupType_ = 0;
    riseup_ = 0;
    openChanceMessage();
    g_TownMenuMessage.setYesNo();
}

// the record past the table's last (an inline predicate: DQV compares the index
// against the count, `cmp r1, r0`; the test written in place compares the other way)
static inline bool isLastRecord(int index)
{
    return index == SugorokuData::s_table.count_;
}

THUMB void __cmd_dqv_021892a8::execute()
{
    int answer = g_TownMenuMessage.stat_;
    if (answer == menu::MenuBase::MENUBASE_STAT_OK) {
        if (phase_ == 0) {
            if (!TownRiseupManager::getSingleton()->isUsed(riseup_)) {
                data_020d9af0.menuType_ = 0x22;
                data_020d9af0.state_ = 7;
                MaterielMenu_WINDOW_MANAGER::setChangeTaishi(riseupType_);
                end_ = 1;
            }
        } else {
            unsigned char count = 0;
            int first = unkfunc_dqv_0214baa8()->square_;
            do {
                if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_04 == 0) {
                    break;
                }
                count++;
                if (isLastRecord(first + count)) {
                    break;
                }
            } while (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->last_ == 0);
            unsigned char weights[12];
            for (int i = 0; i < count; i++) {
                weights[i] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + i, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->weight_;
            }
            int pick = unkfunc_dqv_020506ac(weights, count);
            riseupType_ = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + pick, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_04;
            dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
            if (riseupType_ == 0xd1) {
                riseup_ = TownRiseupManager::getSingleton()->setupMedal(pos);
            } else {
                riseup_ = TownRiseupManager::getSingleton()->setup(riseupType_, pos);
            }
            phase_ = 0;
        }
    }
    if (answer == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        end_ = 1;
    }
}

THUMB int __cmd_dqv_021892a8::isEnd()
{
    if (end_ == 1) {
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_0218946c::initialize()
{
    openChanceMessage();
    data_020dc07c.chance_.points_ = data_020dc07c.chance_.getPoints() + 10;
}

THUMB int __cmd_dqv_0218946c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02189484::initialize()
{
    openChanceMessage();
}

THUMB int __cmd_dqv_02189484::isEnd()
{
    return 10;
}

THUMB void __cmd_dqv_02189490::initialize()
{
    openChanceMessage();
    data_020de2fc.unk_58 = 1;
}

THUMB int __cmd_dqv_02189490::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_021894a8::initialize()
{
    data_020de3bc.unk_05 = 6;
    openChanceMessage();
}

THUMB int __cmd_dqv_021894a8::isEnd()
{
    return 5;
}

THUMB void __cmd_dqv_021894c0::initialize()
{
    data_020dc07c.unk_00 = 1;
    data_020de3bc.unk_05 = 5;
    openChanceMessage();
}

THUMB int __cmd_dqv_021894c0::isEnd()
{
    return 5;
}

THUMB void __cmd_dqv_021894e0::initialize()
{
    openChanceMessage();
    data_020de2fc.unk_50 = 1;
    data_020de33c.unk_14 = 3;
}

THUMB int __cmd_dqv_021894e0::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_02189500::initialize()
{
    openChanceMessage();
}

THUMB int __cmd_dqv_02189500::isEnd()
{
    return 10;
}

THUMB void __cmd_dqv_0218950c::initialize()
{
    chanceFindGold(10);
}

THUMB int __cmd_dqv_0218950c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_0218951c::initialize()
{
    chanceFindGold(20);
}

THUMB int __cmd_dqv_0218951c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_0218952c::initialize()
{
    chanceFindGold(30);
}

THUMB int __cmd_dqv_0218952c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_0218953c::initialize()
{
    chanceLoseGold(10);
}

THUMB int __cmd_dqv_0218953c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_0218954c::initialize()
{
    chanceLoseGold(20);
}

THUMB int __cmd_dqv_0218954c::isEnd()
{
    return 3;
}

THUMB void __cmd_dqv_0218955c::initialize()
{
    chanceLoseGold(30);
}

THUMB int __cmd_dqv_0218955c::isEnd()
{
    return 3;
}

// the chance square's message (its record's first word)
THUMB void openChanceMessage()
{
    int message = ((DqvSugorokuChanceRecord*)SugorokuChanceData::s_table.get(data_020de3bc.chance_, SugorokuChanceData::s_buffer, SugorokuChanceData::s_file, SugorokuChanceData::s_arg))->message_;
    TownWindowSystem::getSingleton()->openCommonMessage();
    TownWindowSystem::getSingleton()->serialCommonMessage(message);
}

// stat 0-4: strength, agility, protection, wisdom, luck
THUMB void changeStat(int stat, char amount, int up)
{
    int message;
    openChanceMessage();
    if (isStatChangeBlocked(stat, up) == 1) {
        if (up == 1) {
            message = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(2, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_04;
        } else {
            message = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(3, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_04;
        }
    } else {
        status::HaveStatus* status = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_;
        int room = 0;
        if (up == 0) {
            amount *= -1;
        }
        switch (stat) {
        case 0:
            room = 255 - status->baseStatus_.strength_;
            status->addStrength(amount);
            break;
        case 1:
            room = 255 - status->getAgility();
            status->AddAgility(amount);
            break;
        case 2:
            room = 255 - status->baseStatus_.protection_;
            status->addProtection(amount);
            break;
        case 3:
            room = 255 - status->getWisdom();
            status->addWisdom(amount);
            break;
        case 4:
            room = 255 - status->getLuck();
            status->addLuck(amount);
            break;
        }
        if (up == 1) {
            if (amount == 2) {
                if (room == 1) {
                    message = 0xca6a7;
                } else {
                    message = 0xca6a9;
                }
            } else {
                message = 0xca6a7;
            }
        } else {
            message = 0xca6ab;
        }
    }
    setStatNameMessage(stat);
    TownWindowSystem::getSingleton()->addCommonMessage(message);
}

// stat 0-4 as above, 5 the HP maximum
THUMB int isStatChangeBlocked(int stat, int up)
{
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(0)->haveStatusInfo_;
    int limit = 0;
    if (up == 1) {
        switch (stat) {
        case 0:
            if (info->getStrength(1) == 255) {
                limit = 1;
            }
            break;
        case 1:
            if (info->getAgility(1) == 255) {
                limit = 1;
            }
            break;
        case 2:
            if (info->getProtection(1) == 255) {
                limit = 1;
            }
            break;
        case 3:
            if (info->getWisdom(1) == 255) {
                limit = 1;
            }
            break;
        case 4:
            if (info->getLuck(1) == 255) {
                limit = 1;
            }
            break;
        case 5:
            if (info->getHpMax() == 999) {
                limit = 1;
            }
            break;
        }
    } else {
        switch (stat) {
        case 0:
            if (info->getStrength(1) == 0) {
                limit = 1;
            }
            break;
        case 1:
            if (info->getAgility(1) == 0) {
                limit = 1;
            }
            break;
        case 2:
            if (info->getProtection(1) == 0) {
                limit = 1;
            }
            break;
        case 3:
            if (info->getWisdom(1) == 0) {
                limit = 1;
            }
            break;
        case 4:
            if (info->getLuck(1) == 0) {
                limit = 1;
            }
            break;
        case 5:
            if (info->getHpMax() == 1) {
                limit = 1;
            }
            break;
        }
    }
    return limit;
}

// a monster group from the square's group (kind 0-3: one of four columns),
// at random; with none, the hero's level picks one
THUMB int getBattleGroup(int kind)
{
    int count = 0;
    int first = unkfunc_dqv_0214baa8()->square_;
    int groups[12];
    int end = 0;
    for (int i = 0; i < 12; i++) {
        groups[i] = 0;
    }
    do {
        switch (kind) {
        case 0:
            if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group0_ != 0) {
                groups[count] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group0_;
                count++;
            } else {
                end = 1;
            }
            break;
        case 1:
            if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group1_ != 0) {
                groups[count] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group1_;
                count++;
            } else {
                end = 1;
            }
            break;
        case 2:
            if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group2_ != 0) {
                groups[count] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group2_;
                count++;
            } else {
                end = 1;
            }
            break;
        case 3:
            if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group3_ != 0) {
                groups[count] = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->group3_;
                count++;
            } else {
                end = 1;
            }
            break;
        }
    } while (end != 1 && ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(first + count, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->last_ == 0);
    if (count == 0) {
        int level = status::g_Party.getPlayerStatus(0)->haveStatusInfo_.haveStatus_.level_;
        return encount::Encount::getSingleton()->tile_.unkfunc_dqv_020357bc(level);
    }
    return groups[dssrand::rand(count)];
}

// a board battle against the group (once no message is open)
THUMB int startChanceBattle(int group)
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() == 1) {
        return 0;
    }
    g_Stage.updateBattleMap();
    encount::Encount::getSingleton()->forceEventBrew(group);
    data_020dc07c.unk_0c = 4;
    data_020dc07c.unk_10 = data_020de27c.unk_7c->id_;
    encount::Encount::getSingleton()->tile_.unk_08 = 0;
    encount::Encount::getSingleton()->tile_.eventEncount_ = 1;
    return 1;
}

// gold found: as much as fits under 999999, with the change table's message
// for all of it or for part of it
THUMB void chanceFindGold(int gold)
{
    int room = 999999 - status::g_Party.gold_;
    int message = 0;
    status::g_Party.addGold(gold);
    TextAPI::setMACRO0(0x32, 0xf0000000, gold);
    TextAPI::setMACRO0(0x6a, 0xf0000000, gold);
    openChanceMessage();
    if (room == 0) {
        message = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(0, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_04;
    } else if (room < gold) {
        message = ((DqvSugorokuChangeRecord*)SugorokuChangeData::s_table.get(0, SugorokuChangeData::s_buffer, SugorokuChangeData::s_file, SugorokuChangeData::s_arg))->unk_08;
    }
    if (message != 0) {
        TextAPI::setMACRO0(0x32, 0xf0000000, room);
        TextAPI::setMACRO0(0x6a, 0xf0000000, room);
        TownWindowSystem::getSingleton()->addCommonMessage(message);
    }
}

// gold lost (not below 0)
THUMB int chanceLoseGold(int gold)
{
    int left = status::g_Party.gold_ - gold;
    if (left < 0) {
        left = 0;
    }
    status::g_Party.setGold(left);
    TextAPI::setMACRO0(0x64, 0xf0000000, gold);
    openChanceMessage();
    return 1;
}

// the stat's name (0-5: strength, agility, protection, wisdom, luck, HP max)
THUMB void setStatNameMessage(int stat)
{
    switch (stat) {
    case 0:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0x11c);
        break;
    case 1:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0xd9);
        break;
    case 2:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0x11e);
        break;
    case 3:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0xda);
        break;
    case 4:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0xdb);
        break;
    case 5:
        TextAPI::setMACRO0(0x17, 0xe0000000, 0x3dd);
        break;
    }
}
