#pragma once
#include <globaldefs.h>
#include "main/window/WorldMapBase.hpp"
#include "main/dss/DssUtils.hpp"

namespace window {
    // DQV: the world's parchment map (main 0x020194C8, 0xF8 bytes), on the upper
    // screen of the world map (FieldGlobalMap) and of the towns (TownGlobalMap)
    struct GlobalMap : WorldMapBase {
        MenuSprite veilSprite_;                 // 0xA8

        GlobalMap();
        ~GlobalMap();
        virtual void setup();
        virtual void cleanup();
        virtual void draw();
        virtual void load();
        virtual void clear();
        virtual void playerMapPosition();
        virtual void setAlpha(unsigned char alpha);
        void drawVeilMap();
        void veilDraw(int x, int y, int flag);
        static dss::Vector2<int> convertMapPos(int x, int y);
    };
}
