#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/Commands/CommonCommand.hpp"
#include "main/data/DataObject.hpp"

struct TextureObject;

// DQV's (ov005): the world map's script commands. DQIV's set_ballon is gone; the
// water gate and the two-sprite scroll are new (placeholders by their
// initialize's address).

struct PARAM_FIELD_PLAYER_MOVE_TO {
    int endX;                        // 0x00
    int endY;                        // 0x04
    int endZ;                        // 0x08
    int rate;                        // 0x0C
    unsigned int absFlag;            // 0x10
};

struct PARAM_FIELD_MOVE_LINE {
    unsigned int line;               // 0x00
    int target;                      // 0x04
};

struct PARAM_FIELD_GET_DOWN_SHIP {
    unsigned int direction;          // 0x00
};

struct PARAM_FIELD_DQV_02128700 {
    long end;                        // 0x00  y at the end (pixels)
    long speed;                      // 0x04  (fx32 a frame)
    long distance;                   // 0x08  from the start
};

// DQV: a symbol texture animated from an archive's frames (gap 0x02134C34-0x02134CD8)
struct DqvFieldTexAnim {
    int frame_;                      // 0x00
    int active_;                     // 0x04
    DataObject data_;                // 0x08

    DqvFieldTexAnim();               // 0x02134C34
    ~DqvFieldTexAnim();              // 0x02134C48
    void load(const char* name);     // 0x02134C58
    void update(TextureObject* texture);    // 0x02134C74: the next frame every 8
    void unload();                   // 0x02134CC8
};

/* vtable 0x02135EA4, object 0x02136BA0 */
struct __cmd_field_get_down_ship : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x02135E44, object 0x02136BA4 */
struct __cmd_field_player_move_to : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual void terminate() {}
    virtual int isEnd();
};

/* vtable 0x02135E8C, object 0x02136BA8 */
struct __cmd_field_move_line : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual void execute() {}
    virtual void terminate() {}
    virtual int isEnd();
};

// the water gate's symbol animated (watergate.pack) on the field's symbol texture
/* vtable 0x02135E74, object 0x02136BE8 */
struct __cmd_field_dqv_021286c8 : ScriptCommand {
    DqvFieldTexAnim anim_;           // 0x04

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

// two sprites (glob.tex, glob2.tex) moved down or up the upper screen until y reaches end_
/* vtable 0x02135E5C, object 0x02136C04 */
struct __cmd_field_dqv_02128700 : ScriptCommand {
    dss::Fix32 x_;                   // 0x04  120
    dss::Fix32 y_;                   // 0x08  moves by speed_ to end_
    dss::Fix32 speed_;               // 0x0C
    int end_;                        // 0x10
    MenuSprite sprite_;              // 0x14
    MenuSprite sprite2_;             // 0x64

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate() {}
    virtual int isEnd();
};

extern __cmd_field_get_down_ship g_cmd_field_get_down_ship;
extern __cmd_field_player_move_to g_cmd_field_player_move_to;
extern __cmd_field_move_line g_cmd_field_move_line;
extern __cmd_field_dqv_021286c8 g_cmd_field_dqv_021286c8;
extern __cmd_field_dqv_02128700 g_cmd_field_dqv_02128700;
