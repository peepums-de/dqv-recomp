// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleExecVictory.cpp, changed to DQV's.
// DQV: the managers hold their steps as members; the battle EXP is a step of
// its own (BattleExecExp) and a monster may ask to join (BattleExecMonsterJoin);
// no event battles (Velorinman, Pissaro, priests): their managers are gone, but
// part of the Velorinman code is still in the source as dead code (see below).
#pragma ipa file
#include "ov003/btl/BattleExecVictory.hpp"
#include "ov003/btl/BattleActorManager2.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/btl/BattleMonster.hpp"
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
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"

THUMB void btl::BattleExecEncount::setup()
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

THUMB bool btl::BattleExecEncount::isEnd()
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

THUMB void btl::BattleExecStatus::setup()
{
    setupLast();
    group_ = 0;
    allAsleepTold_ = 0;
}

THUMB bool btl::BattleExecStatus::isEnd()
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

THUMB void btl::BattleExecStatus::setupLast()
{
    index_ = 0;
    monsterCount_ = g_monster.getCount();
}

// DQV: tells which monsters sleep, a group at a time (all asleep: one message);
// 1 when nothing is left to tell
THUMB int btl::BattleExecStatus::isNext()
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

THUMB void btl::BattleExecFirstAttack::setup()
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

THUMB bool btl::BattleExecFirstAttack::isEnd()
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

// DQIV's Velorinman event, still in DQV's source but removed by the link (nothing
// refers to it); its presence is what DQV's data order shows. The file's objects
// are sorted by size in one pass and the ties fall from the order of creation
// (docs/DECOMP.md, "How mwcc orders data, read from the compiler"): DQV's .bss and
// .data orders come out with four dead step classes in the header and with this
// statics block.
// Known from DQV: VELORINMAN_POS and nowRealVelorinmanIdx (in the .bss, unused),
// verolinmanPos (built by the static initializer), four 24-byte vtables, and three
// objects the link drops: a 16-byte one before VELORINMAN_POS, a 4-byte one after
// nowRealVelorinmanIdx and a 4-byte one after verolinmanPos.
// Chosen: DQIV's declarations for those three, which four step classes, and their
// bodies (DQIV's).
static const int VELORINMAN_POS2[4] = { -0xf6cc, -0x5244, 0x5244, 0xf6cc };
static int VELORINMAN_POS[4];
static int nowRealVelorinmanIdx;
static int preRealVelorinmanIdx = -1;
static dss::Fix32Vector3 verolinmanPos[4];
// the 4-byte object after verolinmanPos: DQIV-DECOMP has this unreferenced constant
// here; extern, because this compiler creates no object for an unused plain const int
extern const int velorinmanUnknown = 0x2f4;

THUMB void InitBattleExecEvent00()
{
    nowRealVelorinmanIdx = 0;
    for (int i = 0; i < 4; i++) {
        VELORINMAN_POS[i] = 0;
    }
    preRealVelorinmanIdx = -1;
}

THUMB int btl::BattleExecEvent00::getRealVelorinman()
{
    return nowRealVelorinmanIdx;
}

THUMB void btl::BattleExecEvent00::setup()
{
    counter_ = 0;
    for (int i = 0; i < 4; i++) {
        setupMonster(i);
    }
    if (preRealVelorinmanIdx == -1) {
        for (int i = 0; i < 4; i++) {
            dss::Fix32Vector3 pos(0, 0, 0);
            pos.vx.value = VELORINMAN_POS[i];
            btl::BattleMonsterDraw2::getSingleton()->monsters_[i].setPosition(pos);
            btl::BattleMonsterDraw2::getSingleton()->monsters_[i].startAnimation(0x25);
        }
    }
    else {
        VELORINMAN_POS[nowRealVelorinmanIdx] = VELORINMAN_POS2[nowRealVelorinmanIdx];
        for (int i = 0; i < 4; i++) {
            if (!(g_monster.getMonsterStatus(i)->eventFlag_.flag_ & 1)) {
                btl::BattleMonsterDraw2::getSingleton()->monsters_[i].startAnimation(0x24);
            }
        }
    }
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        g_monster.getMonsterStatus(i)->eventFlag_.flag_ &= ~1;
    }
    preRealVelorinmanIdx = nowRealVelorinmanIdx;
    nowRealVelorinmanIdx = dssrand::rand(4);
    g_monster.getMonsterStatus(nowRealVelorinmanIdx)->eventFlag_.flag_ |= 1;
    TextAPI::setMACRO0(1, 0x60000000, 0xaa);
    SoundManager::playSe(0x40b, 0);
    g_TownMenuMessage.openMessageForBATTLE();
    g_TownMenuMessage.addMessage(0xc3a64);
    g_TownMenuMessage.setMessageLastCursor(false);
}

THUMB void btl::BattleExecEvent00::cleanup()
{
    for (int i = 0; i < 4; i++) {
        verolinmanPos[i].set(0, 0, 0);
        verolinmanPos[i].vx.value = VELORINMAN_POS[preRealVelorinmanIdx];
        int ctrlId = g_monster.getMonsterInGroup(i, 0)->ctrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setPosition(verolinmanPos[i]);
        btl::BattleMonsterDraw2::getSingleton()->monsters_[i].startAnimation(0x25);
    }
}

THUMB bool btl::BattleExecEvent00::isEnd()
{
    if (++counter_ > 60) {
        return true;
    }
    return false;
}

THUMB int btl::BattleExecEvent00::setupMonster(int index)
{
    if (g_monster.getMonsterCountInGroup(index) == 0) {
        return g_monster.add(index, 0xaa, 1);
    }
    return g_monster.getMonsterInGroup(index, 0)->ctrlId_;
}

THUMB void btl::BattleExecEvent00b::setup()
{
    counter_ = 0;
}

THUMB void btl::BattleExecEvent00b::cleanup()
{
    for (int i = 0; i < 4; i++) {
        verolinmanPos[i].set(0, 0, 0);
        verolinmanPos[i].vx.value = VELORINMAN_POS2[i];
        int ctrlId = g_monster.getMonsterInGroup(i, 0)->ctrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setPosition(verolinmanPos[i]);
    }
}

THUMB bool btl::BattleExecEvent00b::isEnd()
{
    counter_++;
    move();
    if (counter_ > 120) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecEvent00b::move()
{
    for (int i = 0; i < 4; i++) {
        int ctrlId;
        verolinmanPos[i].set(0, 0, 0);
        int start = VELORINMAN_POS[preRealVelorinmanIdx];
        verolinmanPos[i].vx.value = start + (VELORINMAN_POS2[i] - start) * counter_ / 120;
        verolinmanPos[i].vz.value += i * 0x400;
        ctrlId = g_monster.getMonsterInGroup(i, 0)->ctrlId_;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].setPosition(verolinmanPos[i]);
    }
}

THUMB void btl::BattleExecEvent01::setup() {}

THUMB void btl::BattleExecEvent01::cleanup() {}

THUMB bool btl::BattleExecEvent01::isEnd()
{
    if (btl::BattleEffectManager::getSingleton()->isAllEnd()) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecEvent11::setup() {}

THUMB void btl::BattleExecEvent11::cleanup() {}

THUMB bool btl::BattleExecEvent11::isEnd()
{
    return true;
}

static int s_joinAccepted;                  // DQV: the monster was taken in (names ours)

THUMB void btl::BattleExecVictory00::setup()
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

THUMB void btl::BattleExecVictory01::setup()
{
    TextAPI::setMACRO0(0x2f, 0xf0000000, status::g_Party.getBattleExp());
    BattleMessage::setMessage(0xc3c93, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    if (status::PartyStatus::getLevelupPlayer() == -1 && status::g_Party.getBattleGold() == 0) {
        BattleAutoFeed::setDisableCursor(1);
        g_TownMenuMessage.setMessageLastCursor(false);
    }
}

THUMB void btl::BattleExecVictory02::setup()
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

THUMB void btl::BattleExecVictory03::setup()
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

THUMB void btl::BattleExecVictory20::setup()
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

THUMB void btl::BattleExecVictory30::setup()
{
    TextAPI::setMACRO0(0x12, 0x60000000, monsterIndex_);
    TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
    BattleMessage::setMessage(0xc3ca8, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

THUMB void btl::BattleExecVictory31::setup()
{
    status::g_Party.getPlayerStatus(status::PartyStatus::getLeaderIndex());
    BattleMessage::setMessage(0xc3d64, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
    SoundManager::playSe(0x13a, 0);
}

THUMB void btl::BattleExecVictory31a::setup()
{
    TextAPI::setMACRO0(10, 0x40000000, itemIndex_);
    BattleMessage::setMessage(0xc3caa, 0, 0, 0);
    BattleAutoFeed::setMessageSend();
}

// DQV: a mini medal goes to the medal count (explained the first time)
THUMB void btl::BattleExecVictory32::setup()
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

THUMB void btl::BattleExecVictory33::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

THUMB bool btl::BattleExecVictory33::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecVictory34::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

THUMB bool btl::BattleExecVictory34::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecVictory35::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

THUMB bool btl::BattleExecVictory35::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecVictory36::setup()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3c75, 0, 0, 0);
    BattleAutoFeed::setMessage();
}

THUMB bool btl::BattleExecVictory36::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecVictory37::setup()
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

THUMB void btl::BattleExecVictory37::cleanup() {}

THUMB void btl::BattleExecVictory38::setup()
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

THUMB bool btl::BattleExecVictory38::isEnd()
{
    if (counter_ > 120) {
        return true;
    }
    counter_++;
    return false;
}

THUMB void btl::BattleExecVictory39::setup()
{
    BattleMessage::setMessageInTown(0xc3c27, 0, 0, 0);
    BattleAutoFeed::disableAutoFeed();
    BattleAutoFeed::setMessageSend();
}

THUMB void btl::BattleExecVictory40::setup()
{
    data_0209d6cc.fadeOutBlack(30, 1);
    counter_ = 0;
}

THUMB void btl::BattleExecVictory40::cleanup() {}

THUMB bool btl::BattleExecVictory40::isEnd()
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

THUMB void btl::BattleExecMonsterJoin00::setup()
{
    MenuAPI::openBattleMenuOv018();
}

THUMB bool btl::BattleExecMonsterJoin00::isEnd()
{
    if (MenuAPI::isFinishMenu()) {
        return true;
    }
    return false;
}

THUMB void btl::BattleExecMonsterJoin01::setup()
{
    s_joinAccepted = 0;
    BattleMessage::setMessage(0xc3d22, 0, 0, 0);
    g_TownMenuMessage.setYesNo();
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(1);
}

THUMB bool btl::BattleExecMonsterJoin01::isEnd()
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

THUMB void btl::BattleExecMonsterJoin02::setup()
{
    if (s_joinAccepted == 0) {
        TextAPI::setMACRO0(13, 0x60000000, g_monster.unkfunc_dqv_0212a734());
        BattleMessage::setMessage(0xc3cb6, 0, 0, 0);
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(1);
    }
}

THUMB bool btl::BattleExecMonsterJoin02::isEnd()
{
    if (s_joinAccepted != 0) {
        return true;
    }
    return ExecTask::isEnd();
}

THUMB void btl::BattleExecMonsterJoin03::setup()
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

THUMB bool btl::BattleExecMonsterJoin03::isEnd()
{
    if (s_joinAccepted != 0) {
        return ExecTask::isEnd();
    }
    return true;
}

THUMB void btl::BattleExecMonsterEscape::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory02);
}

THUMB void btl::BattleExecMonsterEscape::terminate() {}

btl::BattleExecMonsterEscape btl::g_BattleExecMonsterEscape;

THUMB void btl::BattleExecMonsterDisappear::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory03);
}

THUMB void btl::BattleExecMonsterDisappear::terminate() {}

btl::BattleExecMonsterDisappear btl::g_BattleExecMonsterDisappear;

THUMB void btl::BattleExecDefeatMonster::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory00);
}

THUMB void btl::BattleExecDefeatMonster::terminate() {}

btl::BattleExecDefeatMonster btl::g_BattleExecDefeatMonster;

THUMB void btl::BattleExecExp::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory01);
}

THUMB void btl::BattleExecExp::terminate()
{
    status::g_Party.battleExp_ = 0;
    status::g_Party.battleMonsterCount_ = 0;
}

btl::BattleExecExp btl::g_BattleExecExp;

THUMB void btl::BattleExecGold::initialize()
{
    ExecTaskManager::initialize();
    status::g_Party.reflectBattleGold();
    resister(0, &battleExecVictory20);
}

THUMB void btl::BattleExecGold::terminate()
{
    status::g_Party.battleGold_ = 0;
}

btl::BattleExecGold btl::g_BattleExecGold;

THUMB void btl::BattleExecItem::initialize()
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

THUMB void btl::BattleExecItem::terminate() {}

btl::BattleExecItem btl::g_BattleExecItem;

THUMB void btl::BattleExecMonsterJoin::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecMonsterJoin00);
}

THUMB void btl::BattleExecMonsterJoin::terminate() {}

btl::BattleExecMonsterJoin btl::g_BattleExecMonsterJoin;

// DQV: members who grow, alive and not paralysed, in party order
THUMB void btl::BattleExecReorder::initialize()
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

THUMB void btl::BattleExecDemolition::initialize()
{
    ExecTaskManager::initialize();
    resister(0, &battleExecVictory37);
}

THUMB void btl::BattleExecDemolition::terminate() {}

btl::BattleExecDemolition btl::g_BattleExecDemolition;

THUMB void btl::BattleExecEscape::setup()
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

THUMB bool btl::BattleExecEscape::isEnd()
{
    if (BattleAutoFeed::isEndMessage() != 0) {
        return true;
    }
    return false;
}

btl::BattleExecEscape btl::g_BattleExecEscape;
