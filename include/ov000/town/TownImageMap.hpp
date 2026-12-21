#pragma once
#include "globaldefs.h"
#include "main/window/ImageMap.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/Camera.hpp"

// DQV's layout (0x208 long; DQIV's 0xC8, as DQV's constructor builds it):
// a third sprite, and the map file's name and the camera (DQIV: statics of
// the file) are members; the map file comes from dq5ds_map_camera.dat
/* vtable 0x02151ECC */
struct TownImageMap : window::ImageMap {
    dss::Vector2<int> pointScreenPos_;                   // 0x04
    MenuSprite mapSprite_;                   // 0x0C
    MenuSprite pointSprite_;                 // 0x5C
    MenuSprite unk_dqv_ac;                      // 0xAC  DQV
    char mapdata_[0x80];                        // 0xFC  DQV (DQIV: a static of the file)
    dss::Camera camera_;                        // 0x17C  DQV
    dss::Fix32Vector3 unk_ac;                   // 0x1EC (DQIV 0xAC)
    int isEnable_;                              // 0x1F8
    int frame_;                                 // 0x1FC
    int phase_;                                 // 0x200
    int index_;                                 // 0x204

    TownImageMap();
    ~TownImageMap();
    void setup();
    virtual void cleanup();
    void execute();
    void exitFloor();
    void checkData();
    void draw();
    virtual void open();
    virtual void close();
    virtual void closeBlack();                  // DQV: fades the black screen out (phase 5)
    virtual int isOpen();
    virtual int isClose();
    void calcTargetPos();
    void updatePointScreenPos();
    void initialize();
    virtual int isEnable() { return isEnable_; }
};
