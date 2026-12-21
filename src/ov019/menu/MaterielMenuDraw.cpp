// Dragon Quest V: from DQIV-DECOMP's src/ov016/UnkMaterielMenuDraw/MaterielMenuDraw.cpp, changed to
// DQV's (in overlay 19): the materiel menus' windows (shop, church, bank, casino, picture book, the
// tag mode, the envoys) with DQV's message ids and the party through DQV's accessors; DQV's own
// helpers are unkfunc_dqv_ov019_*.
#pragma ipa file
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDraw.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/status/MemberStore.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov028/MaterielMenu_SHOP/MaterielMenu_SHOP.hpp"
#include "ov009/casino/PokerManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/GameStatus.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/dss/Utf8Iterator.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int isPartyMemberType(int member, int);  // DQV: 1 if the member cannot leave (story)
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int partyMemberHasItem(int member, int item);
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item is equipped
extern "C" int getSackItemCount();                 // DQV: the bag's item count
extern "C" int getSackItem(int index, int);   // DQV: the bag's item
extern "C" int getSackItemTotal(int item);         // DQV: how many of the item the bag holds
extern "C" int func_0201c364(int type);         // DQV: an equipment kind's name
extern "C" int getItemTypeName(int item);
extern "C" int getHpTextColorIndex(int member);       // DQV: the member's HP colour
extern "C" void drawMemberFace(int member, int x, int y);    // DQV: the member's icon

using namespace menu;

// names the parked functions' asm uses
extern "C" void _s32_div_f();
extern "C" void _ZN3dss5clampIiEET_S1_S1_S1_();
extern "C" void _ZN6status12BattleResult12getMonsterNoEj();
extern "C" void _ZN6status12BattleResult9isEncountEj();
extern "C" void _ZN6status14g_BattleResultE();
extern "C" void _ZN6status6g_GameE();

// names the parked functions' asm uses


extern "C" int getSackItemNumber(int index);         // DQV: the bag's item count at the index
extern "C" int getPartyAccessMode();                 // DQV: the party mode
extern "C" void setPartyAccessMode(int mode);        // DQV: sets the party mode
extern "C" int getItemEffectName(int item);
extern "C" int getMemberStat(int member, int kind, int);    // DQV: a member's value (7 HP, 8 HP max)
extern "C" int func_0201cce4(int member);       // DQV: the member's icon
extern "C" int partyMemberWearsItem(int member, int item);     // DQV: 1 if the member has the item equipped
extern "C" int canPartyMemberEquip(int member, int item);     // DQV: 1 if the member can equip the item
extern "C" void drawFaceIcon(int icon, int x, int y);  // DQV: an icon
extern "C" int func_0201cd88(int member);
extern "C" int getMemberClassName(int member);
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

// the parts lists defined between the functions below (DQV address order)
extern MenuPartsEntry g_parts_021802f4[];
extern MenuPartsEntry g_parts_02180310[];
extern MenuPartsEntry g_parts_0218032c[];
extern MenuPartsEntry g_parts_02180348[];
extern MenuPartsEntry g_parts_02180364[];
extern MenuPartsEntry g_parts_02180380[];
extern MenuPartsEntry g_parts_0218039c[];
extern MenuPartsEntry g_parts_021803b8[];
extern MenuPartsEntry g_parts_021803d4[];
extern MenuPartsEntry g_parts_021803f0[];
extern MenuPartsEntry g_parts_0218040c[];
extern MenuPartsEntry g_parts_02180428[];
extern MenuPartsEntry g_parts_02180444[];
extern MenuPartsEntry g_parts_02180460[];
extern MenuPartsEntry g_parts_0218047c[];
extern MenuPartsEntry g_parts_02180498[];
extern MenuPartsEntry g_parts_021804b4[];
extern MenuPartsEntry g_parts_021804d0[];
extern MenuPartsEntry g_parts_021804ec[];
extern MenuPartsEntry g_parts_02180508[];
extern MenuPartsEntry g_parts_02180524[];
extern MenuPartsEntry g_parts_02180540[];
extern MenuPartsEntry g_parts_0218055c[];
extern MenuPartsEntry g_parts_02180578[];
extern MenuPartsEntry g_parts_02180594[];
extern MenuPartsEntry g_parts_021805b0[];
extern MenuPartsEntry g_parts_021805cc[];
extern MenuPartsEntry g_parts_021805e8[];
extern MenuPartsEntry g_parts_02180604[];
extern MenuPartsEntry g_parts_02180620[];
extern MenuPartsEntry g_parts_0218063c[];
extern MenuPartsEntry g_parts_02180658[];
extern MenuPartsEntry g_parts_02180674[];
extern MenuPartsEntry g_parts_02180690[];
extern MenuPartsEntry g_parts_021806ac[];
extern MenuPartsEntry g_parts_021806c8[];
extern MenuPartsEntry g_parts_021806e4[];
extern MenuPartsEntry g_parts_02180700[];
extern MenuPartsEntry g_parts_0218071c[];
extern MenuPartsEntry g_parts_02180738[];
extern MenuPartsEntry g_parts_02180754[];
extern MenuPartsEntry g_parts_02180770[];
extern MenuPartsEntry g_parts_0218078c[];
extern MenuPartsEntry g_parts_021807a8[];
extern MenuPartsEntry g_parts_021807c4[];
extern MenuPartsEntry g_parts_021807e0[];
extern MenuPartsEntry g_parts_021807fc[];
extern MenuPartsEntry g_parts_02180826[];
extern MenuPartsEntry g_parts_02180850[];
extern MenuPartsEntry g_parts_0218087a[];
extern MenuPartsEntry g_parts_021808a4[];
extern MenuPartsEntry g_parts_021808ce[];
extern MenuPartsEntry g_parts_021808f8[];
extern MenuPartsEntry g_parts_02180922[];
extern MenuPartsEntry g_parts_0218094c[];
extern MenuPartsEntry g_parts_02180976[];
extern MenuPartsEntry g_parts_021809a0[];
extern MenuPartsEntry g_parts_021809ca[];
extern MenuPartsEntry g_parts_021809f4[];
extern MenuPartsEntry g_parts_02180a1e[];
extern MenuPartsEntry g_parts_02180a48[];
extern MenuPartsEntry g_parts_02180a72[];
extern MenuPartsEntry g_parts_02180a9c[];
extern MenuPartsEntry g_parts_02180ac6[];
extern MenuPartsEntry g_parts_02180af0[];
extern MenuPartsEntry g_parts_02180b1a[];
extern MenuPartsEntry g_parts_02180b44[];
extern MenuPartsEntry g_parts_02180b6e[];
extern MenuPartsEntry g_parts_02180b98[];
extern MenuPartsEntry g_parts_02180bc2[];
extern MenuPartsEntry g_parts_02180bfa[];
extern MenuPartsEntry g_parts_02180c32[];
extern MenuPartsEntry g_parts_02180c6a[];
extern MenuPartsEntry g_parts_02180ca2[];
extern MenuPartsEntry g_parts_02180cda[];
extern MenuPartsEntry g_parts_02180d12[];
extern MenuPartsEntry g_parts_02180d4a[];
extern MenuPartsEntry g_parts_02180d82[];
extern MenuPartsEntry g_parts_02180dba[];
extern MenuPartsEntry g_parts_02180df2[];
extern MenuPartsEntry g_parts_02180e2a[];
extern MenuPartsEntry g_parts_02180e62[];
extern MenuPartsEntry g_parts_02180e9a[];
extern MenuPartsEntry g_parts_02180ed2[];
extern MenuPartsEntry g_parts_02180f0a[];
extern MenuPartsEntry g_parts_02180f42[];
extern MenuPartsEntry g_parts_02180f7a[];
extern MenuPartsEntry g_parts_02180fb2[];
extern MenuPartsEntry g_parts_02180fea[];
extern MenuPartsEntry g_parts_02181030[];
extern MenuPartsEntry g_parts_02181076[];
extern MenuPartsEntry g_parts_021810bc[];
extern MenuPartsEntry g_parts_02181102[];
extern MenuPartsEntry g_parts_02181148[];
extern MenuPartsEntry g_parts_0218118e[];
extern MenuPartsEntry g_parts_021811d4[];
extern MenuPartsEntry g_parts_02181228[];
extern MenuPartsEntry g_parts_0218127c[];
extern MenuPartsEntry g_parts_021812d0[];
extern MenuPartsEntry g_parts_02181324[];
extern MenuPartsEntry g_parts_02181378[];
extern MenuPartsEntry g_parts_021813cc[];
extern MenuPartsEntry g_parts_02181420[];
extern MenuPartsEntry g_parts_02181474[];
extern MenuPartsEntry g_parts_021814c8[];
extern MenuPartsEntry g_parts_0218151c[];
extern MenuPartsEntry g_parts_0218157e[];
extern MenuPartsEntry g_parts_021815e0[];
extern MenuPartsEntry g_parts_02181650[];
extern MenuPartsEntry g_parts_02181768[];
extern MenuPartsEntry g_parts_0218182c[];
extern MenuPartsEntry g_parts_021818fe[];
extern MenuPartsEntry g_parts_021819d0[];
extern MenuPartsEntry g_parts_02181ab0[];
extern MenuPartsEntry g_parts_02181b9e[];

MenuPartsEntry g_parts_0218151c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa, 0x44, 0x38, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x3c, 0x44, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 1, 0, 0, 0x1a, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0xa, 0x54, 0x38, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x3c, 0x54, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x1a, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180460[] = {
    { 0x0f, 0x09, (short)0xf000, 0, 0xb0, 0xa, 0x10, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180d82[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x50, 0, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x58, 0, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181324[] = {
    { 0x0c, 0xf4, 0, 0, 0x58, 0xa4, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x74, 0xa8, 8, 0xc },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x78, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x84, 0xa8, 8, 0xc },
    { 0x0c, 0xf4, 0, 4, 0x90, 0xa4, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawShopRootCommands(int bank, int type)
{
    int command = 0;
    int mode = 0;
    if (type == 1) {
        mode = 3;
    }
    for (int i = 0; i < 3; i++) {
        command = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(bank, i);
        drawMenuParts(g_parts_02180508, &command, 0xa4, i * 16 + 8 + i * 8, g_menuTextColors[mode]);
    }
    drawMenuFrame(0x98, 0, 0x68, 0x50, -1);
}

THUMB void drawShopEquipCompare()
{
    setMenuDrawOffset(0, 0);
    int param[4] = { 0 };
    for (int k = 0; k < 4; k++) {
        param[k] = 0;
    }
    MenuPartsEntry* parts = 0;
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        switch (getShopEquipCompare(i, param, -1)) {
        case 0:
            parts = g_parts_02180a1e;
            break;
        case 1:
            parts = g_parts_021810bc;
            break;
        case 2:
            parts = g_parts_02180d82;
            break;
        }
        drawMenuParts(parts, param, (i % 2) << 7, ((i / 2) << 4) + 0x28, g_menuTextColors[0]);
    }
    drawShopItemHeader(-1);
    drawMenuFrame(0, 0, 0x100, 0x90, 0x20);
    drawMenuFrame(0, 0x90, 0x100, 0x30, -1);
}

THUMB void drawShopHeldCounts()
{
    setMenuDrawOffset(0, 0);
    int param[3] = { 0 };
    for (int k = 0; k < 3; k++) {
        param[k] = 0;
    }
    for (int i = 0; i < getPartyMemberCount(0); i++) {
        MenuPartsEntry* parts;
        if (getShopHeldCount(i, param, -1)) {
            parts = g_parts_02180dba;
        } else {
            parts = g_parts_02180ac6;
        }
        drawMenuParts(parts, param, (i % 2) << 7, ((i / 2) << 4) + 0x28, g_menuTextColors[0]);
    }
    drawShopItemHeader(-1);
    drawMenuFrame(0, 0, 0x100, 0x90, 0x20);
    drawMenuFrame(0, 0x90, 0x100, 0x30, -1);
}

THUMB void drawShopSackCount(int item)
{
    setMenuDrawOffset(0, 0);
    MenuPartsEntry* parts = g_parts_02180df2;
    int count = getSackItemTotal(item);
    int param[3] = { 0x5000024e, (int)"\xff\xfe\xa9\x24\0", 0 };
    param[2] = count;
    if (count == 0) {
        param[1] = 0xe00000e4;
        parts = g_parts_02180af0;
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[0]);
}

MenuPartsEntry g_parts_02180a1e[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x50, 0, 0x48, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180a48[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x46, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x44, 0xa, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180a72[] = {
    { 0x0c, 0xf0, 0, 0, 0, 0xa0, 0x20, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x28, 0xaa, 0x50, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181102[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0, 0, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x18, 0, 0x10, 0x10 },
    { 0x0c, 0xf4, 0, 3, 0x10, 8, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180674[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x98, 0x98, 0x50, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181b9e[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 8, 0x18, 0x28, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x38, 0x18, 0x68, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x98, 0x18, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x98, 0x18, 0x50, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x98, 0x28, 0x38, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 5, 0x98, 0x28, 0x50, 0xa },
    { 0x0d, 0x08, (short)0xf000, 6, 0x98, 0x38, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x98, 0x38, 0x50, 0xa },
    { 0x0d, 0x08, (short)0xf000, 8, 0x98, 0x48, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 9, 0x98, 0x48, 0x50, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x98, 0x58, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 0xb, 0x98, 0x58, 0x50, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0xc, 0x98, 0x68, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 0xd, 0x98, 0x68, 0x50, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 0xe, 0x78, 0x78, 0x70, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 0xf, 0x88, 0x88, 0x60, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0x10, 0xa8, 0x98, 0x40, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0x11, 0x18, 0x28, 0x68, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0x12, 0x30, 0x18, 0x68, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180dba[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x50, 0, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x58, 0, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181378[] = {
    { 0x0c, 0xf4, 0, 0, 0xa8, 0x30, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x3a, 8, 0xc },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x78, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xd8, 0x3a, 8, 0xc },
    { 0x0c, 0xf4, 0, 4, 0xe0, 0x30, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawShopItemKind()
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
    int param[2] = { 0, 0xe0000066 };
    param[0] = itemID;
    if (status::UseItem::getItemType(itemID) <= 4) {
        param[1] = func_0201c364(status::UseItem::getItemType(itemID));
    }
    drawMenuPartsColored(g_parts_02180a72, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0xa0, 0x88, 0x20, -1);
}

MenuPartsEntry g_parts_0218063c[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x98, 0x54, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021805cc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 2, 0x70, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180700[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x50, 0x18, 0x18, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218032c[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x50, 0xaa, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021813cc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0c, 0xf0, 0, 4, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180770[] = {
    { 0x0d, 0x05, (short)0xf000, 0, 0x38, 0, 0xa0, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180738[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x48, 0x18, 0xe, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawShopBuyList(int flag)
{
    MenuPartsEntry partsA[] = {
        { 0x0d, 0x08, (short)0xf000, 0, 0xa, 2, 0x80, 0xc },
        { 0x0d, 0x08, (short)0xf000, 1, 0x9c, 2, 8, 0xc },
        { 0x0f, 0x0b, (short)0xf000, 2, 0, 0, 8, 0xc },
        { 0x0f, 0x0a, (short)0xf000, 3, 0xa8, 2, 0x38, 0xc },
        { 0x0d, 0x0b, (short)0xf000, 4, 0, 0, 8, 0xc },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    MenuPartsEntry partsB[] = {
        { 0x0d, 0x08, (short)0xf000, 0, 0xa, 2, 0x80, 0xc },
        { 0x0f, 0x0a, (short)0xf000, 1, 0xa8, 2, 0x38, 0xc },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    int param[5] = { 0 };
    for (int k = 0; k < 5; k++) {
        param[k] = 0;
    }
    int count = MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount();
    for (int i = 0; i < count; i++) {
        MenuPartsEntry* parts;
        if (flag == 0) {
            param[0] = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(i) + 0x40000000;
            param[1] = (int)"\xff\xfe\xa9\x24\0";
            param[2] = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemQuantity(i);
            param[3] = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPriceSum(i);
            param[4] = 0xe0000071;
            parts = partsA;
        } else {
            param[0] = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(i) + 0x40000000;
            param[1] = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPriceSum(i);
            parts = partsB;
        }
        drawMenuParts(parts, param, 0xc, i * 16 + 0xc + i * 8, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, -1);
}

// the members' item names, two columns: the parts chosen before the parameters are filled (DQV
// keeps the parts pointer in r1 at the join)
THUMB void drawCharaItemNames()
{
    setMenuDrawOffset(0, 0);
    MenuPartsEntry partsA[] = {
        { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x68, 0x10 },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    MenuPartsEntry partsB[] = {
        { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 8, 0x10 },
        { 0x0d, 0x08, (short)0xf000, 1, 8, 0, 0x68, 0x10 },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    int param[2] = { 0 };
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    int count;
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int partyCount = getPartyMemberCount(0);
    if (member == partyCount) {
        count = getSackItemCount();
        if (count > 12) {
            count = 12;
        }
    } else {
        count = getPartyMemberItemCount(member);
    }
    for (int i = 0; i < count; i++) {
        int x = (i % 2) * 0x70 + 0xc;
        int y = ((i / 2) << 4) + 0x58;
        MenuPartsEntry* parts;
        if (member == partyCount) {
            int item = getSackItem(i, 0);
            parts = partsA;
            param[0] = item + 0x40000000;
        } else {
            int item = getPartyMemberItem(member, i);
            if (isPartyMemberItemEquipped(member, i) == 1) {
                parts = partsB;
                param[0] = 0xe000003c;
                param[1] = item + 0x40000000;
            } else {
                parts = partsA;
                param[0] = item + 0x40000000;
            }
        }
        drawMenuParts(parts, param, x, y, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0x50, 0x100, 0x70, -1);
}

THUMB void drawShopGiveCompare(int itemID)
{
    MenuPartsEntry* parts = 0;
    int param[8] = { -1 };
    for (int k = 0; k < 8; k++) {
        param[k] = -1;
    }
    int value[5] = { -1 };
    for (int k = 0; k < 5; k++) {
        value[k] = -1;
    }
    int count = getPartyMemberCount(0);
    int item = unkfunc_dqv_ov019_0217c5ac()->index_;
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    if (itemID == 0) {
        itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(item);
    }
    param[0] = itemID + 0x40000000;
    param[1] = (int)"\xff\xfe\xaf\x24\0";
    if (member == count) {
        param[2] = 0x5000024e;
    } else {
        param[2] = getPartyMemberIndex(member) + 0x50000000;
    }
    if (status::UseItem::getItemType(itemID) <= 4 && member != count) {
        param[3] = getItemTypeName(itemID);
        switch (getShopEquipCompare(member, value, -1)) {
        case 0:
            parts = g_parts_021813cc;
            param[3] = value[1];
            param[4] = itemID;
            break;
        case 1:
            parts = g_parts_02181650;
            param[4] = value[1];
            param[5] = value[2];
            param[6] = value[3];
            param[7] = itemID;
            break;
        case 2:
            parts = g_parts_021815e0;
            param[4] = value[1];
            param[5] = value[2];
            param[6] = itemID;
            break;
        }
    } else {
        parts = g_parts_021813cc;
        if (member == count) {
            if (getSackItemTotal(itemID)) {
                param[3] = 0xe00000e3;
            } else {
                param[3] = 0xe00000e4;
            }
        } else if (partyMemberHasItem(member, itemID) == 1) {
            param[3] = 0xe00000e1;
        } else {
            param[3] = 0xe00000e2;
        }
        param[4] = itemID;
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0, 0x100, 0x48, 0x28);
}

MenuPartsEntry g_parts_0218071c[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0x60 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218118e[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0xd0, 0x78, 0x10, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0xe0, 0x78, 8, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xe8, 0x78, 0x10, 0xa },
    { 0x0c, 0xf4, 0, 3, 0xe0, 0x84, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawPartyIcons(int y, int flag)
{
    int param = 0;
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        int x = ((i % 5) << 5) + 0x10 + ((i % 5) << 3);
        int yy = (i / 5) * 0x28 + 0x48 - y;
        drawMemberFace(i, x, yy);
    }
    if (flag == 1) {
        setPartyMode(2);
        int n = 0;
        for (int i = 0; i < getPartyMemberCount(2); i++) {
            int x = ((n % 5) << 5) + 0xc + ((n % 5) << 3);
            if (isPartyMemberType(i, 0) == 1) {
                param = i + 1;
                drawMenuParts(g_parts_021806c8, &param, x, 0x50 - y, g_menuTextColors[getHpTextColorIndex(i)]);
                n++;
            }
        }
        setPartyMode(1);
    } else {
        for (int i = 0; i < getPartyMemberCount(2); i++) {
            int m = i % 5;
            param = i + 1;
            drawMenuParts(g_parts_021806c8, &param, (m << 5) + 0xc + (m << 3), 0x50 - y, g_menuTextColors[getHpTextColorIndex(i)]);
        }
    }
    if (y == 0) {
        drawMemberFace(-1, ((count % 5) << 5) + 0x10 + ((count % 5) << 3), (count / 5) * 0x28 + 0x48);
    }
    drawMenuFrame(0, 0x48 - y, 0xe0, 0x58, -1);
}

THUMB void drawSellPriceList()
{
    setMenuDrawOffset(0, 0);
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int param[5] = { 0 };
    for (int k = 0; k < 5; k++) {
        param[k] = 0;
    }
    if (member == getPartyMemberCount(0)) {
        int count = getSackItemCount();
        if (count > 12) {
            count = 12;
        }
        for (int i = 0; i < count; i++) {
            MenuPartsEntry* parts;
            if (getSellListRow(param, member, i) == 0) {
                parts = g_parts_02180b44;
            } else {
                parts = g_parts_02181420;
            }
            drawMenuParts(parts, param, 0, i * 14 + 0xc, g_menuTextColors[0]);
        }
    } else {
        int count = getPartyMemberItemCount(member);
        for (int i = 0; i < count; i++) {
            MenuPartsEntry* parts;
            if (getSellListRow(param, member, i) == 0) {
                parts = g_parts_02180b44;
            } else {
                parts = g_parts_02180e9a;
            }
            drawMenuParts(parts, param, 0, i * 14 + 0xc, g_menuTextColors[0]);
            if (isPartyMemberItemEquipped(member, i) == 1) {
                int mark = 0xe000003c;
                drawMenuParts(g_parts_02180578, &mark, 0, i * 14 + 0xc, g_menuTextColors[0]);
            }
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1);
}

THUMB void drawItemPage(int flag)
{
    int page = unkfunc_dqv_ov019_0217c5ac()->page_;
    int param[2] = { 0 };
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    int end = (page + 1) * 6;
    if (flag == 1) {
        int n = 0;
        int count = getSackItemCount();
        if (end > count) {
            end = count;
        }
        for (int i = page * 6; i < end; i++) {
            int item = getSackItem(i, 0);
            int x = (n % 2) * 0x78 + 0x14;
            int y = (n / 2) << 5;
            param[0] = item + 0x40000000;
            param[1] = item;
            drawMenuParts(g_parts_02180f0a, param, x, y + 4, g_menuTextColors[0]);
            if (getSackItemNumber(i) > 1) {
                int count = getSackItemNumber(i);
                if (count > 99) {
                    count = 99;
                }
                drawMenuParts(g_parts_02180700, &count, x, y + 4, g_menuTextColors[0]);
            }
            n++;
        }
    } else {
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        int n = 0;
        int count = getPartyMemberItemCount(member);
        if (end > count) {
            end = count;
        }
        for (int i = page * 6; i < end; i++) {
            int item = getPartyMemberItem(member, i);
            int x = (n % 2) * 0x78 + 0x14;
            int y = (n / 2) << 5;
            param[0] = item + 0x40000000;
            param[1] = item;
            drawMenuParts(g_parts_02180f0a, param, x, y + 4, g_menuTextColors[0]);
            if (isPartyMemberItemEquipped(member, i) == 1) {
                int mark = 0xe000003c;
                drawMenuParts(g_parts_02180738, &mark, x, y + 4, g_menuTextColors[0]);
            }
            n++;
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xa0, 0x70);
}

THUMB void drawSellPrice(int flag)
{
    int param[4] = { 0 };
    for (int k = 0; k < 4; k++) {
        param[k] = 0;
    }
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int start;
    int item;
    item = state->index_;
    start = state->page_ * 6;
    MenuPartsEntry* parts;
    if (flag == 1) {
        int itemID = getSackItem(item + start, 0);
        if (status::UseItem::getSellType(itemID) == 1) {
            param[0] = 0xe0000231;
            parts = g_parts_021807c4;
        } else {
            parts = g_parts_02181148;
            param[0] = status::UseItem::getBuyPrice(itemID);
            param[1] = 0xe0000071;
            param[2] = (int)"\xff\xfe\xa9\x24\0";
            param[3] = getSackItemNumber(item + start);
            if (param[3] > 99) {
                param[3] = 99;
            }
        }
    } else {
        int itemID = getPartyMemberItem(unkfunc_dqv_ov019_0217c5ac()->member_, item + start);
        if (status::UseItem::getSellType(itemID) == 1) {
            param[0] = 0xe0000231;
            parts = g_parts_021807c4;
        } else {
            parts = g_parts_02180b6e;
            param[0] = status::UseItem::getBuyPrice(itemID);
            param[1] = 0xe0000071;
        }
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[0]);
}

// DQV: the page number of a member's items or the bag's (DQIV: unkfunc_0201e234)
THUMB void drawItemPageNumber(int flag)
{
    MenuPartsEntry* parts = g_parts_02181474;
    int param[5] = { 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xc, 0xd };
    param[0] = unkfunc_dqv_ov019_0217c5ac()->page_ + 1;
    param[2] = (getSackItemCount() - 1) / 6 + 1;
    if (flag == 1) {
        if (getSackItemCount() <= 6) {
            return;
        }
    } else {
        int count = getPartyMemberItemCount(unkfunc_dqv_ov019_0217c5ac()->member_);
        if (count <= 6) {
            return;
        }
        param[0] = unkfunc_dqv_ov019_0217c5ac()->page_ + 1;
        param[2] = count / 6 + 1;
        if (count == 12) {
            param[2] = 2;
        }
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[0]);
}

MenuPartsEntry g_parts_02181474[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0xcc, 0x78, 0x10, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0xdc, 0x78, 8, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xe4, 0x78, 0x10, 0xa },
    { 0x0c, 0xf4, 0, 3, 0xc0, 0x84, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 4, 0xe0, 0x84, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180f0a[] = {
    { 0x14, 0xc0, 0, -1, 0, 8, 0x68, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 0, 4, 8, 0x40, 0x18 },
    { 0x0c, 0xf0, 0, 1, 0x48, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180f7a[] = {
    { 0x0d, 0x08, (short)0xf100, 0, 0xc, 8, 0x38, 0xa },
    { 0x0f, 0x0a, (short)0xf100, 1, 8, 0x14, 0x3c, 0xa },
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x50, 0x28 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180b98[] = {
    { 0x0f, 0x08, (short)0xf000, 1, 0x10, 0xa, 0x60, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x60, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180620[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x3e, 0x80, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218157e[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa, 0, 0xa, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x18, 0, 0x20, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 2, 0, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x48, 0, 0xa, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 5, 0x48, 0, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181768[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x40, 0x80, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x48, 0x80, 0x70, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x8d, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x40, 0x8d, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x48, 0x8d, 0x70, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 6, 8, 0x9b, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x40, 0x9b, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x48, 0x9b, 0x70, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 8, 0xa8, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x40, 0xa8, 8, 0x10 },
    { 0x0f, 0x08, (short)0xf000, 0xb, 0x48, 0xa8, 0x70, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xc, 0, 0, 8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021807c4[] = {
    { 0x0d, 0x0a, (short)0xf000, 0, 8, 0x80, 0x48, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021819d0[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0xe, 0xf0, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x38, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x68, 0x38, 8, 0x10 },
    { 0x0f, 0x08, (short)0xf000, 3, 0x78, 0x38, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x1c, 0x50, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x68, 0x50, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 6, 0x1c, 0x60, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x68, 0x60, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x1c, 0x70, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x68, 0x70, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x1c, 0x88, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xb, 0x38, 0x88, 8, 0x10 },
    { 0x19, 0x08, (short)0xf000, 0xc, 0x40, 0x88, 0xb8, 0x40 },
    { 0x0c, 0xf0, 0, 0xd, 0xa8, 0x28, 0x20, 0x20 },
    { 0x14, 0xc0, 0, -1, 0xac, 0x38, 0x20, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021805b0[] = {
    { 0x0f, 0x09, (short)0xf000, 0, 0x58, 0x54, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021805e8[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0, 0xc, 0xf0, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawItemDetail(int item, int flag)
{
    MenuPartsEntry* parts = g_parts_021807fc;
    setMenuDrawOffset(0, 0);
    int param[5] = { -1 };
    for (int k = 0; k < 5; k++) {
        param[k] = -1;
    }
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int start;
    int index;
    index = state->index_;
    start = state->page_ * 6;
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int mode = getPartyAccessMode();
    int count = getPartyMemberCount(0);
    setPartyAccessMode(mode);
    if (item == -1) {
        if (member == count) {
            item = getSackItem(index + start, 0);
        } else {
            int chara = unkfunc_dqv_ov019_0217c5ac()->member_;
            int value[4] = { -1 };
            for (int k = 0; k < 4; k++) {
                value[k] = -1;
            }
            item = getPartyMemberItem(chara, index + start);
            switch (getShopEquipCompare(chara, value, item)) {
            case 0:
                param[2] = value[1];
                parts = g_parts_02180fb2;
                break;
            case 1:
                param[2] = value[1];
                parts = g_parts_021814c8;
                param[3] = value[2];
                param[4] = value[3];
                break;
            case 2:
                param[2] = value[1];
                parts = g_parts_02180fea;
                param[3] = value[2];
                break;
            }
        }
    }
    if (status::UseItem::getItemType(item) <= 4) {
        param[0] = func_0201c364(status::UseItem::getItemType(item));
        param[1] = getItemEffectName(item);
    } else {
        parts = g_parts_021807fc;
        param[0] = getItemTypeName(item);
        param[1] = getItemEffectName(item);
    }
    if (flag == 1) {
        drawMenuParts(parts, param, 0, 0x28, g_menuTextColors[0]);
        drawMenuFrame(0, 0x78, 0x100, 0x48, 0x90);
        return;
    }
    int message = status::UseItem::getMenuMessage(item) + 0x20000000;
    drawMenuPartsColored(parts, param, g_menuTextColors[0]);
    drawMenuPartsColored(g_parts_021804ec, &message, g_menuTextColors[0]);
    drawMenuFrame(0, 0x50, 0x100, 0x70, 0x68);
    drawMenuFrameLine(0, 0x90, 0x100);
}

MenuPartsEntry g_parts_0218039c[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x90, 0xaa, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180310[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0x1a, 0x54, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180bc2[] = {
    { 0x0f, 0x0a, (short)0xf100, 0, 0x18, 0, 0x18, 0xa },
    { 0x0f, 0x0a, (short)0xf100, 1, 0x66, 0, 0x18, 0xa },
    { 0x0f, 0x0a, (short)0xf100, 2, 0x98, 0, 0x40, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180850[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x98, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xa0, 0, 0x58, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180fea[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x58, 0xa0, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x70, 0xa0, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x28, 0x80, 8, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x30, 0x80, 0x1c, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218087a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x88, 8, 0x40, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc0, 8, 0x38, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180348[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0xc, 0x90, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawSellQuantity(int quantity)
{
    int param[2] = { (int)"\xff\xfe\xa9\x24\0", quantity };
    drawMenuPartsColored(g_parts_02180826, param, g_menuTextColors[0]);
    drawMenuFrame(0x98, 0x50, 0x68, 0x28, -1);
}

MenuPartsEntry g_parts_0218182c[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0xe, 0xf0, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x20, 0x38, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x68, 0x38, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x20, 0x50, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x68, 0x50, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x20, 0x60, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 6, 0x68, 0x60, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x20, 0x70, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x68, 0x70, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x20, 0x90, 0x48, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x38, 0x90, 8, 0x10 },
    { 0x19, 0x08, (short)0xf000, 0xb, 0x40, 0x90, 0xb8, 0x40 },
    { 0x0c, 0xf0, 0, 0xc, 0xa8, 0x28, 0x20, 0x20 },
    { 0x14, 0xc0, 0, -1, 0xac, 0x38, 0x20, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021811d4[] = {
    { 0x0c, 0xf4, 0, 0, 0x50, 0x98, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x64, 0xa4, 0x10, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x78, 0xa4, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x7e, 0xa4, 0x10, 0x10 },
    { 0x0c, 0xf4, 0, 4, 0x88, 0x98, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181228[] = {
    { 0x0c, 0xf4, 0, 0, 0xb0, 0, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xca, 0xe, 8, 0xc },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x78, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xda, 0xe, 8, 0xc },
    { 0x0c, 0xf4, 0, 4, 0xe0, 0, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021806c8[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181030[] = {
    { 0x14, 0xc0, 0, -1, 0x70, 0x90, 0x20, 0x10 },
    { 0x14, 0xc0, 0, -1, 0x70, 0xa8, 0x20, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 0, 0x70, 0x92, 0x20, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 1, 0x70, 0xaa, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the poker's pay table (the hand won lit)
THUMB void drawPokerPayTable()
{
    setMenuDrawOffset(0, 0);
    int pay[10] = { 1, 1, 2, 4, 5, 10, 20, 50, 100, 500 };
    int message[10] = { 0xe000036a, 0xe0000369, 0xe0000368, 0xe0000367, 0xe0000366,
                        0xe0000365, 0xe0000364, 0xe0000363, 0xe0000362, 0xe0000361 };
    int param[2] = { 2, 0 };
    int hand = PokerManager::getSingleton()->winningCombination_ - 2;
    int bet = PokerManager::getSingleton()->betCoin_;
    if (bet == 0) {
        bet = 1;
    }
    for (int i = 9; i >= 0; i--) {
        param[0] = message[i];
        param[1] = bet * pay[i];
        if (i == hand) {
            drawMenuParts(g_parts_02180850, param, 0, 0xa4 - i * 16, g_menuTextColors[5]);
        } else {
            drawMenuParts(g_parts_02180850, param, 0, 0xa4 - i * 16, g_menuTextColors[0]);
        }
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, -1);
}

MenuPartsEntry g_parts_021806e4[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0x3a, 0xf0, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawPokerCoins(int coin, int getCoin, int flag, int type)
{
    int param[2] = { (int)0xe0000140, coin };
    int mode = 0;
    drawMenuPartsColored(g_parts_0218087a, param, g_menuTextColors[0]);
    param[1] = getCoin;
    if (flag == 1) {
        param[0] = 0xe0000355;
        mode = 5;
    } else {
        param[0] = 0xe0000354;
    }
    drawMenuPartsColored(type == 1 ? g_parts_02180380 : g_parts_021808a4, param, g_menuTextColors[mode]);
    drawMenuFrame(0x80, 0, 0x80, 0x30, -1);
}

MenuPartsEntry g_parts_021808f8[] = {
    { 0x14, 0xc0, 0, -1, 0, 4, 0x21, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 0, 0, 6, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218127c[] = {
    { 0x0c, 0xf4, 0, 0, 0xa8, 0x30, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x3a, 8, 0xc },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x78, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xd8, 0x3a, 8, 0xc },
    { 0x0c, 0xf4, 0, 4, 0xe0, 0x30, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218040c[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0x78, 0xf0, 0x1c },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawHighLowCommands(int win)
{
    int command[2] = { -1 };
    for (int k = 0; k < 2; k++) {
        command[k] = -1;
    }
    menu::MenuDataCommon::getHighAndLowCommand(command, win);
    drawMenuPartsColored(g_parts_02181030, command, g_menuTextColors[0]);
}

MenuPartsEntry g_parts_021810bc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x30, 0, 0x20, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x50, 0, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x58, 0, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021803f0[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x50, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180444[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x78, 8, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180976[] = {
    { 0x14, 0xc0, 0, -1, 0, 0x10, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021812d0[] = {
    { 0x0c, 0xf4, 0, 0, 4, 0, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 1, 0x4c, 0, 0x18, 0x18 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x20, 8, 0xa, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 3, 0x30, 8, 0xa, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x40, 8, 0xa, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021804b4[] = {
    { 0x0d, 0x09, (short)0xf100, 0, 0x29, 0xaa, 0x50, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021804d0[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x68, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the poker's bet buttons (lit where flags says so)
// DQV: the buttons' x positions are a const table defined at the end of the file
struct BetX { int v[5]; };
extern const BetX s_betX;

THUMB void drawPokerBetButtons(int* flags)
{
    BetX x = s_betX;
    int param = 0;
    for (int i = 0; i < 5; i++) {
        param = 0xe000035c;
        if (flags[i] == 1) {
            param = 0xe000035d;
        }
        drawMenuParts(g_parts_021808ce, &param, x.v[i] + 0xb, 0x7a, g_menuTextColors[0]);
    }
    param = 0xe000035e;
    drawMenuParts(g_parts_021808f8, &param, 0x6f, 0x8c, g_menuTextColors[0]);
}

// not in DQV (never called, its linker removed it): it stands for the code that used the parts lists
// DQV's file still has in its data but no live code uses (dropped by -dead, the lists stay)
THUMB void unkfunc_unused_14(int index, int x, int y)
{
    int param[1];
    param[0] = index;
    drawMenuParts(g_parts_0218078c, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_02180a9c, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_02180b1a, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_02180c32, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_02180c6a, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_0218118e, param, x, y, g_menuTextColors[0]);
    drawMenuParts(g_parts_02181324, param, x, y, g_menuTextColors[0]);
}

// the monster book's page of sixteen entries (the encounter check takes an
// unsigned index: its page offset is an unsigned shift, a second expression to
// mwcc, kept on the stack as DQV has it; the count is computed before top)
THUMB void drawMonsterBookPage()
{
    int param[2] = { -1 };
    for (int k = 0; k < 2; k++) {
        param[k] = -1;
    }
    int page = unkfunc_dqv_ov019_0217c5ac()->page_;
    int count = 0xca - (page << 4);
    int top = page << 4;
    count = dss::clamp<int>(1, count, 0x10);
    for (int i = 0; i < count; i++) {
        if (status::g_BattleResult.isEncount(i + ((unsigned int)page << 4)) == 1) {
            param[0] = status::g_BattleResult.getMonsterNo(top + i) + 0x60000000;
        } else {
            param[0] = 0xe0000321;
        }
        drawMenuParts(g_parts_02180498, param, (i % 2) * 0x70 + 0x20, (i / 2) * 12 + (i / 2) * 4 + 0xd, g_menuTextColors[4]);
    }
    param[0] = page + 1;
    param[1] = 0xe0000320;
    if (status::g_Game.language == Japanese) {
        drawMenuPartsColored(g_parts_02180922, param, g_menuTextColors[4]);
    } else {
        drawMenuPartsColored(g_parts_0218094c, param, g_menuTextColors[4]);
    }
}

THUMB void drawMonsterBookDetail(int monster)
{
    int count = status::g_BattleResult.result_[monster].monsterCount_;
    int item = status::g_BattleResult.getItemIndex(monster);
    int kind = status::g_BattleResult.getBookUnk02(monster);
    int level = status::g_BattleResult.result_[monster].level_;
    int kindName[4] = { 0xe0000325, 0xe0000326, 0xe0000327, 0xe0000328 };
    int param[19] = { 0, 0, 0xe000032d, 0, 0xe000032e, 0, 0xe000032f, 0, 0xe0000330, 0, 0xe0000331, 0,
                      0xe0000332, 0, 0xe0000321, 0xe0000334, 0xe0000118, 0, (int)"\xff\xfe\xa8\x24\0" };
    param[0] = monster + 1;
    param[1] = status::g_BattleResult.getMonsterNo(monster) + 0x60000000;
    param[3] = count;
    param[5] = status::g_BattleResult.getMaxExp(monster);
    param[7] = status::g_BattleResult.getExpTotal(monster);
    param[9] = status::g_BattleResult.getMaxGold(monster);
    param[11] = status::g_BattleResult.getGoldTotal(monster);
    param[13] = status::g_BattleResult.result_[monster].itemCount_;
    param[17] = kindName[kind];
    if (item == 0) {
        param[14] = (int)"NASHI";
    } else if (item != -1) {
        param[14] = item + 0x40000000;
    }
    drawMenuPartsColored(g_parts_02181b9e, param, g_menuTextColors[4]);
    if (level == 0) {
        level = (int)"@\x81\x5c";
        drawMenuPartsColored(g_parts_02180428, &level, g_menuTextColors[4]);
    } else {
        drawMenuPartsColored(g_parts_02180674, &level, g_menuTextColors[4]);
    }
}

MenuPartsEntry g_parts_021804ec[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0x98, 0xf0, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180508[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x54, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180498[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x10, 0x58, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021809ca[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawChurchCommands()
{
    int command[6];
    int count = unkfunc_dqv_ov019_0217c5ac()->churchCommandNum_;
    bool extra = false;
    if (count != 6) {
        extra = true;
    }
    menu::MenuDataCommon::getChurchCommand(command, extra);
    for (int i = 0; i < count; i++) {
        drawMenuParts(g_parts_021803f0, &command[i], (i % 2) * 0x60 + 0x44, (i / 2) * 0x18 + 0xc, g_menuTextColors[0]);
    }
    drawMenuFrame(0x30, 0, 0xd0, 0x58, -1);
}

THUMB void drawBankDigits(int money, int flag)
{
    int div = 100000;
    int y = 0;
    int param = 0;
    if (flag == 1) {
        y = 0x50;
    }
    for (int i = 0; i < 6; i++) {
        param = money / div;
        if (flag == 0 && i == 0) {
            money %= div;
            div /= 10;
        } else {
            drawMenuParts(g_parts_02180460, &param, i * 10 + 5, y, g_menuTextColors[0]);
            money %= div;
            div /= 10;
        }
    }
    drawMenuFrame(0xa8, y, 0x58, 0x20, -1);
}

THUMB void drawActiveCharaHp(int flag)
{
    int param[2] = { 0 };
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    if (member == -2 || member == getPartyMemberCount(0)) {
        if (member == -2) {
            param[0] = 0x5000024d;
        } else {
            param[0] = 0x5000024e;
        }
        drawMenuFrame(0x48, 0xa0, 0x40, 0x20, -1);
        drawMenuPartsColored(g_parts_0218032c, param, g_menuTextColors[0]);
        return;
    }
    int hp = getMemberStat(member, 7, 0);
    int hpMax = getMemberStat(member, 8, 0);
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[1] = hp * 100 / hpMax;
    if (param[1] <= 0 && hp > 0) {
        param[1] = 1;
    }
    MenuPartsEntry* parts;
    if (flag == 1) {
        parts = g_parts_02180cda;
        drawMenuFrame(0, 0, 0x40, 0x20, -1);
    } else {
        parts = g_parts_02180ca2;
        drawMenuFrame(0x48, 0xa0, 0x40, 0x20, -1);
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[getHpTextColorIndex(member)]);
}

// DQV: a command and the member it is for (the church's and the bank's confirmation)
THUMB void drawCommandForMember(int command, int monster)
{
    int param[2] = { 0 };
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    if (command == 10) {
        param[0] = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(2, 6);
    } else if (command < 6) {
        param[0] = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(2, command);
    } else {
        param[0] = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(3, command - 6);
    }
    drawMenuPartsPlain(g_parts_021804b4, param);
    drawMenuFrame(0x18, 0xa0, 0x70, 0x20, -1);
    drawCommandCursor(0x18, 0xb0);
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    int color = 0;
    MenuPartsEntry* parts;
    if (member == -1) {
        param[0] = 0x5000024e;
        parts = g_parts_0218039c;
    } else {
        parts = g_parts_02180d12;
        if (member == 999) {
            param[0] = getMemberStoreBase(monster) + 0x50000000;
            param[1] = 100;
        } else {
            int hp = getMemberStat(member, 7, 0);
            int hpMax = getMemberStat(member, 8, 0);
            param[0] = getPartyMemberIndex(member) + 0x50000000;
            param[1] = hp * 100 / hpMax;
            if (param[1] <= 0 && hp > 0) {
                param[1] = 1;
            }
            color = getHpTextColorIndex(member);
        }
    }
    drawMenuFrame(0x88, 0xa0, 0x40, 0x20, -1);
    drawMenuPartsColored(parts, param, g_menuTextColors[color]);
}

// DQIV's drawCommandCursor
THUMB void drawCommandCursor(int x, int y)
{
    drawMenuPartsAt(g_parts_0218055c, 0, x, y);
}

// DQV: a member's icon in the name entry's window (-1: the default icon)
THUMB void drawNameEntryMemberIcon(int member, int y)
{
    int icon = 0x5d;
    if (member != -1) {
        icon = func_0201cce4(member);
    }
    drawMenuPartsAt(g_parts_02180976, &icon, 0xc, y);
    drawMenuFrame(0, y, 0x38, 0x30, -1);
}

// DQV: an envoy's icon in the name entry's window
THUMB void drawNameEntryEnvoyIcon(int icon, int y)
{
    int param = icon;
    drawMenuPartsAt(g_parts_021809a0, &param, 0xc, y);
    drawMenuFrame(0, y, 0x38, 0x30, -1);
}

// DQV: a member's name and HP in percent
THUMB void drawNameAndHpPercent(int member, int x, int y)
{
    setPartyMode(1);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int hpMax;
    int index = info->haveStatus_.playerIndex_;
    hpMax = info->getHpMax();
    int param[2] = { 0 };
    for (int k = 0; k < 2; k++) {
        param[k] = 0;
    }
    param[0] = index + 0x50000000;
    param[1] = info->getHp() * 100 / hpMax;
    if (param[1] <= 0 && info->getHp() > 0) {
        param[1] = 1;
    }
    if (info->getHp() > hpMax / 4 - 1 && param[1] < 26) {
        param[1] = 26;
    }
    drawMenuParts(g_parts_02181076, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
}

// DQV: a member's icon
THUMB void drawMenuMemberIcon(int icon, int x, int y)
{
    drawMenuPartsAt(g_parts_021809ca, &icon, x, y);
}

// DQV: a member's number and condition marks (death or poison, a spell or a cursed item)
THUMB void drawNumberAndConditionMarks(int member, int x, int y)
{
    setPartyMode(1);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int param[3] = { 0, (int)" ", (int)" " };
    int curse = 0;
    param[0] = member + 1;
    int count = info->haveItem_.getMaxCount();
    for (int i = 0; i < count; i++) {
        if (info->haveItem_.isEquipment(i) == 1 && status::UseItem::isCurse(info->haveItem_.getItem(i))) {
            curse = 1;
        }
    }
    if (info->isDeath()) {
        param[1] = 0xe0000037;
    } else {
        if (info->statusChange_.isEnable(status::StatusChange::StatusPoison) ||
            info->statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            param[1] = 0xe0000038;
        }
        if (info->isSpell() || curse) {
            param[2] = 0xe0000039;
        }
    }
    drawMenuParts(g_parts_02180d4a, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
}

MenuPartsEntry g_parts_02180658[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x10, 0x60, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: a member's status (level, HP and MP, attack and defence)
THUMB void drawMemberStats(int member, int x, int y)
{
    setPartyMode(1);
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int color = getHpTextColorIndex(member);
    drawMenuPartsAt(g_parts_021809f4, 0, x, y);
    int level[2] = { (int)"\xff\xfe\xa8\x24\0", 0 };
    static MenuPartsEntry s_parts_021816ce[] = {
        { 0x0d, 0x09, (short)0xf000, 0, 8, 0xa, 0x30, 0xa },
        { 0x0d, 0x08, (short)0xf000, 1, 0x38, 0xa, 0x28, 0xa },
        { 0x0d, 0x08, (short)0xf000, 2, 0xc, 0x24, 0x18, 0xa },
        { 0x0f, 0x0a, (short)0xf000, 3, 0x1c, 0x24, 0x20, 0xa },
        { 0x0d, 0x08, (short)0xf000, 8, 0x3c, 0x24, 0xa, 0xa },
        { 0x0f, 0x0a, (short)0xf000, 4, 0x3c, 0x24, 0x20, 0xa },
        { 0x0d, 0x08, (short)0xf000, 5, 0xc, 0x34, 0x18, 0xa },
        { 0x0f, 0x0a, (short)0xf000, 6, 0x1c, 0x34, 0x20, 0xa },
        { 0x0d, 0x08, (short)0xf000, 8, 0x3c, 0x34, 0xa, 0xa },
        { 0x0f, 0x0a, (short)0xf000, 7, 0x3c, 0x34, 0x20, 0xa },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    level[1] = info->haveStatus_.level_;
    int status[9] = { 0, 0xe0000016, 0xe0000014, 0, 0, 0xe0000015, 0, 0, (int)"\xff\xfe\xa7\x24\0" };
    status[0] = info->haveStatus_.playerIndex_ + 0x50000000;
    status[3] = info->getHp();
    status[4] = info->getHpMax();
    status[6] = info->getMp();
    status[7] = info->getMpMax();
    int power[5] = { 0xe0000019, 0, 0xe000001a, 0, (int)"\xff\xfe\xa8\x24\0" };
    power[1] = info->getAttack(0);
    power[3] = info->getDefence(0);
    drawMenuParts(g_parts_02180a48, level, x, y, g_menuTextColors[color]);
    drawMenuParts(s_parts_021816ce, status, x, y, g_menuTextColors[color]);
    drawMenuParts(g_parts_0218151c, power, x, y, g_menuTextColors[color]);
}

MenuPartsEntry g_parts_021806ac[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa2, 4, 0x58, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: a slime race pair (the two slimes, the odds as a decimal, the coins on it)
THUMB void drawSlimeRacePair(int first, int second, int odds, int coins, int x, int y, int lit)
{
    int param[6] = { (int)"@\x81\x5c", 0, (int)"@\x81\x44", 0, (int)"\xff\xfe\xa9\x24\0", 0 };
    param[1] = odds / 10;
    param[3] = odds % 10;
    param[5] = coins;
    if (lit) {
        drawMenuParts(g_parts_0218157e, param, x, y, 0xb);
    } else {
        drawMenuParts(g_parts_0218157e, param, x, y, g_menuTextColors[0]);
    }
    drawSlimeRaceNumber(first, x, y, lit);
    drawSlimeRaceNumber(second, x + 0x16, y, lit);
}

MenuPartsEntry g_parts_02180af0[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x7c, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x40, 0x7c, 0x48, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180b1a[] = {
    { 0x14, 0xc0, 0, -1, 0, 0xc, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180e2a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x48, 0, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x6a, 0, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x74, 0, 0x78, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021803b8[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0x78, 0x38, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180e62[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x48, 0x1c, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x6a, 0x1c, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x74, 0x1c, 0x78, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180ed2[] = {
    { 0x0d, 0x0a, (short)0xf000, 0, 8, 0xa, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x28, 0xa, 0x18, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180754[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0x50 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180b6e[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x14, 0x80, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x28, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218078c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x20, 0, 0xe, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: a slime race number in its colour
THUMB void drawSlimeRaceNumber(int slime, int x, int y, int lit)
{
    if (lit) {
        drawMenuParts(g_parts_0218047c, &slime, x, y, 0xb);
        return;
    }
    switch (slime) {
    case 1:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 5);
        return;
    case 2:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 6);
        return;
    case 3:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 7);
        return;
    case 4:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 8);
        return;
    case 5:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 9);
        return;
    case 6:
        drawMenuParts(g_parts_0218047c, &slime, x, y, 10);
        return;
    }
}

// DQV: the slime race's pairs, in columns (the pair that came in lit)
THUMB void drawSlimeRacePairs(int mode, int x, int y, int flag)
{
    MenuPartsEntry* frame = g_parts_02180754;
    if (mode == 6) {
        frame = g_parts_0218071c;
    }
    drawMenuParts(frame, 0, x, y, 1);
    int n = 0;
    int lastY = 0;
    int dx = 0x10;
    int dy = 8;
    int rows = 6;
    int count = 5;
    if (mode == 6) {
        rows = 8;
        count = 6;
    }
    for (int i = 1; i < count; i++) {
        for (int j = i + 1; j <= count; j++) {
            int lit;
            if (n == data_020f2f24.pairIndex_ && data_020f2f24.won_ != 0xff) {
                lit = 1;
            } else {
                lit = 0;
            }
            drawSlimeRacePair(i, j, data_020f2f24.entry_[n].unk_00, data_020f2f24.entry_[n].count_, dx + x, dy + y, lit);
            n++;
            dy += 10;
            if (n == rows) {
                lastY = dy;
                lastY -= 10;
                dy = 8;
                dx += 0x78;
            }
        }
    }
    if (flag) {
        int param = 0xe0000384;
        drawMenuParts(g_parts_021807a8, &param, dx + x, lastY + y, 1);
    }
}

// DQV: a value in a box (the slime race's bet)
THUMB void drawValueBox(int value, int x, int y)
{
    int param[2] = { (int)0xe0000352, 0 };
    param[1] = value;
    drawMenuParts(g_parts_02180f7a, param, x, y, 1);
}

// DQV: a number, an item and a count
THUMB void unkfunc_dqv_ov019_0217a9f8(int number, int item, int count, int x, int y)
{
    int param[3] = { number, count, item };
    drawMenuParts(g_parts_02180bc2, param, x, y, 1);
}

THUMB void drawTagModeRootMenu()
{
    drawMenuPartsColored(g_parts_021802f4, 0, g_menuTextColors[0]);
    for (int i = 0; i < 5; i++) {
        int param = menu::MenuDataCommon::getSuretigaiRootMenu(i);
        drawMenuParts(g_parts_021805cc, &param, 0, i * 16 + 0xc + i * 4, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0, 0x90, 0x78, -1);
}

THUMB void drawTagModeIconGrid(int page, int value)
{
    int count = 12;
    if (page == 5) {
        count = 4;
    }
    for (int i = 0; i < count; i++) {
        int index = page * 12 + i;
        int param = SurechigaiData::getModel(index + 1);
        int x = (i % 6) * 0x28 + 0xc;
        int y = (i / 6) * 0x28 + 0x20;
        if (data_020f0ed8.unk_14b8[index] == 1) {
            drawMenuParts(g_parts_02180540, &param, x, y, g_menuTextColors[0]);
        }
        drawMenuParts(g_parts_021803d4, 0, x, y, g_menuTextColors[0]);
    }
    int message = 0xe00003c0;
    drawMenuPartsColored(g_parts_02180348, &message, g_menuTextColors[0]);
    int param[5] = { 0xc, 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xd };
    param[1] = page + 1;
    param[3] = value;
    drawMenuPartsColored(g_parts_02181228, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0, 0x100, 0x78, 0x20);
}

MenuPartsEntry g_parts_02180524[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x50, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021802f4[] = {
    { 0x15, 0xb6, 0, 0, 0x80, 0x12, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180578[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 0, 8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180bfa[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 0x10, 0x36, 0x80, 0x10 },
    { 0x0e, 0x08, (short)0xf000, 1, 0x40, 0x14, 0x38, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 2, 0x78, 0x14, 0x10, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181650[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 4, 0xa8, 0x32, 0x1c, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 5, 0xc8, 0x32, 0xc, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0xb0, 0x32, 0x44, 0x10 },
    { 0x0c, 0xf0, 0, 7, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021808a4[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x88, 0x1a, 0x38, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc0, 0x1a, 0x38, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180ca2[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x50, 0xa6, 0x30, 8 },
    { 0x07, 0x00, (short)0xf000, 0x11, 0x50, 0xa0, 0x30, 8 },
    { 0x11, 0x00, 0, 1, 0x48, 0xb0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180380[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x88, 0x1a, 0x38, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180cda[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 6, 0x30, 8 },
    { 0x07, 0x00, (short)0xf000, 0x11, 8, 0, 0x30, 8 },
    { 0x11, 0x00, 0, 1, 0, 0x10, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021808ce[] = {
    { 0x14, 0xc0, 0, -1, 4, 0, 0x21, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 0, 0, 2, 0x29, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021803d4[] = {
    { 0x14, 0xc0, 0, -1, 0, 0x10, 0x20, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180922[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x64, 0x9e, 0x10, 0xc },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x28, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021815e0[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 4, 0xc8, 0x32, 0xc, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 5, 0xb0, 0x32, 0x44, 0x10 },
    { 0x0c, 0xf0, 0, 6, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218094c[] = {
    { 0x0d, 0x0a, (short)0xf000, 1, 0x58, 0x9e, 0x28, 0xc },
    { 0x0f, 0x0b, (short)0xf000, 0, 4, 0, 0x10, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021818fe[] = {
    { 0x0c, 0xf0, 0, 0, 0x58, 8, 0x20, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x28, 0x30, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x48, 0x30, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x54, 0x30, 0x68, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x28, 0x40, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x48, 0x40, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 6, 0x54, 0x40, 0x68, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x28, 0x50, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x48, 0x50, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x54, 0x50, 0x68, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x28, 0x60, 0x2c, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xb, 0x48, 0x60, 8, 0x10 },
    { 0x0f, 0x08, (short)0xf000, 0xc, 0x54, 0x60, 0x40, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xd, 0, 0, 8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180d12[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x90, 0xa6, 0x30, 8 },
    { 0x07, 0x00, (short)0xf000, 0x11, 0x90, 0xa0, 0x30, 8 },
    { 0x11, 0x00, 0, 1, 0x88, 0xb0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawTagModeTenantList(int page, int pageMax, int flag)
{
    int index = page << 3;
    int count = data_020f0ed8.unkfunc_dqv_020424b4() - index;
    count = dss::clamp<int>(0, count, 8);
    for (int i = 0; i < count; i++) {
        int param = (int)data_020f0ed8.getEnvoy(i + (page << 3))->name_;
        drawMenuParts(g_parts_021804d0, &param, 0x78 * (i % 2) + 0x10, 0x18 * (i / 2) + 0x5c, g_menuTextColors[0]);
    }
    int message[3] = { 0xe00003b8, 0xe00003bb, (int)"\xff\xfe\xac\x24\0" };
    if (flag == 1) {
        message[0] = 0xe00003b9;
    }
    drawMenuPartsColored(g_parts_02180bfa, message, g_menuTextColors[0]);
    if (data_020f0ed8.unkfunc_dqv_020424b4() > 8) {
        int param[5] = { 0xc, 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xd };
        param[1] = page + 1;
        param[3] = pageMax;
        drawMenuPartsColored(g_parts_0218127c, param, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0x30, 0x100, 0x90, 0x50);
    drawMenuFrame(0x38, 0x10, 0x58, 0x20, -1);
}

MenuPartsEntry g_parts_021809a0[] = {
    { 0x14, 0xc0, 0, -1, 0, 0x10, 0x20, 0x18 },
    { 0x0c, 0xf0, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180540[] = {
    { 0x0c, 0xf0, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_0218055c[] = {
    { 0x15, 0xb5, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawTagModeTenantDetail(int index, int mode)
{
    if (mode == 0 && data_020f0ed8.unkfunc_dqv_020424b4() == 0) {
        return;
    }
    setMenuDrawOffset(0, 0);
    DqvNameRecord* record;
    if (mode == 1) {
        record = &data_020f0ed8.myEnvoy_;
    } else {
        record = &data_020f0ed8.envoy_[index];
    }
    int param[13] = { 0xe00003c5, (int)"\xff\xfe\xa8\x24\0", 0, 0xe00003c6, (int)"\xff\xfe\xa8\x24\0", 0,
                      0xe00003c7, (int)"\xff\xfe\xa8\x24\0", 0, 0xe00003c8, (int)"\xff\xfe\xa8\x24\0", 0, 0xe0000071 };
    param[2] = (int)record->name_;
    param[5] = record->unk_0d + 0xc0000320;
    param[8] = (int)record->heroName_;
    param[11] = record->unk_08;
    drawMenuPartsColored(g_parts_02181768, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0x70, 0xc0, 0x50, -1);
}

// DQV: an envoy's card (its object, name, title, hero and level)
THUMB void drawEnvoyCard(int index, int mode, int flag)
{
    int x = 0;
    if (flag == 1) {
        x = 0x18;
    }
    DqvNameRecord* record;
    if (mode == 1) {
        record = &data_020f0ed8.myEnvoy_;
    } else {
        record = &data_020f0ed8.envoy_[index];
    }
    int param[14] = { 0, 0xe00003c5, (int)"\xff\xfe\xa8\x24\0", 0, 0xe00003c6, (int)"\xff\xfe\xa8\x24\0", 0,
                      0xe00003c7, (int)"\xff\xfe\xa8\x24\0", 0, 0xe00003c8, (int)"\xff\xfe\xa8\x24\0", 0, 0xe0000071 };
    param[0] = SurechigaiData::getModel(record->unk_0c);
    param[3] = (int)record->name_;
    param[6] = record->unk_0d + 0xc0000320;
    param[9] = (int)record->heroName_;
    param[12] = record->unk_08;
    drawMenuParts(g_parts_021818fe, param, x, 0, g_menuTextColors[0]);
    drawMenuFrame(x + 0x18, 0, 0xa8, 0x78, 0x28);
}

MenuPartsEntry g_parts_02180a9c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x46, 0xa, 0x10, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x44, 0xa, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180ac6[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x38, 0, 0x48, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180364[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x78, 8, 0x28, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181420[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0, 0x60, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x88, 0, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x98, 0, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0xd8, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 4, 0xe0, 0, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180e9a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0, 0x60, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x88, 0, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x98, 0, 0x30, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180b44[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0, 0x60, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x80, 0, 0x48, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180f42[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x38, 0xb0, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x10, 0x48, 0xb0, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x10, 0x58, 0xb0, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the envoy's titles to choose from (eight a page)
THUMB void drawEnvoyTitles(int page)
{
    drawNameEditName(data_020f0ed8.myEnvoy_.name_, 1);
    int top = page << 3;
    int count = 0x40 - top;
    count = dss::clamp<int>(0, count, 8);
    for (int i = 0; i < count; i++) {
        int param = i + 0xc0000321 + top;
        drawMenuParts(g_parts_02180604, &param, 0x78 * (i % 2) + 0x10, 0x18 * (i / 2) + 0x5c, g_menuTextColors[0]);
    }
    int message = 0xe00003c2;
    drawMenuPartsColored(g_parts_02180620, &message, g_menuTextColors[0]);
    int param[5] = { 0xc, 0, (int)"\xff\xfe\xa7\x24\0", 8, 0xd };
    param[1] = page + 1;
    drawMenuPartsColored(g_parts_02181378, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0x30, 0x100, 0x90, 0x50);
}

// DQV: the envoy's title, name and a six-digit number
THUMB void drawTitleNameNumber(int number)
{
    int param[3] = { 0xe00003c6, (int)"\xff\xfe\xa8\x24\0", 0 };
    param[2] = data_020f0ed8.myEnvoy_.unk_0d + 0xc0000320;
    drawMenuPartsColored(g_parts_02180e62, param, g_menuTextColors[0]);
    drawNameEditName(data_020f0ed8.myEnvoy_.name_, 0);
    int div = 100000;
    for (int i = 0; i < 6; i++) {
        param[0] = number / div;
        drawMenuParts(g_parts_021805b0, param, i * 10 + 5, 0, g_menuTextColors[0]);
        number %= div;
        div /= 10;
    }
    param[0] = 0xe0000071;
    drawMenuPartsColored(g_parts_0218063c, param, g_menuTextColors[0]);
    param[0] = 0xe00003c3;
    drawMenuPartsColored(g_parts_021806e4, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0x30, 0x100, 0x48, 0x48);
}

MenuPartsEntry g_parts_02180c32[] = {
    { 0x14, 0xc0, 0, -1, 0, 0xc, 0x68, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 0, 0xc, 0xc, 0x40, 0x18 },
    { 0x0c, 0xf0, 0, 1, 0x44, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180c6a[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 0x14, 6, 0x90, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 1, 0xb0, 6, 0x10, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 2, 0xc0, 6, 0x38, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the envoy's greeting, in three lines
THUMB void drawEnvoyGreeting()
{
    char line1[0x40];
    char line2[0x40];
    char line3[0x40];
    splitCommentLines(line1, line2, line3, (char*)data_020f0ed8.myEnvoy_.comment_);
    int param[3];
    param[0] = (int)line1;
    param[1] = (int)line2;
    param[2] = (int)line3;
    drawMenuPartsColored(g_parts_02180f42, param, g_menuTextColors[0]);
    param[0] = 0xe00003c9;
    drawMenuPartsColored(g_parts_021807e0, param, g_menuTextColors[0]);
    drawMenuFrame(0, 8, 0xc0, 0x70, 0x20);
}

// DQV: the specialty goods' catalogue, a page (the goods not collected yet as "???")
THUMB void drawCatalogueGoods(int list)
{
    int param[5] = { 0 };
    for (int k = 0; k < 5; k++) {
        param[k] = 0;
    }
    int page = unkfunc_dqv_ov019_0217c5ac()->page_;
    int index = page << 4;
    int count = 0x1c - index;
    count = dss::clamp<int>(1, count, 0x10);
    for (int i = 0; i < count; i++) {
        MeisanhinRecord* record = MeisanhinData::get(getGoodsRecord(index));
        int item = record->item_;
        param[0] = item + 0x40000000;
        if ((list == 0 && record->getFlagsBit0() == 1) || (list == 1 && record->getFlagsBit1() == 1)) {
            if (item == 0xf7 || item == 0xfa) {
                if (data_020d432c.check(0x226) == 0 && data_020d432c.check(isGoodsCollected(item)) == 0) {
                    param[0] = 0xe0000321;
                }
            } else if (data_020d432c.check(isGoodsCollected(item)) == 0) {
                param[0] = 0xe0000321;
            }
        }
        drawMenuParts(g_parts_02180658, param, (i % 2) * 0x70 + 0x18, (i / 2) * 12 + (i / 2) * 4 + 0xd, g_menuTextColors[0]);
        index++;
    }
    param[0] = 0xc;
    param[1] = page + 1;
    param[2] = (int)"\xff\xfe\xa7\x24\0";
    param[3] = 2;
    param[4] = 0xd;
    drawMenuPartsColored(g_parts_021811d4, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0, 0x100, 0xc0, -1);
}

// DQV: the specialty catalogue's detail page (its stars, or "???" when not collected yet)
THUMB void drawCatalogueDetail()
{
    MeisanhinRecord* record = MeisanhinData::get(getGoodsRecord(unkfunc_dqv_ov019_0217c5ac()->index_));
    int stars = record->score_;
    int count0 = record->be_;
    int count1 = record->fu_;
    int count2 = record->fe_;
    int star = (int)"\xff\xfe\xb9\x24\0";
    int item = record->item_;
    int param[13] = { 0, 0xe00003a4, (int)"\xff\xfe\xa8\x24\0", 0xe00003a6, (int)"\xff\xfe\xa8\x24\0", 0xe00003a7,
                      (int)"\xff\xfe\xa8\x24\0", 0xe00003a8, (int)"\xff\xfe\xa8\x24\0", 0xe00003a9, (int)"\xff\xfe\xa8\x24\0", 0, 0 };
    param[0] = item + 0x40000000;
    param[11] = record->unk_00;
    param[12] = item;
    if (item == 0xdc && data_020d432c.check(isGoodsCollected(0xdd)) == 1) {
        param[11] = record->unk_04;
    }
    int shown = 1;
    if (data_020d432c.check(isGoodsCollected(item)) == 0) {
        param[12] = 0x14f;
        if (record->getFlagsBit0() == 1) {
            if (item == 0xf7 || item == 0xfa) {
                if (data_020d432c.check(0x226) == 0 && data_020d432c.check(isGoodsCollected(item)) == 0) {
                    shown = 0;
                }
            } else if (data_020d432c.check(isGoodsCollected(item)) == 0) {
                shown = 0;
            }
        }
    }
    if (shown == 1) {
        drawMenuPartsColored(g_parts_021803b8, &stars, g_menuTextColors[0]);
        for (int i = 0; i < count0; i++) {
            drawMenuParts(g_parts_02180364, &star, i * 8 + i * 2, 0x48, g_menuTextColors[0]);
        }
        for (int i = 0; i < count1; i++) {
            drawMenuParts(g_parts_02180364, &star, i * 8 + i * 2, 0x58, g_menuTextColors[0]);
        }
        for (int i = 0; i < count2; i++) {
            drawMenuParts(g_parts_02180364, &star, i * 8 + i * 2, 0x68, g_menuTextColors[0]);
        }
    } else {
        star = stars = param[11] = param[0] = 0xe0000321;
        drawMenuParts(g_parts_02180364, &stars, 0, 0x30, g_menuTextColors[0]);
        drawMenuParts(g_parts_02180364, &star, 0, 0x48, g_menuTextColors[0]);
        drawMenuParts(g_parts_02180364, &star, 0, 0x58, g_menuTextColors[0]);
        drawMenuParts(g_parts_02180364, &star, 0, 0x68, g_menuTextColors[0]);
    }
    drawMenuPartsColored(g_parts_0218182c, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0, 0x100, 0xc0, 0x20);
}

MenuPartsEntry g_parts_02181076[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x40, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 0, 8, 6, 0x30, 0x10 },
    { 0x07, 0x00, (short)0xf000, 0x11, 8, 0, 0x30, 8 },
    { 0x11, 0x00, 0, 1, 0, 0x10, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: a town's specialty (its record in data_020f2490)
THUMB void drawTownSpecialty(int town)
{
    MeisanhinRecord* record = &data_020f2490.entry_[town].record_;
    int param[14] = { 0, 0xe00003a4, (int)"\xff\xfe\xa8\x24\0", 0, 0xe00003a6, (int)"\xff\xfe\xa8\x24\0", 0xe00003a7,
                      (int)"\xff\xfe\xa8\x24\0", 0xe00003a8, (int)"\xff\xfe\xa8\x24\0", 0xe00003a9, (int)"\xff\xfe\xa8\x24\0", 0, 0 };
    int item = record->item_;
    param[0] = item + 0x40000000;
    param[13] = item;
    param[3] = record->score_;
    param[12] = record->unk_00;
    drawMenuPartsColored(g_parts_021819d0, param, g_menuTextColors[0]);
    int count0 = record->be_;
    int count1 = record->fu_;
    int count2 = record->fe_;
    int star = (int)"\xff\xfe\xb9\x24\0";
    for (int i = 0; i < count0; i++) {
        drawMenuParts(g_parts_02180444, &star, i * 8 + i * 2, 0x48, g_menuTextColors[0]);
    }
    for (int i = 0; i < count1; i++) {
        drawMenuParts(g_parts_02180444, &star, i * 8 + i * 2, 0x58, g_menuTextColors[0]);
    }
    for (int i = 0; i < count2; i++) {
        drawMenuParts(g_parts_02180444, &star, i * 8 + i * 2, 0x68, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0, 0x100, 0xc0, 0x20);
}

MenuPartsEntry g_parts_02180604[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x68, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawShopItemHeader(int item)
{
    setMenuDrawOffset(0, 0);
    int param = 0;
    int active = unkfunc_dqv_ov019_0217c5ac()->index_;
    if (item == -1) {
        item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
    }
    if (status::UseItem::getItemType(item) <= 4) {
        param = getItemEffectName(item);
    } else {
        param = getItemTypeName(item);
    }
    drawMenuPartsColored(g_parts_021805e8, &param, g_menuTextColors[0]);
    param = status::UseItem::getMenuMessage(item) + 0x20000000;
    drawMenuPartsColored(g_parts_02180594, &param, g_menuTextColors[0]);
}

THUMB int getShopEquipCompare(int member, int* param, int item)
{
    int result = 1;
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    if (item == -1) {
        DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
        item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(state->index_);
    }
    int equipped = partyMemberWearsItem(member, item);
    if (canPartyMemberEquip(member, item) == 0) {
        param[1] = 0xe00000de;
        result = 0;
    } else {
        param[2] = (int)"\xff\xfe\xaf\x24\0";
        switch (status::UseItem::getEquipType(item)) {
    case 2:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 2, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 2, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeStrength(item);
        }
        break;
    case 0:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 0, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 0, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeAttack(item);
        }
        break;
    case 1:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 1, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 1, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeDefence(item);
        }
        break;
    case 3:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 3, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 3, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeAgility(item);
        }
        break;
    case 5:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 5, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 5, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeWisdom(item);
        }
        break;
    case 4:
        if (equipped == 1) {
            param[1] = 0xe000003c;
            param[2] = getMemberStat(member, 6, 0);
            result = 2;
        } else {
            param[1] = getMemberStat(member, 6, 0);
            param[3] = getPartyMemberStatusInfo(member)->getChangeLuck(item);
        }
        break;
        }
    }
    return result;
}

THUMB int getShopHeldCount(int member, int* param, int item)
{
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    int count = 0;
    int active = unkfunc_dqv_ov019_0217c5ac()->index_;
    if (item == -1) {
        item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
    }
    for (int i = 0; i < getPartyMemberItemCount(member); i++) {
        if (item == getPartyMemberItem(member, i)) {
            count++;
        }
    }
    if (count > 0) {
        param[1] = (int)"\xff\xfe\xa9\x24\0";
        param[2] = count;
        return 1;
    }
    param[1] = 0xe00000e2;
    return 0;
}

THUMB int getSellListRow(int* param, int member, int index)
{
    int result = 1;
    if (member == getPartyMemberCount(0)) {
        param[0] = getSackItem(index, 0) + 0x40000000;
        if (status::UseItem::getSellType(getSackItem(index, 0)) == 1) {
            param[1] = 0xe0000231;
            param[2] = param[3] = param[4] = result = 0;
        } else {
            param[1] = status::UseItem::getBuyPrice(getSackItem(index, 0));
            param[2] = 0xe0000071;
            param[3] = (int)"\xff\xfe\xa9\x24\0";
            param[4] = getSackItemNumber(index);
        }
    } else {
        param[0] = getPartyMemberItem(member, index) + 0x40000000;
        if (status::UseItem::getSellType(getPartyMemberItem(member, index)) == 1) {
            param[1] = 0xe0000231;
            param[2] = param[3] = param[4] = result = 0;
        } else {
            param[1] = status::UseItem::getBuyPrice(getPartyMemberItem(member, index));
            param[2] = 0xe0000071;
            param[3] = param[4] = 0;
        }
    }
    return result;
}

THUMB void drawNameEditName(unsigned char* name, int flag)
{
    if (flag == 1) {
        int param = (int)name;
        drawMenuParts(g_parts_02180770, &param, 0, 0x18, g_menuTextColors[0]);
        drawMenuFrame(0x38, 0x10, 0xa0, 0x20, -1);
        return;
    }
    int param[3] = { 0xe00003c5, (int)"\xff\xfe\xa8\x24\0", 0 };
    param[2] = (int)name;
    drawMenuParts(g_parts_02180e2a, param, 0, 0xa, g_menuTextColors[0]);
    drawMenuFrame(0x38, 0, 0xa8, 0x30, -1);
}

THUMB void splitCommentLines(char* line1, char* line2, char* line3, char* comment)
{
    Utf8Iterator src;
    src.setText(comment);
    Utf8Iterator dst1;
    dst1.initBuffer(line1, 0x400);
    Utf8Iterator dst2;
    dst2.initBuffer(line2, 0x400);
    Utf8Iterator dst3;
    dst3.initBuffer(line3, 0x400);
    for (int i = 0; ; i++) {
        int c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        dst1.putChar(c);
        if (i == 0xe) {
            break;
        }
    }
    for (int i = 0; ; i++) {
        int c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        dst2.putChar(c);
        if (i == 0xe) {
            break;
        }
    }
    for (int i = 0; ; i++) {
        int c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        dst3.putChar(c);
        if (i == 0xe) {
            break;
        }
    }
}

// DQV: a list of four commands under a value (data_020de3bc's)
THUMB void drawValueCommands()
{
    int title[3] = { 0xe0000375, 0, 0xe0000376 };
    title[1] = data_020de3bc.points_;
    int command[4] = { 0xe0000370, 0xe0000371, 0xe0000372, 0xe0000373 };
    if (status::g_Game.language == Japanese) {
        drawMenuPartsColored(g_parts_02180ed2, title, g_menuTextColors[0]);
    } else {
        drawMenuPartsColored(g_parts_02180b98, title, g_menuTextColors[0]);
    }
    for (int i = 0; i < 4; i++) {
        drawMenuParts(g_parts_02180310, &command[i], 0, i * 16 + 8 + i * 8, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0, 0x68, 0x80, 0x18);
}

MenuPartsEntry g_parts_021809f4[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x68, 0x68 },
    { 0x16, 0x00, (short)0xf000, 0, 0, 0x18, 0x68, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the help line of the hero's item at the cursor
THUMB void drawHeroItemHelp()
{
    DqvMaterielMenuState* state = unkfunc_dqv_ov019_0217c5ac();
    int message = status::UseItem::getMenuMessage(getPartyMemberItem(0, state->index_ + state->page_ * 6)) + 0x20000000;
    drawMenuPartsColored(g_parts_0218040c, &message, g_menuTextColors[0]);
}

// DQV: the six commands of the church's menu
THUMB void drawChurchSixCommands()
{
    int count = unkfunc_dqv_ov019_0217c5ac()->churchCommandNum_;
    for (int i = 0; i < 6; i++) {
        int command = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(2, i);
        drawMenuParts(g_parts_02180524, &command, (i % 2) * 0x60 + 0x44, (i / 2) * 0x18 + 0xc, g_menuTextColors[0]);
    }
    drawMenuFrame(0x30, 0, 0xd0, 0x58, -1);
}

// DQV: the party's icons by pages of five (with the monster that may join, 999, first)
THUMB void drawPartyIconPages(int page, int pageMax, int monster)
{
    int total;
    int mode = MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_;
    int count = getPartyMemberCount(0);
    int n = count;
    int list[8] = { -1 };
    for (int k = 0; k < 8; k++) {
        list[k] = -1;
    }
    if (mode == 1) {
        n = 0;
        if (monster != 0) {
            list[0] = 999;
            n = 1;
        }
        for (int i = 0; i < count; i++) {
            if (isPartyMemberType(i, 1) == 1) {
                list[n] = i;
                n++;
            }
        }
    }
    total = n;
    if (page == pageMax) {
        n -= page * 5;
    } else if (n > 5) {
        n = 5;
    }
    int num = n;
    num = dss::clamp<int>(0, num, 5);
    for (int i = 0; i < num; i++) {
        int index = page * 5 + i;
        int x = i * 0x28 + 0x10;
        if (mode == 1) {
            if (list[index] == 999) {
                drawFaceIcon(g_MemberStore[getMemberStoreBase(monster)].unkfunc_02032c7c(), x, 0x70);
            } else {
                drawMemberFace(list[index], x, 0x70);
            }
        } else {
            drawMemberFace(index, x, 0x70);
        }
    }
    if (data_020ef2f0.unk_10 == 0 && page == 0) {
        int members = getPartyMemberCount(2);
        int param = 0;
        if (mode == 1) {
            for (int i = 0; i < total; i++) {
                if (list[i] < members) {
                    param = list[i] + 1;
                    drawMenuParts(g_parts_02180690, &param, i * 0x28 + 0x10, 0x78, g_menuTextColors[getHpTextColorIndex(list[i])]);
                }
            }
        } else {
            for (int i = 0; i < members; i++) {
                param = i + 1;
                drawMenuParts(g_parts_02180690, &param, i * 0x28 + 0x10, 0x78, g_menuTextColors[getHpTextColorIndex(i)]);
            }
        }
    }
    if (pageMax > 0) {
        int param[5] = { 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xd, 0 };
        param[0] = page + 1;
        param[2] = pageMax + 1;
        drawMenuParts(g_parts_02181102, param, 0xd0, 0x78, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0x70, 0x100, 0x30, -1);
}

MenuPartsEntry g_parts_02180690[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: members' icons by pages of twelve (-1: an empty place); the index from
// page and i inside the loop, as drawPartyIconPages has it
THUMB void drawMemberIconPages(int page, int pageMax, short* members, int count)
{
    int num = count - page * 12;
    num = dss::clamp<int>(0, num, 12);
    for (int i = 0; i < num; i++) {
        int index = page * 12 + i;
        int x = (i % 6) * 0x28 + 8;
        int y = (i / 6) * 0x28 + 0x20;
        if (members[index] == -1) {
            drawMemberFace(-1, x, y);
        } else {
            drawMemberFace(members[index], x, y);
        }
    }
    if (pageMax > 0) {
        int param[5] = { 0xc, 0xd, 0, (int)"\xff\xfe\xa7\x24\0", 0 };
        param[2] = page + 1;
        param[4] = pageMax + 1;
        drawMenuParts(g_parts_021812d0, param, 0x48, 0x80, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0x20, 0x100, 0x80, -1);
}

MenuPartsEntry g_parts_021807a8[] = {
    { 0x0d, 0x08, (short)0xf100, 0, 0, 0, 0x50, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021807fc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x58, 0xa0, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x70, 0xa0, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_021807e0[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0x10, 0xb0, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: the member's status window (the cursor's member)
THUMB void drawCursorMemberStatus()
{
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    if (member == -1) {
        return;
    }
    setMenuDrawOffset(0, 0);
    int kind = func_0201cd88(member);
    int param[16] = { 0, 0, 0xe0000113, (int)"\xff\xfe\xa8\x24\0", 0xe0000321, 0xe0000016, (int)"\xff\xfe\xa8\x24\0", 0,
                      0xe0000014, 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xe0000015, 0, (int)"\xff\xfe\xa7\x24\0", 0 };
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[1] = getMemberClassName(member);
    param[7] = getMemberStat(member, 0xb, 0);
    param[9] = getMemberStat(member, 7, 0);
    param[11] = getMemberStat(member, 8, 0);
    param[13] = getMemberStat(member, 9, 0);
    param[15] = getMemberStat(member, 0xa, 0);
    if (kind == 0x114) {
        param[4] = 0xe0000114;
    }
    if (kind == 0x115) {
        param[4] = 0xe0000115;
    }
    drawMenuPartsColored(g_parts_02181ab0, param, g_menuTextColors[getHpTextColorIndex(member)]);
    drawMenuFrame(0, 0x60, 0x98, 0x60, 0x78);
}

MenuPartsEntry g_parts_0218047c[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 0, 0xa, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180d4a[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 8, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 8, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x1c, 0x13, 0xa, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181ab0[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0x6a, 0x88, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 1, 8, 0x80, 0x88, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0x8c, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 3, 0x50, 0x8c, 8, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 4, 0, 0, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x20, 0x97, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 6, 0x50, 0x97, 8, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 7, 0, 0, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x20, 0xa2, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 9, 0x38, 0xa2, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xa, 0, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xb, 0x58, 0xa2, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xc, 0x20, 0xae, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xd, 0x38, 0xae, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xe, 0, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xf, 0x58, 0xae, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180df2[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x7c, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x50, 0x7c, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x58, 0x7c, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180fb2[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x58, 0xa0, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x70, 0xa0, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 8, 0x80, 0xa0, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180826[] = {
    { 0x0d, 0x0a, (short)0xf000, 0, 0xc0, 0x5e, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xc8, 0x5e, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180428[] = {
    { 0x0d, 0x0a, (short)0xf000, 0, 0x98, 0x98, 0x50, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02180594[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x9c, 0xf0, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

MenuPartsEntry g_parts_02181148[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x14, 0x80, 0x30, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x28, 0x80, 0x28, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x60, 0x80, 8, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x60, 0x80, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

const BetX s_betX = { { 0, 0x30, 0x60, 0x90, 0xc0 } };

MenuPartsEntry g_parts_021814c8[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x58, 0xa0, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x70, 0xa0, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 2, 8, 0x80, 0x1c, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 3, 0x28, 0x80, 8, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x30, 0x80, 0x1c, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

// DQV: Luida's four commands
THUMB void drawLuidaCommands()
{
    const int none = 0;   // a dead const (dropped by -dead) that DQV's layout shows at this place
    int command = 0;
    for (int i = 0; i < 4; i++) {
        command = menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(3, i);
        drawMenuParts(g_parts_021806ac, &command, 0, i * 16 + 8 + i * 8, g_menuTextColors[0]);
    }
    drawMenuFrame(0x90, 0, 0x70, 0x70, -1 + none);
}

