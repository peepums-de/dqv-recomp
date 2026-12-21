#pragma once
#include <globaldefs.h>
#include "main/dss/Sprite2D.hpp"
#include "main/dss/Render.hpp"

namespace window {
    // DQV: abstract base of the world maps (main 0x02019884; window::GlobalMap and the
    // world map overlay's maps, ov005). DQV's layout and virtuals: DQIV's had a
    // setup(Render*) first and more members; the names follow DQIV's
    struct WorldMapBase {
        // vtable                               // 0x00
        MenuSprite mapSprite_;                  // 0x04
        MenuSprite symbolSprite_;               // 0x54
        int blinkCounter_;                      // 0xA4

        WorldMapBase();
        ~WorldMapBase();
        virtual void setup() = 0;               // load the files, then load() (DQV: no Render argument)
        virtual void cleanup() = 0;             // unload
        virtual void draw() = 0;
        virtual void load() = 0;                // into VRAM
        virtual void clear() = 0;
        virtual void playerMapPosition() = 0;
        virtual void setAlpha(unsigned char alpha) = 0;
        void drawSymbols(int world);
    };
}
