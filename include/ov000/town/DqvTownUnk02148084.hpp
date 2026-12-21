#pragma once
#include "globaldefs.h"
#include "main/window/ImageMap.hpp"
#include "main/dss/Sprite2D.hpp"

// DQV: not in DQIV (not named yet; its singleton is ov001 0x02148084). An image
// map of the world (data/field/2d/dq5ds_wmap1.tex) on the lower screen with two
// marks (point_s.tex, point_s2.tex), used by the town's parts at 0x02129DF8 and
// 0x0212CE42. 0x108 long, the object at 0x0216B728.
/* vtable 0x02151E4C */
struct DqvTownUnk02148084 : window::ImageMap {
    MenuSprite mapSprite_;                      // 0x04
    MenuSprite pointSprite_[2];                 // 0x54
    int isEnable_;                              // 0xF4
    int unk_f8;                                 // 0xF8
    int unk_fc;                                 // 0xFC
    int frame_;                                 // 0x100
    int phase_;                                 // 0x104

    DqvTownUnk02148084();
    ~DqvTownUnk02148084();
    static DqvTownUnk02148084* getSingleton();
    void loadMap();                // loads the map
    virtual void cleanup();
    void execute();                // fades in (phase 1) and out (phase 3)
    void draw();
    void setPoint(int x, int y, int index);  // puts mark index at (x, y)
    void unloadPoints();                // unloads the marks
    virtual void open();
    virtual void close();
    virtual int isOpen();
    virtual int isClose();
    virtual int isEnable() { return isEnable_; }
};
