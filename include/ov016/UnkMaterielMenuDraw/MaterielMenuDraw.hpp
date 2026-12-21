#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PlayerStatus.hpp"

// materiel menu window drawing (shop, bank, church, picture book, extra menus); DQV's (ov019
// 0x02178d6c-0x0217be3c): the member is an index (DQV's accessors), the item a DqvMaterielMenuState's
int getGoodsRecord(int index);      // DQV: the goods' MeisanhinData record
int isGoodsCollected(int item);       // DQV: the goods' "collected" flag
int unkfunc_dqv_ov019_02178f7c(int index);      // DQV: a message by index (2-11)
void drawShopRootCommands(int bank, int type);
void drawShopEquipCompare();
void drawShopHeldCounts();
void drawShopSackCount(int item);
void drawShopItemKind();
void drawShopBuyList(int flag);
void drawCharaItemNames();
void drawShopGiveCompare(int itemID);           // DQV: 0 for the shop's item
void drawPartyIcons(int y, int flag);
void drawSellPriceList();
void drawItemPage(int flag);
void drawSellPrice(int flag);
void drawItemPageNumber(int flag);      // DQV: the item pages' number (DQIV: unkfunc_0201e234)
void drawItemDetail(int item, int flag);
void drawSellQuantity(int quantity);
void drawPokerPayTable();              // DQV: the poker's pay table
void drawPokerCoins(int coin, int getCoin, int flag, int type);
void drawHighLowCommands(int win);
void drawPokerBetButtons(int* flags);    // DQV: the poker's bet buttons
void drawMonsterBookPage();                     // DQV: the page from DqvMaterielMenuState
void drawMonsterBookDetail(int monster);
void drawChurchCommands();
void drawBankDigits(int money, int flag);
void drawActiveCharaHp(int flag);
void drawCommandForMember(int command, int monster);  // DQV: a command and the member it is for
void drawCommandCursor(int x, int y);  // DQIV's drawCommandCursor
void drawNameEntryMemberIcon(int member, int y);     // DQV: a member's icon (name entry)
void drawNameEntryEnvoyIcon(int icon, int y);       // DQV: an envoy's icon (name entry)
void drawNameAndHpPercent(int member, int x, int y);  // DQV: name and HP in percent
void drawMenuMemberIcon(int icon, int x, int y);    // DQV: a member's icon
void drawNumberAndConditionMarks(int member, int x, int y);  // DQV: number and condition marks
void drawMemberStats(int member, int x, int y);  // DQV: level, HP, MP, attack, defence
void drawSlimeRacePair(int first, int second, int odds, int coins, int x, int y, int lit);  // DQV: a slime race pair
void drawSlimeRaceNumber(int slime, int x, int y, int lit);  // DQV: a slime race number
void drawSlimeRacePairs(int mode, int x, int y, int flag);  // DQV: the slime race's pairs
void drawValueBox(int value, int x, int y);   // DQV: a value in a box
void unkfunc_dqv_ov019_0217a9f8(int number, int item, int count, int x, int y);  // DQV
void drawTagModeRootMenu();
void drawTagModeIconGrid(int page, int value);
void drawTagModeTenantList(int page, int pageMax, int flag);
void drawTagModeTenantDetail(int index, int mode);
void drawEnvoyCard(int index, int mode, int flag);     // DQV: an envoy's card
void drawEnvoyTitles(int page);      // DQV: the envoy's titles
void drawTitleNameNumber(int number);    // DQV: title, name and number
void drawEnvoyGreeting();              // DQV: the envoy's greeting
void drawCatalogueGoods(int list);      // DQV: the specialty catalogue's goods
void drawCatalogueDetail();              // DQV: the catalogue's detail page
void drawTownSpecialty(int town);      // DQV: a town's specialty
void drawValueCommands();              // DQV: four commands under a value
void drawHeroItemHelp();              // DQV: the hero's item's help line
void drawChurchSixCommands();              // DQV: the church's six commands
void drawPartyIconPages(int page, int pageMax, int monster);   // DQV: the party's icons, five a page
void drawMemberIconPages(int page, int pageMax, short* members, int count);  // DQV: twelve a page
void drawCursorMemberStatus();              // DQV: the cursor's member's status
void drawLuidaCommands();              // DQV: Luida's commands
void drawShopItemHeader(int member);
int getShopEquipCompare(int member, int* param, int item);
int getShopHeldCount(int member, int* param, int item);
int getSellListRow(int* param, int member, int index);
void drawNameEditName(unsigned char* name, int flag);
void splitCommentLines(char* line1, char* line2, char* line3, char* comment);
