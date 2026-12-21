#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"

// DQV: not in DQIV (names not known). The town's darkness mask: a black Sprite2D over
// both screens with up to 8 holes of light (data/mask/en01.tex, en02.tex) that follow
// world positions. The town stage singleton (DqvTownUnk02152b9c) keeps it at +0x24.

// one hole of light (0x20 long)
struct DqvTownUnk0212e690 {
    int size_;                                  // 0x00
    int index_;                                 // 0x04  its screen position slot
    int enable_;                                // 0x08
    dss::Fix32 unk_0c;                          // 0x0C
    int x_;                                     // 0x10  on the screen
    int y_;                                     // 0x14
    dss::Fix32Vector3* position_;               // 0x18  in the world
    unsigned short color_;                      // 0x1C
    unsigned char alpha_;                       // 0x1E

    DqvTownUnk0212e690();
    ~DqvTownUnk0212e690();
    void show(int index, dss::Fix32Vector3* position);  // shows it
    void hide();                // hides it
    static void loadSprites();         // loads the two hole pictures
    static void unloadSprites();         // unloads them
    void draw(int sprite);      // draws it with picture sprite
    void updateScreenPosition();                // its place on the screen
};

// the mask (0x144 long)
struct DqvTownUnk0212e7fc {
    int visible_;                               // 0x00
    int loaded_;                                // 0x04
    Sprite2D sprite_;                           // 0x08  the darkness
    DqvTownUnk0212e690 hole_[8];                // 0x40
    dss::Fix32 unk_140;                         // 0x140

    DqvTownUnk0212e7fc();
    ~DqvTownUnk0212e7fc();
    void setup();                // sets it up
    void showHole(int index, dss::Fix32Vector3* position);  // a hole over position
    void hideHole(int index);       // hides a hole
    void cleanup();                // releases it
    void execute();                // each frame
    void draw();                // draws it
    void setVisible(int visible);     // also g_screenPositionEnabled
    void unkfunc_dqv_0212e968(unsigned char alpha);
    void unkfunc_dqv_0212e974(int r, int g, int b);
};
