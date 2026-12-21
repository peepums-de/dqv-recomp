#pragma once
#include <globaldefs.h>
#include "main/dss/Billboard.hpp"
#include "main/dss/PolygonObject.hpp"
#include "main/dss/Camera.hpp"
#include "main/data/DataObject.hpp"

// Shadow under a billboard character: a textured quad, or the shadow volume of s_shadowPolygons[0]
/* vtable 0x0209a630 (DQV) */
struct CharacterShadow : PolygonObject {
    virtual void draw();
    virtual void setPosition(const dss::Fix32Vector3& position);    // DQV: 0x80 above the ground

    CharacterShadow();
    ~CharacterShadow();
    void setup(int type);            // setup
    void unkfunc_02049f70();

    static void reload();             // reload the shadow texture and polygons
    static void load();             // load the shadow texture, build the shadow polygons
    static void unload();             // release the shadow texture
    static void setType(int type);     // shadow type
    static int isEnable();              // shadow enable
    static dss::Fix32Vector3 getScale();    // DQV: the shadow scale for a 32-dot character
};

/* vtable 0x0209a5f0 (DQV) */

#include "main/dss/TextureBillboard.hpp"

struct BillboardCharacter : TextureBillboard {
    // DQV's flags (DQIV's below 0x40 are one bit lower)
    enum {
        FLAG_ENABLE = 0x2,
        FLAG_DISPLAY = 0x4,
        FLAG_ANIM = 0x8,
        FLAG_STAY = 0x10,                       // the shadow follows the character
        FLAG_NEAR = 0x20,
        FLAG_SHADOW = 0x40,
        FLAG_SLEEP = 0x80,
        FLAG_WRIGGLE = 0x100,
        FLAG_ANIM_NEUTRAL = 0x200,
        FLAG_ANIM_PALLET = 0x400,
        FLAG_RELOAD = 0x800,
        FLAG_DRAW_RESET = 0x1000,
        FLAG_BODY_OFF = 0x2000,                 // DQV: the shadow only (no box test in DisplayCharacter)
        FLAG_DEFAULT = 0x1256
    };

    virtual void draw();
    virtual void setPosition(const dss::Fix32Vector3& position);

    unsigned short direction_;                  // 0xB8
    unsigned short preDirection_;               // 0xBA
    int textureNum_;                            // 0xBC
    int dispDirection_;                         // 0xC0
    int reverse_;                               // 0xC4
    unsigned short flag_;                       // 0xC8
    DataObject data_;                           // 0xCC
    void* textures_[8];                         // 0xDC
    dss::Fix32Vector3 paletteRgbRate_;          // 0xFC palette rgb rate
    dss::Fix32Vector3 shadowScale_;             // 0x108 DQV: the shadow's scale for this character's size
    short textureIndex_;                        // 0x114
    dss::Vector2<dss::Fix32> uvOffset;          // 0x118
    int anmIndex_;                              // 0x120
    unsigned int anmTime_;                      // 0x124
    CharacterShadow shadow_;                    // 0x128
    unsigned char width_;                       // 0x1AC DQV: the sprite's size in dots (32 by default)
    unsigned char height_;                      // 0x1AD DQV

    static dss::BitFlag<unsigned char> allFlag_;
    static dss::Camera* camera_;
    static int allAnimLock;
    static int changeAngle_;

    BillboardCharacter();
    ~BillboardCharacter() {}
    void setSize(int width, int height);  // DQV: the sprite's size
    void setTexture(void* data);
    void resetTexture();
    void freeTexture();                    // free the texture VRAM
    void* getTexture(int index);      // DQV: a direction's texture
    void setup(const char* name, int a);
    void setupTexture();                    // initialize after the data is loaded
    void cleanup();
    void execute();
    void startAnimation(int index);
    void setRotate(unsigned short direction);
    unsigned short getDirection();      // DQV: getRotate
    void setTextureIndex(int index);           // select the direction texture
    void setCameraDirection(const dss::Fix32Vector3* direction);
    void setShadowPos(const dss::Fix32Vector3* position);
    void setStaticShadowType(int type);    // CharacterShadow's type, shared by all
    void setShadowAlpha(int alpha);
    void setDisplayEnable(int flag);
    void setDisplay(int flag);
    int isDisplay();
    int isDisplayEnable();
    void setShadowStay(int flag);
    void setAnimFlag(int type);
    void setNearFlag(int flag);
    void setShadowFlag(int flag);
    void setBoxTestOff(int off);               // DQV: FLAG_BODY_OFF
    void setSleepFlag(int flag);
    void setWriggleFlag(int flag);
    void setScaleByDistance(dss::Fix32 scale);    // scale by the camera distance
    static void setCamera(dss::Camera* camera);
    static dss::Camera* getCamera();     // camera
    static void setAllCharaAnim(int flag);
    static bool isAllAnimation();
    void setPaletteRgbRate(const dss::Fix32Vector3* rate);   // palette rgb rate
    void setPaletteAnim(int flag);            // FLAG_ANIM_PALLET
    void reload();                    // reload the shadow
};

extern dss::Fix32 data_020f22c4;
