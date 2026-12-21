#pragma once
#include "ov028/DqvSugorokuCommand.hpp"

// Dragon Quest V: the sugoroku (T 'n' T board) script commands of overlay
// 28, 0x02188D8C-0x02189BB0 (DQV's own; named after their initialize).
// ov001's board code builds the command objects. The file is compiled with `#pragma ipa file`:
// the vtables come out in this order but the first class's last, the
// inline copies in the reverse of the declarations (so here: the class with
// the last vtable, then the others by ascending vtable address).

/* vtable 0x0218befc */
struct __cmd_dqv_02188d8c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bb84 */
struct __cmd_dqv_02188da0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bb9c */
struct __cmd_dqv_02188db4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bbb4 */
struct __cmd_dqv_02188dc8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bbcc */
struct __cmd_dqv_02188ddc : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bbe4 */
struct __cmd_dqv_02188df0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bbfc */
struct __cmd_dqv_02188e04 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc14 */
struct __cmd_dqv_02188e18 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc2c */
struct __cmd_dqv_02188e2c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc44 */
struct __cmd_dqv_02188e40 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc5c */
struct __cmd_dqv_02188e54 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc74 */
struct __cmd_dqv_02188e68 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bc8c */
struct __cmd_dqv_02188e7c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bca4 */
struct __cmd_dqv_02188e90 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bcbc */
struct __cmd_dqv_02188ea4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bcd4 */
struct __cmd_dqv_02188eb0 : DqvSugorokuCommand {
    int group_;                      // 0x04  the monster group picked
    int started_;                    // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bcec */
struct __cmd_dqv_02188ee0 : DqvSugorokuCommand {
    int group_;                      // 0x04  the monster group picked
    int started_;                    // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bd04 */
struct __cmd_dqv_02188f10 : DqvSugorokuCommand {
    int group_;                      // 0x04  the monster group picked
    int started_;                    // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bd1c */
struct __cmd_dqv_02188f40 : DqvSugorokuCommand {
    int group_;                      // 0x04  the monster group picked
    int started_;                    // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bd34 */
struct __cmd_dqv_02188f70 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bd4c */
struct __cmd_dqv_02188f80 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bd64 */
struct __cmd_dqv_02188f90 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bd7c */
struct __cmd_dqv_02188fa8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bd94 */
struct __cmd_dqv_02188fc4 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int stat_;                       // 0x08  1-6
    int roll_;                       // 0x0C
    int phase_;                      // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
    void rollStatChange();      // the change rolled
};

/* vtable 0x0218bdac */
struct __cmd_dqv_021892a8 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int phase_;                      // 0x08
    int riseupType_;                 // 0x0C
    int riseup_;                     // 0x10

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bdc4 */
struct __cmd_dqv_0218946c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bddc */
struct __cmd_dqv_02189484 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bdf4 */
struct __cmd_dqv_02189490 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be0c */
struct __cmd_dqv_021894a8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be24 */
struct __cmd_dqv_021894c0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be3c */
struct __cmd_dqv_021894e0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be54 */
struct __cmd_dqv_02189500 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be6c */
struct __cmd_dqv_0218950c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be84 */
struct __cmd_dqv_0218951c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218be9c */
struct __cmd_dqv_0218952c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218beb4 */
struct __cmd_dqv_0218953c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218becc */
struct __cmd_dqv_0218954c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x0218bee4 */
struct __cmd_dqv_0218955c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute() {}
    virtual int isEnd();
};

// the commands' helpers
void openChanceMessage();                          // opens the chance square's message
void changeStat(int stat, char amount, int up);  // a stat up or down, with its message
int isStatChangeBlocked(int stat, int up);           // 1: the stat cannot go that way
int getBattleGroup(int kind);                   // a monster group for a board battle
int startChanceBattle(int group);                  // starts the battle (0 while a message is open)
void chanceFindGold(int gold);                  // gold found
int chanceLoseGold(int gold);                   // gold lost
void setStatNameMessage(int stat);                  // the stat's name into the message
