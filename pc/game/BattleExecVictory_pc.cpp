#if 0  // 2026-11-12: superseded. The unit is decompiled (src/ov000/btl/BattleExecVictory.cpp, data order included) and the PC
       // build compiles that file like every other; this stand-in is kept for reference (pc/datamap.txt has its line commented).
// PC build: DQV's battle-flow steps (overlay 0, 0x021375AC-0x02138658;
// .bss 0x0216E6C0-0x0216EB58; static init 0x0213CA00): the battle start
// message, the sleeping monsters, the first attack, the victory (defeated,
// EXP, gold, items), a monster asking to join, the party's reorder, the
// defeat and the escape. The unit is not decompiled for DQV yet (its code
// matches, its data order does not: scratch/BattleExecVictory_wip.cpp,
// docs/TODO.md), so on the DS the retail code runs; the PC compiles this
// copy of that C, which matches DQV's code function for function.
//
// It stands in for the unit (pc/datamap.txt "@ov000"): the 13 objects
// (btl::g_BattleExec...) go to their retail addresses and their static
// constructors run when overlay 0 starts, at the retail init's .ctor slot.
// Left out: DQIV's dead Velorinman statics and InitBattleExecEvent00 (no
// code uses them in DQV). s_joinAccepted is native (retail keeps it at
// 0x0216E6C4, read by nothing else).
#include "ov003/btl/BattleExecVictory.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"

#include "main/status/MemberStore.hpp"


void btl::BattleExecEncount::setup()
{
    encount::Encount::getSingleton();
    BattleMessage::openEncountMessage();
    for (int i = 0; i < 4; i++) {
        int monsterIndex = encount::Encount::getSingleton()->monsterIndex_[i];
        int monsterCount = encount::Encount::getSingleton()->monsterCount_[i];
        if (monsterCount != 0) {
            TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
            if (monsterCount == 1) {
                BattleMessage::addEncountMessage(0xc38ea);
            }
            else {
                BattleMessage::addEncountMessage(0xc38ee);
            }
        }
    }
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
    BattleAutoFeed::setEncountMessage();
}

bool btl::BattleExecEncount::isEnd()
{
    if (g_GlobalDQ4.getPartId() == 5) {
        if (BattleAutoFeed::isEndEncountMessage()) {
            return true;
        }
    }
    else if (MenuAPI::isFinishMessageWindow()) {
        return true;
    }
    return false;
}

btl::BattleExecEncount btl::g_BattleExecEncount;

void btl::BattleExecStatus::setup()
{
    setupLast();
    group_ = 0;
    allAsleepTold_ = 0;
}

bool btl::BattleExecStatus::isEnd()
{
    if (g_GlobalDQ4.getPartId() == 5) {
        if (BattleAutoFeed::isEndEncountMessage() && isNext()) {
            return true;
        }
    }
    else if (MenuAPI::isFinishMessageWindow() && isNext()) {
        return true;
    }
    return false;
}

void btl::BattleExecStatus::setupLast()
{
    index_ = 0;
    monsterCount_ = g_monster.getCount();
}

// DQV: tells which monsters sleep, a group at a time (all asleep: one message);
// 1 when nothing is left to tell
int btl::BattleExecStatus::isNext()
{
    int allAsleep = 1;
    for (int i = 0; i < monsterCount_; i++) {
        if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
            allAsleep = 0;
        }
    }
    if (allAsleep) {
        if (allAsleepTold_) {
            return 1;
        }
        if (encount::Encount::getSingleton()->monsterCount_[1] != 0) {
            TextAPI::setMACRO0(13, 0x60000000, 0xf6);
            BattleMessage::openEncountMessage();
            BattleMessage::addEncountMessage(0xc390e);
        }
        else {
            TextAPI::setMACRO0(13, 0x60000000, g_monster.getMonsterStatus(0)->characterIndex_);
            BattleMessage::openEncountMessage();
            if (monsterCount_ == 1) {
                BattleMessage::addEncountMessage(0xc390a);
            }
            else {
                BattleMessage::addEncountMessage(0xc390c);
            }
        }
        allAsleepTold_ = 1;
        return 0;
    }
    int monsterIndex = 0;
    for (int group = group_; group < 4; group++) {
        if (g_monster.getMonsterCountInGroup(group) == 0) {
            continue;
        }
        int groupAsleep = 1;
        int asleep = 0;
        for (int i = 0; i < monsterCount_; i++) {
            if (group == g_monster.getMonsterStatus(i)->characterGroup_) {
                if (!g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
                    groupAsleep = 0;
                }
                else {
                    asleep++;
                }
                monsterIndex = g_monster.getMonsterStatus(i)->characterIndex_;
            }
        }
        if (groupAsleep && asleep > 1) {
            TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
            BattleMessage::openEncountMessage();
            BattleMessage::addEncountMessage(0xc390c);
            group_ = group + 1;
            return 0;
        }
        for (int i = index_; i < monsterCount_; i++) {
            if (group == g_monster.getMonsterStatus(i)->characterGroup_
                && g_monster.getMonsterStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSleep)) {
                int index = g_monster.getMonsterStatus(i)->characterIndex_;
                if (g_monster.getMonsterCountDeadOrAlive(index) == 1 && !encount::Encount::getSingleton()->getMonsterCountName(index)) {
                    TextAPI::setMACRO0(13, 0x60000000, index);
                }
                else {
                    TextAPI::setMACRO0(13, 0x60000000, index, g_monster.getMonsterStatus(i)->sortIndex_);
                }
                BattleMessage::openEncountMessage();
                BattleMessage::addEncountMessage(0xc390a);
                index_ = i + 1;
                return 0;
            }
        }
    }
    return 1;
}

btl::BattleExecStatus btl::g_BattleExecStatus;

void btl::BattleExecFirstAttack::setup()
{
    int kind;
    FirstAttack firstAttack = BattleActorManager2::getSingleton()->getFirstAttack();
    if (firstAttack == 1) {
        kind = dssrand::rand(2);
    }
    else if (firstAttack == 2) {
        kind = dssrand::rand(2) + 2;
    }
    else {
        return;
    }

    BattleMessage::openEncountMessage();
    int message = 0;
    int callType = g_monster.getMonsterCallType();
    switch (kind) {
    case 0:
        if (callType == 0) message = 0xc38f2;
        if (callType == 1) message = 0xc38f4;
        if (callType == 2) message = 0xc38f6;
        break;
    case 1:
        if (callType == 0) message = 0xc38f8;
        if (callType == 1) message = 0xc38fa;
        if (callType == 2) message = 0xc38fc;
        break;
    case 2:
        if (callType == 0) message = 0xc38fe;
        if (callType == 1) message = 0xc3900;
        if (callType == 2) message = 0xc3902;
        break;
    case 3:
        if (callType == 0) message = 0xc3904;
        if (callType == 1) message = 0xc3906;
        if (callType == 2) message = 0xc3908;
        break;
    }
    if (callType == 2) {
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
    }
    else {
        TextAPI::setMACRO0(13, 0x60000000, g_monster.getMonsterCallIndex());
    }
    BattleMessage::addEncountMessage(message);
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
    BattleAutoFeed::setEncountMessage();
}

bool btl::BattleExecFirstAttack::isEnd()
{
    if (g_GlobalDQ4.getPartId() == 5) {
        if (BattleAutoFeed::isEndEncountMessage()) {
            return true;
        }
    }
    else if (MenuAPI::isFinishMessageWindow()) {
        return true;
    }
    return false;
}

btl::BattleExecFirstAttack btl::g_BattleExecFirstAttack;

static int s_joinAccepted;                  // DQV: the monster was taken in (names ours)

void btl::BattleExecVictory00::setup()
{
    int message = 0;
    if ((BattleActorManager2::getSingleton()->winningStatus_ & 0xffff0000) == 0x40000) {
        TextAPI::setMACRO0(13, 0x60000000, (unsigned short)BattleActorManager2::getSingleton()->winningStatus_);
        message = 0xc3c81;
    }
    else if ((BattleActorManager2::getSingleton()->winningStatus_ & 0xffff0000) == 0x10000) {
        TextAPI::setMACRO0(13, 0x60000000, (unsigned short)BattleActorManager2::getSingleton()->winningStatus_);
        message = 0xc3c83;
    }
    else if ((BattleActorManager2::getSingleton()->winningStatus_ & 0xffff0000) == 0x20000) {
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
        message = 0xc3c85;
    }
    BattleMessage::setMessage(message, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    if (status::g_Party.getBattleExp() == 0) {
        BattleAutoFeed::setDisableCursor(1);
    }
    if (status::g_Party.getBattleGold() == 0) {
        BattleAutoFeed::setDisableCursor(1);
    }
}

void btl::BattleExecVictory01::setup()
{
    TextAPI::setMACRO0(0x2f, 0xf0000000, status::g_Party.getBattleExp());
    BattleMessage::setMessage(0xc3c93, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    if (status::PartyStatus::getLevelupPlayer() == -1 && status::g_Party.getBattleGold() == 0) {
        BattleAutoFeed::setDisableCursor(1);
        g_TownMenuMessage.setMessageLastCursor(false);
    }
}

void btl::BattleExecVictory02::setup()
{
    int message;
    int type = encount::Encount::getSingleton()->getEncountNumberType();
    TextAPI::setMACRO0(13, 0x60000000, encount::Encount::getSingleton()->encountNumberIndex_);
    switch (type) {
    case 0:
        message = 0xc3c8d;
        break;
    case 1:
        message = 0xc3c8f;
        break;
    case 2:
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
        message = 0xc3c91;
        break;
    default:
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
        message = 0xc3c91;
        break;
    }
    BattleAutoFeed::setCursor();
    BattleMessage::setMessage(message, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
}

void btl::BattleExecVictory03::setup()
{
    int type = 0;
    int firstIndex = 0;
    int message;
    for (int i = 0; i < 4; i++) {
        int monsterIndex = encount::Encount::getSingleton()->monsterIndex_[i];
        int monsterCount = encount::Encount::getSingleton()->monsterCount_[i];
        if (monsterCount != 0) {
            if (i == 0) {
                if (monsterCount == 1) {
                    type = 0;
                    TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
                    firstIndex = monsterIndex;
                }
                else {
                    type = 1;
                    TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
                    firstIndex = monsterIndex;
                }
            }
            if (i > 0) {
                if (firstIndex != monsterIndex) {
                    type = 2;
                    TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
                }
                else {
                    type = 1;
                    TextAPI::setMACRO0(13, 0x60000000, monsterIndex);
                }
            }
        }
    }
    switch (type) {
    case 0:
        message = 0xc3c87;
        break;
    case 1:
        message = 0xc3c89;
        break;
    case 2:
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
        message = 0xc3c8b;
        break;
    default:
        TextAPI::setMACRO0(13, 0x60000000, 0xf6);
        message = 0xc3c8b;
        break;
    }
    BattleAutoFeed::setCursor();
    BattleMessage::setMessage(message, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
}

void btl::BattleExecVictory20::setup()
{
    int gold = status::g_Party.getBattleGold();
    if (gold != 0) {
        TextAPI::setMACRO0(0x32, 0xf0000000, gold);
        BattleMessage::setMessage(0xc3ca5, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
        if (g_monster.getDropItem() == 0) {
            BattleAutoFeed::setDisableCursor(1);
        }
    }
}

void btl::BattleExecVictory30::setup()
{
    TextAPI::setMACRO0(0x12, 0x60000000, monsterIndex_);
    TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
    BattleMessage::setMessage(0xc3ca8, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

void btl::BattleExecVictory31::setup()
{
    status::g_Party.getPlayerStatus(status::PartyStatus::getLeaderIndex());
    BattleMessage::setMessage(0xc3d64, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    SoundManager::playSe(0x13a, 0);
}

void btl::BattleExecVictory31a::setup()
{
    TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
    BattleMessage::setMessage(0xc3caa, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

// DQV: a mini medal goes to the medal count (explained the first time)
void btl::BattleExecVictory32::setup()
{
    if (itemIndex_ == 0xd1) {
        status::g_Party.addPlayerMedalCoin(1);
        if (!data_020d4718.isMedalExplained()) {
            BattleMessage::setMessage(0xc3d26, 0, 0, 0);
        }
        data_020d4718.setMedalExplained(1);
    }
    else {
        int index = status::PartyStatus::giveItem(itemIndex_);
        if (index != -1) {
            TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_);
            TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
            BattleMessage::setMessage(0xc3cad, 0, 0, 0);
        }
        else {
            TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
            BattleMessage::setMessage(0xc3cb0, 0, 0, 0);
        }
    }
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
}

void btl::BattleExecVictory33::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

bool btl::BattleExecVictory33::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

void btl::BattleExecVictory34::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

bool btl::BattleExecVictory34::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

void btl::BattleExecVictory35::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

bool btl::BattleExecVictory35::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

void btl::BattleExecVictory36::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

bool btl::BattleExecVictory36::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

void btl::BattleExecVictory37::setup()
{
    if (data_020d4718.unk_04 == 1) {
        BattleMessage::setMessage(0xc3c77, 0, 0, 0);
    }
    else {
        status::g_Party.setBattleMode();
        if (status::g_Party.getCount() == 1) {
            BattleMessage::setMessage(0xc3c7a, 0, 0, 0);
        }
        else {
            BattleMessage::setMessage(0xc3c7d, 0, 0, 0);
        }
    }
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
    BattleAutoFeed::disableAutoFeed();
}

void btl::BattleExecVictory37::cleanup() {}

void btl::BattleExecVictory38::setup()
{
    SoundManager::play(0x17, 5);
    g_SpriteFade.state_ = GlobalFade::FADE_NONE;
    g_SpriteFade.count_ = 0;
    g_SpriteFade.frames_ = 30;
    g_SpriteFade.sprite_[0].setColor(0, 0, 0);
    g_SpriteFade.sprite_[1].setColor(0, 0, 0);
    g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    MenuAPI::closeMenu();
    counter_ = 0;
}

bool btl::BattleExecVictory38::isEnd()
{
    if (counter_ > 120) {
        return true;
    }
    counter_++;
    return false;
}

void btl::BattleExecVictory39::setup()
{
    BattleMessage::setMessageInTown(0xc3c27, 0, 0, 0);
    BattleAutoFeed::disableAutoFeed();
    BattleAutoFeed::setMessageSend();
}

void btl::BattleExecVictory40::setup()
{
    data_0209d6cc.fadeOutBlack(30, 1);
    counter_ = 0;
}

void btl::BattleExecVictory40::cleanup() {}

bool btl::BattleExecVictory40::isEnd()
{
    if (counter_ > 30) {
        return true;
    }
    if (counter_ == 25) {
        switch (g_SpriteFade.state_) {
        case GlobalFade::FADE_NONE:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
            break;
        case GlobalFade::FADE_IN_BLACK:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_WHITE;
            break;
        default:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
            break;
        }
        g_SpriteFade.count_ = 0;
        g_SpriteFade.frames_ = 5;
        g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    }
    counter_++;
    return false;
}

void btl::BattleExecMonsterJoin00::setup()
{
    MenuAPI::openBattleMenuOv018();
}

bool btl::BattleExecMonsterJoin00::isEnd()
{
    if (MenuAPI::isFinishMenu()) {
        return true;
    }
    return false;
}

void btl::BattleExecMonsterJoin01::setup()
{
    s_joinAccepted = 0;
    BattleMessage::setMessage(0xc3d22, 0, 0, 0);
    g_TownMenuMessage.setYesNo();
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
}

bool btl::BattleExecMonsterJoin01::isEnd()
{
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        s_joinAccepted = 1;
        return true;
    }
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        s_joinAccepted = 0;
        return true;
    }
    return false;
}

void btl::BattleExecMonsterJoin02::setup()
{
    if (s_joinAccepted == 0) {
        TextAPI::setMACRO0(13, 0x60000000, g_monster.unkfunc_dqv_0212a734());
        BattleMessage::setMessage(0xc3cb6, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(1);
    }
}

bool btl::BattleExecMonsterJoin02::isEnd()
{
    if (s_joinAccepted != 0) {
        return true;
    }
    return ExecTask::isEnd();
}

void btl::BattleExecMonsterJoin03::setup()
{
    if (s_joinAccepted != 0) {
        int monster = g_monster.unkfunc_dqv_0212a734();
        int kind = MonsterLevelData::get(monster)->unk1e;
        if (!countMemberStoreKindInUse(kind)) {
            status::g_Party.add(takeMemberStoreRecord(kind), 1);
        }
        TextAPI::setMACRO0(13, 0x60000000, monster);
        BattleMessage::setMessage(0xc3cb9, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(1);
    }
}

bool btl::BattleExecMonsterJoin03::isEnd()
{
    if (s_joinAccepted != 0) {
        return ExecTask::isEnd();
    }
    return true;
}

void btl::BattleExecMonsterEscape::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory02);
}

void btl::BattleExecMonsterEscape::terminate() {}

btl::BattleExecMonsterEscape btl::g_BattleExecMonsterEscape;

void btl::BattleExecMonsterDisappear::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory03);
}

void btl::BattleExecMonsterDisappear::terminate() {}

btl::BattleExecMonsterDisappear btl::g_BattleExecMonsterDisappear;

void btl::BattleExecDefeatMonster::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory00);
}

void btl::BattleExecDefeatMonster::terminate() {}

btl::BattleExecDefeatMonster btl::g_BattleExecDefeatMonster;

void btl::BattleExecExp::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory01);
}

void btl::BattleExecExp::terminate()
{
    status::g_Party.battleExp_ = 0;
    status::g_Party.battleMonsterCount_ = 0;
}

btl::BattleExecExp btl::g_BattleExecExp;

void btl::BattleExecGold::initialize()
{
    ExecTaskManager::initialize();
    status::g_Party.reflectBattleGold();
    resister(0, &battleExecVictory20);
}

void btl::BattleExecGold::terminate()
{
    status::g_Party.battleGold_ = 0;
}

btl::BattleExecGold btl::g_BattleExecGold;

void btl::BattleExecItem::initialize()
{
    ExecTaskManager::initialize();
    int item = g_monster.getDropItem();
    if (item != 0) {
        resister(0, &battleExecVictory30);
        battleExecVictory30.monsterIndex_ = g_monster.getDropItemMonster();
        battleExecVictory30.itemIndex_ = item;
        resister(1, &battleExecVictory31);
        resister(2, &battleExecVictory31a);
        battleExecVictory31a.itemIndex_ = item;
        resister(3, &battleExecVictory32);
        battleExecVictory32.itemIndex_ = item;
    }
}

void btl::BattleExecItem::terminate() {}

btl::BattleExecItem btl::g_BattleExecItem;

void btl::BattleExecMonsterJoin::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecMonsterJoin00);
}

void btl::BattleExecMonsterJoin::terminate() {}

btl::BattleExecMonsterJoin btl::g_BattleExecMonsterJoin;

// DQV: members who grow, alive and not paralysed, in party order
void btl::BattleExecReorder::initialize()
{
    status::PartyStatus::forceReorder();
    ExecTaskManager::initialize();
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int n = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->isGrowType()) {
            if (n == 0 && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
                && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                resister(n, &battleExecVictory33);
                n++;
                battleExecVictory33.playerIndex_ = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            }
            else if (n == 1 && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
                && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                resister(n, &battleExecVictory34);
                n++;
                battleExecVictory34.playerIndex_ = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            }
            else if (n == 2 && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
                && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                resister(n, &battleExecVictory35);
                n++;
                battleExecVictory35.playerIndex_ = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            }
            else if (n == 3 && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()
                && !status::g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) {
                resister(n, &battleExecVictory36);
                n++;
                battleExecVictory36.playerIndex_ = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            }
        }
    }
}

btl::BattleExecReorder btl::g_BattleExecReorder;

void btl::BattleExecDemolition::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory37);
}

void btl::BattleExecDemolition::terminate() {}

btl::BattleExecDemolition btl::g_BattleExecDemolition;

void btl::BattleExecEscape::setup()
{
    status::g_Party.getPlayerStatus(status::PartyStatus::getLeaderIndex());
    status::g_Party.setBattleMode();
    int outside = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i)) {
            outside++;
        }
    }
    if (BattleActorManager2::getSingleton()->escapeSuccess_) {
        if (outside == 1) {
            BattleMessage::setMessage(0xc39b8, 0, 0, 0);
            BattleAutoFeed::setDisableCursor(1);
        }
        else {
            BattleMessage::setMessage(0xc39bd, 0, 0, 0);
            BattleAutoFeed::setDisableCursor(1);
        }
    }
    else if (outside == 1) {
        BattleMessage::setMessage(0xc39b8, 0xc39bb, 0, 0);
    }
    else {
        BattleMessage::setMessage(0xc39bd, 0xc39bb, 0, 0);
    }
    SoundManager::playSe(0x198, 0);
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
}

bool btl::BattleExecEscape::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

btl::BattleExecEscape btl::g_BattleExecEscape;
#endif
