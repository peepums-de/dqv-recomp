// Dragon Quest V: the party as the menus see it (main 0x0201CA40-0x0201DA54,
// DQV's own; the file name is ours). The town and materiel menus call these
// C functions with a member's index instead of reaching into
// status::g_Party: data_020ef2f0.unk_10 picks the list they work on (0 the
// party, 1 and 2 the members kept by Luida's bar and the monster keeper,
// whose records are in g_MemberStore). The names are ours, from what each does
// (extern "C" as the overlays declare them); the nine func_ left read fields whose
// meaning is not known yet.
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/DqvPartyMoney.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov016/status/FukuroItemInfo.hpp"

// PartyStatus's, not named yet
// the bar's and the keeper's lists (main 0x0203E954-)
// the full recovery (main 0x020332EC-)

extern "C" {
void setPartyAccessMode(unsigned int mode);
int getPartyAccessMode();
int getPartyMemberCount(int kind);
int func_0201cbb8();
int getPartyMemberIndex(int member);
int getPartyMemberItem(int member, int index);
int isPartyMemberType(int member, int state);
int getPartyMemberItemCount(int member);
int partyMemberWearsItem(int member, int item);
int isPartyMemberItemEquipped(int member, int index);
int canPartyMemberEquipIndex(int member, int index);
int isPartyMemberInState(int member, int state);
int getPartyMemberActionCount(int member, int kind);
int getPartyMemberAction(int member, int index);
int isActionOfKind(int action, int kind);
status::HaveStatusInfo* getPartyMemberStatusInfo(int member);
MemberStore* getPartyMemberStore(int member);
int getSackItemCount();
int getSackItemNumber(int index);
int getSackItem(int index, int page);
status::PlayerStatus* getPartyMemberPlayerStatus(int member);
status::HaveAction* getPartyMemberHaveAction(int member);
}

// g_Party seen as its money (DqvPartyMoney.hpp)
static inline status::PartyStatus* partyMoney()
{
    return &status::g_Party;
}

// the party changed: rebuild it in the access mode it had
static inline void resetParty()
{
    int mode = getPartyAccessMode();
    cmn::GameManager::getSingleton()->resetParty();
    setPartyAccessMode(mode);
}

extern "C" THUMB void setPartyMode(int mode)
{
    if (mode == 0) {
        status::g_Party.setNormalMode();
    }
    if (mode == 1) {
        status::g_Party.setPlayerMode();
    }
    if (mode == 2) {
        status::g_Party.setBattleMode();
    }
    if (mode == 3) {
        status::g_Party.setBattleModeWithCarriage();
    }
    if (mode == 4) {
        status::g_Party.unkfunc_dqv_0200c004();
    }
    if (mode == 5) {
        status::g_Party.setDisplayMode();
    }
    if (mode == 6) {
        status::g_Party.setMemberShiftMode();
    }
    if (mode == 7) {
        status::g_Party.setAllPlayerMode();
    }
}

extern "C" THUMB void setPartyAccessMode(unsigned int mode)
{
    status::g_Party.setAccessMode(mode);
}

extern "C" THUMB int getPartyAccessMode()
{
    return status::g_Party.getAccessMode();
}

extern "C" THUMB unsigned int getPartyGold()
{
    return status::g_Party.gold_;
}

extern "C" THUMB void setPartyGold(int gold)
{
    partyMoney()->setGold(gold);
}

extern "C" THUMB unsigned int getPartyCasinoCoins()
{
    return status::g_Party.unk_24;
}

extern "C" THUMB void setPartyCasinoCoins(unsigned int v)
{
    partyMoney()->setCasinoCoin(v);
}

extern "C" THUMB unsigned int func_0201caf0()
{
    return status::g_Party.unk_20;
}

extern "C" THUMB void func_0201cafc(unsigned int v)
{
    partyMoney()->unkfunc_dqv_020330b0(v);
}

extern "C" THUMB unsigned int func_0201cb0c()
{
    return status::g_Party.unk_28;
}

extern "C" THUMB void func_0201cb18(unsigned int v)
{
    partyMoney()->unkfunc_dqv_020330e0(v);
}

extern "C" THUMB int getPartyMemberCount(int kind)
{
    int count = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        if (kind == 0) {
            count = status::g_Party.getCount();
        }
        if (kind == 1) {
            count = status::g_Party.getCarriageCount();
        }
        if (kind == 2) {
            count = status::g_Party.getCarriageOutCount();
        }
        break;
    case 1:
        count = countMemberStoreAtJisan();
        break;
    case 2:
        count = countMemberStoreAtLuida();
        break;
    }
    return count;
}

extern "C" THUMB int func_0201cb74()
{
    return status::g_Party.unkfunc_dqv_02033030();
}

extern "C" THUMB int checkPartyMemberCarriage(int member, int outside)
{
    if (outside == 0) {
        return status::g_Party.isInsideCarriage(member);
    }
    if (outside == 1) {
        if (status::g_Party.isInsideCarriage(member) == 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern "C" THUMB int func_0201cbb8()
{
    status::HaveAction::ActionMode mode = status::HaveAction::getActionMode();
    status::HaveAction::setTownMode();
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        int spells = getPartyMemberActionCount(i, 1);
        for (int j = 0; j < spells; j++) {
            if (getPartyMemberAction(i, j) == 0x84) {
                status::HaveAction::setActionMode(mode);
                return 1;
            }
        }
    }
    status::HaveAction::setActionMode(mode);
    return 0;
}

extern "C" THUMB void reorderParty(int a, int b, int c, int d)
{
    status::g_Party.reorder(a, b, c, d);
    if (!g_GlobalDQ4.isPartId(5)) {
        int mode = getPartyAccessMode();
        cmn::GameManager::getSingleton()->resetParty();
        setPartyAccessMode(mode);
    }
}

extern "C" THUMB void addPartyMember(int playerIndex)
{
    status::g_Party.add(playerIndex, 1);
    unkfunc_dqv_02034660();
}

extern "C" THUMB void removePartyMember(int playerIndex)
{
    status::g_Party.del(playerIndex);
    unkfunc_dqv_02034660();
}

extern "C" THUMB int getPartyMemberIndex(int member)
{
    int chara = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        chara = status::g_Party.getPlayerStatus(member)->haveStatusInfo_.haveStatus_.playerIndex_;
        break;
    case 1:
        chara = getMemberStoreAtJisan(member);
        break;
    case 2:
        chara = getMemberStoreAtLuida(member);
        break;
    }
    return chara;
}

extern "C" THUMB int getPartyMemberCharaIndex(int member)
{
    int chara = 0;
    if (data_020ef2f0.unk_10 == 0) {
        chara = status::g_Party.getPlayerStatus(member)->haveStatusInfo_.haveStatus_.charaIndex_;
    }
    return chara;
}

extern "C" THUMB int func_0201cce4(int member)
{
    int value = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        value = getPartyMemberStatusInfo(member)->getUnk12();
        break;
    case 1:
        value = getPartyMemberStore(member)->unkfunc_02032c7c();
        break;
    case 2:
        value = getPartyMemberStore(member)->unkfunc_02032c7c();
        break;
    }
    return value;
}

extern "C" THUMB int getPartyMemberIconIndex(int member)
{
    return getPartyMemberStatusInfo(member)->getIconIndex();
}

extern "C" THUMB int func_0201cd30(int member)
{
    int value = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        if (isPartyMemberType(member, 1) == 1) {
            value = getPartyMemberStatusInfo(member)->haveStatus_.unk_1b;
        } else {
            value = getPartyMemberStatusInfo(member)->haveStatus_.unk_0e;
        }
        break;
    case 1:
        value = getPartyMemberStore(member)->unkfunc_02032dc4();
        break;
    case 2:
        value = getPartyMemberStore(member)->unkfunc_02032d94();
        break;
    }
    return value;
}

extern "C" THUMB int func_0201cd88(int member)
{
    int value = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        value = getPartyMemberStatusInfo(member)->haveStatus_.unk_10;
        break;
    case 1:
        value = getPartyMemberStore(member)->unkfunc_02032df4();
        break;
    case 2:
        value = getPartyMemberStore(member)->unkfunc_02032df4();
        break;
    }
    return value;
}

extern "C" THUMB int getPartySortIndex(int chara)
{
    return status::g_Party.getSortIndex(chara);
}

extern "C" THUMB int getPartyMemberItem(int member, int index)
{
    int item = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        item = getPartyMemberStatusInfo(member)->haveItem_.getItem(index);
        break;
    case 1:
    case 2:
        item = getPartyMemberStore(member)->haveItem_.getItem(index);
        break;
    }
    return item;
}

extern "C" THUMB int isPartyMemberType(int member, int state)
{
    int result = 0;
    int kind = data_020ef2f0.unk_10;
    switch (state) {
    case 0:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->isGrowType()) {
                result = 1;
            } else {
                result = 0;
            }
        }
        if (kind == 1) {
            result = 0;
        }
        if (kind == 2) {
            result = 1;
        }
        break;
    case 1:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->haveStatus_.type_ == 5) {
                result = 1;
            } else {
                result = 0;
            }
        }
        if (kind == 1) {
            result = 1;
        }
        if (kind == 2) {
            result = 0;
        }
        break;
    case 2:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->haveStatus_.type_ == 3) {
                result = 1;
            } else {
                result = 0;
            }
        }
        if (kind == 1 || kind == 2) {
            result = 0;
        }
        break;
    case 3:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->haveStatus_.type_ == 4) {
                result = 1;
            } else {
                result = 0;
            }
        }
        if (kind == 1 || kind == 2) {
            result = 0;
        }
        break;
    }
    return result;
}

extern "C" THUMB int getPartyMemberItemCount(int member)
{
    int count = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        count = getPartyMemberStatusInfo(member)->haveItem_.getCount();
        break;
    case 1:
    case 2:
        count = getPartyMemberStore(member)->haveItem_.getCount();
        break;
    }
    return count;
}

extern "C" THUMB int partyMemberHasItem(int member, int item)
{
    return getPartyMemberStatusInfo(member)->haveItem_.isItem(item);
}

extern "C" THUMB int partyMemberWearsItem(int member, int item)
{
    status::HaveItem* haveItem = &getPartyMemberStatusInfo(member)->haveItem_;
    for (int type = 0; type < 4; type++) {
        int equip = haveItem->getEquipItem(type, 0);
        if (equip == item) {
            return 1;
        }
    }
    for (int i = 0; i < 7; i++) {
        int equip = haveItem->getEquipItem(4, i);
        if (equip == item) {
            return 1;
        }
    }
    return 0;
}

extern "C" THUMB int isPartyMemberItemEquipped(int member, int index)
{
    int equipped = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        equipped = getPartyMemberStatusInfo(member)->haveItem_.isEquipment(index);
        break;
    case 1:
    case 2:
        equipped = getPartyMemberStore(member)->haveItem_.isEquipment(index);
        break;
    }
    return equipped;
}

extern "C" THUMB int canPartyMemberEquip(int member, int item)
{
    return getPartyMemberStatusInfo(member)->isEquipEnable(item);
}

extern "C" THUMB int getPartyMemberEquipItem(int member, int type, int nth)
{
    int item = 0;
    switch (data_020ef2f0.unk_10) {
    case 0:
        item = getPartyMemberStatusInfo(member)->haveItem_.getEquipItem(type, nth);
        break;
    case 1:
    case 2:
        item = getPartyMemberStore(member)->haveItem_.getEquipItem(type, nth);
        break;
    }
    return item;
}

extern "C" THUMB int canPartyMemberEquipIndex(int member, int index)
{
    if (getPartyMemberCount(0) <= member) {
        return 0;
    }
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    return info->isEquipEnable(getPartyMemberItem(member, index));
}

extern "C" THUMB void throwPartyMemberItem(int member, int index)
{
    switch (data_020ef2f0.unk_10) {
    case 0:
        getPartyMemberStatusInfo(member)->execThrow(index);
        break;
    case 1:
    case 2:
        getPartyMemberStore(member)->haveItem_.del(index);
        break;
    }
}

extern "C" THUMB void addPartyMemberItem(int member, int item)
{
    getPartyMemberStatusInfo(member)->haveItem_.add(item);
}

extern "C" THUMB int getPartyMemberItemFlags(int member, int index)
{
    int flag = 0;
    if (canPartyMemberEquipIndex(member, index) == 1) {
        flag |= 1;
    }
    if (func_0201cbb8() == 1) {
        flag |= 2;
    }
    return flag;
}

extern "C" THUMB int equipPartyMemberItem(int member, int index, int itemType)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int item = getPartyMemberItem(member, index);
    int type = status::UseItem::getItemType(item);
    if (info->isEquipEnable(item) == 1 && type == itemType) {
        if (partyMemberWearsItem(member, item) == 0) {
            info->setEquipment(index);
            if (getPartyMemberIndex(member) == 7) {
                resetParty();
            }
            return 0;
        }
        return 2;
    }
    return 1;
}

extern "C" THUMB void sortPartyMemberEquipmentForTest(int member, int index)
{
    getPartyMemberStatusInfo(member)->haveItem_.sortEquipmentForTest(index);
}

extern "C" THUMB int isPartyMemberInState(int member, int state)
{
    int kind = data_020ef2f0.unk_10;
    int result = 0;
    switch (state) {
    case 0:
        if (kind == 0) {
            if (!getPartyMemberStatusInfo(member)->isDeath()) {
                result = 1;
            }
        } else if (getPartyMemberStore(member)->status_.hp_ != 0) {
            result = 1;
        }
        break;
    case 1:
        if (kind == 0) {
            result = getPartyMemberStatusInfo(member)->isDeath();
        } else if (getPartyMemberStore(member)->status_.hp_ == 0) {
            result = 1;
        }
        break;
    case 2:
        if (kind == 0) {
            result = getPartyMemberStatusInfo(member)->setNearDeath();
        } else {
            int hp = getPartyMemberStore(member)->status_.hp_;
            int hpMax = getPartyMemberStore(member)->status_.hpMax_;
            if (hp > 0 && hp <= hpMax / 4 - 1) {
                result = 1;
            }
        }
        break;
    case 3:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->isPoison() == 1) {
                result = 1;
            }
        } else if (getPartyMemberStore(member)->isPoison() == 1) {
            result = 1;
        }
        break;
    case 4:
        if (kind == 0) {
            if (getPartyMemberStatusInfo(member)->statusChange_.isEnable((status::StatusChange::Status)0x22) == 1) {
                result = 1;
            }
        } else if (getPartyMemberStore(member)->isPoison2() == 1) {
            result = 1;
        }
        break;
    case 5:
        if (kind == 0) {
            result = getPartyMemberStatusInfo(member)->isSpell();
        } else if (getPartyMemberStore(member)->isCurse1() == 1 || getPartyMemberStore(member)->isCurse2() == 1) {
            result = 1;
        }
        break;
    case 6: {
        int count = getPartyMemberItemCount(member);
        for (int i = 0; i < count; i++) {
            if (isPartyMemberItemEquipped(member, i) == 1 && status::UseItem::isCurse(getPartyMemberItem(member, i)) == 1) {
                result = 1;
            }
        }
        break;
    }
    }
    return result;
}

extern "C" THUMB void setPartyMemberState(int member, int state)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    switch (state) {
    case 0:
        info->revival();
        break;
    case 1:
        info->setDeath();
        break;
    case 3:
        info->setPoison();
        break;
    case 4:
        info->statusChange_.setup2((status::StatusChange::Status)0x22, 0);
        break;
    case 5:
        info->statusChange_.setup2((status::StatusChange::Status)0x2d, 0);
        break;
    }
}

extern "C" THUMB void curePartyMemberState(int member, int state)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    switch (state) {
    case 0:
    case 1:
        info->revival();
        break;
    case 3:
        info->detoxPoison();
        break;
    case 4:
        info->statusChange_.release((status::StatusChange::Status)0x22);
        break;
    case 5:
        info->unkfunc_dqv_0200f148();
        break;
    }
}

extern "C" THUMB int partyMemberHasItemRoom(int member)
{
    int count = 0;
    for (int i = 0; i < getPartyMemberItemCount(member); i++) {
        if (!status::UseItem::isOrder(getPartyMemberItem(member, i)) || isPartyMemberItemEquipped(member, i) == 1) {
            count++;
        }
    }
    if (count == 12) {
        return 0;
    }
    return 1;
}

extern "C" THUMB int canPartyMemberTakeOrders(int member)
{
    if (getPartyMemberStatusInfo(member)->statusChange_.isEnable((status::StatusChange::Status)0x1f)) {
        return 0;
    }
    if (getPartyMemberStatusInfo(member)->haveStatus_.type_ != 5) {
        return 1;
    }
    if (getPartyMemberStatusInfo(member)->haveStatus_.getWisdom() >= 0x14) {
        return 1;
    }
    return 0;
}

extern "C" THUMB int partyMemberHasSpells(int member)
{
    int found = 0;
    status::HaveAction::ActionMode mode = status::HaveAction::getActionMode();
    status::HaveAction::setBattleMode();
    int battle = getPartyMemberActionCount(member, 2);
    status::HaveAction::setTownMode();
    int town = getPartyMemberActionCount(member, 1);
    if (battle > 0 || town > 0) {
        found = 1;
    }
    status::HaveAction::setActionMode(mode);
    return found;
}

extern "C" THUMB int getPartyMemberActionCount(int member, int kind)
{
    status::HaveAction* action = getPartyMemberHaveAction(member);
    if (kind == 0) {
        return action->getAllCount();
    }
    int count = 0;
    int n = action->getCount();
    for (int i = 0; i < n; i++) {
        if (isActionOfKind(getPartyMemberAction(member, i), kind) == 1) {
            count++;
        }
    }
    return count;
}

extern "C" THUMB int getPartyMemberAction(int member, int index)
{
    return getPartyMemberHaveAction(member)->getAction(index);
}

extern "C" THUMB int getPartyMemberActionByKind(int member, int index, int kind)
{
    if (kind == 0) {
        return getPartyMemberHaveAction(member)->getHaveAction(index);
    }
    int list[24] = { 0 };
    for (int i = 0; i < 24; i++) {
        list[i] = 0;
    }
    int count = getPartyMemberActionCount(member, kind);
    for (int i = 0; i < 24; i++) {
        list[i] = 0;
    }
    int n = 0;
    for (int i = 0; i < count; i++) {
        int action = getPartyMemberAction(member, i);
        if (isActionOfKind(action, kind) == 1) {
            list[n] = action;
            n++;
        }
    }
    return list[index];
}

extern "C" THUMB int isActionOfKind(int action, int kind)
{
    if (kind == 1) {
        return status::UseAction::func_02021be0(action);
    }
    return status::UseAction::func_02021c08(action);
}

extern "C" THUMB int getPartyMemberTactics(int member)
{
    return getPartyMemberPlayerStatus(member)->haveStatusInfo_.haveStatus_.battleCommand_;
}

extern "C" THUMB void setPartyMemberTactics(int member, int tactics)
{
    getPartyMemberPlayerStatus(member)->haveStatusInfo_.haveStatus_.battleCommand_ = tactics;
}

extern "C" THUMB status::HaveStatusInfo* getPartyMemberStatusInfo(int member)
{
    if (data_020ef2f0.unk_10 != 0) {
        return &status::g_Party.getPlayerStatus(0)->haveStatusInfo_;
    }
    return &status::g_Party.getPlayerStatus(member)->haveStatusInfo_;
}

extern "C" THUMB status::HaveBattleStatus* getPartyMemberBattleStatus(int member)
{
    return &status::g_Party.getPlayerStatus(member)->haveBattleStatus_;
}

extern "C" THUMB MemberStore* getPartyMemberStore(int member)
{
    int chara = 1;
    switch (data_020ef2f0.unk_10) {
    case 0:
        chara = getPartyMemberIndex(member);
        break;
    case 1:
        chara = getMemberStoreAtJisan(member);
        break;
    case 2:
        chara = getMemberStoreAtLuida(member);
        break;
    }
    return &g_MemberStore[chara];
}

extern "C" THUMB int getSackItemCount()
{
    return status::g_Party.haveItemSack_.getCount();
}

extern "C" THUMB int getSackItemNumber(int index)
{
    return status::g_Party.haveItemSack_.getItemCount(index);
}

THUMB int status::FukuroItemInfo::getPageMax()
{
    return (getSackItemCount() - 1) / 6 + 1;
}

extern "C" THUMB int getSackItem(int index, int page)
{
    if (page != 0) {
        index = status::FukuroItemInfo::getIndexToAll(index, page);
    }
    return status::g_Party.haveItemSack_.getItem(index);
}

THUMB int status::FukuroItemInfo::getIndexToAll(int index, int page)
{
    getSackItemCount();
    return index + page * 6;
}

THUMB int status::FukuroItemInfo::getPageItemCount(int page)
{
    getPageMax();
    return dss::max<int>(dss::min<int>(getSackItemCount() - page * 6, 6), 0);
}

extern "C" THUMB int getSackItemFlags()
{
    int flag = 0;
    if (func_0201cbb8() == 1) {
        flag |= 2;
    }
    return flag;
}

THUMB void status::FukuroItemInfo::getItemId(int index, int page)
{
    status::g_Party.haveItemSack_.execThrow(getIndexToAll(index, page));
}

extern "C" THUMB void throwSackItem(int item)
{
    int count = getSackItemCount();
    for (int i = 0; i < count; i++) {
        if (item == getSackItem(i, 0)) {
            status::FukuroItemInfo::getItemId(i, 0);
            return;
        }
    }
}

extern "C" THUMB void addSackItems(int item, int count)
{
    status::g_Party.haveItemSack_.adds(item, count);
}

extern "C" THUMB int getSackItemTotal(int item)
{
    int count = 0;
    if (status::g_Party.haveItemSack_.isItem(item) == 1) {
        int n = getSackItemCount();
        for (int i = 0; i < n; i++) {
            if (item == getSackItem(i, 0)) {
                count = getSackItemNumber(i);
                break;
            }
        }
    }
    return count;
}

extern "C" THUMB void setSackName(const char* name)
{
    status::g_Party.haveItemSack_.setName(name);
}

extern "C" THUMB void* getSackName()
{
    return status::g_Party.haveItemSack_.name_;
}

extern "C" THUMB status::HaveItemSack* getSack()
{
    return &status::g_Party.haveItemSack_;
}

extern "C" THUMB void movePartyMemberItem(int member, int index, int target, int targetIndex)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    status::UseItem::give2(info, index, getPartyMemberStatusInfo(target), targetIndex);
    getPartyMemberStatusInfo(member)->haveItem_.sortEquipment();
    getPartyMemberStatusInfo(target)->haveItem_.sortEquipment();
    if (getPartyMemberIndex(member) == 7) {
        resetParty();
    }
}

extern "C" THUMB void givePartyMemberItemToSack(int member, int index)
{
    status::UseItem::give(getPartyMemberStatusInfo(member), index, &status::g_Party.haveItemSack_, -1);
    if (getPartyMemberIndex(member) == 7) {
        resetParty();
    }
}

extern "C" THUMB void giveSackItemToMember(int index, int member, int targetIndex)
{
    status::UseItem::give2(&status::g_Party.haveItemSack_, index, getPartyMemberStatusInfo(member), targetIndex);
    getPartyMemberStatusInfo(member)->haveItem_.sortEquipment();
}

extern "C" THUMB int usePartyMemberItem(status::UseActionParam* param, int member, int index, int target)
{
    int item = getPartyMemberItem(member, index);
    param->clear();
    param->actorCharacterStatus_ = status::g_Party.getPlayerStatus(member);
    if (target == -1) {
        if (item == 0xa8) {
            param->targetCount_ = 1;
            param->targetCharacterStatus_[0] = status::g_Party.getPlayerStatus(member);
        } else {
            status::g_Party.setBattleMode();
            int count = 0;
            for (int i = 0; i < status::g_Party.getCount(); i++) {
                if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
                    param->targetCharacterStatus_[count] = status::g_Party.getPlayerStatus(i);
                    count++;
                }
            }
            param->targetCount_ = count;
            status::g_Party.setPlayerMode();
        }
    } else {
        param->targetCount_ = 1;
        param->targetCharacterStatus_[0] = status::g_Party.getPlayerStatus(target);
    }
    param->itemSortIndex_ = index;
    status::UseItem::execUse(param);
    return param->result_;
}

extern "C" THUMB int useSackItem(status::UseActionParam* param, int index, int target)
{
    int actor = 0;
    status::g_Party.haveItemSack_.getItem(index);
    while (isPartyMemberInState(actor, 1) == 1) {
        actor++;
        if (actor == getPartyMemberCount(0)) {
            break;
        }
    }
    param->clear();
    param->actorHaveItemSack_ = &status::g_Party.haveItemSack_;
    param->actorCharacterStatus_ = getPartyMemberPlayerStatus(actor);
    if (target == -1) {
        setPartyMode(2);
        int count = 0;
        for (int i = 0; i < getPartyMemberCount(0); i++) {
            if (isPartyMemberInState(i, 1) == 0) {
                param->targetCharacterStatus_[count] = getPartyMemberPlayerStatus(i);
                count++;
            }
        }
        param->targetCount_ = count;
        setPartyMode(1);
    } else {
        param->targetCount_ = 1;
        param->targetCharacterStatus_[0] = getPartyMemberPlayerStatus(target);
    }
    param->itemSortIndex_ = index;
    status::UseItem::execUse(param);
    return param->result_;
}

extern "C" THUMB int usePartyMemberAction(status::UseActionParam* param, int actor, int target, int action)
{
    int count = 1;
    param->clear();
    param->actorCharacterStatus_ = getPartyMemberPlayerStatus(actor);
    if (target == -1) {
        count = 0;
        for (int i = 0; i < getPartyMemberCount(0); i++) {
            if (isPartyMemberInState(i, 1) == 0) {
                param->targetCharacterStatus_[count] = getPartyMemberPlayerStatus(i);
                count++;
            }
        }
    } else {
        param->targetCharacterStatus_[0] = getPartyMemberPlayerStatus(target);
    }
    param->targetCount_ = count;
    param->setActionIndex(action);
    status::UseAction::execUse(param);
    return count;
}

extern "C" THUMB int isPartyRecoveryForMantan()
{
    return status::PartyStatus::isRecoveryForMantan();
}

extern "C" THUMB int partyRecoveryForMantan(status::UseActionParam* param)
{
    return status::PartyStatus::recoveryForMantan(param);
}

extern "C" THUMB int isPartyPoisonForMantan()
{
    return status::PartyStatus::isPoisonForMantan();
}

extern "C" THUMB int partyDestroyPoisonForMantan(status::UseActionParam* param)
{
    return status::PartyStatus::destroyPoisonForMantan(param);
}

extern "C" THUMB void sortOutSackWithMember(int member)
{
    status::g_Party.haveItemSack_.sortOutItem(&getPartyMemberStatusInfo(member)->haveItem_);
}

extern "C" THUMB void sortOutSack()
{
    status::g_Party.haveItemSack_.sortOutSack((status::HaveItemSack::SortType)g_Option.getSackSort());
}

extern "C" THUMB int getActionWordIndex(int action)
{
    return status::UseAction::getWordDBIndex(action);
}

extern "C" THUMB status::PlayerStatus* getPartyMemberPlayerStatus(int member)
{
    return status::g_Party.getPlayerStatus(member);
}

extern "C" THUMB status::HaveAction* getPartyMemberHaveAction(int member)
{
    switch (data_020ef2f0.unk_10) {
    case 0:
        return &getPartyMemberStatusInfo(member)->haveAction_;
    case 1:
    case 2:
        return &getPartyMemberStore(member)->haveAction_;
    }
    return &getPartyMemberStatusInfo(0)->haveAction_;
}
