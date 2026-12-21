#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "ov001/fld/SpriteShipCharacter.hpp"

// DQV's (ov005, Thumb): the world map's carriers, the player manager's five
// (getCarrier: the two ships at +0x934 and +0xA28, then +0xB1C, +0xCEC, +0xDFC).
// DQV's base keeps no carrier_ pointer and has 17 virtuals; slots 8-16 pass
// SpriteCharacter's calls on to the carrier's sprites.

/* vtable 0x02135F44 */
struct FieldCarrirerDraw {
    virtual void setup() = 0;
    virtual void cleanup() = 0;
    virtual void setRotate(unsigned int rot) = 0;
    virtual void draw(dss::Vector2<int>& pos) = 0;
    virtual void setHigh(int high);                                                 // 0x10
    virtual void setAlpha(unsigned char alpha);                                     // 0x14
    virtual void unkvirt_18(int a, int b);                                          // 0x18
    virtual void unkvirt_1c(int a);                                                 // 0x1C
    virtual void setSpritePosition(int x, int y) = 0;                                     // 0x20
    virtual void setDepth(int depth) = 0;                                           // 0x24
    virtual void setShadowWH(int w, int h) = 0;                                     // 0x28
    virtual void setDisplayEnable(int flag) = 0;                                    // 0x2C
    virtual int isDisplayEnable() = 0;                                              // 0x30
    virtual void setStayFlag(int flag) = 0;                                         // 0x34
    virtual void setAnimFlag(int flag) = 0;                                         // 0x38
    virtual void setShadowFlag(int flag) = 0;                                       // 0x3C
    virtual void setShadowDepth(int depth) = 0;                                     // 0x40

    dss::Fix32Vector3 position_;                                                    // 0x04

    FieldCarrirerDraw();
    ~FieldCarrirerDraw();
    void setPosition(dss::Fix32Vector3& pos);
    dss::Fix32Vector3* getPosition();
};

// +0xB1C: a carrier drawn above its shadow (h304, h305) by high_ pixels
/* vtable 0x02135D7C */
struct DqvFieldCarrier02128174 : FieldCarrirerDraw {
    SpriteCharacter body_;                                                          // 0x010
    SpriteCharacter shadow_;                                                        // 0x0EC
    int unk_1c8;                                                                    // 0x1C8
    int high_;                                                                      // 0x1CC

    virtual void setup();
    virtual void cleanup();
    virtual void setRotate(unsigned int rot);
    virtual void draw(dss::Vector2<int>& pos);
    virtual void setHigh(int high);
    virtual void setSpritePosition(int x, int y);
    virtual void setDepth(int depth);
    virtual void setShadowWH(int w, int h);
    virtual void setDisplayEnable(int flag);
    virtual int isDisplayEnable();
    virtual void setStayFlag(int flag);
    virtual void setAnimFlag(int flag);
    virtual void setShadowFlag(int flag);
    virtual void setShadowDepth(int depth);

    DqvFieldCarrier02128174();
    ~DqvFieldCarrier02128174();
};

// +0x934, +0xA28: the ships (h302), sharing one wave sprite (h303, s_nami) that
// is drawn under the one being sailed; the hull bobs on a 84-frame cycle
/* vtable 0x02135FD0 */
struct FieldShipDraw : FieldCarrirerDraw {
    SpriteCharacter ship_;                                                          // 0x010
    int ride_;                                                                      // 0x0EC
    int counter_;                                                                   // 0x0F0

    static SpriteShipCharacter s_nami;

    virtual void setup();
    virtual void cleanup();
    virtual void setRotate(unsigned int rot);
    virtual void draw(dss::Vector2<int>& pos);
    virtual void setSpritePosition(int x, int y);
    virtual void setDepth(int depth);
    virtual void setShadowWH(int w, int h);
    virtual void setDisplayEnable(int flag);
    virtual int isDisplayEnable();
    virtual void setStayFlag(int flag);
    virtual void setAnimFlag(int flag);
    virtual void setShadowFlag(int flag);
    virtual void setShadowDepth(int depth);

    FieldShipDraw();
    ~FieldShipDraw();
    static void setupNami();
    static void cleanupNami();
};

// +0xCEC: the sky castle (tenkujo.tex) on its cloud (kumo.tex) above its
// shadow (tenkukage.tex), raised by high_
/* vtable 0x0213604C */
struct DqvFieldCarrier02128d9c : FieldCarrirerDraw {
    MenuSprite kumo_;                                                               // 0x010
    MenuSprite castle_;                                                             // 0x060
    MenuSprite shadow_;                                                             // 0x0B0
    int displayEnable_;                                                             // 0x100
    int animFlag_;                                                                  // 0x104
    int counter_;                                                                   // 0x108  0-119: the cloud swells for the first 60
    int high_;                                                                      // 0x10C

    virtual void setup();
    virtual void cleanup();
    virtual void setRotate(unsigned int rot);
    virtual void draw(dss::Vector2<int>& pos);
    virtual void setHigh(int high);
    virtual void setAlpha(unsigned char alpha);
    virtual void setSpritePosition(int x, int y);
    virtual void setDepth(int depth);
    virtual void setShadowWH(int w, int h);
    virtual void setDisplayEnable(int flag);
    virtual int isDisplayEnable();
    virtual void setStayFlag(int flag);
    virtual void setAnimFlag(int flag);
    virtual void setShadowFlag(int flag);
    virtual void setShadowDepth(int depth);

    DqvFieldCarrier02128d9c();
    ~DqvFieldCarrier02128d9c();
};

// +0xDFC: h309 (64x64) over h310, both moved by offset_ and the first by high_
/* vtable 0x021360DC */
struct DqvFieldCarrier021290a4 : FieldCarrirerDraw {
    SpriteCharacter body_;                                                          // 0x010
    SpriteCharacter shadow_;                                                        // 0x0EC
    int offsetX_;                                                                   // 0x1C8
    int offsetY_;                                                                   // 0x1CC
    int high_;                                                                      // 0x1D0

    virtual void setup();
    virtual void cleanup();
    virtual void setRotate(unsigned int rot);
    virtual void draw(dss::Vector2<int>& pos);
    virtual void unkvirt_18(int a, int b);
    virtual void unkvirt_1c(int a);
    virtual void setSpritePosition(int x, int y);
    virtual void setDepth(int depth);
    virtual void setShadowWH(int w, int h);
    virtual void setDisplayEnable(int flag);
    virtual int isDisplayEnable();
    virtual void setStayFlag(int flag);
    virtual void setAnimFlag(int flag);
    virtual void setShadowFlag(int flag);
    virtual void setShadowDepth(int depth);

    DqvFieldCarrier021290a4();
    ~DqvFieldCarrier021290a4();
};
