// Dragon Quest V: from DQIV-DECOMP's src/main/status/BasePartyStatus.cpp (its
// PartyStatus half), changed to DQV's (main 0x0200BB34-0x0200C9D4). DQV
// keeps the party in its places (DqvPartySlots, slots_): party_ lists the
// slots the access mode lets through (-1: none) and count_ how many, the
// lists of slots replace DQIV's memberOutside_/memberBackside_ and the
// player flags, and the modes 0x608, all players and unk_4a8 are new.
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/MemberStore.hpp"

status::PartyStatus status::g_Party;

THUMB status::PartyStatus::PartyStatus()
{
    clear();
}

THUMB status::PartyStatus::~PartyStatus()
{
}

THUMB void status::PartyStatus::clear()
{
    slots_.clear();
    accessFlag_.flag_ = 0;
    unk_4a8 = 0;
}

THUMB void status::PartyStatus::add(int playerIndex, int front)
{
    if (playerIndex == 0) {
        return;
    }
    if (playerIndex >= 0x10) {
        setMemberStoreInUse(playerIndex, 1);
    }
    int added;
    if (playerIndex == 8) {
        added = slots_.add(playerIndex, 0);
    } else if (playerIndex == 0xe) {
        added = slots_.add(playerIndex, 0);
    } else {
        added = slots_.add(playerIndex, front);
        if (!added) {
            added = slots_.add(playerIndex, 0);
        }
    }
    // DQV tests the result and returns either way (a message left out of
    // the release build, likely)
    if (!added) {
        return;
    }
}

THUMB void status::PartyStatus::unkfunc_dqv_0200bbf0(int icon)
{
    add(8, 0);
    int count = slots_.getCount336c();
    for (int i = 0; i < count; i++) {
        int slot = slots_.unkfunc_dqv_02037a30(i);
        if (slot != -1) {
            PlayerStatus* player = slots_.getPlayer(slot);
            if (player->haveStatusInfo_.haveStatus_.playerIndex_ == 8 && player->getIconIndex() == 0x3d) {
                player->setIconIndex(icon);
                return;
            }
        }
    }
}

THUMB void status::PartyStatus::del(int index)
{
    slots_.remove(index);
}

THUMB void status::PartyStatus::unkfunc_dqv_0200bc68()
{
    for (;;) {
        if (slots_.getCount() == 0) {
            break;
        }
        del(0);
    }
    accessFlag_.flag_ = 0;
    unk_4a8 = 0;
}

THUMB void status::PartyStatus::unkfunc_dqv_0200bc98()
{
    int count = slots_.getCount();
    for (int i = 0; i < count; i++) {
        slots_.store(i);
    }
}

THUMB void status::PartyStatus::reorder(int od0, int od1, int od2, int od3)
{
    slots_.setOrder(od0, od1, od2, od3);
}

THUMB int status::PartyStatus::getPlayerIndex(int index)
{
    return getPlayerStatus(index)->haveStatusInfo_.haveStatus_.playerIndex_;
}

THUMB int status::PartyStatus::unkfunc_dqv_0200bce8()
{
    int index = 0;
    for (int i = 0; i < count_; i++) {
        if (getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 4) {
            index = i;
            break;
        }
    }
    if (index == 0) {
        return 8;
    }
    int chara = 8;
    switch (getPlayerStatus(index)->getIconIndex()) {
    case 0x21:
        chara = 15;
        break;
    case 0xd3:
    case 0xd4:
        chara = 4;
        break;
    case 0xdb:
        chara = 6;
        break;
    case 0xe1:
        chara = 9;
        break;
    case 0xe3:
        chara = 5;
        break;
    case 0xe7:
        chara = 10;
        break;
    case 0x19c:
        chara = 16;
        break;
    }
    return chara;
}

THUMB status::PlayerStatus* status::PartyStatus::getPlayerStatus(int index)
{
    return slots_.getPlayer(party_[index]);
}

THUMB status::PlayerStatus* status::PartyStatus::getPlayerStatusForPlayerIndex(int playerIndex)
{
    for (int i = 0; i < count_; i++) {
        if (playerIndex == slots_.getPlayer(party_[i])->haveStatusInfo_.haveStatus_.playerIndex_) {
            return slots_.getPlayer(party_[i]);
        }
    }
    return slots_.getPlayer(0);
}

THUMB int status::PartyStatus::isInsideCarriage(int index)
{
    if (index < slots_.getCount3340()) {
        return 0;
    }
    return 1;
}

THUMB int status::PartyStatus::isOutsideCarriage(int index)
{
    if (index >= slots_.getCount3340()) {
        return 0;
    }
    return 1;
}

THUMB int status::PartyStatus::isInsideCarriageForPlayerIndex(int playerIndex)
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) == 0
            && playerIndex == g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::PartyStatus::getSortIndex(int playerIndex)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (playerIndex == getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_) {
            return i;
        }
    }
    return -1;
}

THUMB void status::PartyStatus::setNormalMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0xE00 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isNormalModeEnabled()
{
    int flag = this->accessFlag_.flag_;
    if (!(flag & 0x200)) return 0;
    if (!(flag & 0x400)) return 0;
    return (!(flag & 0x800)) ? PARTY_MODE_DISABLED : PARTY_MODE_ENABLED;
}

THUMB void status::PartyStatus::setPlayerMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x200 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isPlayerModeEnabled()
{
    int flag = this->accessFlag_.flag_;
    if (!(flag & 0x200)) return 0;
    if (flag & 0x400)    return 0;
    return (flag & 0x800) ? RESULT_FALSE : RESULT_TRUE;
}

THUMB void status::PartyStatus::setBattleMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x600 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isBattleModeEnabled()
{
    int flag = this->accessFlag_.flag_;
    if (!(flag & 0x200)) return 0;
    if (!(flag & 0x400)) return 0;
    if (flag & 0x800)    return 0;
    return (flag & 0x4) ? PARTY_MODE_DISABLED : PARTY_MODE_ENABLED;
}

THUMB void status::PartyStatus::setBattleModeWithCarriage()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x604 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isBattleModeWithCarriageEnabled()
{
    int flag = this->accessFlag_.flag_;
    if (!(flag & 0x200)) return 0;
    if (!(flag & 0x400)) return 0;
    if (!(flag & 0x4))   return 0;
    return (flag & 0x800) ? RESULT_FALSE : RESULT_TRUE;
}

// DQV: a mode of its own (0x608)
THUMB void status::PartyStatus::unkfunc_dqv_0200c004()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x608 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::unkfunc_dqv_0200c024()
{
    int flag = this->accessFlag_.flag_;
    if (!(flag & 0x200)) return 0;
    if (!(flag & 0x400)) return 0;
    if (!(flag & 0x8))   return 0;
    return (flag & 0x800) ? RESULT_FALSE : RESULT_TRUE;
}

THUMB void status::PartyStatus::setDisplayMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x1 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isDisplayMode()
{
    if (!(this->accessFlag_.flag_ & 0x1)) {
        return 0;
    }
    return 1;
}

THUMB void status::PartyStatus::setMemberShiftMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x2 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::isMemberShiftMode()
{
    int flag = this->accessFlag_.flag_;
    return !(flag & 0x2) ? RESULT_FALSE : RESULT_TRUE;
}

// DQV: every place in the party (unkfunc_dqv_0200c7e4)
THUMB void status::PartyStatus::setAllPlayerMode()
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = 0x10 | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::unkfunc_dqv_0200c0e0()
{
    int flag = this->accessFlag_.flag_;
    return !(flag & 0x10) ? RESULT_FALSE : RESULT_TRUE;
}

THUMB int status::PartyStatus::unkfunc_dqv_0200c0f8()
{
    return unk_4a8;
}

THUMB void status::PartyStatus::setAccessMode(unsigned int val)
{
    this->accessFlag_.flag_ = 0;
    this->accessFlag_.flag_ = val | this->accessFlag_.flag_;
    setParty();
}

THUMB int status::PartyStatus::getAccessMode()
{
    return this->accessFlag_.flag_;
}

THUMB void status::PartyStatus::setParty()
{
    for (int i = 0; i < 10; i++) {
        this->party_[i] = -1;
    }
    setPartyMemberShiftMode();
    setPartyDisplayMode();
    setPartyNormalMode();
    setPartyBattleModeWithCarriage();
    unkfunc_dqv_0200c41c();
    setPartyBattleMode();
    setPartyPlayerMode();
    unkfunc_dqv_0200c7e4();
    unkfunc_dqv_0200c830();
    count_ = 0;
    for (int i = 0; i < 10; i++) {
        if (this->party_[i] != -1) {
            count_++;
        }
    }
}

THUMB void status::PartyStatus::setPartyPlayerMode()
{
    if (isPlayerModeEnabled() == 0) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && slots_.isGrowType(slot)) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0 && g_Stage.isBashaEnable() != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && slots_.isGrowType(slot)) {
                this->party_[out++] = slot;
            }
        }
    }
}

THUMB void status::PartyStatus::setPartyBattleMode()
{
    if (!isBattleModeEnabled()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0 && g_Stage.isBashaEnable() != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
                this->party_[out++] = slot;
            }
        }
    }
    count_ = out;
}

THUMB void status::PartyStatus::setPartyBattleModeWithCarriage()
{
    if (!isBattleModeWithCarriageEnabled()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0
        && g_Stage.isBashaEnable() != 0
        && g_Stage.isBashaEnter() != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
                this->party_[out++] = slot;
            }
        }
    }
    count_ = out;
}

// DQV: mode 0x608's: the wagon's members whether or not it is there
THUMB void status::PartyStatus::unkfunc_dqv_0200c41c()
{
    if (!unkfunc_dqv_0200c024()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
                this->party_[out++] = slot;
            }
        }
    }
    count_ = out;
}

THUMB void status::PartyStatus::setPartyMemberShiftMode()
{
    if (!isMemberShiftMode()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0
        && g_Stage.isBashaEnable() != 0
        && g_Stage.isBashaEnter() != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
                this->party_[out++] = slot;
            }
        }
    }
    count_ = out;
}

THUMB void status::PartyStatus::setPartyNormalMode()
{
    if (!isNormalModeEnabled()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    if (this->basha_ != 0 && g_Stage.isBashaEnable() != 0) {
        int inside = slots_.getCount3350();
        for (int i = 0; i < inside; i++) {
            int slot = slots_.unkfunc_dqv_02037a20(i);
            if (slot != -1 && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
                this->party_[out++] = slot;
            }
        }
    }
    count_ = out;
}

THUMB void status::PartyStatus::setPartyDisplayMode()
{
    if (!isDisplayMode()) {
        return;
    }
    int out = 0;

    int outside = slots_.getCount3340();
    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1
            && slots_.getPlayer(slot)->haveStatusInfo_.isDeath() == 0
            && (slots_.isGrowType(slot) || slots_.isType3(slot) || slots_.isType4(slot))) {
            this->party_[out++] = slot;
        }
    }

    for (int i = 0; i < outside; i++) {
        int slot = slots_.unkfunc_dqv_02037a14(i);
        if (slot != -1
            && slots_.getPlayer(slot)->haveStatusInfo_.isDeath() != 0
            && (slots_.isGrowType(slot) || slots_.isType3(slot))) {
            this->party_[out++] = slot;
        }
    }

    int back = slots_.getCount336c();
    for (int i = 0; i < back; i++) {
        int slot = slots_.unkfunc_dqv_02037a30(i);
        if (slot != -1 && slots_.isType4(slot)) {
            this->party_[out++] = slot;
        }
    }
}

// DQV: the all player mode's: every place, in the places' order
THUMB void status::PartyStatus::unkfunc_dqv_0200c7e4()
{
    if (!unkfunc_dqv_0200c0e0()) {
        return;
    }
    int out = 0;

    int count = slots_.getCount();
    for (int i = 0; i < count; i++) {
        this->party_[out++] = slots_.getSlot(i);
    }
    count_ = out;
}

// DQV: unk_4a8's: only the first member alive
THUMB void status::PartyStatus::unkfunc_dqv_0200c830()
{
    if (!unkfunc_dqv_0200c0f8()) {
        return;
    }
    for (int i = 0; i < 10; i++) {
        this->party_[i] = -1;
    }
    int out = 0;

    int count = slots_.getCount();
    for (int i = 0; i < count; i++) {
        int slot = slots_.getSlot(i);
        if (slot != -1
            && slots_.getPlayer(slot)->haveStatusInfo_.isDeath() == 0
            && slots_.isGrowType(slot)) {
            out++;
            this->party_[0] = slot;
            break;
        }
    }
    count_ = out;
}

THUMB int status::PartyStatus::getCount()
{
    return count_;
}

THUMB int status::PartyStatus::getCarriageCount()
{
    return slots_.getCount3350();
}

THUMB int status::PartyStatus::getCarriageOutCount()
{
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (this->party_[i] != -1) {
            if (slots_.isIn3340(this->party_[i])) {
                count++;
            }
            if (slots_.isIn336c(this->party_[i])) {
                count++;
            }
        }
    }
    return count;
}

// DQV: the alive test reads the place by i, not by party_[i]
THUMB int status::PartyStatus::getCarriageOutAliveCount()
{
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (this->party_[i] != -1 && slots_.getPlayer(i)->haveStatusInfo_.isDeath() == 0) {
            if (slots_.isIn3340(this->party_[i])) {
                count++;
            }
            if (slots_.isIn336c(this->party_[i])) {
                count++;
            }
        }
    }
    return count;
}

THUMB int status::PartyStatus::unkfunc_dqv_0200c984()
{
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (this->party_[i] != -1 && slots_.getPlayer(i)->haveStatusInfo_.isDeath() == 0) {
            if (slots_.isIn3350(this->party_[i])) {
                count++;
            }
        }
    }
    return count;
}
