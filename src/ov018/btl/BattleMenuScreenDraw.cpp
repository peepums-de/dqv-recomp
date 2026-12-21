// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenuScreenDraw.cpp, changed to DQV's:
// DQV's message ids, the party through DQV's accessors (getPartyMemberStatusInfo and friends), members
// that grow take tactics, the monster command's icon in the spell header, and DQV's status
// screen (drawBattleStatusScreen: the name is ours)
#pragma ipa file
#include "ov015/btl/BattleMenuScreenDraw.hpp"
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov015/btl/BattleMenu.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuCommonDraw.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int index);        // DQV: the member's character
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status

static MenuPartsEntry s_partsTacticsSelectWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x18, 0x58, 0xe0, 0x48 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsTacticsMemberWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x10, 0x70, 0xe8, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationIconsWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x68, 0xe0, 0x58 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsItemEquipWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x40, 0xa0, 0x98, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleTacticsOption[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 6, 0, 0x40, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsHistoryWindow[] = {
    { 0x03, 0xd0, (short)0xf000, 0, 0, 8, 0x100, 0x40 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsCharaSpellName[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0, 4, 0x70, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x18, 0x78, 0xd0, 0x28 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationAllWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x98, 0x68 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsTacticsMemberLabel[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMemberIconReserve[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsItemListWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 0, 0, 0x68, 0x100, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationSlotNumber[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 0, 0xa, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0xa, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationSlotName[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x14, 0xc, 0x28, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMemberIconEmpty[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsItemUseEquipOptions[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x4c, 0xab, 0x3c, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x94, 0xab, 0x3c, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationSlotLevel[] = {
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0xc, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x14, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationSlotNpcLevel[] = {
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0xc, 0xa, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 3, 0, 0, 0x14, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsSelectedCharaNone[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x48, 0x20 },
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0xa, 0x38, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMagicListWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 0, 0, 0x68, 0x100, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFormationOptions[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0xf, 0x4c, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x74, 0xf, 0x4c, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMemberIconActive[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0x0f, 0x0a, (short)0xf000, 1, -4, 8, 0xc, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsPartyTargetWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0xa0 },
    { 0x16, 0x00, (short)0xf000, 2, 0, 8, 0x100, 0 },
    { 0x16, 0x00, (short)0xf000, 3, 0, 0x90, 0x100, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsCharaSpellListWindow[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x100, 0xc0 },
    { 0x16, 0x00, (short)0xf000, 1, 0, 0x18, 0x100, 0 },
    { 0x0d, 0x09, (short)0xf000, 0, 0x10, 0xc, 0xe0, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

static int s_param[2];

THUMB void drawAttackTargetMenu()
{
    drawAttackCommandButton();
}

THUMB void drawItemMenu(int* items, int count, int page)
{
    drawItemCommandHeader();
    drawItemList(items, count, page);
}

THUMB void drawItemUseEquipMenu(int* items, int count, int page)
{
    drawMenuPartsPlain(s_partsItemEquipWindow, 0);
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleActiveMember(info, Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp, 0);
    s_param[0] = 0xe00000a1;
    s_param[1] = 0xe00000a4;
    drawMenuPartsColored(s_partsItemUseEquipOptions, s_param, 1);
    drawItemList(items, count, page);
}

THUMB void drawItemUseOnPartyMenu()
{
    drawItemCommandHeader();
    drawPartyTargetSelect();
}

THUMB void drawItemUseOnEnemyMenu()
{
    drawItemCommandHeader();
}

THUMB void drawEnemyListMenu(int group)
{
    drawEnemyTargetSelect(group);
}

THUMB void drawMagicMenu(int* actions, int count, int page)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    int pageMax;
    drawMagicCommandHeader();
    drawMenuPartsPlain(s_partsMagicListWindow, 0);
    pageMax = (count - 1) / 6;
    int num = (count - 1) % 6 + 1;
    if (pageMax > page) {
        num = 6;
    }
    int top = page * 6;
    for (int i = 0; i < num; i++) {
        int x = i % 2;
        int y = i / 2;
        x = x * 120 + 20;
        y = y * 32 + 12;
        drawBattleActionName(x, y, actions[top + i]);
    }
    drawBattleHelpMessage(8, 0x74, status::UseAction::getMenuMessage(info->haveAction_.getAction(Ov018Singleton_02173f9c::getSingleton()->activeMagic_)));
    drawBattlePageNumber(0xd8, 0x78, pageMax, page);
    drawBattleCancelButton();
}

THUMB void drawMagicOnEnemyMenu()
{
    drawMagicCommandHeader();
}

THUMB void drawMagicOnPartyMenu()
{
    drawMagicCommandHeader();
    drawPartyTargetSelect();
}

THUMB void drawTacticsMemberMenu()
{
    drawMenuPartsPlain(s_partsTacticsMemberWindow, 0);
    drawTacticsCommandButton();
    int list[4] = { 0 };
    for (int j = 0; j < 4; j++) {
        list[j] = 0;
    }
    int n = 0;
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        int index = getPartyMemberIndex(i);
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        if (info->isGrowType() && index != 1) {
            int x = n * 0x28 + 0x48;
            drawMemberIcon(x, 0x70, index);
            drawBattleMemberConditionMarks(info, x, 0x70);
            n++;
        }
    }
    int param = 0x5c;
    drawMenuPartsAt(s_partsTacticsMemberLabel, &param, 0x20, 0x70);
    drawSelectedCharaHp(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    drawBattleCancelButton();
}

THUMB void drawTacticsSelectMenu()
{
    static const int tactics[6] = { 0x90000001, 0x90000002, 0x90000005, 0x90000003, 0x90000004, 0x90000006 };
    drawMenuPartsPlain(s_partsTacticsSelectWindow, 0);
    drawTacticsCommandButton();
    const int* p = tactics;
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 3; i++) {
            int param = *p;
            drawMenuParts(s_partsBattleTacticsOption, &param, i * 0x40 + 0x24, j * 0x1e + 0x60, 1);
            p++;
        }
    }
    int max = getPartyMemberCount(2);
    int count = 0;
    int list[4] = { 0 };
    for (int k = 0; k < 4; k++) {
        list[k] = 0;
    }
    for (int i = 0; i < max && count < 4; i++) {
        int index = getPartyMemberIndex(i);
        if (getPartyMemberStatusInfo(i)->isGrowType() && index != 1) {
            list[count] = i;
            count++;
        }
    }
    int k;
    int member;
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (chara == -1) {
        for (k = 0; k < count; k++) {
            status::HaveStatusInfo* info = getPartyMemberStatusInfo(list[k]);
            member = list[k];
            drawBattleMemberHpPercent(k * 0x40, 0x38, Ov018Singleton_02173f9c::getSingleton()->status_[member].hp, info);
        }
    }
    drawSelectedCharaHp(chara);
    drawBattleCancelButton();
}

THUMB void drawFormationMenu()
{
    drawMenuPartsPlain(s_partsFormationWindow, 0);
    int param[2] = { (int)0xe0000009, (int)0xe000000a };
    drawMenuParts(s_partsFormationOptions, param, 0x18, 0x78, 1);
    drawFormationCommandButton();
    drawBattleCancelButton();
}

THUMB void drawFormationChangeMemberMenu()
{
    MenuPartsEntry window[] = {
        { 0x01, 0x00, (short)0xf000, 0, 0x20, 0x70, 0xc0, 0x30 },
        { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
    };
    drawMenuPartsPlain(window, 0);
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        int x = i * 0x28 + 0x30;
        int index = getPartyMemberIndex(i);
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        drawMemberIcon(x, 0x70, index);
        drawBattleMemberConditionMarks(info, x, 0x70);
    }
    drawFormationCommandButton();
    drawSelectedCharaHp(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    drawBattleCancelButton();
}

THUMB void drawFormationChangeTargetMenu(int* list, int count, int page)
{
    setPartyMode(6);
    drawBattleMemberSelectList(list, count, page);
    drawFormationCommandButton();
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    int hp = Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp;
    drawBattleActiveMember(getPartyMemberStatusInfo(chara), hp, 0);
    int target = Ov018Singleton_02173f9c::getSingleton()->targetChara_;
    drawSelectedCharaHp(target);
    drawBattleCharaStatus(0x78, 8, getPartyMemberStatusInfo(target));
    drawBattleCancelButton();
}

THUMB void drawFormationAllMenu(int* list, int count, int* order, int orderCount)
{
    setPartyMode(6);
    drawMenuPartsPlain(s_partsFormationAllWindow, 0);
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int x = (i % 2) * 0x48 + 8;
        int y = (i / 2) * 0x30 + 8;
        int number[3];
        number[0] = i + 1;
        number[1] = (int)"\xff\xfe\xa8\x24\0";
        number[2] = (int)"\xff\xfe\xa6\x24\0";
        int color = 0;
        if (orderCount > n && *order != -1) {
            status::HaveStatusInfo* info = getPartyMemberStatusInfo(*order);
            color = getBattleHpColorIndex(info);
            int param[4] = { 0, (int)0xe0000016, (int)"\xff\xfe\xa8\x24\0", 0 };
            param[0] = info->haveStatus_.playerIndex_ + 0x50000000;
            param[3] = info->haveStatus_.level_;
            drawMenuParts(s_partsFormationSlotLevel, param, x, y, g_menuTextColors[color]);
            drawMenuParts(s_partsFormationSlotName, param, x, y, g_menuTextColors[color]);
            n++;
        }
        drawMenuParts(s_partsFormationSlotNumber, number, x, y, g_menuTextColors[color]);
        order++;
    }
    int target = Ov018Singleton_02173f9c::getSingleton()->targetChara_;
    setPartyMode(2);
    if (target < getPartyMemberCount(0)) {
        drawBattleCharaStatus(0x98, 0, getPartyMemberStatusInfo(target));
    }
    drawFormationMemberIcons(list, count);
    drawBattleCancelButton();
}

THUMB void drawPartyHpPercents()
{
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        drawBattleMemberHpPercent(i * 0x40, 0xa0, Ov018Singleton_02173f9c::getSingleton()->status_[i].hp, info);
    }
}

// DQV: the status screen (page by page: the stored member first, then the members of type 5)
THUMB void drawBattleStatusScreen(int page, int maxPage, int member)
{
    int list[5] = { -1 };
    for (int j = 0; j < 5; j++) {
        list[j] = -1;
    }
    status::g_Party.unkfunc_dqv_0200c004();
    int total = status::g_Party.getCarriageOutCount() + status::g_Party.getCarriageCount();
    int n = 0;
    int first = page * 5;
    int slots = 5;
    int drawn;
    MemberStore* store = &g_MemberStore[member];
    int x = 0x10;
    if (first == 0) {
        drawBattleMemberIcon(x, 0x70, store->unkfunc_02032c7c());
        slots--;
        x += 0x28;
    }
    drawn = 0;
    for (int i = 0; i < total; i++) {
        if (drawn >= slots) {
            break;
        }
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (info->haveStatus_.type_ == 5) {
            if (n >= first - 1) {
                list[drawn] = i;
                drawBattleMemberIcon(x, 0x70, info->getUnk12());
                drawBattleMemberConditionMarks(info, x, 0x70);
                drawn++;
                x += 0x28;
            }
            n++;
        }
    }
    drawBattleStatusPage(page, maxPage);
    int sel = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    if (page == 0) {
        sel = sel - 1;
    } else {
        sel = sel - first;
    }
    if (sel >= 0) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(list[sel])->haveStatusInfo_;
        status::HaveStatus* have = &info->haveStatus_;
        short hp = info->getHp();
        unsigned short hpMax = info->getHpMax();
        int mp = info->getMp();
        int mpMax = info->getMpMax();
        drawBattleStatusMain(hp, mp, hpMax, mpMax, have->unkfunc_dqv_0200d5f8(), have->level_, info->haveStatus_.playerIndex_, have->unk_1b);
        unsigned short protection = have->baseStatus_.protection_;
        unsigned short strength = have->baseStatus_.strength_;
        drawBattleStatusAbility(hp, hpMax, strength, have->getAgility(), protection,
                                have->getWisdom(), have->getLuck(), info->getAttack(0), info->getDefence(0));
        drawBattleStatusItems(&info->haveItem_, hp, hpMax);
        drawBattleStatusSpells(&info->haveAction_, hp, hpMax);
        return;
    }
    unsigned short hpMax;
    short hp = store->status_.hp_;
    hpMax = store->status_.hpMax_;
    int condition;
    int kind = store->unkfunc_02032df4();
    if (kind == 1) {
        condition = 0;
    } else if (kind == 2) {
        condition = 1;
    } else {
        condition = 2;
    }
    int level = store->status_.level_;
    int mpMax = store->status_.mpMax_;
    int mp = store->status_.mp_;
    drawBattleStatusMain(hp, mp, hpMax, mpMax, condition, level, member, store->unkfunc_02032dc4());
    drawBattleStatusAbility(hp, hpMax, store->status_.strength_, store->status_.agility_, store->status_.protection_,
                            store->status_.wisdom_, store->status_.luck_, store->status_.strength_, store->status_.protection_);
    drawBattleStatusItems(&store->haveItem_, hp, hpMax);
    drawBattleStatusSpells(&store->haveAction_, hp, hpMax);
}

THUMB void drawEnemyTargetSelect(int group)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleActiveMember(info, Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp, 0);
    drawMonsterNamePlates(group);
    drawBattleCancelButton();
}

THUMB void drawPartyTargetSelect()
{
    drawMenuPartsPlain(s_partsPartyTargetWindow, 0);
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        drawBattleMemberStatusPanel(getPartyMemberStatusInfo(i), i);
    }
    drawBattleCancelButton();
}

THUMB void drawItemList(int* items, int count, int page)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(Ov018Singleton_02173f9c::getSingleton()->activeChara_);
    int pageMax;
    int top;
    pageMax = (count - 1) / 6;
    int num = (count - 1) % 6 + 1;
    if (pageMax > page) {
        num = 6;
    }
    drawMenuPartsPlain(s_partsItemListWindow, 0);
    top = page * 6;
    for (int i = 0; i < num; i++) {
        int x = i % 2;
        int y = i / 2;
        x = x * 120 + 20;
        y = y * 32;
        drawBattleItemEntry(x, y, items[top + i], info->haveItem_.isEquipment(i + top));
    }
    drawBattlePageNumber(0xd8, 0x78, pageMax, page);
    drawBattleHelpMessage(8, 0x74, status::UseItem::getMenuMessage(Ov018Singleton_02173f9c::getSingleton()->getPlayerItemId()));
    drawBattleCancelButton();
}

THUMB void drawAttackCommandButton()
{
    drawBattleCommandIcon(0x10, 0x40, 0xa0, 0);
}

THUMB void drawMagicCommandHeader()
{
    int useMp;
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleActiveMember(info, Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp, 0);
    if (Ov018Singleton_02173f9c::getSingleton()->records_[chara].flag) {
        drawBattleCommandIcon(0x100, 0x40, 0xa0, 0);
    } else {
        drawBattleCommandIcon(0x20, 0x40, 0xa0, 0);
    }
    useMp = status::UseAction::getUseMp(info->haveAction_.getAction(Ov018Singleton_02173f9c::getSingleton()->activeMagic_));
    if (useMp == 0xff) {
        useMp = info->getMp();
        if (useMp == 0) {
            useMp = 1;
        }
    } else if (useMp == 1000) {
        useMp = info->getMp();
    }
    drawBattleMpCost(info->getMp(), useMp);
}

THUMB void drawItemCommandHeader()
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleActiveMember(info, Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp, 0);
    drawBattleCommandIcon(0x40, 0x40, 0xa0, 0);
}

THUMB void drawTacticsCommandButton()
{
    drawBattleCommandIcon(4, 0x40, 0xa0, 0);
}

THUMB void drawFormationCommandButton()
{
    drawBattleCommandIcon(2, 0x40, 0xa0, 0);
}

THUMB void drawFormationMemberIcons(int* list, int count)
{
    drawMenuPartsPlain(s_partsFormationIconsWindow, 0);
    for (int i = 0; i < count; i++) {
        int x = (i % 5) * 0x28 + 0x10;
        int y = (i / 5) * 0x28 + 0x68;
        if (list[i] != -1) {
            status::HaveStatusInfo* info = getPartyMemberStatusInfo(list[i]);
            drawMemberIcon(x, y, getPartyMemberIndex(list[i]));
            drawBattleMemberConditionMarks(info, x, y);
        } else {
            drawMemberIcon(x, y, -1);
        }
    }
}

THUMB void drawSelectedCharaHp(int chara)
{
    if (chara == -1) {
        int param = 0x5000024d;
        drawMenuParts(s_partsSelectedCharaNone, &param, 0x88, 0xa0, 1);
        return;
    }
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleMemberHpPercent(0x88, 0xa0, info->getHp(), info);
}

THUMB void drawMemberIcon(int x, int y, int index)
{
    int inParty = 0;
    int found = 0;
    setPartyMode(2);
    int count = getPartyMemberCount(0);
    for (int i = 0; i < count; i++) {
        if (index == getPartyMemberIndex(i)) {
            if (i < getPartyMemberCount(2)) {
                inParty = 1;
            }
            found = i;
        }
    }
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(found);
    int param[2];
    param[0] = info->getUnk12();
    param[1] = found + 1;
    if (index == -1) {
        param[0] = 0x5e;
        drawMenuPartsAt(s_partsMemberIconEmpty, param, x, y);
        return;
    }
    if (inParty) {
        drawMenuParts(s_partsMemberIconActive, param, x, y, g_menuTextColors[getBattleHpColorIndex(info)]);
        return;
    }
    drawMenuPartsAt(s_partsMemberIconReserve, param, x, y);
}

THUMB void drawBattleHistory(int chara)
{
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(i);
        int hp = info->getHp();
        drawBattleTopStatusWindow(info, hp, info->getMp(), info->haveStatus_.level_, i);
        int first = Ov018Singleton_02173f9c::getSingleton()->records_[i].first;
        int second = Ov018Singleton_02173f9c::getSingleton()->records_[i].second;
        drawBattleActionHistory(i, first, second, Ov018Singleton_02173f9c::getSingleton()->getHPColor(i));
        if (i != chara) {
            drawBattleMemberIconInSlot(i * 0x40 + 8, 0x4a, info->getUnk12(), i);
        }
    }
    drawMenuPartsPlain(s_partsHistoryWindow, 0);
}

THUMB void drawCharaBattleSpellList(int* actions, int count, int chara)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    setMenuDrawOffset(0, 0);
    TextAPI::setMACRO0(1, 0x50000000, info->haveStatus_.playerIndex_);
    int message = 0xe000001b;
    drawMenuPartsColored(s_partsCharaSpellListWindow, &message, g_menuTextColors[0]);
    for (int i = 0; i < count; i++) {
        int param = actions[i] + 0x70000000;
        drawMenuParts(s_partsCharaSpellName, &param, (i % 2) * 120 + 16, (i / 2) * 16 + 36, g_menuTextColors[getBattleHpColorIndex(info)]);
    }
}

// not in DQV (never called, its linker removed it): it stands for the code that drew a
// guest's level in the formation slots (DQIV's NPC level list, still in DQV's data)
THUMB void unkfunc_unused_13(int* param, int x, int y, int color)
{
    drawMenuParts(s_partsFormationSlotNpcLevel, param, x, y, g_menuTextColors[color]);
}
