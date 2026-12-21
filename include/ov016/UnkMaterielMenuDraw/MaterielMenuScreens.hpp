#pragma once
#include "globaldefs.h"

// materiel menu screen drawing (each one combines the window drawings of MaterielMenuDraw)
void drawShopRootScreen();
void drawShopBuyScreen(int flag);                // DQV: ov019 0x0217BE4C (DQIV: the bag's counts too)
void drawShopWhoseScreen(int flag);
void drawShopWhoSellScreen();
void drawShopSellItemScreen(int flag);           // DQV: ov019 0x0217BED8
void drawShopSellSackScreen();
void drawShopSellQuantityScreen(int quantity);
void drawShopScreen();
void drawChurchScreen(int activeCommand, int firstFlag);
void drawChurchMiracleScreen(int count);
void drawChangeGiftScreen();
void drawBankRootScreen();
void drawBankAmountScreen(int a, int b, int money);
void drawCoinSaleroomScreen(int coin, int flag);
void drawPokerHighLowScreen(int coin, int flag);
void drawSlotCoins(int coin, int flag);
void drawPokerBetScreen(int coin, int bet, int flag);  // DQV: the poker bet screen
void drawPokerCardsScreen(int mode, int coin, int bet, int* hold, int flag);  // DQV: the poker cards screen (mode 1: with the HOLD labels)
void drawPokerDoubleUpScreen(int mode, int coin, int bet, int flag);  // DQV: the poker double-up screen
void drawMonsterBookScreen();                      // DQV: ov019 0x0217C368 (DQIV: names and flags)
void drawMonsterBookDetailScreen(int monster);      // DQV: ov019 0x0217C370
void drawPresentExpScreen(int activeChara, int extraExp);
void drawHostageScreen();
void drawColosseumScreen();
void drawNeneSellScreen();
void drawNeneStorageScreen(int count, int page, int pageMax);
void drawChapterTitleScreen(int chapter, int chapterEnd);
void drawTagModeRootScreen();
void drawTagModeTenantScreen(int count, int page, int pageMax, int index, int flag, int select);
void drawTagModeTenantListScreen(int mode, int count, int page, int pageMax, int index);
void drawTagModeAmbassadorScreen(int mode, int active, int page, int value);
void drawNameEditScreen(int mode, int active);
void drawSideJobScreen();
void drawMoneyAndPartyWindows();
