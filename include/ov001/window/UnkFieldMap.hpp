#pragma once
#include "globaldefs.h"
#include "main/window/GlobalMap.hpp"

struct Render;

// DQV: the world map overlay's maps (ov005, DQIV's ov001 field); DQV's layouts,
// code not decompiled yet except FieldImageMap's

// DQV: the large map Y shows (ov005 0x02133CE0, 0xAC bytes), on the upper screen
struct FieldLargeMap {
    Render* render_;                            // 0x00  FieldSystem::render_
    MenuSprite pointSprite_;                    // 0x04
    MenuSprite mapSprite_;                      // 0x54
    int pointX_;                                // 0xA4 the player's point on the map
    int pointY_;                                // 0xA8

    FieldLargeMap();
    ~FieldLargeMap();
    void open(Render* render);                  // 0x02133D0C: load and show
    void close();                               // 0x02133D18: free and unload
    void load();                                // 0x02133D38
    int loadSpecialBlock(int x, int y, void* buffer);
    void loadMapBlocks(int x, int y);
    void place();                               // the blocks around the player, the point
    void setAlpha(unsigned char alpha);
    void update();                              // 0x021340E0: while it is open
};

// the parchment map of the world (field type 0), upper screen (ov005 0x0213424C)
struct FieldGlobalMap : window::GlobalMap {
    MenuSprite playerSprite_;                   // 0xF8

    FieldGlobalMap();
    ~FieldGlobalMap();
    virtual void setup();
    virtual void cleanup();
    virtual void draw();
    virtual void load();
    virtual void clear();
    virtual void playerMapPosition();
    virtual void setAlpha(unsigned char alpha);
};

// base of the maps of the other field types (ov005 0x02134108, 0xFC bytes)
struct FieldSubWorldMap : window::WorldMapBase {
    MenuSprite playerSprite_;                   // 0xA8 player marker
    int world_;                                 // 0xF8

    FieldSubWorldMap();
    ~FieldSubWorldMap();
    virtual void cleanup();
    virtual void draw();
    virtual void load();
    virtual void clear();
    virtual void playerMapPosition();
    virtual void setAlpha(unsigned char alpha);
    static dss::Vector2<int> convertMapPos(int x, int y);
};

// DQV: the map of field types 1 and 2 (ov005 0x02128060; DQIV's names kept)
struct FieldSubWorldMap_GW : FieldSubWorldMap {
    FieldSubWorldMap_GW();
    ~FieldSubWorldMap_GW();
    virtual void setup();
};

// DQV: the map of field type 3 (ov005 0x02134434)
struct FieldSubWorldMap_YW : FieldSubWorldMap {
    FieldSubWorldMap_YW();
    ~FieldSubWorldMap_YW();
    virtual void setup();
};
