#pragma once
#include "ov028/DqvSugorokuCommand.hpp"
#include "main/global/DqvSugoroku.hpp"

// Dragon Quest V: the sugoroku (T 'n' T board) panel commands of overlay
// 28, 0x02186FB8-0x02188D8C (DQV's own; named after their initialize, or
// their isEnd where the initialize is inline). ov001's board code builds
// the command objects. The file is compiled with `#pragma ipa file`:
// the vtables come out in this order but the first class's last, the
// inline copies in the reverse of the declarations (so here: the class with
// the last vtable, then the others by ascending vtable address).

/* vtable 0x0218bb6c */
struct __cmd_dqv_02188d88 : DqvSugorokuCommand {
    virtual void initialize() {}
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b554 */
struct __cmd_dqv_02188d80 : DqvSugorokuCommand {
    virtual void initialize() {}
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b56c */
struct __cmd_dqv_02186fe0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b584 */
struct __cmd_dqv_02186ff0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b59c */
struct __cmd_dqv_02187000 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b5b4 */
struct __cmd_dqv_02187010 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b5cc */
struct __cmd_dqv_02187020 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b5e4 */
struct __cmd_dqv_02187030 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b5fc */
struct __cmd_dqv_02187040 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b614 */
struct __cmd_dqv_02187050 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b62c */
struct __cmd_dqv_02187064 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b644 */
struct __cmd_dqv_02187078 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b65c */
struct __cmd_dqv_02187098 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b674 */
struct __cmd_dqv_021870b8 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b68c */
struct __cmd_dqv_021870d8 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b6a4 */
struct __cmd_dqv_021870f8 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b6bc */
struct __cmd_dqv_02187118 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b6d4 */
struct __cmd_dqv_02187138 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b6ec */
struct __cmd_dqv_02187158 : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b704 */
struct __cmd_dqv_0218717c : DqvSugorokuCommand {
    int lost_;                       // 0x04  1: the gold was there to lose

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b71c */
struct __cmd_dqv_021871a0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b734 */
struct __cmd_dqv_021871b0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b74c */
struct __cmd_dqv_021871c0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b764 */
struct __cmd_dqv_021871d0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b77c */
struct __cmd_dqv_021871e0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b794 */
struct __cmd_dqv_021871f8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b7ac */
struct __cmd_dqv_02187210 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b7c4 */
struct __cmd_dqv_02187228 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b7dc */
struct __cmd_dqv_02187240 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b7f4 */
struct __cmd_dqv_02187258 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b80c */
struct __cmd_dqv_02187270 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b824 */
struct __cmd_dqv_02187288 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b83c */
struct __cmd_dqv_021872a0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b854 */
struct __cmd_dqv_021872b8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b86c */
struct __cmd_dqv_021872d0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b884 */
struct __cmd_dqv_021872e8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b89c */
struct __cmd_dqv_02187300 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b8b4 */
struct __cmd_dqv_02187318 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b8cc */
struct __cmd_dqv_02187330 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b8e4 */
struct __cmd_dqv_02187348 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b8fc */
struct __cmd_dqv_02187360 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b914 */
struct __cmd_dqv_02187370 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b92c */
struct __cmd_dqv_02187380 : DqvSugorokuCommand {
    int end_;                        // 0x04

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b944 */
struct __cmd_dqv_021873fc : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b95c */
struct __cmd_dqv_02187498 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int stat_;                       // 0x08  1-6
    int roll_;                       // 0x0C
    int phase_;                      // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
    int isStatBlocked(int up);   // 1: the stat cannot go that way
    void rollStatChange();        // the change rolled
};

/* vtable 0x0218b974 */
struct __cmd_dqv_02187850 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b98c */
struct __cmd_dqv_021878a0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b9a4 */
struct __cmd_dqv_021878ac : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b9bc */
struct __cmd_dqv_021878c4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218b9d4 */
struct __cmd_dqv_021878cc : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08  1 while the YES/NO is up
    int item_;                       // 0x0C  1: an item (the shop menu gives it)
    DqvSugorokuPrize prize_;         // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218b9ec */
struct __cmd_dqv_021879a0 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08  1 while the YES/NO is up
    int item_;                       // 0x0C  1: an item (the shop menu gives it)
    DqvSugorokuPrize prize_;         // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218ba04 */
struct __cmd_dqv_02187a74 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08  1 while the YES/NO is up
    int item_;                       // 0x0C  1: an item (the shop menu gives it)
    DqvSugorokuPrize prize_;         // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218ba1c */
struct __cmd_dqv_02187b48 : DqvSugorokuCommand {
    int unk_04;                      // 0x04  (in DQV's object, unused by the command)

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218ba34 */
struct __cmd_dqv_02187b50 : DqvSugorokuCommand {
    int unk_04;                      // 0x04  (in DQV's object, unused by the command)

    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218ba4c */
struct __cmd_dqv_02187b58 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08
    int kind_;                       // 0x0C  what was drawn (-1 none yet)
    int battle_;                     // 0x10  1: a battle instead
    DqvSugorokuPrize prize_;         // 0x14

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218ba64 */
struct __cmd_dqv_02187cb0 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08
    int kind_;                       // 0x0C  what was drawn (-1 none yet)
    int battle_;                     // 0x10  1: a battle instead
    DqvSugorokuPrize prize_;         // 0x14

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218ba7c */
struct __cmd_dqv_02187e08 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08
    int kind_;                       // 0x0C  what was drawn (-1 none yet)
    int battle_;                     // 0x10  1: a battle instead
    DqvSugorokuPrize prize_;         // 0x14

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218ba94 */
struct __cmd_dqv_02187f60 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218baac */
struct __cmd_dqv_02187ff0 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bac4 */
struct __cmd_dqv_02188080 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218badc */
struct __cmd_dqv_02188110 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218baf4 */
struct __cmd_dqv_021881a0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bb0c */
struct __cmd_dqv_021881a8 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08
    int yes_;                        // 0x0C

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bb24 */
struct __cmd_dqv_02188254 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int asking_;                     // 0x08
    int yes_;                        // 0x0C

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bb3c */
struct __cmd_dqv_021882c4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bb54 */
struct __cmd_dqv_021882e4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

// the commands' helpers
void findGold(int gold);                  // gold found
int loseGold(int gold);                   // gold lost: 0 when there was none
void addPoints(int points);                // the board's points up
void subPoints(int points);                // and down
void moveForward(int n);                     // n squares forward
void moveBack(signed char n);             // n squares back
signed char absSteps(signed char n);      // its size
int isChanceAllowed(int chance);                 // 1: the chance square is allowed on this board
void openPanelMessage();                          // opens the panel's message
int getTreasure(int index, DqvSugorokuPrize* prize);  // a treasure (SugorokuSpecialData index); 1: an item
int drawPrize(DqvSugorokuPrize* prize);    // a prize drawn: 0-5
void startBoardBattle(int kind);                  // a board battle (kind 0-4)
int moveIsEnd(int move);                   // the move commands' isEnd
