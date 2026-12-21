#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"
#include "ov015/btl/BattleMenuPlayerControl.hpp"
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov015/btl/MenuTemplate_battle.hpp"
#include "ov015/btl/BattleMenuDrawCommon.hpp"
#include "ov015/btl/BattleMenuScreenDraw.hpp"

struct BattleMenu_NGMESSAGE : menu::MenuBase
{
    enum RETURN_MENU {
        MENU_ROOT = 0,
        MENU_ACTIONMENU = 1
    };

    int messageID_;                     /* 0x1C */
    int returnPos_;                     /* 0x20 */
    RETURN_MENU returnMenu_;            /* 0x24 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

struct BattleMenuSub_HISTORY : menu::MenuBase
{
    int select_;                        /* 0x1C */
    int history_;                       /* 0x20 */
    int update_;                        /* 0x24 */
    int isRedraw_;                      /* 0x28 */
    int commandChara_;                  /* 0x2C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

struct BattleMenu_ROOT : menu::MenuBase
{
    static const short MEMBER_MAX = 4;
    static const short CANCEL_WAIT_TIME = 8;
    static const short EXIT_WAIT_TIME = 120;
    static const short LAST_QUEST = 5;

    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    CursorMoveGridLoop navigator_;     /* 0xE4 */
    short cancelWait_;                       /* 0xF0 */
    int isCancelWait_;                         /* 0xF4 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

struct BattleMenu_ACTIONMENU : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem pageItem_;           /* 0x80 */
    menu::MenuItem cancelItem_;         /* 0xE4 */
    int activeCharacter_;               /* 0x148 */
    int unk_14c;                        /* 0x14C */
    CursorMoveGridLoop navigator_;     /* 0x150 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int getUseActionNum(int* first);    // DQV: also the index of the first battle spell
    void selectAttack();
    void selectMagic();
    void selectItem();
    void selectDefence();
    bool isAllTargetWeapon(int item);   // DQV (the name is ours)
};

struct BattleMenu_MAGIC2PARTY : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    int partyMax_;                      /* 0xE4 */
    int unk_e8;                         /* 0xE8 */
    int magic_;                         /* 0xEC  */
    int activeMagicPos_;                /* 0xF0  */
    CursorMoveGridLoop navigator_;     /* 0xF4 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool isReviveMagic(int action);     // DQV (the name is ours)
};

struct BattleMenu_ITEMUSE2PARTY : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    int activeChara_;                         /* 0xE4 */
    int activeItem_;                         /* 0xE8 */
    int partyMax_;                         /* 0xEC */
    CursorMoveGridLoop navigator_;     /* 0xF0 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();    bool isReviveItem(int item);        // DQV (the name is ours)
};

struct BattleMenu_ARRAYMENU : menu::MenuBase
{
    int cursorPos_;                         /* 0x1C */
    menu::MenuItem menuItem_;           /* 0x20 */
    menu::MenuItem cancelItem_;         /* 0x84 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int judgeArray();                   // DQV (the names are ours): 0 can, 1 or 2 cannot
    int judgeArrayInCarriage();
    void selectArray();
};

struct TOUCHRECT
{
    short x;
    short y;
    short width;
    short height;
    short group;
};

// DQV's layout: the confirmation shown with the enemy list (gBattleMenu_ov018_02178b1c)
struct BattleMenu_ATTACK : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    int unk_80[2];                      /* 0x80  (DQV's code does not use them; 0x88 in all) */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void decide();                      // DQV (the name is ours)
};

struct BattleMenu_MAGIC2ENEMY : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    int activeChara_;                   /* 0xE4 */
    int activeMagic_;                   /* 0xE8 */
    int activeMagicPos_;                /* 0xEC */
    int activeMagicIndex_;              /* 0xF0 */
    int enemyNumMax_;                   /* 0xF4 */
    int monsterMask_;                         /* 0xF8 */
    TOUCHRECT touchRect_[12];           /* 0xFC */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// DQV's layout: the confirmation shown with the enemy list (gBattleMenu_ov018_02178b1c), as for
// spells; the words between 0x80 and 0x148 are not used by its code
struct BattleMenu_ITEMUSE2ENEMY : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    int unk_80[50];                     /* 0x80 */
    int activeChara_;                   /* 0x148 */
    int activeItem_;                    /* 0x14C */
    int unk_150;                        /* 0x150 */
    int unk_154;                        /* 0x154 */
    int active_;                        /* 0x158 */
    int unk_15c;                        /* 0x15C */
    int closed_;                        /* 0x160 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void decide();                      // DQV (the names are ours)
    void select();
    int checkCancel();
    void setItem(int chara, int item);
};

struct BattleMenu_ARRAY_CHANGE : menu::MenuBase
{
    int phase_;                         /* 0x1C */
    int prevPhase_;                         /* 0x20 */
    int targetPos_;                         /* 0x24 */
    menu::MenuItem menuItem_;           /* 0x28 */
    menu::MenuItem targetItem_;              /* 0x8C */
    menu::MenuItem pageItem_;              /* 0xF0 */
    menu::MenuItem cancelItem_;         /* 0x154 */
    CursorMoveGridLoop memberNavigator_;        /* 0x1B8 */
    CursorMoveGridLoop targetNavigator_;        /* 0x1C4 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int unkfunc_0216f37c();
    int unkfunc_0216f3c4();
    int unkfunc_0216f4cc();
};

// DQV's layout: members of type 3 stay in front (fixedNum_); the names after menuUpdate are ours
struct BattleMenu_ARRAY_ALL : menu::MenuBase
{
    int newOrder_[4];                   /* 0x1C */
    int selectNum_;                     /* 0x2C */
    int fixedNum_;                      /* 0x30 DQV */
    int unk_34[25];                     /* 0x34 */
    menu::MenuItem menuItem_;           /* 0x98 */
    menu::MenuItem cancelItem_;         /* 0xFC */
    CursorMoveGridLoop navigator_;     /* 0x160 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void drawList();
    void drawSpells();
    bool isCarriageUsable();
    int getMemberCount();
    void addOrder(int member);
    void removeLast();
    void decide();
    int canAct();
};

struct BattleMenu_TACTICSMENU : menu::MenuBase
{
    int phase_;                         /* 0x1C */
    int prevPhase_;                         /* 0x20 */
    int memberPos_;                         /* 0x24 */
    int tacticsPos_;                         /* 0x28 */
    int memberList_[10];                     /* 0x2C */
    int memberNum_;                         /* 0x54 */
    int unk_58[25];                     /* 0x58 */
    menu::MenuItem menuItem_;           /* 0xBC */
    menu::MenuItem tacticsItem_;             /* 0x120 */
    menu::MenuItem cancelItem_;         /* 0x184 */
    CursorMoveGridLoop memberNavigator_;        /* 0x1E8 */
    CursorMoveGridLoop tacticsNavigator_;        /* 0x1F4 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int unkfunc_0216fb88();
    void unkfunc_0216fbdc();
    int unkfunc_0216fc4c();
    void unkfunc_0216fc98();
    void unkfunc_0216fcec();
};

struct BattleMenu_ITEM : menu::MenuBase
{
    int activeChara_;                         /* 0x1C */
    int unk_20;                         /* 0x20 */
    menu::MenuItem menuItem_;           /* 0x24 */
    menu::MenuItem cancelItem_;         /* 0x88 */
    menu::MenuItem pageItem_;              /* 0xEC */
    CursorMoveGridLoop navigator_;     /* 0x150 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectUseItem();
    int isSelectEquipEnable();          // DQV: canPartyMemberEquip's int
};

// DQV: overlay 18's player control (DQIV: btl::BattleMenuPlayerControl; 0x3A4 bytes, its object at
// 0x0217932C). The history keeps message ids or, for disguised monsters, pointers to its name buffers
struct Ov018Singleton_02173f9c {
    struct Record {
        int chara;                              // 0x00 the member's character
        int flag;                               // 0x04 1: a member of type 5 (the action menu sits lower)
        int first;                              // 0x08 the history's first line
        int second;                             // 0x0C the history's second line
        short itemId;                           // 0x10 the item chosen (from second)
        short targetGroup;                      // 0x12
    };
    struct Status {
        int condition;                          // 0x00 the condition's message
        int conditionChange;                    // 0x04
        short hp;                               // 0x08
        short mp;                               // 0x0A
        short lv;                               // 0x0C
        short hpColor;                          // 0x0E
    };

    int activeChara_;                           // 0x00
    int targetChara_;                           // 0x04
    int activeItem_;                            // 0x08
    int activeMagic_;                           // 0x0C
    int unk_10;                                 // 0x10
    Record records_[4];                         // 0x14 per member
    Status status_[4];                          // 0x64 per member
    char groupName_[0x100];                     // 0xA4 a disguised monster's name (group 0)
    char otherGroupName_[0x100];                // 0x1A4 (other groups)
    char targetName_[0x100];                    // 0x2A4 (a target picked from the list)

    static Ov018Singleton_02173f9c* getSingleton();
    int getCondition(int index) { return status_[index].condition; }
    int getHPColor(int index) { return (index < 0) ? 0 : status_[index].hpColor; }
    bool isConditionChange(int index) { return status_[index].conditionChange; }
    int getPlayerItemId();
    void clear();
    void setup();
    int makePlayerHistory();
    int resetPlayerHistory(int playerNum);
    void setNoSelectHistory(int index);
    void setAttackHistory();
    void setDefenceHistory();
    void setUseItemHistory();
    void setUseActionHistory();
    bool flashStatus(int memberNum);
    bool flashHP(int memberNum);
    bool flashMP(int memberNum);
    bool flashHPColor(int memberNum);
    int flashCondition(int memberNum);
    int isFlashCondition(int memberNum, int check);
    int getTargetGroup();
    void setTargetGroup(int group);
    void clearTargetMonsterGroup();
    void setMagicPosition(int pos);
    int getMagicPosition();
    void setMonsterFlag(int memberNum);         // DQV (the names of these two are ours)
    int sortHistory();
};

struct BattleMenuJudge
{
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    int playerMaxNum_;                  /* 0x08 */
    int minadeinFlag_;                  /* 0x0C */
    TOUCHRECT touchRect_[12];           /* 0x10 */

    static BattleMenuJudge* getSingleton();
    void turnSetup();
    void baseSetup();
    void setAttack(int group);
    void setMagicEnemy(int magic, int group);
    void setMagicParty(int magic, int target);
    void setItemEnemy(int item, int group);
    void setItemEnemyAll(int item);
    void setItemParty(int item, int target);
    void setItemPartyAll(int item);
    bool judgeNextChara();
    bool judgeBackChara();
    void backActionMenu(int page);
    bool judgeBattleArrayChange();
    int getPlayerIndex() { return Ov018Singleton_02173f9c::getSingleton()->activeChara_; }
    void setNextPlayer();
    void setPrevPlayer();
    int getMonsterTouchRect(TOUCHRECT* rect);
    int getLiveMonsterID();
    bool isCommandingPlayer(int index);
};

// DQV: the monster-join scene after a battle (names ours), opened by MenuAPI::openBattleMenuOv018
struct BattleMenu_MonsterJoin : menu::MenuBase
{
    int member_;                        /* 0x1C the member picked to leave (a record index) */
    int unk_20;                         /* 0x20 getMemberStoreInUse's */
    int partyIndex_;                    /* 0x24 that member's party index */
    int monster_;                       /* 0x28 the monster (g_monster.unkfunc_dqv_0212a734: the one that may join) */
    int monsterKind_;                   /* 0x2C its record's byte 0x1E */
    int newMember_;                     /* 0x30 the joining monster's record (peekMemberStoreRecord) */
    int joinWagon_;                     /* 0x34 room in the wagon only (four members out) */
    int joinParty_;                     /* 0x38 room in the party */
    int swapItems_;                     /* 0x3C a member leaves for the new one */
    int state_;                         /* 0x40 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int updateMessage();
    void updateState();
    void selectMember();
    int getMemberRecord(int nth);
    int getMemberIndex(int nth);
};

// DQV: overlay 18's icon-row picker, opened by the monster-join menu (names ours): a row
// of five icons, the first plus one per member of type 5; it reports the pick to the player control
struct BattleMenu_ov018_02177f94 : menu::MenuBase
{
    int monster_;                       /* 0x1C */
    int monsterKind_;                   /* 0x20 the monster's record, byte 0x1E */
    int unk_24;                         /* 0x24 peekMemberStoreRecord's */
    int count_;                         /* 0x28 */
    int list_[8];                       /* 0x2C */
    int selected_;                      /* 0x4C */
    int cancelled_;                     /* 0x50 */
    int decided_;                       /* 0x54 */
    int unk_58;                         /* 0x58 */
    menu::MenuItem menuItem_;           /* 0x5C */
    CursorMoveGridLoop navigator_;     /* 0xC0 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void select();
};

// DQV: overlay 18's enemy list, shown under the attack, spell and item confirmations (DQIV's
// MAGIC2ENEMY less one word; names after menuUpdate are ours)
struct BattleMenu_ov018_02178b1c : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    int enemyNumMax_;                   /* 0xE4 */
    int group_;                         /* 0xE8 the group under the cursor */
    int oldActive_;                     /* 0xEC */
    int monsterMask_;                   /* 0xF0 */
    int closeRequest_;                  /* 0xF4 the confirmations set it when they close */
    TOUCHRECT touchRect_[12];           /* 0xF8 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void nextTarget(int i);
    void prevTarget(int i);
    void select();
    int checkCancel();
};

// DQV: overlay 18's confirmation shown with it (names ours)
struct BattleMenu_ov018_02177f08 : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    int unk_80;                         /* 0x80 */
    int activeMagicPos_;                /* 0x84 */
    int activeMagicIndex_;              /* 0x88 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

struct BattleMenu_MAGIC : menu::MenuBase
{
    static const int BTL_ACT_MAX = 30;

    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    menu::MenuItem pageItem_;              /* 0xE4 */
    CursorMoveGridLoop navigator_;     /* 0x148 */
    int count_;                         /* 0x154 */
    int haveAction_[BTL_ACT_MAX];       /* 0x158 */
    int haveActionIndex_[BTL_ACT_MAX];  /* 0x1D0 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setActiveMagicPos(int pos);
    void selectEnemyTarget(int action, int magic);     // DQV (the name is ours)
    void setMagicTargetFree(int magic);
    void unkfunc_0216ded8();
};

struct BattleMenu_StadiumAbort : menu::MenuBase
{
    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

// use / equip choice for an equipment item, opened from the item menu
struct BattleMenu_ITEMUSEEQUIP : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */
    menu::MenuItem cancelItem_;         /* 0x80 */
    menu::MenuItem useEquipItem_;              /* 0xE4 */
    int activeChara_;                        /* 0x148 */
    int activeItem_;                        /* 0x14C */
    int equipEnable_;                        /* 0x150 */
    int unk_154;                        /* 0x154 */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    int unkfunc_0216d0c0();
    void unkfunc_0216d0f0();            // DQV: DQIV's empty unkfunc_0216d0ec is gone
    void selectUseItem();
    void selectEquip();
    void unkfunc_0216d488();
};

// test menu with one item
struct BattleMenu_TEST : menu::MenuBase
{
    menu::MenuItem menuItem_;           /* 0x1C */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

void ChangeParty(BattleMenu_ARRAY_ALL* self);

extern BattleMenu_NGMESSAGE gBattleMenu_NGMESSAGE;          /* 0x02179758 */
extern BattleMenuSub_HISTORY gBattleMenuSub_HISTORY;        /* 0x02179780 */
extern BattleMenu_ARRAYMENU gBattleMenu_ARRAYMENU;          /* 0x02179830 */
extern BattleMenu_ITEMUSE2PARTY gBattleMenu_ITEMUSE2PARTY;  /* 0x02179918 */
extern BattleMenu_ROOT gBattleMenu_ROOT;                    /* 0x02179a14 */
extern BattleMenu_MAGIC2PARTY gBattleMenu_MAGIC2PARTY;      /* 0x02179b10 */
extern BattleMenu_ACTIONMENU gBattleMenu_ACTIONMENU;        /* 0x02179ec4 */
extern BattleMenu_ARRAY_ALL gBattleMenu_ARRAY_ALL;          /* 0x0217a020 */
extern BattleMenu_ATTACK gBattleMenu_ATTACK;                /* 0x0217a188 */
extern BattleMenu_MAGIC2ENEMY gBattleMenu_MAGIC2ENEMY;      /* 0x0217a2f0 */
extern BattleMenu_ITEMUSE2ENEMY gBattleMenu_ITEMUSE2ENEMY;  /* 0x0217a634 */
extern BattleMenu_ARRAY_CHANGE gBattleMenu_ARRAY_CHANGE;    /* 0x0217a464 */
extern BattleMenu_TACTICSMENU gBattleMenu_TACTICSMENU;      /* 0x0217a80c */
extern BattleMenu_MAGIC gBattleMenu_MAGIC;
extern BattleMenu_ov018_02177f94 gBattleMenu_ov018_02177f94;
extern BattleMenu_MonsterJoin gBattleMenu_ov018_02177dbc;
extern BattleMenu_ov018_02178b1c gBattleMenu_ov018_02178b1c;
extern BattleMenu_ov018_02177f08 gBattleMenu_ov018_02177f08;                  /* 0x0217aa0c */
extern BattleMenuJudge gBattleMenuJudge;                    /* 0x021796b4 */
extern BattleMenu_ITEM gBattleMenu_ITEM;                    /* 0x02179d68 */
extern BattleMenu_StadiumAbort gBattleMenu_StadiumAbort;    /* 0x0217973c */
extern BattleMenu_ITEMUSEEQUIP gUnkBattleMenu_0216cf44;      /* 0x02179c10 */
extern BattleMenu_TEST gUnkBattleMenu_0216e270;      /* 0x021797b0 */

