#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/status/HaveStatusInfo.hpp"

// town menu window drawing (root, item, magic, status, operation menus)
// DQV (ov019 0x021715B4-0x02172EF0, not decompiled yet): members are
// indices; the signatures are DQV's where the screens call them
void drawRootMenuButtonFrames(int x, int y, int flag);
void drawRootMenuCommands(int type, int x);
void drawPartyMemberIcon(int member, int x, int y);    // -2: DQIV's drawSpecialCharaIcon
void drawCharaItemNameList(int member);
void drawBagItemNameList();
void drawActiveCharaNameBar(int member, int mode, int fukuro, int flag);
void drawTargetCharaNameBar(int member);
void drawItemSlot(int item, int x, int y);
void drawBagItemSlot(int item, int index, int x, int y);
void drawItemEquippedMark(int index);
void drawPageIndicatorWide(int x, int pageMax, int page);
void drawPageIndicator(int x, int pageMax, int page, int flag);
void drawMenuDescription(int index, int flag, int mode);
void drawItemUsageInfo(int item);
void drawEquipCompareWindow(int member, int item, int itemType, int flag, int mode, int button);
void drawItemUseCommands(int mode);
void drawPartyIconRow(int mode, int flag);
void drawCharaSummaryPanel(int member, int index, int page);
void drawCasterMpBar(int member, int mp, int useMp);
void drawTownSpellList(int member);
void drawSpellName(int x, int y, int value, int member);
void drawRuraTownList(int page);
void drawCarriageOrderNumber(int number, int x, int y, int index);
void drawMenuHeaderText(int x, int y, int value);
void drawCommandLabel(int x, int y, int value);
void drawCharaTacticsRow(int member, int x, int y);
void drawTacticsOptions();
void drawShiftPartyIconList(char* order, char* list, int count);
void drawShiftPartyFrontSlots(char* order);
void drawEquipTitle(int type);
void drawEquipTypeTitle(int itemType);
void unkfunc_dqv_ov019_02172728();              // the setting screen's (DQIV: drawSettingTitle?)
void unkfunc_dqv_ov019_02172804();              // the shift screen with no member (DQIV's unkfunc_0217ccac)
void drawTownCommandCursor(int x, int y);
void drawItemTargetInfo(int member, int item, int flag);
void drawChooseCharaPrompt(int mode);
void drawSpellOrTownSelectPrompt(int mode);
void unkfunc_dqv_ov019_02172ad0(int a);
