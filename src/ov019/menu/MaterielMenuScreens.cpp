// Dragon Quest V: from DQIV-DECOMP's src/ov016/UnkMaterielMenuDraw/MaterielMenuScreens.cpp, changed to
// DQV's (in overlay 19): the shop, church, bank and casino screens with DQV's drawing, and DQV's own
// screens (unkfunc_dqv_ov019_*: the slime race, tag mode, the envoys, the member lists). The drawing
// helpers they call are not decompiled yet (extern "C", by address)
#pragma ipa file
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDraw.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"

extern "C" void drawPartyStatusWindows();
extern "C" void drawCharaStatusWindow(int member, int a);
extern "C" void drawMemberFace(int a, int x, int y);
extern "C" void drawMemberPage(int member, int a, int b);
extern "C" void drawMemberStats(int member, int a);
extern "C" void drawStatusEquipment(int member, int a);
extern "C" void drawStatusSpellList(int member, int a);
extern "C" void drawPartyMoney();
extern "C" void drawPartyHpMpSummary(int a);
extern "C" void drawPartyAttackDefence(int a);
extern "C" void drawMemberItems(int member);
extern "C" void drawMemberAbilities(int member, int a);
extern "C" void setPartyMode(int);
extern "C" int getPartyCasinoCoins();
extern "C" int getPartyMemberCount(int);
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);

// parts lists (their definition order sets the .data and .rodata layout, see docs/DECOMP.md)
static MenuPartsEntry s_parts_02181df6[] = {
    { 0x0d, 0x08, (short)0xf100, 0, 0x10, 8, 0x90, 0xa },
    { 0x0d, 0x08, (short)0xf100, 1, 0x10, 0x17, 0x90, 0xa },
    { 0x0d, 0x08, (short)0xf100, 2, 0x10, 0x26, 0x90, 0xa },
    { 0x0d, 0x08, (short)0xf100, 3, 0x10, 0x35, 0x90, 0xa },
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0xb0, 0x48 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181dbe[] = {
    { 0x0d, 0x09, (short)0xf100, 0, 0x40, 0x50, 0x80, 0x10 },
    { 0x0d, 0x09, (short)0xf100, 1, 0x40, 0x5c, 0x80, 0xc },
    { 0x01, 0x00, (short)0xf000, 0, 0x38, 0x48, 0x90, 0x28 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181e4a[] = {
    { 0x0d, 0x09, (short)0xf100, 0, 0x58, 0x2e, 0x48, 0xc },
    { 0x0d, 0x0b, (short)0xf100, 1, 0, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf100, 2, 0x10, 0x50, 0xd0, 0x20 },
    { 0x01, 0x00, (short)0xf000, 0, 0x50, 0x20, 0x60, 0x28 },
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x48, 0x100, 0x28 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181e9e[] = {
    { 0x0d, 0x08, (short)0xf100, 0, 0x1c, 0x10, 0x28, 0xa },
    { 0x0d, 0x08, (short)0xf100, 1, 0x64, 0x10, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf100, 2, 0xb0, 0x10, 0x28, 0xa },
    { 0x01, 0x00, (short)0xf000, 0, 0x10, 8, 0xe0, 0xb0 },
    { 0x16, 0x00, (short)0xf000, 0, 0x10, 0x20, 0xe0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181ef2[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0xb0, 0x48 },
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 8, 0x94, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x14, 0x17, 0x94, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x14, 0x26, 0x94, 0xa },
    { 0x0d, 0x08, (short)0xf000, 3, 0x14, 0x35, 0x94, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181f46[] = {
    { 0x0d, 0x09, (short)0xf100, 0, 0x58, 0xb, 0x48, 0xa },
    { 0x0d, 0x0b, (short)0xf100, 1, 0, 0, 0x10, 0xa },
    { 0x01, 0x00, (short)0xf000, 0, 0x50, 0, 0x60, 0x20 },
    { 0x0d, 0x08, (short)0xf100, 2, 0xc, 0xa0, 0xe4, 0x14 },
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x98, 0x100, 0x28 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181d08[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x48, 0x40, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181d24[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x48, 0xb8, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181d86[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0xb8, 0, 0x48, 0x30 },
    { 0x0d, 0x08, (short)0xf000, 0, 0xc0, 0xa, 0x38, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc0, 0x1a, 0x38, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181cec[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x48, 0x68, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181f9a[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0xb0, 0x78, 0x50, 0x20 },
    { 0x01, 0x00, (short)0xf000, 0, 0xb0, 0x98, 0x50, 0x28 },
    { 0x0d, 0x08, (short)0xf000, 0, 0xec, 0x82, 0xc, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xb8, 0x82, 0x34, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0xbc, 0xa0, 0x38, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xbc, 0xac, 0x38, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181d5c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0xb8, 0, 0x48, 0x30 },
    { 0x0d, 0x08, (short)0xf000, 0, 0xc0, 0xa, 0x38, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_02181d40[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x48, 0x90, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// not in the ROM (dead-stripped), keeps the const local of this file
THUMB void unkfunc_unused_9()
{
    const int unk0 = 0;
}

THUMB void drawShopRootScreen()
{
    drawShopRootCommands(0, 0);
    drawMoneyAndPartyWindows();
}

THUMB void drawShopBuyScreen(int flag)
{
    drawShopBuyList(flag);
    drawShopItemKind();
    drawMoneyWindow(0x88, 0xa0, flag);
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
    drawShopSackCount(item);
    if (status::UseItem::getItemType(item) <= 4) {
        drawShopEquipCompare();
    } else {
        drawShopHeldCounts();
    }
}

// DQV: the shop's screen for the member to give the item to
THUMB void unkfunc_dqv_ov019_0217be90(int coin, int item)
{
    drawShopGiveCompare(item);
    drawPartyIcons(0, 1);
    drawActiveCharaHp(0);
    drawMoneyWindow(0x88, 0xa0, coin);
    drawCharaItemNames();
}

THUMB void drawShopWhoSellScreen()
{
    drawPartyIcons(0, 1);
    drawActiveCharaHp(0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawSellPriceList();
}

THUMB void drawShopSellItemScreen(int flag)
{
    drawActiveCharaHp(0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawItemPageNumber(0);
    drawItemPage(0);
    if (flag == 1) {
        drawHeroItemHelp();
    } else {
        drawSellPrice(0);
    }
    drawItemDetail(-1, flag);
}

THUMB void drawShopSellSackScreen()
{
    drawActiveCharaHp(0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawSellPrice(1);
    drawItemPageNumber(1);
    drawItemPage(1);
    drawItemDetail(-1, 0);
}

THUMB void drawShopSellQuantityScreen(int quantity)
{
    drawSellQuantity(quantity);
    drawShopRootCommands(0, 0);
    drawCommandCursor(0xa4, 0x28);
    drawItemDetail(-1, 0);
}

THUMB void drawShopScreen()
{
    int y = 0x10;
    switch (MaterielMenu_SHOP_MANAGER::getSingleton()->getShopAction()) {
    case 1:
        y = 0x28;
        break;
    case 2:
        y = 0x40;
        break;
    }
    drawCommandCursor(0xa4, y);
    drawShopRootScreen();
}

THUMB void drawChurchScreen(int activeCommand, int firstFlag)
{
    if (activeCommand == -1 && g_TownMenuMessage.isMessageWAITPROG() == 1 && firstFlag == 0) {
        drawChurchCommands();
    }
    drawMoneyAndPartyWindows();
}

THUMB void drawChurchMiracleScreen(int count)
{
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    drawPartyIcons(0x28, 0);
    drawActiveCharaHp(1);
    drawCharaStatusWindow(member, 1);
    drawMoneyWindow(-1, -1, 0);
}

THUMB void drawChangeGiftScreen()
{
    drawPartyStatusWindows();
}

THUMB void drawBankRootScreen()
{
    drawShopRootCommands(1, 0);
    drawMoneyAndPartyWindows();
}

THUMB void drawBankAmountScreen(int a, int b, int money)
{
    if (a == 0) {
        if (b) {
            drawCommandCursor(0xa4, 0x10);
        } else {
            drawCommandCursor(0xa4, 0x28);
        }
        drawShopRootCommands(1, 1);
        drawBankDigits(money, 1);
    }
    drawMoneyAndPartyWindows();
}

THUMB void drawCoinSaleroomScreen(int coin, int flag)
{
    if (flag) {
        drawBankDigits(coin, 0);
    }
    drawMoneyAndPartyWindows();
}

// DQV: the poker screens
THUMB void drawPokerBetScreen(int coin, int bet, int flag)
{
    drawPokerCoins(coin, bet, 0, flag);
    drawPokerPayTable();
}

THUMB void drawPokerCardsScreen(int mode, int coin, int bet, int* lit, int flag)
{
    if (mode == 1) {
        drawPokerBetButtons(lit);
    }
    drawPokerCoins(coin, bet, flag, 0);
    drawPokerPayTable();
}

THUMB void drawPokerDoubleUpScreen(int mode, int coin, int bet, int flag)
{
    if (mode == 1) {
        drawHighLowCommands(flag);
    }
    drawPokerCoins(coin, bet, flag, 0);
    drawPokerPayTable();
}

THUMB void drawSlotCoins(int coin, int flag)
{
    int param[2] = { (int)0xe0000352, 0 };
    param[1] = coin;
    if (coin > 9999999) {
        coin = 9999999;
    }
    param[1] = coin;
    if (flag) {
        drawMenuPartsColored(s_parts_02181d5c, param, 1);
    } else {
        drawMenuPartsColored(s_parts_02181d86, param, 1);
    }
}

// DQV: the slime race's money window
THUMB void unkfunc_dqv_ov019_0217c0e8(int coins, int gold)
{
    int param[4] = { (int)0xe0000071, 0, (int)0xe0000352, 0 };
    param[1] = gold;
    param[3] = coins;
    if (coins > 9999999) {
        coins = 9999999;
    }
    param[3] = coins;
    setMenuDrawOffset(0, 0);
    drawMenuPartsColored(s_parts_02181f9a, param, 1);
}

// DQV: the slime race counter's commands
THUMB void unkfunc_dqv_ov019_0217c12c()
{
    int param[4];
    param[0] = 0xe000037f;
    param[1] = 0xe000037f + 1;
    param[2] = 0xe000037f + 2;
    param[3] = 0xe0000214;
    drawMenuPartsColored(s_parts_02181ef2, param, 1);
}

// DQV: the slime race's chosen member
THUMB void unkfunc_dqv_ov019_0217c15c(int member)
{
    setPartyMode(1);
    int count = getPartyMemberCount(2);
    MenuPartsEntry* frames[4] = { s_parts_02181d08, s_parts_02181cec, s_parts_02181d40, s_parts_02181d24 };
    drawMenuPartsColored(frames[count - 1], 0, 1);
    for (int i = 0; i < count; i++) {
        drawMenuMemberIcon(getPartyMemberStatusInfo(i)->getUnk12(), 0x10 + i * 0x28, 0x48);
        drawNumberAndConditionMarks(i, 0x10 + i * 0x28, 0x48);
    }
    drawNameAndHpPercent(member, 0, 0x28);
    setMenuDrawOffset(0, 0);
    drawMemberStats(member, 0, 0x58);
}

// DQV: the slime race's grid
THUMB void unkfunc_dqv_ov019_0217c1e0(int mode, int racing)
{
    int param[3] = { (int)0xe0000385, (int)"\xff\xfe\xac\x24\0", 0xc9af5 };
    int x = getPartyCasinoCoins();
    if (mode == 5) {
        if (racing) {
            setMenuDrawOffset(0, 0);
            drawSlimeRacePairs(mode, 0, 0, 0);
            drawValueBox(x, 0xb0, 0x50);
            return;
        }
        drawSlimeRacePairs(mode, 0, 0x70, 1);
        drawValueBox(x, 0xb0, 0x20);
        drawMenuPartsColored(s_parts_02181e4a, param, 1);
        return;
    }
    if (racing) {
        setMenuDrawOffset(0, 0);
        drawSlimeRacePairs(mode, 0, 0, 0);
        drawValueBox(x, 0xb0, 0x60);
        return;
    }
    drawSlimeRacePairs(mode, 0, 0x60, 1);
    drawValueBox(x, 0xb0, 0x10);
    drawMenuParts(s_parts_02181e4a, param, 0, -0x10, 1);
}

// DQV: the slime race's result
THUMB void unkfunc_dqv_ov019_0217c2a4()
{
    int param[3] = { (int)0xe0000386, (int)"\xff\xfe\xac\x24\0", 0xc9a9c };
    drawMenuPartsColored(s_parts_02181f46, param, 1);
}

// DQV: the tag mode menu
THUMB void unkfunc_dqv_ov019_0217c2cc()
{
    int param[4] = { (int)0xe0000389, (int)0xe000038a, (int)0xe000038b, (int)0xe0000214 };
    drawMenuPartsColored(s_parts_02181df6, param, 1);
}

// DQV: the tag mode report: what was brought
THUMB void unkfunc_dqv_ov019_0217c2f4()
{
    int title[2] = { (int)"\xff\xfe\xac\x24\0", (int)0xe0000392 };
    drawMenuPartsColored(s_parts_02181dbe, title, 1);
    int header[3] = { (int)0xe000038e, (int)0xe000038f, (int)0xe0000390 };
    setMenuDrawOffset(0, 0);
    drawMenuPartsColored(s_parts_02181e9e, header, 1);
    for (int i = 0; i < 10; i++) {
        DqvUnk020f3348::Record* record = &data_020f3348.record_[i];
        int count = record->unk_04;
        int item = record->unk_00;
        if (count == 0) {
            break;
        }
        unkfunc_dqv_ov019_0217a9f8(i + 1, item, count, 0, 0x28 + i * 0xe);
    }
}

THUMB void drawMonsterBookScreen()
{
    drawMonsterBookPage();
}

THUMB void drawMonsterBookDetailScreen(int monster)
{
    drawMonsterBookDetail(monster);
}

// DQV: draws the commands
THUMB void unkfunc_dqv_ov019_0217c378()
{
    drawChurchSixCommands();
}

// DQV: draws the members
THUMB void unkfunc_dqv_ov019_0217c380(int mode, int page, int maxPage, int a)
{
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    drawCommandForMember(a, 0);
    drawPartyIconPages(page, maxPage, 0);
    switch (mode) {
    case 0:
        drawMemberPage(member, 1, 0);
        drawMemberStats(member, 0);
        drawStatusEquipment(member, 0);
        break;
    case 1:
        drawStatusSpellList(member, 0);
        drawStatusSpellList(member, 1);
        break;
    }
}

// DQV: draws a member list
THUMB void drawMemberList(int page, int pageMax, int a, int b)
{
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    drawCommandForMember(a, b);
    drawPartyIconPages(page, pageMax, b);
    drawMemberPage(member, 1, b);
    drawMemberStats(member, b);
    drawMemberItems(member);
    drawMemberAbilities(member, b);
}

// DQV: draws the list
THUMB void unkfunc_dqv_ov019_0217c424(int open, int page, int pageMax, int a, short* members, int count)
{
    if (open == 1) {
        drawNameEntryMemberIcon(unkfunc_dqv_ov019_0217c5ac()->member_, 0x48);
        return;
    }
    drawCommandForMember(a, 0);
    drawMemberIconPages(page, pageMax, members, count);
    drawCursorMemberStatus();
}

// DQV: draws the counter
THUMB void unkfunc_dqv_ov019_0217c458()
{
    drawTagModeRootMenu();
}

THUMB void drawTagModeAmbassadorScreen(int mode, int active, int page, int value)
{
    if (mode == 0) {
        drawTagModeIconGrid(page, value);
        return;
    }
    drawNameEntryEnvoyIcon(active, 0x48);
}

// DQV: draws the envoy list
THUMB void unkfunc_dqv_ov019_0217c47c(int page, int pageMax, int index, int model, int removing)
{
    drawTagModeTenantList(page, pageMax, removing);
    if (index != -1) {
        drawNameEntryEnvoyIcon(model, 0);
        drawTagModeTenantDetail(index, 0);
    }
}

// DQV: draws the envoy
THUMB void unkfunc_dqv_ov019_0217c4a4(int mode, int envoy, int page, int number)
{
    if (mode <= 1) {
        drawNameEntryEnvoyIcon(envoy, 0);
    }
    switch (mode) {
    case 0:
        drawEnvoyTitles(page);
        break;
    case 1:
        drawTitleNameNumber(number);
        break;
    case 2:
        drawEnvoyCard(envoy, 1, 0);
        break;
    }
}

// DQV: draws the envoy being edited
THUMB void unkfunc_dqv_ov019_0217c4e4(int open, int kind, int envoy)
{
    if (kind == 0) {
        if (open == 0) {
            drawNameEntryEnvoyIcon(envoy, 0);
        }
    } else if (open == 1) {
        drawEnvoyGreeting();
    }
}

THUMB void drawMoneyAndPartyWindows()
{
    drawMoneyWindow(-1, -1, 0);
    drawPartyStatusWindows();
}

THUMB void unkfunc_dqv_ov019_0217c518()
{
    drawValueCommands();
}

// DQV: the member chosen and its status
THUMB void unkfunc_dqv_ov019_0217c520(int mode)
{
    drawActiveCharaHp(0);
    drawMemberFace(0, 0x10, 0x70);
    drawMemberFace(-2, 0x38, 0x70);
    drawMenuFrame(0, 0x70, 0xb8, 0x30, -1);
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    if (member == 0) {
        if (mode == 0) {
            drawMemberPage(member, 1, 0);
            drawMemberStats(member, 0);
            drawStatusEquipment(member, 0);
            return;
        }
        drawStatusSpellList(member, 0);
        drawStatusSpellList(member, 1);
        return;
    }
    if (mode == 2) {
        drawPartyMoney();
        return;
    }
    if (mode == 3) {
        drawPartyHpMpSummary(1);
        return;
    }
    drawPartyAttackDefence(1);
}
