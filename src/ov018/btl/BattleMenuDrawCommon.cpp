// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMenuDrawCommon.cpp, changed to DQV's:
// DQV's message ids (0xe000....), the member status through DQV's accessors, no NPC level
// (its parts lists stay), a cursed item marks the member, the 0x100 command (the monster
// command) and the status screen's blocks (drawBattleStatus*: names ours)
#pragma ipa file
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov015/btl/BattleMenu.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov003/btl/BattleMenuFace.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/UseItem.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuCommonDraw.hpp"

extern "C" int getPartySortIndex(int chara);        // DQV: the character's member
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" int getActionWordIndex(int action);       // DQV: UseAction::getWordDBIndex
extern "C" int getStatName(int kind);         // DQV: an ability's name

// the parts lists: their definition order gives DQV's .data order (docs/DECOMP.md, "heapsort")
static MenuPartsEntry s_partsBattleHpPercent[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x40, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 0, 8, 6, 0x30, 0x10 },
    { 0x07, 0x00, (short)0xf000, 0x11, 8, 0, 0x30, 8 },
    { 0x11, 0x00, 0, 1, 0, 0x10, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleTopStatus[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 8, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x1a, 0x18, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 8, 0x26, 0x18, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x34, 0x30, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 5, 0x18, 0x1a, 0x20, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0x18, 0x26, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleItemName[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 8, 0x60, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleTopStatusFrame[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x40, 0x48 },
    { 0x17, 0x00, (short)0xf000, 1, 0, 0x10, 0x40, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberIconSlot1[] = {
    { 0x09, 0x00, 0x1, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCommandIcon[] = {
    { 0x0c, 0xf4, 0, 0, 0x28, 0, 0x18, 0x18 },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0xa, 0x28, 0x10 },
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x48, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCancelButton[] = {
    { 0x0c, 0xf4, 0, 0, 0xe0, 0xa0, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleTargetCursor[] = {
    { 0x15, 0xb4, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberFace[] = {
    { 0x0a, 0x00, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCharaHpMp[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0xa, 0x30, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x3c, 0xa, 0x18, 0xa },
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
static MenuPartsEntry s_partsBattleTopStatusLevel[] = {
    { 0x0d, 0x08, (short)0xf000, 4, 0x14, 0x34, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x18, 0x34, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusIcon[] = {
    { 0x0a, 0x00, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleSpellName[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 0x68, 0x48, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleHelpMessage[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 0, 0, 0xc8, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusLevel[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x60, 0x42, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleItemEntry[] = {
    { 0x14, 0xc0, 0, -1, 0, 0xc, 0x68, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0xc, 0x40, 0x18 },
    { 0x0c, 0xf0, 0, 1, 0x48, 0, 0x20, 0x20 },
    { 0x0d, 0x0a, (short)0xf000, 2, 0x3e, 0x18, 0x10, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberIconSlot2[] = {
    { 0x09, 0x00, 0x2, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMpCost[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x10, 0xa, 0x20, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x30, 0xa, 0x10, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x1e, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusPanelLevelNpc[] = {
    { 0x0d, 0x08, (short)0xf000, 0xd, 0x2c, 0x27, 0x10, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 7, 0x30, 0x27, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberIconSlot0[] = {
    { 0x09, 0x00, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusPanel[] = {
    { 0x14, 0xc0, 0, -1, 0, 0, 0x70, 0x38 },
    { 0x0c, 0xf1, 0, 0, -4, 0x10, 0x20, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 3, 0x50, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0x27, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x20, 0x10, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 4, 0x44, 0x10, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 5, 0x20, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 6, 0x44, 0x1a, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 8, 0x30, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 9, 0x50, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xa, 0x30, 0x1a, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xb, 0x50, 0x1a, 0x18, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 0xc, 0, 3, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCharaLevelNpc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x48, 0xa, 0xe, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x46, 0xa, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusAbility[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa0, 8, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0xd8, 8, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xe0, 8, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCharaPower[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa, 0x44, 0x38, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x3c, 0x44, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 1, 0, 0, 0x1a, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0xa, 0x54, 0x38, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x3c, 0x54, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x1a, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusPanelLevel[] = {
    { 0x0d, 0x08, (short)0xf000, 0xd, 0x2c, 0x27, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x30, 0x27, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberSelectArrow[] = {
    { 0x0c, 0xf4, 0, 0, 0, 0, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberIconSlot3[] = {
    { 0x09, 0x00, 0x3, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMpCostFrame[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x58, 0x20 },
    { 0x07, 0x00, (short)0xf000, 0x19, 0x50, 8, 8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberSelectFrame[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0x70, 0xe0, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleConditionMarks[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x1c, 8, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 0x13, 0xa, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleActionName[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 6, 7, 0x60, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleActionHistoryValue[] = {
    { 0x0e, 0x09, (short)0xf000, 0, 2, 8, 0x3e, 0x30 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleItemEquippedMark[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 8, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusPage[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0xc, 0, 0xa, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0xa, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 2, 0, 0, 0xa, 0x10 },
    { 0x0c, 0xf4, 0, 3, 0x10, 8, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleMemberIcon[] = {
    { 0x14, 0xc2, 0, 0, 4, 0xe, 0x20, 0x18 },
    { 0x0c, 0xf1, 0, 0, 0, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattlePageNumber[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 6, 4, 0xa, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0xa, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 2, 0, 0, 0xa, 0x10 },
    { 0x0c, 0xf4, 0, 3, 8, 0x10, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleStatusMain[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x58, 0xa, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x68, 0xa, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x38, 0x24, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x38, 0x34, 0x28, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 5, 0, 0, 8, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 6, 0, 0, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x38, 0x42, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 8, 0x60, 0x42, 8, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x38, 0x4f, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xa, 0x48, 0x4f, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xb, 0, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xc, 0x68, 0x4f, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 0xd, 0x38, 0x5c, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0xe, 0x48, 0x5c, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 0xf, 0, 0, 8, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 0x10, 0x68, 0x5c, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleActionHistory[] = {
    { 0x0e, 0x09, (short)0xf000, 0, 2, 0, 0x3e, 0x14 },
    { 0x0d, 0x09, (short)0xf000, 1, 2, 0x14, 0x3e, 0xa },
    { 0x0e, 0x09, (short)0xf000, 2, 2, 0x20, 0x3e, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCommandDisabled[] = {
    { 0x15, 0xb5, 0, 0, 0, 0x10, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleTopStatusLevelNpc[] = {
    { 0x0d, 0x08, (short)0xf000, 4, 0x14, 0x34, 0x10, 0xa },
    { 0x0d, 0x0a, (short)0xf000, 7, 0x18, 0x34, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCharaStatusFrame[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x68, 0x68 },
    { 0x16, 0x00, (short)0xf000, 0, 0, 0x18, 0x68, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsBattleCharaLevel[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x48, 0xa, 0xe, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x46, 0xa, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawBattleCommandIcons(int command0, int command1, int command2, int command3)
{
    drawBattleCommandIcon(command0, 0x40, 0x80, 1);
    drawBattleCommandIcon(command1, 0x88, 0x80, 1);
    drawBattleCommandIcon(command2, 0x40, 0xa0, 1);
    drawBattleCommandIcon(command3, 0x88, 0xa0, 1);
}

THUMB void drawBattleMemberHpPercent(int x, int y, int hp, status::HaveStatusInfo* info)
{
    int index = info->haveStatus_.playerIndex_;
    getPartySortIndex(index);
    int hpMax = info->getHpMax();
    int param[2];
    param[0] = index + 0x50000000;
    param[1] = hp * 100 / hpMax;
    if (param[1] <= 0 && hp > 0) {
        param[1] = 1;
    }
    if (hp > hpMax / 4 - 1 && param[1] < 26) {
        param[1] = 26;
    }
    if (hp == 0) {
        param[1] = 0;
    }
    drawMenuParts(s_partsBattleHpPercent, param, x, y, g_menuTextColors[getBattleHpColorIndexByHp(info->getHpMax(), hp)]);
}

THUMB void drawBattleActiveMember(status::HaveStatusInfo* info, int hp, int flag)
{
    drawBattleMemberHpPercent(0, 0xa0, hp, info);
    drawBattleMemberFace(8, 0x72, info, flag);
}

THUMB void drawMonsterNamePlates(int group)
{
    int plateGroup;
    int count = BattleMonsterNamePlate::getSingleton().addCount_;
    if (count == 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        BattleMonsterNamePlate::Monster_DATA* data = BattleMonsterNamePlate::getSingleton().getMonsterData(i);
        int drawID = data->drawID;
        int y = data->height;
        plateGroup = data->group;
        int x = data->center - (data->leng >> 1);
        if (group == plateGroup || group == -1) {
            showNamePlate(i, x, y, drawID, 1);
            if (group == plateGroup) {
                drawMenuPartsAt(s_partsBattleTargetCursor, 0, x, y + 8);
            }
        } else {
            showNamePlate(i, x, y, drawID, 0);
        }
    }
}

THUMB void drawBattleCommandIcon(int command, int x, int y, int flag)
{
    int param[2] = { -1, 0 };
    switch (command) {
    case 0x01:
        param[0] = 6;
        param[1] = 0xe0000001;
        break;
    case 0x02:
        param[0] = 1;
        param[1] = 0xe0000002;
        break;
    case 0x04:
        param[0] = 9;
        param[1] = 0xe0000003;
        break;
    case 0x08:
        param[0] = 10;
        param[1] = 0xe0000004;
        break;
    case 0x10:
        param[0] = 6;
        param[1] = 0xe0000005;
        break;
    case 0x20:
        param[0] = 2;
        param[1] = 0xe0000006;
        break;
    case 0x100:
        param[0] = 2;
        param[1] = 0xe000000d;
        break;
    case 0x40:
        param[0] = 3;
        param[1] = 0xe0000007;
        break;
    case 0x80:
        param[0] = 7;
        param[1] = 0xe0000008;
        break;
    default:
        return;
    }
    if (flag == 0 && param[0] != -1) {
        drawMenuParts(s_partsBattleCommandIcon, param, x, y, g_menuTextColors[0]);
        drawMenuPartsAt(s_partsBattleCommandDisabled, 0, x, y);
    } else {
        drawMenuParts(s_partsBattleCommandIcon, param, x, y, g_menuTextColors[0]);
    }
}

THUMB void drawBattleHelpMessage(int x, int y, int message)
{
    drawMenuParts(s_partsBattleHelpMessage, &message, x, y, g_menuTextColors[0]);
}

THUMB void drawBattlePageNumber(int x, int y, int max, int page)
{
    if (max != 0) {
        int param[4] = { 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xd };
        param[0] = page + 1;
        param[2] = max + 1;
        drawMenuParts(s_partsBattlePageNumber, param, x, y - 8, g_menuTextColors[0]);
    }
}

THUMB void drawBattleItemEntry(int x, int y, int item, int flag)
{
    int param[3] = { 0, 0, (int)"\xff\xfe\xa6\x24\0" };
    param[0] = item + 0x40000000;
    param[1] = item;
    if (flag) {
        param[2] = 0xe000003c;
    }
    drawMenuParts(s_partsBattleItemEntry, param, x, y, g_menuTextColors[0]);
}

THUMB void drawBattleActionName(int x, int y, int action)
{
    int param = getActionWordIndex(action) + 0x70000000;
    drawMenuParts(s_partsBattleActionName, &param, x, y, g_menuTextColors[0]);
}

THUMB void drawBattleMemberStatusPanel(status::HaveStatusInfo* info, int index)
{
    int playerIndex = info->haveStatus_.playerIndex_;
    int param[14];
    param[0] = info->getUnk12();
    param[1] = playerIndex + 0x50000000;
    param[2] = 0xe0000016;
    param[3] = 0xe0000017;
    param[4] = (int)"\xff\xfe\xa7\x24\0";
    param[5] = 0xe0000018;
    param[6] = (int)"\xff\xfe\xa7\x24\0";
    param[7] = info->haveStatus_.level_;
    param[8] = info->haveStatus_.getHp();
    param[9] = info->haveStatus_.getHpMax();
    param[10] = info->haveStatus_.getMp();
    param[11] = info->haveStatus_.getMpMax();
    param[12] = index + 1;
    param[13] = (int)"\xff\xfe\xa8\x24\0";
    param[2] = Ov018Singleton_02173f9c::getSingleton()->getCondition(index);
    int color = Ov018Singleton_02173f9c::getSingleton()->getHPColor(index);
    int x = (index % 2) * 120 + 12;
    int y = (index / 2) * 64 + 20;
    drawMenuParts(s_partsBattleStatusPanel, param, x, y, g_menuTextColors[color]);
    if (!Ov018Singleton_02173f9c::getSingleton()->isConditionChange(index)) {
        drawMenuParts(s_partsBattleStatusPanelLevel, param, x, y, g_menuTextColors[color]);
    }
}

THUMB void drawBattleCharaStatus(int x, int y, status::HaveStatusInfo* info)
{
    getPartySortIndex(info->haveStatus_.playerIndex_);
    int color = getBattleHpColorIndex(info);
    drawMenuPartsAt(s_partsBattleCharaStatusFrame, 0, x, y);
    int level[2] = { (int)"\xff\xfe\xa8\x24\0", 0 };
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
    drawMenuParts(s_partsBattleCharaLevel, level, x, y, g_menuTextColors[color]);
    drawMenuParts(s_partsBattleCharaHpMp, status, x, y, g_menuTextColors[color]);
    drawMenuParts(s_partsBattleCharaPower, power, x, y, g_menuTextColors[color]);
}

THUMB void drawBattleMemberSelectList(int* list, int count, int page)
{
    drawMenuPartsPlain(s_partsBattleMemberSelectFrame, 0);
    int pageMax = (count - 1) / 4;
    int num = (count - 1) % 4 + 1;
    if (pageMax != page) {
        num = 4;
    }
    for (int i = 0; i < num; i++) {
        int x = i * 40 + 16;
        status::HaveStatusInfo* info = getPartyMemberStatusInfo(list[page * 4 + i]);
        drawBattleMemberIcon(x, 0x70, info->getUnk12());
        drawBattleMemberConditionMarks(info, x, 0x70);
    }
    int param = 0xd;
    if (pageMax > 0) {
        drawMenuParts(s_partsBattleMemberSelectArrow, &param, 0xc4, 0x80, g_menuTextColors[0]);
    }
}

THUMB void drawBattleMemberConditionMarks(status::HaveStatusInfo* info, int x, int y)
{
    int param[3] = { (int)" ", (int)" ", (int)" " };
    getPartySortIndex(info->haveStatus_.playerIndex_);
    int curse = 0;
    int count = info->haveItem_.getMaxCount();
    for (int i = 0; i < count; i++) {
        if (info->haveItem_.isEquipment(i) == 1 && status::UseItem::isCurse(info->haveItem_.getItem(i))) {
            curse = 1;
        }
    }
    if (info->isDeath()) {
        param[0] = 0xe0000037;
    } else {
        if (info->statusChange_.isEnable(status::StatusChange::StatusPoison) ||
            info->statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
            param[0] = 0xe0000038;
        }
        if (info->isSpell() || curse) {
            param[1] = 0xe0000039;
        }
    }
    drawMenuParts(s_partsBattleConditionMarks, param, x, y, g_menuTextColors[getBattleHpColorIndex(info)]);
}

THUMB void drawBattleCancelButton()
{
    int param = 5;
    drawMenuPartsPlain(s_partsBattleCancelButton, &param);
}

THUMB void drawBattleTopStatusWindow(status::HaveStatusInfo* info, int a, int b, int c, int index)
{
    setMenuDrawOffset(0, 0);
    int x = index * 64;
    drawMenuPartsAt(s_partsBattleTopStatusFrame, 0, x, 0x78);
    int param[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        param[i] = 0;
    }
    int color = Ov018Singleton_02173f9c::getSingleton()->getHPColor(index);
    param[0] = info->haveStatus_.playerIndex_ + 0x50000000;
    param[1] = 0xe0000014;
    param[2] = 0xe0000015;
    param[3] = 0xe0000016;
    param[4] = (int)"\xff\xfe\xa8\x24\0";
    param[5] = a;
    param[6] = b;
    param[7] = c;
    param[3] = Ov018Singleton_02173f9c::getSingleton()->getCondition(index);
    if (!Ov018Singleton_02173f9c::getSingleton()->isConditionChange(index)) {
        drawMenuParts(s_partsBattleTopStatusLevel, param, x, 0x78, g_menuTextColors[color]);
    }
    drawMenuParts(s_partsBattleTopStatus, param, x, 0x78, g_menuTextColors[color]);
}

THUMB void drawBattleActionHistory(int index, int value, int message, int color)
{
    setMenuDrawOffset(0, 0);
    int x = index * 64;
    if (message != -1) {
        int param[3] = { 0, (int)"\xff\xfe\xbe\x24\0", 0 };
        param[2] = message;
        param[0] = value;
        drawMenuParts(s_partsBattleActionHistory, param, x, 0x10, g_menuTextColors[color]);
    } else if (value != -1) {
        drawMenuParts(s_partsBattleActionHistoryValue, &value, x, 0x10, g_menuTextColors[color]);
    }
}

THUMB void drawBattleMemberIconInSlot(int x, int y, int value, int type)
{
    switch (type) {
    case 0:
        drawMenuPartsAt(s_partsBattleMemberIconSlot0, &value, x, y);
        break;
    case 1:
        drawMenuPartsAt(s_partsBattleMemberIconSlot1, &value, x, y);
        break;
    case 2:
        drawMenuPartsAt(s_partsBattleMemberIconSlot2, &value, x, y);
        break;
    case 3:
        drawMenuPartsAt(s_partsBattleMemberIconSlot3, &value, x, y);
        break;
    }
}

THUMB void drawBattleMpCost(int mp, int useMp)
{
    drawMenuPartsAt(s_partsBattleMpCostFrame, 0, 0x88, 0xa0);
    int param[4] = { 0xe0000018, 0, (int)"\xff\xfe\xa7\x24\0", 0 };
    param[1] = useMp;
    param[3] = mp;
    drawMenuParts(s_partsBattleMpCost, param, 0x88, 0xa0, g_menuTextColors[0]);
}

// DQV: the status screen's page number (page and pages counted from 0)
THUMB void drawBattleStatusPage(int page, int maxPage)
{
    int param[5] = { 0, (int)"\xff\xfe\xa7\x24\0", 0, 0xd, 0 };
    param[0] = page + 1;
    param[2] = maxPage + 1;
    if (maxPage != 0) {
        drawMenuParts(s_partsBattleStatusPage, param, 0xd0, 0x78, g_menuTextColors[0]);
    }
    drawMenuFrame(0, 0x70, 0x100, 0x30, -1);
}

// DQV: the status screen's first block: name, HP and MP, level, type
THUMB void drawBattleStatusMain(int hp, int mp, int hpMax, int mpMax, int condition, int level, int member, int kind)
{
    MemberStore* store = &g_MemberStore[member];
    int param[18];
    param[0] = store->unk_00 + 0x50000000;
    param[1] = (int)"\xff\xfe\xac\x24\0";
    param[2] = 0xe0000066;
    param[3] = kind + 0x60000000;
    param[4] = 0xe0000113;
    param[5] = (int)"\xff\xfe\xa8\x24\0";
    if (condition == 2) {
        param[6] = (int)"???";
    } else if (condition == 0) {
        param[6] = 0xe0000114;
    } else if (condition == 1) {
        param[6] = 0xe0000115;
    }
    param[7] = 0xe0000118;
    param[8] = (int)"\xff\xfe\xa8\x24\0";
    param[9] = 0xe0000014;
    param[10] = hp;
    param[11] = (int)"\xff\xfe\xa7\x24\0";
    param[12] = hpMax;
    param[13] = 0xe0000015;
    param[14] = mp;
    param[15] = (int)"\xff\xfe\xa7\x24\0";
    param[16] = mpMax;
    switch (store->charaIndex_) {
    case 0x3a:
        param[3] = 0xe000010b;
        break;
    case 0x3b:
        param[3] = 0xe000010b;
        break;
    case 0x52:
        param[3] = 0xe000010c;
        break;
    }
    int icon = store->unkfunc_02032c7c();
    int levelParam = level;
    drawMenuPartsColored(s_partsBattleStatusMain, param, g_menuTextColors[getBattleHpColorIndexByHp(hpMax, hp)]);
    drawMenuPartsAt(s_partsBattleStatusIcon, &icon, 6, 0x28);
    drawMenuPartsColored(s_partsBattleStatusLevel, &levelParam, g_menuTextColors[getBattleHpColorIndexByHp(hpMax, hp)]);
    drawMenuFrame(0, 0, 0x98, 0x70, 0x18);
}

// DQV: the status screen's abilities
THUMB void drawBattleStatusAbility(short hp, unsigned short hpMax, unsigned short strength, unsigned short agility,
                                   unsigned short protection, unsigned short wisdom, unsigned short luck,
                                   unsigned short attack, unsigned short defence)
{
    int kind[7] = { 2, 3, 4, 5, 6, 0, 1 };
    unsigned short value[7] = { strength, agility, protection, wisdom, luck, attack, defence };
    for (int i = 0; i < 7; i++) {
        int param[3] = { 0, (int)"ÿþ¨$\0", 0 };
        param[0] = getStatName(kind[i]);
        param[2] = value[i];
        drawMenuParts(s_partsBattleStatusAbility, param, 0, i * 14, g_menuTextColors[getBattleHpColorIndexByHp(hpMax, hp)]);
    }
    drawMenuFrame(0x98, 0, 0x68, 0x70, -1);
}

THUMB void drawBattleMemberIcon(int x, int y, int icon)
{
    drawMenuPartsAt(s_partsBattleMemberIcon, &icon, x, y);
}

// DQV: the status screen's items, two columns
THUMB void drawBattleStatusItems(status::BaseHaveItem* items, int hp, int hpMax)
{
    int x;
    int y;
    setMenuDrawOffset(0, 0);
    int count = items->getCount();
    int param = 0;
    for (int i = 0; i < count; i++) {
        param = items->getItem(i) + 0x40000000;
        x = (i % 2) * 120;
        y = (i / 2) * 16;
        if (items->isEquipment(i) == 1) {
            int mark = 0xe000003c;
            drawMenuParts(s_partsBattleItemEquippedMark, &mark, x, y, g_menuTextColors[getBattleHpColorIndexByHp(hpMax, hp)]);
        }
        drawMenuParts(s_partsBattleItemName, &param, x, y, g_menuTextColors[getBattleHpColorIndexByHp(hpMax, hp)]);
    }
    drawMenuFrame(0, 0, 0xf0, 0x60, -1);
}

// DQV: the status screen's spells, three columns
THUMB void drawBattleStatusSpells(status::HaveAction* actions, int hp, int hpMax)
{
    setMenuDrawOffset(0, 0);
    int param = 0;
    int count = actions->getCount();
    for (int i = 0; i < count; i++) {
        param = actions->getAction(i) + 0x70000000;
        int color = getBattleHpColorIndexByHp(hpMax, hp);
        drawMenuParts(s_partsBattleSpellName, &param, (i % 3) * 80, (i / 3) * 12, g_menuTextColors[color]);
    }
    drawMenuFrame(0, 0x60, 0x100, 0x60, -1);
}

THUMB void drawBattleMemberFace(int x, int y, status::HaveStatusInfo* info, int flag)
{
    int index = info->haveStatus_.playerIndex_;
    if (flag == 1) {
        int icon = info->getUnk12();
        drawMenuPartsAt(s_partsBattleMemberFace, &icon, x, y);
        BattleMenuFace::getSingleton()->setDisplayOn(index, x, y);
    } else {
        BattleMenuFace::getSingleton()->setDisplayOff(index);
    }
}

THUMB int getBattleHpColorIndex(status::HaveStatusInfo* info)
{
    info->getHp();
    if (info->isDeath()) {
        return 2;
    }
    if (info->setNearDeath()) {
        return 1;
    }
    return 0;
}

THUMB int getBattleHpColorIndexByHp(int hpMax, int hp)
{
    if (hp == 0) {
        return 2;
    }
    if (hp <= hpMax / 4 - 1) {
        return 1;
    }
    return 0;
}

THUMB void drawBattleRootMenu()
{
    drawBattleCommandIcons(1, 2, 4, 8);
}

THUMB void drawBattleActionMenu(int flag)
{
    int chara = Ov018Singleton_02173f9c::getSingleton()->activeChara_;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(chara);
    drawBattleActiveMember(info, Ov018Singleton_02173f9c::getSingleton()->status_[chara].hp, 1);
    int command0 = (flag & 0x10) ? 0x10 : 0;
    int command1 = (flag & 0x20) ? 0x20 : 0;
    if (flag & 0x100) {
        command1 = 0x100;
    }
    int command2 = (flag & 0x40) ? 0x40 : 0;
    int command3 = (flag & 0x80) ? 0x80 : 0;
    drawBattleCommandIcons(command0, command1, command2, command3);
    drawMonsterNamePlates(-1);
    drawBattleCancelButton();
}

// not in DQV (never called, its linker removed it): it stands for the code that used the NPC
// level lists (DQIV drew them for guests in battle) and two message tables, which DQV's file
// still has in its data; their place in the file sets the order of the others
THUMB void unkfunc_unused_12(int index, int type, int* param, int x, int y)
{
    int messageB[10] = { 0xe0000027, 0xe000002b, 0xe0000029, 0xe0000028, 0xe000002a, 0xe0000026, 0xe0000025, 0xe0000024, 0xe0000023, 0 };
    int messageA[10] = { 0xe0000031, 0xe0000035, 0xe0000033, 0xe0000032, 0xe0000034, 0xe0000030, 0xe000002f, 0xe000002e, 0xe000002d, 0 };
    param[7] = (type == 0) ? messageA[index] : messageB[index];
    drawMenuParts(s_partsBattleStatusPanelLevelNpc, param, x, y, g_menuTextColors[0]);
    drawMenuParts(s_partsBattleCharaLevelNpc, param, x, y, g_menuTextColors[0]);
    drawMenuParts(s_partsBattleTopStatusLevelNpc, param, x, y, g_menuTextColors[0]);
}
