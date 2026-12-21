#pragma once
#include "globaldefs.h"
#include "main/window/ImageMap.hpp"
#include "ov001/window/UnkFieldMap.hpp"

struct Render;

// The world map's maps (ov005 0x021339D4, at FieldSystem + 0x7A4): the parchment map
// on the upper screen, faded out for the large map while Y shows it. DQV's layout
struct FieldImageMap : window::ImageMap {
    Render* render_;                            // 0x004  FieldSystem::render_
    FieldLargeMap largeMap_;                    // 0x008
    FieldGlobalMap globalMap_;                  // 0x0B4  field type 0
    FieldSubWorldMap_YW subWorldMapYW_;         // 0x1FC  field type 3
    FieldSubWorldMap_GW subWorldMapGW_;         // 0x2F8  field types 1, 2
    window::WorldMapBase* map_;                 // 0x3F4
    int alpha_;                                 // 0x3F8
    int phase_;                                 // 0x3FC  2: the parchment map shown, 7: the large map

    FieldImageMap();
    ~FieldImageMap();
    void setup(Render* render);
    virtual void cleanup();
    void execute();
    void draw();
    void load();                                // DQV
    void startClose();
    void startOpen();
    virtual void open();
    virtual void close();
    virtual int isOpen();
    virtual int isClose();
};
