#pragma once
#include "globaldefs.h"

// battle menu page drawing: action / magic / item lists, tactics, formation and party pages
void drawAttackTargetMenu();                    // DQV: no group
void drawItemMenu(int* items, int count, int page);
void drawItemUseEquipMenu(int* items, int count, int page);
void drawItemUseOnPartyMenu();
void drawItemUseOnEnemyMenu();                  // DQV: no group
void drawEnemyListMenu(int group);              // DQV (the name is ours)
void drawMagicMenu(int* actions, int count, int page);
void drawMagicOnEnemyMenu();                    // DQV: no group
void drawMagicOnPartyMenu();
void drawTacticsMemberMenu();
void drawTacticsSelectMenu();
void drawFormationMenu();
void drawFormationChangeMemberMenu();
void drawFormationChangeTargetMenu(int* list, int count, int page);
void drawFormationAllMenu(int* list, int count, int* order, int orderCount);
void drawPartyHpPercents();
void drawBattleStatusScreen(int page, int maxPage, int member);  // DQV (the name is ours)
void drawEnemyTargetSelect(int group);
void drawPartyTargetSelect();
void drawItemList(int* items, int count, int page);
void drawAttackCommandButton();
void drawMagicCommandHeader();
void drawItemCommandHeader();
void drawTacticsCommandButton();
void drawFormationCommandButton();
void drawFormationMemberIcons(int* list, int count);
void drawSelectedCharaHp(int chara);
void drawMemberIcon(int x, int y, int index);
void drawBattleHistory(int chara);
void drawCharaBattleSpellList(int* actions, int count, int chara);
