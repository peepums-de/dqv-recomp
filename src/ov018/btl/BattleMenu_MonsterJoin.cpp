// Dragon Quest V: the monster-join scene after a battle (DQV's own; the names are ours), opened
// by MenuAPI::openBattleMenuOv018 (gBattleMenu_ov018_02177dbc): the monster asks to join; it goes
// into the party, the wagon, or replaces a member picked in the icon row (gBattleMenu_ov018_02177f94),
// or goes to the monster keeper
#include "ov015/btl/BattleMenu.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/BattleEffectManager.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/text/TextAPI.hpp"

extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item stays with the member
extern "C" void givePartyMemberItemToSack(int member, int slot);    // DQV: the member's item to the bag

THUMB void BattleMenu_MonsterJoin::menuSetup()
{
    member_ = -1;
    unk_20 = -1;
    monster_ = g_monster.unkfunc_dqv_0212a734();
    monsterKind_ = MonsterLevelData::get(monster_)->unk1e;
    newMember_ = peekMemberStoreRecord(monsterKind_);
    joinWagon_ = 0;
    joinParty_ = 0;
    swapItems_ = 1;
    state_ = 0;
    btl::BattleMonsterDraw2::getSingleton()->cleanup();
    btl::BattleMonsterDraw2::getSingleton()->setup(0, monster_, 1);
    dss::Fix32Vector3 pos(0, 0, 0);
    btl::BattleMonsterDraw2::getSingleton()->monsters_[0].setPosition(pos);
    btl::BattleMonsterDraw2::getSingleton()->monsters_[0].startAnimation(0x21);
}

THUMB void BattleMenu_MonsterJoin::menuExecute()
{
}

THUMB void BattleMenu_MonsterJoin::menuDraw()
{
}

THUMB void BattleMenu_MonsterJoin::menuUpdate()
{
    if (!updateMessage()) {
        updateState();
    }
}

// the messages of each state; 0 when the state should move on
THUMB int BattleMenu_MonsterJoin::updateMessage()
{
    switch (state_) {
    case 0:
        if (!g_TownMenuMessage.isOpen()) {
            TextAPI::setMACRO0(13, 0x60000000, monster_);
            g_TownMenuMessage.openMessageForBATTLE();
            g_TownMenuMessage.addMessage(0xc3d21);
            g_TownMenuMessage.addMessage(0xc3d22);
            g_TownMenuMessage.setMessageLastCursor(false);
            g_TownMenuMessage.setYesNo();
            int effect = btl::BattleEffectManager::getSingleton()->setupEffect(0xea);
            if (effect >= 0) {
                btl::BattleEffectManager::getSingleton()->setSpecialTarget(effect, 0, 1);
            }
            btl::BattleMonsterDraw2::getSingleton()->monsters_[0].startAnimation(0x20);
            break;
        }
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            return 0;
        }
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            state_ = 1;
            g_TownMenuMessage.close();
        }
        break;
    case 1:
        TextAPI::setMACRO0(13, 0x60000000, monster_);
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3cb6);
        g_TownMenuMessage.setMessageLastCursor(false);
        state_ = 9;
        btl::BattleMonsterDraw2::getSingleton()->monsters_[0].startAnimation(0x1f);
        break;
    case 2:
        TextAPI::setMACRO0(13, 0x60000000, monster_);
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3cb9);
        g_TownMenuMessage.setMessageLastCursor(false);
        state_ = 8;
        if (joinParty_ == 0) {
            TextAPI::setMACRO0(13, 0x60000000, monster_);
            g_TownMenuMessage.addMessage(0xc3cbc);
            if (joinWagon_ == 0) {
                g_TownMenuMessage.addMessage(0xc3cbf);
                g_TownMenuMessage.addMessage(0xc3cc0);
                state_ = 3;
            }
        }
        break;
    case 3:
    case 8:
    case 9:
        if (g_TownMenuMessage.isOpen()) {
            if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
                g_TownMenuMessage.close();
            }
            break;
        }
        return 0;
    case 4:
        if (!g_TownMenuMessage.isOpen()) {
            TextAPI::setMACRO0(0x81, 0x50000000, newMember_);
            g_TownMenuMessage.openMessageForBATTLE();
            g_TownMenuMessage.addMessage(0xc3cc3);
            g_TownMenuMessage.setMessageLastCursor(false);
            g_TownMenuMessage.setYesNo();
            break;
        }
        {
            int stat = g_TownMenuMessage.stat_;
            if (stat == menu::MenuBase::MENUBASE_STAT_OK) {
                state_ = 1;
                g_TownMenuMessage.close();
            }
            if (stat == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                state_ = 3;
                g_TownMenuMessage.close();
            }
        }
        break;
    case 5:
        if (!g_TownMenuMessage.isOpen()) {
            TextAPI::setMACRO0(0x12, 0x50000000, member_);
            g_TownMenuMessage.openMessageForBATTLE();
            g_TownMenuMessage.addMessage(0xc3cc6);
            g_TownMenuMessage.setMessageLastCursor(false);
            g_TownMenuMessage.setYesNo();
            break;
        }
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            return 0;
        }
        if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
            state_ = 3;
            g_TownMenuMessage.close();
        }
        break;
    case 6:
        TextAPI::setMACRO0(0x12, 0x50000000, member_);
        TextAPI::setMACRO0(0x81, 0x50000000, newMember_);
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3ccc);
        g_TownMenuMessage.setMessageLastCursor(false);
        state_ = 8;
        break;
    case 7:
        TextAPI::setMACRO0(0x81, 0x50000000, newMember_);
        g_TownMenuMessage.openMessageForBATTLE();
        g_TownMenuMessage.addMessage(0xc3cc9);
        g_TownMenuMessage.setMessageLastCursor(false);
        state_ = 8;
        break;
    }
    return 1;
}

THUMB void BattleMenu_MonsterJoin::updateState()
{
    switch (state_) {
    case 0: {
        status::g_Party.unkfunc_dqv_0200c004();
        int out = status::g_Party.getCarriageOutCount();
        if (out + status::g_Party.getCarriageCount() < 8) {
            if (status::g_Party.getCarriageOutCount() == 4) {
                joinWagon_ = 1;
            } else {
                joinParty_ = 1;
            }
        }
        state_ = 2;
        break;
    }
    case 3:
        selectMember();
        break;
    case 5:
        if (member_ == newMember_) {
            state_ = 7;
            swapItems_ = 0;
        } else {
            state_ = 6;
            swapItems_ = 1;
        }
        break;
    case 8: {
        state_ = 9;
        if (joinParty_ != 0 || joinWagon_ != 0) {
            status::g_Party.add(takeMemberStoreRecord(monsterKind_), 1);
            break;
        }
        int record = takeMemberStoreRecord(monsterKind_);
        if (swapItems_ != 0) {
            int count = getPartyMemberItemCount(partyIndex_);
            int kept = 0;
            for (int i = 0; i < count; i++) {
                if (isPartyMemberItemEquipped(partyIndex_, i)) {
                    kept++;
                }
            }
            for (int i = kept; i < count; i++) {
                givePartyMemberItemToSack(partyIndex_, kept);
            }
            status::g_Party.del(status::g_Party.getSortIndex(member_));
            status::g_Party.add(record, 1);
        }
        setMemberStoreAtJisan(member_, 1);
        break;
    }
    case 9:
        close();
        stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        btl::BattleMonsterDraw2::getSingleton()->cleanup();
        break;
    }
}

// the icon row: the joining monster itself (0) or a member of type 5 to leave
THUMB void BattleMenu_MonsterJoin::selectMember()
{
    if (!gBattleMenu_ov018_02177f94.isOpen()) {
        gBattleMenu_ov018_02177f94.open();
    }
    if (gBattleMenu_ov018_02177f94.decided_ != 0) {
        gBattleMenu_ov018_02177f94.close();
        member_ = gBattleMenu_ov018_02177f94.selected_;
        if (member_ == 0) {
            member_ = g_MemberStore[newMember_].unk_00;
        } else {
            partyIndex_ = getMemberIndex(member_);
            member_ = getMemberRecord(member_);
            unk_20 = getMemberStoreInUse(member_);
        }
        state_ = 5;
    }
    if (gBattleMenu_ov018_02177f94.cancelled_ != 0) {
        gBattleMenu_ov018_02177f94.close();
        state_ = 4;
    }
}

// the nth member of type 5's record (else member_)
THUMB int BattleMenu_MonsterJoin::getMemberRecord(int nth)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCarriageOutCount() + status::g_Party.getCarriageCount();
    int num = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
            num++;
            if (num == nth) {
                return status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_;
            }
        }
    }
    return member_;
}

// the nth member of type 5's party index (else member_)
THUMB int BattleMenu_MonsterJoin::getMemberIndex(int nth)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCarriageOutCount() + status::g_Party.getCarriageCount();
    int num = 0;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ == 5) {
            num++;
            if (num == nth) {
                return i;
            }
        }
    }
    return member_;
}
