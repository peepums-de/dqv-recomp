#pragma once
#include "globaldefs.h"

// town menu screen drawing (each one combines the window drawings of TownMenuDraw)
// DQV (ov019 0x02172EF0-0x021742B8): the screens read the player control
// and take whether the message window is open
void drawRootMenuScreen(int messageOpen);
void drawItemCharaSelectScreen(int messageOpen);
void drawItemSelectScreen(int messageOpen, int page);
void drawItemCommandScreen(int messageOpen, int sound, int itemID, int page);
void drawItemUseTargetScreen(int messageOpen, int itemID, int page);
void drawItemTargetCharaScreen(int messageOpen);
void drawItemTargetItemScreen(int messageOpen);
void drawMagicCasterScreen(int messageOpen);    // DQV: the caster list (TownMenu_MAGIC_ROOT)
void drawMagicRootScreen(int messageOpen);
void drawWarpTownSelectScreen(int messageOpen, int page);
void drawMagicCharaSelectScreen(int messageOpen, int page);
void drawStatusMainPage(int page);
void drawStatusSpellPage(int page);
void drawStatusPartySummaryScreen(int index, int type, int page);
void drawStatusMoneyScreen(int page);
void drawOperationRootScreen(int messageOpen);
void drawItemSortScreen(int messageOpen, int mode);    // DQV (DqvItemSortMenu)
void drawTacticsScreen(char* chara, int index);
void drawTacticsSelectScreen(char* chara, int index, int active);
void drawShiftPartyScreen(char* select, char* list, int active, int count);
void drawEquipMemberScreen(int messageOpen);    // DQV (DqvEquipMemberMenu)
void drawEquipScreen(short* list, int count, int itemType, int button);
void unkfunc_dqv_ov019_02173940(int a);         // DQV: calls unkfunc_dqv_ov019_02172ad0 (no caller found)
void drawItemMenuHeader(int member, int flag, int mode, int fukuro);
void drawMagicMenuHeader(int member);
void drawStatusMenuHeader(int index, int page);
void drawEquipMenuHeader(int member);           // DQV
void drawCharaSelectWindow(int mode, int flag);
void drawStatusPartyIcons(int page);
void drawCharaItemList(int member, int target);
void drawItemListPage(int member, int page, int target);
void drawPartyHpMpList(int page);
void drawPartyHpMpListBattle(int page);
void drawFieldSpellList(int member);
void drawTacticsCommandList();
void drawSortSettingList();                     // DQV
void drawPartyOrderIcons(char* order, int mode);
void drawPartyTacticsList(char* order);
void drawEquipItemList(int member, short* list, int count, int page);
void drawEquipItemInfo(int member, int index, int itemType, int button);
void drawSettingScreen();                       // DQV (TownMenu_OPERATION_SETTING)
