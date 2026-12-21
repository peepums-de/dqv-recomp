// Dragon Quest V: from DQIV-DECOMP's src/ov016/UnkTownMenuDraw/TownMenuScreens.cpp, changed to DQV's
// DQV: the screens read the player control themselves and take whether the
// message window is open (messageOpen) instead of DQIV's state arguments;
// members are indices (main's func_0201c... read them), the party's status
// windows are main's drawPartyStatusWindows. Also the sort, equip-member and setting
// screens, which DQIV did not have.
#pragma ipa file
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuDraw.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemUseManager.hpp"
#include "ov016/status/FukuroItemInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

extern "C" void drawPartyStatusWindows();                // DQV: the party's status windows (DQIV's drawPartyStatusWindows)
extern "C" void drawCharaStatusWindow(int member, int a);       // DQV: the member's status window
extern "C" void drawMemberPage(int member, int a, int b);
extern "C" void drawMemberStats(int member, int a);
extern "C" void drawStatusEquipment(int member, int a);       // DQV: the member's equipment (DQIV's drawStatusEquipment)
extern "C" void drawStatusSpellList(int member, int a);       // DQV: the member's spells (DQIV's drawStatusSpellList)
extern "C" void drawPartyMoney();                // DQV: DQIV's drawPartyMoneyAndPlayTime
extern "C" void drawPartyHpMpSummary(int a);           // DQV: DQIV's drawPartyHpMpSummary
extern "C" void drawPartyAttackDefence(int a);           // DQV: DQIV's drawPartyAttackDefenceSummary
extern "C" int getMemberStat(int member, int stat, int);        // DQV: the member's status value (9: MP, 10: max MP)
extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size (2: out of the wagon)
extern "C" int func_0201cb74();                 // DQV: the carriage is there
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartySortIndex(int chara);        // DQV: the character's member
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item is equipped
extern "C" int getPartyMemberItemFlags(int member, int slot);     // DQV: DQIV's PlayerItemInfo::getItemPlayerCommandFlag
extern "C" int getPartyMemberActionCount(int member, int);  // DQV: how many spells the member knows (1: in town)
extern "C" int getPartyMemberAction(int member, int index);    // DQV: the member's action
extern "C" int getPartyMemberActionByKind(int member, int index, int); // DQV: the member's spell
extern "C" int isActionOfKind(int action, int);  // DQV: DQIV's UseAction::isUsuallyUse
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int getSackItemFlags();                 // DQV: DQIV's FukuroItemInfo::getItemFukuroCommandFlag
extern "C" int getActionWordIndex(int action);       // DQV: UseAction::getWordDBIndex

static inline void drawSmallButtonFrame(int x, int y)
{
    drawMenuFrame(x, y, 0x40, 0x20, -1);
}

THUMB void drawRootMenuScreen(int messageOpen)
{
    if (!messageOpen) {
        drawRootMenuCommands(-1, -1);
        drawRootMenuButtonFrames(0, 0, 1);
    }
    drawPartyStatusWindows();
    drawMoneyWindow(-1, -1, 0);
}

THUMB void drawItemCharaSelectScreen(int messageOpen)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    if (!messageOpen) {
        drawItemMenuHeader(member, 0, 1, 0);
        drawChooseCharaPrompt(1);
        drawCharaSelectWindow(1, 0);
    }
    drawPartyStatusWindows();
    if (!messageOpen) {
        drawCharaItemList(member, 0);
        drawMenuFrame(0, 0x50, 0x100, 0x70, -1);
    }
}

THUMB void drawItemSelectScreen(int messageOpen, int page)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int index = TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll();
    int fukuro = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    int itemID;
    if (fukuro == 1) {
        itemID = getSackItem(index, 0);
    } else {
        itemID = getPartyMemberItem(member, index);
    }
    if (!messageOpen) {
        drawItemMenuHeader(member, 0, 1, 0);
        drawItemListPage(member, page, 0);
        drawMenuFrame(0, 0, 0x100, 0xa0, 0x70);
        drawMenuDescription(itemID, 0, 0);
        if (TownMenuPlayerControl::getSingleton()->activeFukuro_ != 0) {
            if (getSackItemCount() > 6) {
                drawPageIndicator(0xb8, status::FukuroItemInfo::getPageMax() - 1, page, 1);
            }
        } else if (getPartyMemberItemCount(member) > 6) {
            drawPageIndicator(0xd0, 1, page, 0);
        }
    }
    drawPartyStatusWindows();
    drawMenuFrame(0, 0x78, 0xb0, 0x48, 0x90);
    switch (status::UseItem::getItemType(itemID)) {
    case ITEM_WEAPON:
    case ITEM_ARMOR:
    case ITEM_SHIELD:
    case ITEM_HELMET:
    case ITEM_ACCESSORY:
        drawEquipCompareWindow(member, itemID, 0, 0, 0, 0);
        break;
    case ITEM_OTHER:
        break;
    default:
        if (fukuro == 0 && unkfunc_dqv_ov019_021789b4(itemID) == 1) {
            drawEquipCompareWindow(member, itemID, 0, 0, 0, 0);
        } else {
            drawItemUsageInfo(itemID);
        }
        break;
    }
}

THUMB void drawItemCommandScreen(int messageOpen, int sound, int itemID, int page)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    if (!messageOpen && sound == 0) {
        int x = (TownMenuPlayerControl::getSingleton()->index_ % 2) * 0x78 + 0x14;
        int y = (TownMenuPlayerControl::getSingleton()->index_ / 2) * 32 + 0x14;
        int command = getPartyMemberItemFlags(member, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
        if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
            command = getSackItemFlags();
        }
        drawItemMenuHeader(member, 0, 1, 0);
        drawItemUseCommands(command);
        drawMenuFrame(0, 0, 0x100, 0xa0, 0x68);
        drawItemListPage(member, page, 0);
        drawTownCommandCursor(x, y + 4);
    }
    drawPartyStatusWindows();
    if (!messageOpen && sound == 0) {
        drawMenuFrame(0, 0x78, 0xb0, 0x48, 0x90);
        switch (status::UseItem::getItemType(itemID)) {
        case ITEM_WEAPON:
        case ITEM_ARMOR:
        case ITEM_SHIELD:
        case ITEM_HELMET:
        case ITEM_ACCESSORY:
            drawEquipCompareWindow(member, itemID, 0, 0, 0, 0);
            break;
        default:
            drawItemUsageInfo(itemID);
            break;
        }
    }
}

THUMB void drawItemUseTargetScreen(int messageOpen, int itemID, int page)
{
    if (!messageOpen) {
        drawItemMenuHeader(TownMenuPlayerControl::getSingleton()->targetMember_, 0, 1, 1);
        drawMenuFrame(0, 0, 0x100, 0xa0, -1);
        drawPartyHpMpListBattle(page);
        setPartyMode(1);
    }
    drawPartyStatusWindows();
    if (!messageOpen) {
        drawItemUsageInfo(itemID);
        drawMenuFrame(0, 0x78, 0xb0, 0x48, 0x90);
    }
}

THUMB void drawItemTargetCharaScreen(int messageOpen)
{
    short itemID;
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int target = TownMenuPlayerControl::getSingleton()->targetMember_;
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        int index = TownMenuPlayerControl::getSingleton()->index_;
        itemID = getSackItem(index, TownMenuPlayerControl::getSingleton()->activeItemPage_);
    } else {
        itemID = getPartyMemberItem(member, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
    }
    if (!messageOpen) {
        drawItemMenuHeader(member, 0, 0, 0);
        drawSmallButtonFrame(0x88, 0xa0);
        drawTargetCharaNameBar(target);
        drawItemTargetInfo(target, itemID, 0);
        drawCharaSelectWindow(1, 0);
        drawMenuFrame(0, 0, 0x100, 0x48, 0x28);
    }
    drawCharaItemList(target, 1);
    drawMenuFrame(0, 0x50, 0x100, 0x70, -1);
    drawPartyStatusWindows();
}

THUMB void drawItemTargetItemScreen(int messageOpen)
{
    short itemID;
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int target = TownMenuPlayerControl::getSingleton()->targetMember_;
    int page = TownMenuPlayerControl::getSingleton()->targetItemPage_;
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ != 0) {
        int index = TownMenuPlayerControl::getSingleton()->index_;
        itemID = getSackItem(index, TownMenuPlayerControl::getSingleton()->activeItemPage_);
    } else {
        itemID = getPartyMemberItem(member, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
    }
    if (!messageOpen) {
        drawItemMenuHeader(member, 0, 0, 0);
        drawSmallButtonFrame(0x88, 0xa0);
        drawTargetCharaNameBar(target);
        drawMenuFrame(0, 0, 0x100, 0xa0, 0x70);
        drawItemListPage(target, page, 1);
        drawMenuDescription(0, 0, 1);
        if (getPartyMemberItemCount(target) + 1 > 6) {
            drawPageIndicator(0xd0, 1, TownMenuPlayerControl::getSingleton()->targetItemPage_, 0);
        }
    }
    drawItemTargetInfo(target, itemID, 1);
    drawMenuFrame(0, 8, 0x100, 0x48, 0x30);
    drawCharaItemList(target, 1);
    drawMenuFrame(0, 0x50, 0x100, 0x70, -1);
}

THUMB void drawMagicCasterScreen(int messageOpen)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int mp = getMemberStat(member, 9, 0);
    int maxMp = getMemberStat(member, 10, 0);
    if (!messageOpen) {
        drawMagicMenuHeader(member);
        drawCharaSelectWindow(0, 0);
        drawCasterMpBar(member, maxMp, mp);
        drawChooseCharaPrompt(0);
        drawTownSpellList(member);
    }
    drawPartyStatusWindows();
}

THUMB void drawMagicRootScreen(int messageOpen)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int magic = getPartyMemberActionByKind(member, TownMenuPlayerControl::getSingleton()->unk_0a, 1);
    int mp = getMemberStat(member, 9, 0);
    int useMp = status::UseAction::getUseMp(magic);
    if (!messageOpen) {
        drawMagicMenuHeader(member);
        drawCasterMpBar(member, mp, useMp);
        drawFieldSpellList(member);
        drawMenuDescription(magic, 1, 0);
        drawMenuFrame(0, 0, 0x100, 0xa0, 0x70);
        drawSpellOrTownSelectPrompt(0);
    }
    drawPartyStatusWindows();
}

THUMB void drawWarpTownSelectScreen(int messageOpen, int page)
{
    if (!messageOpen) {
        int member = TownMenuPlayerControl::getSingleton()->member_;
        int mp = getMemberStat(member, 9, 0);
        int useMp = status::UseAction::getUseMp(0x81);
        drawRootMenuCommands(1, -1);
        drawRootMenuButtonFrames(0x40, 0xa0, 0);
        drawCasterMpBar(member, mp, useMp);
        drawSmallButtonFrame(0, 0xa0);
        drawActiveCharaNameBar(member, 0, 0, 0);
        drawMenuFrame(0, 0, 0x100, 0xa0, 0x70);
        drawRuraTownList(page);
        drawSpellOrTownSelectPrompt(1);
    }
    drawPartyStatusWindows();
}

THUMB void drawMagicCharaSelectScreen(int messageOpen, int page)
{
    if (!messageOpen) {
        int member = TownMenuPlayerControl::getSingleton()->member_;
        int magic = getPartyMemberActionByKind(member, TownMenuPlayerControl::getSingleton()->unk_0a, 1);
        int mp = getMemberStat(member, 9, 0);
        int useMp = status::UseAction::getUseMp(magic);
        drawMagicMenuHeader(member);
        drawCasterMpBar(member, mp, useMp);
        drawMenuFrame(0, 0, 0x100, 0xa0, -1);
        drawPartyHpMpList(page);
    }
    drawPartyStatusWindows();
}

THUMB void drawStatusMainPage(int page)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    drawStatusMenuHeader(member, page);
    drawMemberPage(member, 1, 0);
    drawMemberStats(member, 0);
    drawStatusEquipment(member, 0);
}

THUMB void drawStatusSpellPage(int page)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    drawStatusMenuHeader(member, page);
    drawStatusSpellList(member, 0);
    drawStatusSpellList(member, 1);
}

THUMB void drawStatusPartySummaryScreen(int index, int type, int page)
{
    drawStatusMenuHeader(index, page);
    if (type == 1) {
        drawPartyHpMpSummary(0);
    } else {
        drawPartyAttackDefence(0);
    }
}

THUMB void drawStatusMoneyScreen(int page)
{
    drawStatusMenuHeader(-2, page);
    drawPartyMoney();
}

THUMB void drawOperationRootScreen(int messageOpen)
{
    if (!messageOpen) {
        drawRootMenuCommands(5, -1);
        drawRootMenuButtonFrames(0x40, 0xa0, 0);
        drawTacticsCommandList();
    }
    drawPartyStatusWindows();
}

THUMB void drawItemSortScreen(int messageOpen, int mode)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int partyCount = getPartyMemberCount(0);
    if (!messageOpen) {
        drawRootMenuCommands(5, 0);
        if (mode == 1) {
            drawEquipTitle(2);
            drawRootMenuButtonFrames(0, 0xa0, 0);
            drawSmallButtonFrame(0x98, 0xa0);
            if (member == partyCount) {
                drawActiveCharaNameBar(-2, 1, 0, 0x10);
            } else {
                drawActiveCharaNameBar(member, 1, 0, 0x10);
            }
            char order[10] = { 0 };
            for (int i = 0; i < 10; i++) {
                order[i] = 0;
            }
            char n = 0;
            for (char i = 0; i < partyCount; i++) {
                if (isPartyMemberType(i, 2) == 0) {
                    order[n] = i;
                    n++;
                }
            }
            order[n] = -1;
            drawPartyOrderIcons(order, 2);
        } else {
            drawEquipTitle(3);
            drawRootMenuButtonFrames(0, 0xa0, 0);
            drawSortSettingList();
        }
    }
    drawPartyStatusWindows();
    if (member != partyCount && mode == 1) {
        drawCharaItemList(member, 0);
        drawMenuFrame(0, 0x50, 0x100, 0x70, -1);
    }
}

THUMB void drawTacticsScreen(char* chara, int index)
{
    drawRootMenuCommands(5, 0);
    drawEquipTitle(1);
    drawRootMenuButtonFrames(0, 0xa0, 0);
    drawSmallButtonFrame(0x98, 0xa0);
    drawActiveCharaNameBar(index, 1, 0, 0x10);
    drawPartyOrderIcons(chara, -1);
    drawPartyTacticsList(chara);
}

THUMB void drawTacticsSelectScreen(char* chara, int index, int active)
{
    int x = (active % 5) * 0x28 + 0x14;
    int y = (active / 5) * 0x28 + 0x64;
    int count = getPartyMemberCount(0);
    if (getPartySortIndex(1) != -1) {
        count--;
    }
    if (count < 5) {
        y = 0x8c;
    }
    drawTacticsOptions();
    drawMenuFrame(0x10, 0, 0xd0, 0x48, -1);
    drawTownCommandCursor(x, y);
    drawTacticsScreen(chara, index);
}

THUMB void drawShiftPartyScreen(char* select, char* list, int active, int count)
{
    drawShiftPartyIconList(select, list, count);
    drawMenuFrame(0, 0x68, 0xe0, 0x58, -1);
    drawShiftPartyFrontSlots(select);
    drawMenuFrame(0, 0, 0x90, 0x68, -1);
    if (list[active] != -1) {
        drawCharaStatusWindow(list[active], 0);
        if (func_0201cb74()) {
            drawStatusSpellList(list[active], 1);
            drawMenuFrame(0, 0, 0x100, 0xc0, 0x28);
        } else {
            drawPartyStatusWindows();
        }
    } else {
        unkfunc_dqv_ov019_02172804();
        drawPartyStatusWindows();
    }
}

THUMB void drawEquipMemberScreen(int messageOpen)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    if (!messageOpen) {
        drawEquipMenuHeader(member);
        drawCharaSelectWindow(0, 1);
    }
    drawStatusEquipment(member, 1);
}

THUMB void drawEquipScreen(short* list, int count, int itemType, int button)
{
    int member = TownMenuPlayerControl::getSingleton()->member_;
    int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
    int index = TownMenuPlayerControl::getSingleton()->index_;
    drawEquipMenuHeader(member);
    drawEquipItemList(member, list, count, page);
    if (count > 6) {
        drawPageIndicatorWide(0x50, (count - 1) / 6, page);
    }
    drawEquipTypeTitle(itemType);
    drawMenuFrame(0, 0, 0x100, 0xa0, -1);
    if (index == -1) {
        drawEquipItemInfo(member, -1, itemType, button);
    } else {
        index += page * 6;
        drawEquipItemInfo(member, list[index], itemType, button);
    }
    drawMenuFrame(0, 0x78, 0x68, 0x48, 0x90);
    drawStatusEquipment(member, 1);
}

THUMB void unkfunc_dqv_ov019_02173940(int a)
{
    unkfunc_dqv_ov019_02172ad0(a);
}

THUMB void drawItemMenuHeader(int member, int flag, int mode, int fukuro)
{
    drawRootMenuCommands(2, -1);
    drawRootMenuButtonFrames(0x40, 0xa0, flag);
    if (mode != 0) {
        drawSmallButtonFrame(0x88, 0xa0);
    } else {
        drawSmallButtonFrame(0, 0xa0);
    }
    drawActiveCharaNameBar(member, mode, fukuro, 0);
}

THUMB void drawMagicMenuHeader(int member)
{
    drawRootMenuCommands(1, -1);
    drawRootMenuButtonFrames(0x40, 0xa0, 0);
    drawSmallButtonFrame(0, 0xa0);
    drawActiveCharaNameBar(member, 0, 0, 0);
}

THUMB void drawStatusMenuHeader(int index, int page)
{
    drawRootMenuCommands(4, -1);
    drawRootMenuButtonFrames(0x40, 0xa0, 0);
    drawSmallButtonFrame(0x88, 0xa0);
    drawActiveCharaNameBar(index, 1, 0, 0);
    drawStatusPartyIcons(page);
}

THUMB void drawEquipMenuHeader(int member)
{
    drawRootMenuCommands(5, 0);
    drawRootMenuButtonFrames(0, 0xa0, 0);
    drawEquipTitle(0);
    drawSmallButtonFrame(0x98, 0xa0);
    drawActiveCharaNameBar(member, 1, 0, 0x10);
}

THUMB void drawCharaSelectWindow(int mode, int flag)
{
    int count;
    if (mode == 1) {
        count = getPartyMemberCount(0) + 1;
    } else {
        count = getPartyMemberCount(0);
    }
    drawPartyIconRow(mode, flag);
    if (count < 5) {
        drawMenuFrame(0, 0x70, 0xb8, 0x30, -1);
    } else if (count == 5) {
        drawMenuFrame(0, 0x70, 0xe0, 0x30, -1);
    } else {
        drawMenuFrame(0, 0x48, 0xe0, 0x58, -1);
    }
}

THUMB void drawStatusPartyIcons(int page)
{
    setPartyMode(2);
    int count = getPartyMemberCount(0);
    if (page == 0) {
        if (count > 4) {
            count = 5;
            drawPageIndicator(0xd0, getPartyMemberCount(0) / 5, page, 0);
        }
        for (int i = 0; i < count; i++) {
            drawPartyMemberIcon(i, i * 0x28 + 0x10, 0x70);
        }
        int n = 0;
        for (int i = 0; i < getPartyMemberCount(2); i++) {
            if (isPartyMemberType(i, 3) == 0) {
                drawCarriageOrderNumber(i + 1, n * 0x28 + 8, 0x78, i);
                n++;
            }
        }
        if (getPartyMemberCount(0) < 4) {
            int x = getPartyMemberCount(0) * 0x28 + 0x10;
            drawPartyMemberIcon(-2, x, 0x70);
            drawMenuFrame(0, 0x70, 0xb8, 0x30, -1);
        } else if (getPartyMemberCount(0) == 4) {
            drawPartyMemberIcon(-2, 0xb0, 0x70);
            drawMenuFrame(0, 0x70, 0xe0, 0x30, -1);
        } else {
            drawMenuFrame(0, 0x70, 0x100, 0x30, -1);
        }
    } else {
        if (page == 1) {
            if (count > 10) {
                count = 10;
            }
            for (int i = 5; i < count; i++) {
                drawPartyMemberIcon(i, (i - page * 5) * 0x28 + 0x10, 0x70);
            }
            if (getPartyMemberCount(0) < 10) {
                int x = (getPartyMemberCount(0) - 5) * 0x28 + 0x10;
                drawPartyMemberIcon(-2, x, 0x70);
            }
        } else {
            drawPartyMemberIcon(-2, 0x10, 0x70);
        }
        drawPageIndicator(0xd0, getPartyMemberCount(0) / 5, page, 0);
        drawMenuFrame(0, 0x70, 0x100, 0x30, -1);
    }
}

THUMB void drawCharaItemList(int member, int target)
{
    if ((target != 0 && TownMenuPlayerControl::getSingleton()->targetFukuro_ != 0)
        || (target == 0 && TownMenuPlayerControl::getSingleton()->activeFukuro_ != 0)) {
        drawBagItemNameList();
    } else {
        drawCharaItemNameList(member);
    }
}

THUMB void drawItemListPage(int member, int page, int target)
{
    TownMenuPlayerControl::getSingleton();
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 0) {
        TownMenuPlayerControl::getSingleton();
    }
    if ((target != 0 && TownMenuPlayerControl::getSingleton()->targetFukuro_ != 0)
        || (target == 0 && TownMenuPlayerControl::getSingleton()->activeFukuro_ != 0)) {
        int count = status::FukuroItemInfo::getPageItemCount(page);
        for (int i = 0; i < count; i++) {
            int item = getSackItem(i, page);
            int index = status::FukuroItemInfo::getIndexToAll(i, page);
            drawBagItemSlot(item, index, (i % 2 + 1) * 16 + (i % 2) * 0x68 + 4, (i / 2) * 8 + (i / 2) * 0x18 + 4);
        }
        return;
    }
    int count = getPartyMemberItemCount(member) - page * 6;
    if (count > 6) {
        count = 6;
    }
    for (int i = 0; i < count; i++) {
        if (page == 0) {
            int item = getPartyMemberItem(member, i);
            drawItemSlot(item, (i % 2 + 1) * 16 + (i % 2) * 0x68 + 4, (i / 2) * 8 + (i / 2) * 0x18 + 4);
            if (isPartyMemberItemEquipped(member, i) == 1) {
                drawItemEquippedMark(i);
            }
        } else {
            int item = getPartyMemberItem(member, i + 6);
            drawItemSlot(item, (i % 2 + 1) * 16 + (i % 2) * 0x68 + 4, (i / 2) * 8 + (i / 2) * 0x18 + 4);
            if (isPartyMemberItemEquipped(member, i + page * 6) == 1) {
                drawItemEquippedMark(i);
            }
        }
    }
    if (!g_TownMenuMessage.isOpen() && target != 0 && count < 6) {
        drawItemSlot(-1, (count % 2 + 1) * 16 + (count % 2) * 0x68 + 4, (count / 2) * 8 + (count / 2) * 0x18 + 4);
    }
}

THUMB void drawPartyHpMpList(int page)
{
    int i;
    int end = (page + 1) * 4;
    if (end >= getPartyMemberCount(0)) {
        end = getPartyMemberCount(0);
    }
    for (i = page * 4; i < end; i++) {
        drawCharaSummaryPanel(i, i - page * 4, page);
    }
    if (getPartyMemberCount(0) > 4) {
        drawPageIndicatorWide(0x50, (getPartyMemberCount(0) - 1) / 4, page);
    }
}

THUMB void drawPartyHpMpListBattle(int page)
{
    setPartyMode(2);
    drawPartyHpMpList(page);
    setPartyMode(1);
}

THUMB void drawFieldSpellList(int member)
{
    int count = getPartyMemberActionCount(member, 1);
    int n = 0;
    for (int i = 0; i < count; i++) {
        int action = getPartyMemberAction(member, i);
        if (isActionOfKind(action, 1) == 1) {
            int message = getActionWordIndex(action);
            drawSpellName((n % 2) * 0x78 + 4, (n / 2) * 16 + 0xe + (n / 2) * 8, message + 0x70000000, member);
            n++;
        }
    }
}

#ifdef DQ5_MOD
// the seventh command opens the app's Settings, the game's own three rows
// first (TownMenu_OPERATION_ROOT); its label from no message of the game's
// (the label in .rodata, no table: the file stays its original size)
static const char s_settingsLabel[] = "Settings";
#endif

THUMB void drawTacticsCommandList()
{
#ifdef DQ5_MOD
    for (int i = 0; i < 8; i++) {
        int label = i == 6 ? (int)s_settingsLabel : (int)(0xe000015e + i);
        drawCommandLabel((i % 2) * 0x50 + 0x20 + (i % 2) * 16, (i / 2) * 16 + 0x3c + (i / 2) * 8, label);
    }
#else
    int tactics[8] = { 0xe000015e, 0xe000015f, 0xe0000160, 0xe0000161, 0xe0000162, 0xe0000163, 0xe00001b5, 0xe0000165 };
    for (int i = 0; i < 8; i++) {
        drawCommandLabel((i % 2) * 0x50 + 0x20 + (i % 2) * 16, (i / 2) * 16 + 0x3c + (i / 2) * 8, tactics[i]);
    }
#endif
    drawMenuFrame(0x10, 0x30, 0xd0, 0x70, -1);
}

THUMB void drawSortSettingList()
{
    // unused, kept by the file's .rodata (mwcc places them by name)
    const int unk0 = 1;
    const int unk1 = 2;
    const int unk2 = -1;
    const int unk3 = -1;
    int setting[2] = { 0xe00001ae, 0xe00001af };
    drawCommandLabel(0x10, 0x88, setting[0]);
    drawCommandLabel(0x70, 0x88, setting[1]);
    drawMenuFrame(0, 0x80, 0xd0, 0x20, -1);
}

THUMB void drawPartyOrderIcons(char* order, int mode)
{
    setPartyMode(2);
    int carriageOut = getPartyMemberCount(2);
    int count = getPartyMemberCount(0);
    if (mode != 2 && getPartySortIndex(1) != -1) {
        count--;
    }
    for (int index = 0; index < getPartyMemberCount(0); index++) {
        if (isPartyMemberType(index, 0) == 0) {
            count--;
        }
    }
    int y = 0x48;
    int i = 0;
    if (count < 5) {
        y = 0x70;
    }
    if (count < 5) {
        drawMenuFrame(0, 0x70, 0xe0, 0x30, -1);
    } else {
        drawMenuFrame(0, 0x48, 0xe0, 0x58, -1);
    }
    for (; order[i] != -1 && i < 5; i++) {
        drawPartyMemberIcon(order[i], i * 32 + 16 + i * 8, y);
    }
    int n = 0;
    for (int j = 0; j < carriageOut; j++) {
        if (mode != 2 && getPartyMemberIndex(j) == 1) {
            continue;
        }
        if (isPartyMemberType(j, 0) != 0) {
            int x = n * 32 + 16 + n * 8;
            drawCarriageOrderNumber(j + 1, x - 8, y + 8, order[n]);
            n++;
        }
    }
    if (order[i] == -1 || i < 5) {
        int x = i * 32 + 16 + i * 8;
        if (i == 5) {
            x = 16;
        }
        drawPartyMemberIcon(-2, x, 0x70);
        return;
    }
    for (; order[i] != -1 && i < 9; i++) {
        drawPartyMemberIcon(order[i], (i - 5) * 32 + 16 + (i - 5) * 8, 0x70);
    }
    drawPartyMemberIcon(-2, (i - 5) * 32 + 16 + (i - 5) * 8, 0x70);
}

THUMB void drawPartyTacticsList(char* order)
{
    int i = 0;
    drawMenuHeaderText(0, 0xe, 0xe00001aa);
    for (; order[i] != -1; i++) {
        drawCharaTacticsRow(order[i], 0, i * 16 + 0x30);
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, 0x20);
}

THUMB void drawEquipItemList(int member, short* list, int count, int page)
{
    if (page == 0) {
        count = dss::clamp<int>(0, count, 6);
        for (int i = 0; i < count; i++) {
            int item = getPartyMemberItem(member, list[i]);
            drawItemSlot(item, (i % 2 + 1) * 16 + 4 + (i % 2) * 0x68, (i / 2) * 8 + (i / 2) * 0x18 + 4);
            if (isPartyMemberItemEquipped(member, list[i]) == 1) {
                drawItemEquippedMark(i);
            }
        }
        return;
    }
    for (int i = 6; i < count; i++) {
        int item = getPartyMemberItem(member, list[i]);
        drawItemSlot(item, ((i - 6) % 2 + 1) * 16 + 4 + ((i - 6) % 2) * 0x68, ((i - 6) / 2) * 8 + ((i - 6) / 2) * 0x18 + 4);
        if (isPartyMemberItemEquipped(member, list[i]) == 1) {
            drawItemEquippedMark(i - 6);
        }
    }
}

THUMB void drawEquipItemInfo(int member, int index, int itemType, int button)
{
    if (itemType != -1) {
        if (index == -1) {
            drawEquipCompareWindow(member, -1, itemType, 0, 1, button);
        } else {
            drawEquipCompareWindow(member, getPartyMemberItem(member, index), itemType, 0, 1, button);
        }
    }
}

THUMB void drawSettingScreen()
{
    unkfunc_dqv_ov019_02172728();
    drawRootMenuCommands(5, -1);
    drawRootMenuButtonFrames(0x40, 0xa0, 0);
    drawPartyStatusWindows();
    drawMoneyWindow(-1, -1, 0);
}
