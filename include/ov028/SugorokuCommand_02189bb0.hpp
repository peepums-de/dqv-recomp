#pragma once
#include "ov028/DqvSugorokuCommand.hpp"
#include "main/global/DqvSugoroku.hpp"

// Dragon Quest V: the sugoroku (T 'n' T board) walking and camera commands
// of overlay 28, 0x02189BB0-0x0218B4E0 (DQV's own; named after their
// initialize). ov001's board code builds the command objects. The vtables
// come out in the reverse of the declaration order here.

/* vtable 0x0218c13c */
struct __cmd_dqv_0218af48 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c124 */
struct __cmd_dqv_0218b464 : DqvSugorokuCommand {
    int unk_04;                      // 0x04  (in DQV's object, unused by the command)

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c10c */
struct __cmd_dqv_0218b248 : DqvSugorokuCommand {
    int phase_;                      // 0x04
    int total_;                      // 0x08 (the steps: ten times the first die, then the second)
    int number_;                     // 0x0C (the die's number)
    int done_;                       // 0x10
    int unk_14;                      // 0x14  (in DQV's object, unused by the command)

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c0f4 */
struct __cmd_dqv_0218b1d0 : DqvSugorokuCommand {
    int answer_;                     // 0x04 (1 YES, 2 NO)

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c0dc */
struct __cmd_dqv_0218b104 : DqvSugorokuCommand {
    int unk_04;                      // 0x04
    int onSurface_;                  // 0x08

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c0c4 */
struct __cmd_dqv_0218b16c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c0ac */
struct __cmd_dqv_0218b458 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c094 */
struct __cmd_dqv_0218b044 : DqvSugorokuCommand {
    int number_;                     // 0x04 (the die's face)
    int frames_;                     // 0x08
    int stopped_;                    // 0x0C

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c07c */
struct __cmd_dqv_0218afac : DqvSugorokuCommand {
    int asked_;                      // 0x04

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c064 */
struct __cmd_dqv_02189bb0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c04c */
struct __cmd_dqv_0218aef4 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c034 */
struct __cmd_dqv_0218af80 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c01c */
struct __cmd_dqv_0218aa14 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218c004 */
struct __cmd_dqv_0218ae9c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bfec */
struct __cmd_dqv_0218ae6c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bfd4 */
struct __cmd_dqv_0218aaa0 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
    void unkfunc_dqv_ov028_0218acec();
    void unkfunc_dqv_ov028_0218ad7c(int* a, int* b);
};

/* vtable 0x0218bfbc */
struct __cmd_dqv_02189da8 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bfa4 */
struct __cmd_dqv_0218aa64 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bf8c */
struct __cmd_dqv_0218a90c : DqvSugorokuCommand {
    int frames_;                     // 0x04

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bf74 */
struct __cmd_dqv_0218a08c : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bf5c */
struct __cmd_dqv_0218a948 : DqvSugorokuCommand {
    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bf44 */
struct __cmd_dqv_0218a114 : DqvSugorokuCommand {
    int end_;                        // 0x04
    int walking_;                    // 0x08
    int unk_0c;                      // 0x0C
    int unk_10;                      // 0x10
    int unk_14;                      // 0x14
    int frames_;                     // 0x18
    int unk_1c;                      // 0x1C

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
    int unkfunc_dqv_ov028_0218a234();
    int unkfunc_dqv_ov028_0218a4c0(DqvSugorokuSquare* from, DqvSugorokuSquare* to, int dir, int flag);
    void unkfunc_dqv_ov028_0218a5a0();
};

/* vtable 0x0218bf2c */
struct __cmd_dqv_02189c8c : DqvSugorokuCommand {
    int done_;                       // 0x04

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x0218bf14 */
struct __cmd_dqv_02189f74 : DqvSugorokuCommand {
    int asked_;                      // 0x04

    virtual void initialize();
    virtual void execute();
    virtual int isEnd();
};

