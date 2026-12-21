#pragma once
#include "globaldefs.h"
#include "main/Commands/CommonCommand.hpp"
#include "main/Commands/ScriptCommand.hpp"
#include "main/Commands/CommonScriptCommand.hpp"

// Dragon Quest V: the command classes of main's ScriptCommand2.cpp (DQIV's
// message commands are classes in DQV). Objects at 0x020C3BCC-0x020C3CD0;
// their vtables run backwards from 0x02096850. Named by their initialize's
// address where DQIV has no counterpart.

struct PARAM_MESSAGE1 {
    unsigned int message;        // 0x00
    unsigned int count;          // 0x04
};

/* vtable 0x02096848, object 0x020C3BD4: DQIV's cmd_message1 */
struct __cmd_message1 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x020967A0, object 0x020C3BE8: DQIV's cmd_message2 */
struct __cmd_message2 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x02096830, object 0x020C3BE4: cmd_message1, then waits for the window */
struct __cmd_dqv_0202c354 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x020967E8, object 0x020C3BCC: cmd_message2, then waits for the window */
struct __cmd_dqv_0202c3a4 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

// DQIV ScriptCommand.cpp's (DQV: in this file, waits for the message window first)
struct __cmd_menu_yes_no : ScriptCommand {
    unsigned int type_;          // 0x04
    unsigned int index_;         // 0x08
    unsigned int position_;      // 0x0C

    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual void terminate() {}
    virtual int isEnd();
    void setFlag(bool flag);
};

/* vtable 0x02096740, object 0x020C3C98: the party is put back as the stage
   flags list it (type_ 1) around a menu (0x11) */
struct __cmd_dqv_0202c8bc : ScriptCommand {
    int type_;                                  // 0x04
    int unk_08;                                 // 0x08  (DQV's object is 0x10 long; nothing here uses these)
    int unk_0c;                                 // 0x0C

    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
    void unkfunc_dqv_0202c9d0(int index);       // the member's unequipped items go into the bag
    void unkfunc_dqv_0202ca2c(int index);       // the first member leaves (to the bar or the keeper)
};

// DQIV ScriptCommand.cpp's
struct __cmd_message_with_sound : ScriptCommand {
    static const int STOP_WAIT_COUNT = 30;

    int musicNo_;                // 0x04
    int playTime_;               // 0x08
    int soundCount_;             // 0x0C
    int preMusicNo_;             // 0x10
    int lastMessage_;            // 0x14
    int stopSound_;              // 0x18
    int playEnd_;                // 0x1C
    int flag_;                   // 0x20
    int wait_;                   // 0x24

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

// DQIV CommonCommand.cpp's
struct __cmd_message1_self_closing : ScriptCommand {
    unsigned int count_;         // 0x04
    unsigned int countFrame_;    // 0x08

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x020967D0, object 0x020C3BE0: a message, the window shaking */
struct __cmd_dqv_0202ce50 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x020967B8, object 0x020C3BD0: a message printed slowly, then waits for the window */
struct __cmd_dqv_0202cef4 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x02096770, object 0x020C3BD8: cmd_message1 on the screen window, until a key */
struct __cmd_dqv_0202cfd4 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x02096758, object 0x020C3BDC: cmd_message2 on the screen window, until a key */
struct __cmd_dqv_0202d06c : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

// CommonCommand.cpp's, declared in this order: the vtables are created in the
// reverse order and sort into DQV's, and the inline execute/terminate come
// out in DQV's order
/* vtable 0x020968E0, object 0x020C3CD0: the sugoroku board's walk */
struct __cmd_dqv_0202f0f8 : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

/* DQIV's (CommonScriptCommand.hpp); vtable 0x02096898, object 0x020C3CDC */
struct __cmd_key_wait_type_b : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual int isEnd();
};

/* vtable 0x020968C8, object 0x020C3D00: waits some frames */
struct __cmd_dqv_0202f2b4 : ScriptCommand {
    int count_;                                 // 0x04
    int wait_;                                  // 0x08

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x020968B0, object 0x020C3CD8: the third kept monster talks */
struct __cmd_dqv_0202f5cc : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

/* vtable 0x02096880, object 0x020C3CE0: a member's equipped item rises up */
struct __cmd_dqv_0202f774 : ScriptCommand {
    int riseup_;                                // 0x04  TownRiseupManager's slot

    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual int isEnd();
};

extern __cmd_message1 g_cmd_message1;
extern __cmd_message2 g_cmd_message2;
extern __cmd_dqv_0202c354 g_cmd_dqv_0202c354;
extern __cmd_dqv_0202c3a4 g_cmd_dqv_0202c3a4;
extern __cmd_menu_yes_no g_cmd_menu_yes_no;
extern __cmd_dqv_0202c8bc g_cmd_dqv_0202c8bc;
extern __cmd_message_with_sound g_cmd_message_with_sound;
extern __cmd_message1_self_closing g_cmd_message1_self_closing;
extern __cmd_dqv_0202ce50 g_cmd_dqv_0202ce50;
extern __cmd_dqv_0202cef4 g_cmd_dqv_0202cef4;
extern __cmd_dqv_0202cfd4 g_cmd_dqv_0202cfd4;
extern __cmd_dqv_0202d06c g_cmd_dqv_0202d06c;
extern __cmd_dqv_0202f0f8 g_cmd_dqv_0202f0f8;
extern __cmd_key_wait_type_b g_cmd_key_wait_type_b;
extern __cmd_dqv_0202f2b4 g_cmd_dqv_0202f2b4;
extern __cmd_dqv_0202f5cc g_cmd_dqv_0202f5cc;
extern __cmd_dqv_0202f774 g_cmd_dqv_0202f774;
