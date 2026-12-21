#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/Commands/CommonCommand.hpp"

struct PARAM_COUNT {
    unsigned int start;          // 0x00
    unsigned int end;            // 0x04
    unsigned int add;            // 0x08
};

struct PARAM_WAIT {
    unsigned int frame;          // 0x00
};

struct PARAM_CHARACTER_ACTION_VANISH {
    unsigned int frame;          // 0x00
    unsigned int flash;          // 0x04
};

struct PARAM_MENU_YES_NO {
    unsigned int type;           // 0x00
    unsigned int index;          // 0x04
    unsigned int position;       // 0x08
};

struct PARAM_MESSAGE_WITH_SOUND {
    unsigned int message;        // 0x00
    unsigned int count;          // 0x04
    unsigned int sound;          // 0x08
    unsigned int frame;          // 0x0C
    unsigned int flag;           // 0x10
    unsigned int automes;        // 0x14
};

/* vtable 0x020be010, object 0x020ec61c */
struct __cmd_count : ScriptCommand {
    unsigned int count_;         // 0x04
    unsigned int start_;         // 0x08
    unsigned int end_;           // 0x0C
    unsigned int add_;           // 0x10

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x020bdfb0, object 0x020ec5e8 */
struct __cmd_wait : ScriptCommand {
    int count_;                  // 0x04
    int countFrame_;             // 0x08

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x020bdf98, object 0x020ec5a0 */
struct __cmd_character_action_vanish : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};



extern __cmd_character_action_vanish g_cmd_character_action_vanish;
extern __cmd_wait g_cmd_wait;
extern __cmd_count g_cmd_count;
