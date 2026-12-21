#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Billboard.hpp"
#include "main/dss/Camera.hpp"
#include "main/data/DataObject.hpp"
#include "main/cmn/ResourceStorage.hpp"
#include "main/cmn/CommonEffect.hpp"
#include "main/cmn/CommonEffectResource.hpp"

struct BillboardItem : TextureBillboard {
    DataObject data_;                           // 0xB8

    BillboardItem();
    ~BillboardItem();
    void setup(const char* name);
    void setup(const char* name, int icon);
    void setVertex(const BillboardVertex* vertex);      // DQV: Billboard's setVertex
    void setTexCoord(const BillboardTexCoord* texCoord);  // DQV: Billboard's setTexCoord
    virtual void draw();
    void cleanup();
};

extern "C" {
    void MI_UncompressLZ8(const void* src, void* dst);              // MI_UncompressLZ8
    void MI_UncompressHuffman(const void* src, void* dst);              // MI_UncompressHuffman
    void MI_UncompressRL8(const void* src, void* dst);              // MI_UncompressRL8
}

// DQV: 32 items (DQIV 4); ids below 1000 are item icons, 1000-1002 gold, ! and ?,
// 2000 the exhibit mark, 9999 numbers
/* vtable 0x02151B60 */
struct BillboardItemResource : cmn::ResourceStorage {
    BillboardItem m_item[32];                   // 0x80C

    BillboardItemResource();
    ~BillboardItemResource();
    virtual void initialize();
    virtual void terminate();
    BillboardItem* getResource(int id);
    virtual int loadResource(int id);
    virtual void releaseResource(int id);
};

struct RiseupParam {
    int maxHigh_;                               // 0x00
    int velocity_;                              // 0x04
    int startWait_;                             // 0x08
    int endWait_;                               // 0x0C
    int sound_;                                 // 0x10
    int fadein_;                                // 0x14
    int fadeout_;                               // 0x18
};

// DQV: 0x18 long (DQIV's counters and phase are the derived classes'); four more virtuals
/* vtable 0x02151A0C */
struct TownRiseupBase {
    // vtable                                   // 0x00
    int index_;                                 // 0x04
    dss::Fix32Vector3 position_;                // 0x08
    int enable_;                                // 0x14

    static dss::Camera* camera_;
    static RiseupParam defaultParam[4];

    TownRiseupBase();
    ~TownRiseupBase();
    virtual void execute();
    virtual void draw() = 0;
    virtual int getType() = 0;
    virtual int getResorceType() = 0;
    virtual void setup(int type);
    virtual void setType(int type);
    virtual void setupNear(int flag);
    virtual void unkVirtual_1c(int a);          // DQV (the medal passes it to its sprite)
    virtual void cleanup();
    virtual void setPosition(dss::Fix32Vector3 pos);
    virtual void setScriptData(dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int wait);  // DQV: wait
    virtual void setScriptFade(dss::Fix32Vector3 pos, int frame, int flag);
    virtual void setEndWait(int a);          // DQV: the icon's end wait
    virtual void setStartWait(int a);          // DQV: the icon's start wait
    virtual bool isFinish() { return enable_ == 0; }
    virtual void setResource(void* resource) = 0;
    virtual void setIcon(int a);          // DQV
    static void setCamera(dss::Camera* camera);
    static dss::Camera* getCamera();
    void calcNearPos(dss::Fix32Vector3& pos, dss::Fix32 scale);
};

// DQV: types up to 0x107 and 1000 rise with the first parameters, 1001 the second
/* vtable 0x02151AC8 */
struct TownRiseupIcon : TownRiseupBase {
    enum {
        RISEUP_NONE = 0,
        RISEUP_START_WAIT = 1,
        RISEUP_RISING = 2,
        RISEUP_END_WAIT = 3,
        RISEUP_FADE_OUT = 4
    };

    BillboardItem* item_;                       // 0x18
    int phase_;                                 // 0x1C
    char alpha_;                                // 0x20
    int height_;                                // 0x24
    int endCounter_;                            // 0x28
    int startCounter_;                          // 0x2C
    const RiseupParam* param;                   // 0x30

    TownRiseupIcon();
    ~TownRiseupIcon();
    virtual void setup(int type);
    virtual void setType(int type);
    virtual void setResource(void* resource);
    virtual void setPosition(dss::Fix32Vector3 pos);
    virtual void execute();
    virtual void draw();
    virtual bool isFinish();
    virtual void setEndWait(int a) { endCounter_ = a; }
    virtual void setStartWait(int a) { startCounter_ = a; }
    virtual int getResorceType() { return 0; }
    virtual int getType() { return 0; }
};

// DQV: a start wait (startCounter_, set with setScriptData or setStartWait) delays the move
/* vtable 0x02151C50 */
struct TownRiseupSprite : TownRiseupBase {
    enum {
        SPRITE_START_WAIT = 0,
        SPRITE_ANIMATION = 1,
        SPRITE_MOVE = 2,
        SPRITE_FADE_IN = 3,
        SPRITE_FADE_OUT = 4
    };

    cmn::CommonEffectFlat sprite_;              // 0x018
    int phase_;                                 // 0x0E8
    dss::Fix32Vector3 move_;                    // 0x0EC
    dss::Fix32Vector3 start_;                   // 0x0F8
    dss::Fix32Vector3 end_;                     // 0x104
    int frame_;                                 // 0x110
    int counter_;                               // 0x114
    dss::Fix32 alpha_;                          // 0x118
    int startCounter_;                          // 0x11C  DQV

    TownRiseupSprite();
    ~TownRiseupSprite();
    virtual void setup(int type);
    virtual void setupNear(int flag);
    virtual void unkVirtual_1c(int a);
    virtual void setResource(void* resource);
    virtual void execute();
    virtual void draw();
    virtual void cleanup();
    virtual void setPosition(dss::Fix32Vector3 pos);
    virtual bool isFinish();
    virtual void setScriptData(dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int wait);
    virtual void setScriptFade(dss::Fix32Vector3 pos, int frame, int flag);
    virtual void setStartWait(int a);
    virtual int getResorceType() { return 1; }
    virtual int getType() { return 1; }
};

/* vtable 0x02151C04 */
struct TownRiseupScriptMove : TownRiseupBase {
    BillboardItem* item_;                       // 0x18
    dss::Fix32Vector3 start_;                   // 0x1C
    dss::Fix32Vector3 end_;                     // 0x28
    int frame_;                                 // 0x34
    int counter_;                               // 0x38

    TownRiseupScriptMove();
    ~TownRiseupScriptMove();
    virtual void setup(int type);
    virtual void setResource(void* resource);
    virtual void execute();
    virtual void draw();
    virtual bool isFinish();
    virtual void setScriptData(dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int wait);
    virtual int getResorceType() { return 0; }
    virtual int getType() { return 3; }         // DQV (DQIV 2)
};

// DQV: 0x100 long, its own phase and counters; getType 4
/* vtable 0x02151B14 */
struct TownRiseupMedal : TownRiseupBase {
    enum {
        RISEUP_NONE = 0,
        RISEUP_START_WAIT = 1,
        RISEUP_RISING = 2,
        RISEUP_END_WAIT = 3,
        RISEUP_FADE_OUT = 4
    };

    cmn::CommonEffectFlat sprite_;              // 0x018
    int phase_;                                 // 0x0E8
    unsigned char alpha_;                       // 0x0EC
    int height_;                                // 0x0F0
    int endCounter_;                            // 0x0F4
    int startCounter_;                          // 0x0F8
    const RiseupParam* param;                   // 0x0FC

    TownRiseupMedal();
    ~TownRiseupMedal();
    virtual void setup(int type);
    virtual void setType(int type);
    virtual void setResource(void* resource);
    virtual void setPosition(dss::Fix32Vector3 pos);
    virtual void execute();
    virtual void draw();
    virtual void cleanup();
    virtual bool isFinish();
    virtual void setEndWait(int a) { endCounter_ = a; }
    virtual void setStartWait(int a) { startCounter_ = a; }
    virtual int getResorceType() { return 1; }
    virtual int getType() { return 4; }
};

// DQV: not in DQIV (not named yet; its file is ov001 0x021295A4). A rising 3D effect
// (type 2 of the manager); 0x360 long
/* vtable 0x0215064C */
struct DqvTownRiseup021295a4 : TownRiseupBase {
    cmn::CommonEffectCubic effect_;             // 0x018
    int unk_32c;                                // 0x32C
    dss::Fix32Vector3 unk_330;                  // 0x330
    dss::Fix32Vector3 unk_33c;                  // 0x33C
    dss::Fix32Vector3 unk_348;                  // 0x348
    int unk_354[3];                             // 0x354

    DqvTownRiseup021295a4();
    ~DqvTownRiseup021295a4();
    virtual void setup(int type);
    virtual void setResource(void* resource);
    virtual void execute();
    virtual void draw();
    virtual void cleanup();
    virtual void setPosition(dss::Fix32Vector3 pos);
    virtual bool isFinish();
    virtual int getResorceType() { return 1; }
    virtual int getType() { return 2; }
};

// DQV: not in DQIV (not named yet; its file is ov001 0x02129858). A 32-pixel cell of
// data/rise/exhibit.tex that fades in and out (the manager's type 5); 0x48 long
/* vtable 0x021506A0 */
struct DqvTownRiseup02129858 : TownRiseupBase {
    BillboardItem* item_;                       // 0x18
    int phase_;                                 // 0x1C  1: fading in, 2: fading out
    int icon_;                                  // 0x20
    BillboardTexCoord texCoord_;                // 0x24
    unsigned char fadeInFrame_;                 // 0x44
    unsigned char fadeOutFrame_;                // 0x45
    unsigned char counter_;                     // 0x46
    unsigned char alpha_;                       // 0x47

    DqvTownRiseup02129858();
    ~DqvTownRiseup02129858();
    virtual void setup(int type);
    virtual void setResource(void* resource);
    virtual void setStartWait(int a);          // fades in in a frames
    virtual void setEndWait(int a);          // fades out in a frames
    virtual void execute();
    virtual void draw();
    virtual bool isFinish();
    virtual void setIcon(int a);          // the icon (0xD0 on, 8 to a row of 32 pixels)
    virtual int getType() { return 5; }
    virtual int getResorceType() { return 0; }
};

// DQV: six kinds; the 32 of type 5 are on the heap
struct TownRiseupStorage {
    TownRiseupIcon icon_[4];                    // 0x0000
    TownRiseupSprite sprite_[16];               // 0x00D0
    DqvTownRiseup021295a4 cubic_[1];            // 0x12D0
    TownRiseupScriptMove script_[2];            // 0x1630
    TownRiseupMedal medal_[1];                  // 0x16A8
    DqvTownRiseup02129858* type5_;              // 0x17A8  32 of them
    int iconCounter_;                           // 0x17AC
    int spriteCounter_;                         // 0x17B0
    int cubicCounter_;                          // 0x17B4
    int scriptCounter_;                         // 0x17B8
    int medalCounter_;                          // 0x17BC
    int type5Counter_;                          // 0x17C0

    TownRiseupStorage();
    ~TownRiseupStorage();
    void initialize();
    void terminate();
    TownRiseupBase* getContainer(int type);
    void restoreContainer(int type);
};

// DQV: 32 at a time; drawing or running one that ended cleans it up
struct TownRiseupManager {
    TownRiseupStorage riseupStorage_;           // 0x0000
    BillboardItemResource riseupResourece_;     // 0x17C4
    cmn::CommonEffectResource effectResourece_; // 0x38D0
    TownRiseupBase* riseup_[32];                // 0x4140

    static int riseupCounter_;

    TownRiseupManager();
    ~TownRiseupManager();
    static TownRiseupManager* getSingleton();
    void initialize();
    void terminate();
    int setup(int type, dss::Fix32Vector3 pos);
    int setupMedal(dss::Fix32Vector3 pos);
    int setupSpriteNear(int type, dss::Fix32Vector3 pos, int flag, int wait);   // DQIV's setupSprite (TownActionRura's sparkles)
    int setupSprite(int type, dss::Fix32Vector3 pos, int flag, int wait);            // DQV: the flag goes to unkVirtual_1c
    int setupScript(int type, dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame);
    int setupSpriteMove(int type, dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int wait);
    int setup3DEffect(int type, dss::Fix32Vector3 pos);         // DQV: the 3D effect
    int setupSpriteFade(int type, dss::Fix32Vector3 pos, int frame, int flag);
    int setupIcon(int icon, dss::Fix32Vector3 pos);         // DQV: a type 5 icon cell (resource 2000)
    void setStartWait(int index, int a);                       // DQV: setStartWait
    void setEndWait(int index, int a);                       // DQV: setEndWait
    void setRiseupPosition(int index, dss::Fix32Vector3 pos);       // DQV: moves it
    void cleanup(int index);
    void draw();
    void execute();
    bool isFinish(int index);
    bool isUsed(int index);                              // DQV: slot index is in use
    bool isGarbageCorrect(int index);
};
