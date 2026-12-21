#pragma once
#include "main/sound/Sound.hpp"
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/fld/FldStage.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/object/PaletteAnimationObject.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/global/DemoPart.hpp"

// Dragon Quest V's opening and ending scenes (overlay 4). DQIV had the
// opening in the main module (LogoPart); DQV runs each scene as a DemoPart.


#ifdef DQ5_MOD
// DQ5 mod (the Thor's 16:9 screen): the opening's 2D animations drawn once
// for both DS screens. Their screen space (x 0-256, y 0-192, y down) is
// stretched over the upper screen (y -256..-64 there), the gap between the
// screens (-64..0) and the lower one (0..192), as wide as 16:9 makes it.
struct ModScreenDSSA : DSSAScreenObject {
    ModScreenDSSA() {}
    virtual void setupDraw();
};
typedef ModScreenDSSA OpeningDSSA;
// The logo: 35% bigger and its landing place moved to the middle of the
// screen (the copyright lines stay at the bottom), with "Recompiled" under
// the subtitle once it has landed
struct ModLogoDSSA : ModScreenDSSA {
    ModLogoDSSA() {}
    virtual void setupRoot();
    virtual void drawParts(DSSAParts* parts);
};
typedef ModLogoDSSA OpeningLogoDSSA;
#else
typedef DSSAScreenObject OpeningDSSA;
typedef DSSAScreenObject OpeningLogoDSSA;
#endif

// The scenes' cameras: on the DS, the upper and lower screen's cameras of
// the map (ev17's camera 1 and 2, FLDObject::SetCameraNo) are used on
// alternate frames
struct OpeningCamera {
    dss::DualCamera camera_;                    // 0x000

    OpeningCamera();
    ~OpeningCamera();
    static OpeningCamera* getSingleton();
    void setup();
    void cleanup();
    void apply();
};

// The scenes' stage: the castle (map ev17)
struct OpeningStage {
    int loaded_;                                // 0x000
    FldStage stage_;                            // 0x004

    OpeningStage();
    ~OpeningStage();
    static OpeningStage* getSingleton();
    void load();
    void unload();
    void draw();
};

// Runs one scene (main's opening and ending part calls it)
struct OpeningDirector {
    DemoPart* part_;                            // 0x000

    OpeningDirector();
    ~OpeningDirector();
    static OpeningDirector* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
};

// The other scenes (their members when their files are decompiled)
// The staff credits before the logo: staff_u.dssa on the upper screen,
// staff_d.dssa on the lower one, both 24 pixels down
struct OpeningStaffPart : DemoPart {
    enum {
        STATE_WAIT = 0,
        STATE_CREDITS = 1,
        STATE_NEXT = 2,
        STATE_END = 3
    };

    DataObject upperData_;                      // 0x004  staff_u.dssa
    OpeningDSSA upper_;                         // 0x014
    DataObject lowerData_;                      // 0x0B0  staff_d.dssa
    OpeningDSSA lower_;                         // 0x0C0
    LZDataObject textureData_;                  // 0x15C  staff.tex.lz
    TextureObject* texture_;                    // 0x16C
    int state_;                                 // 0x170
    int frame_;                                 // 0x174

    OpeningStaffPart();
    ~OpeningStaffPart();
    static OpeningStaffPart* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void setState(int state);
};
// The ending's credits: the pictures scroll up through three sprites in turn
// (EndingPetalPart.cpp); petals from dq5ds_endhanabira.dat's heights
struct EndingPetalPart : DemoPart {
    int y_[128];                                // 0x004  each picture's height: 0x180 + 0xC0 a picture, one less a frame
    int offset_[3];                             // 0x204  the three sprites' heights apart (0, 0xC0, 0x180)
    Sprite2D sprites_[3];                       // 0x210  the pictures in turn (enable_: has a texture)
    LZDataObject textureData_[3];               // 0x2B8  endroll%02d.tex.lz
    TextureObject* textures_[3];                // 0x2E8
    int first_[6];                              // 0x2F4  the ending's first picture, by the region
    int last_[6];                               // 0x30C  ... and last
    DataObject petalData_[3];                   // 0x324  hanabira_1-3.dssa
    DSSAScreenObject petals_[3];                // 0x354
    DataObject petalTextureData_;               // 0x528  hanabira.tex
    TextureObject* petalTexture_;               // 0x538
    int ending_;                                // 0x53C  DqvSaveInfo's unk04_ (0-5; 5 ends on the last picture)
    int count_;                                 // 0x540  pictures to scroll (two dummies after the last, none for 5)
    int state_;                                 // 0x544  0 a wait, 1 scrolling, 2 the hand-over, 3 the ending 5's wait (Japan), 4 done
    int counter_;                               // 0x548
    int done_;                                  // 0x54C

    EndingPetalPart();
    ~EndingPetalPart();
    static EndingPetalPart* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void setState(int state);
    int isEnd();
};
// The ending's last picture: the pen (pen.dssa, 18 up) writes "The End"
// while the letters' palette (end.pam) fades them in; a colour that is still
// 0 leaves its pixels clear in the letters' textures
struct EndingTheEndPart : DemoPart {
    int playing_;                               // 0x004  the palette animation runs
    int wait_;                                  // 0x008  frames on this palette frame
    int frame_;                                 // 0x00C  the palette frame
    MenuSprite the_[2];                         // 0x010  the_u.tex, the_d.tex
    MenuSprite end_[2];                         // 0x0B0  end_u.tex, end_d.tex
    unsigned short colors_[256];                // 0x150  the palette frame's colours
    DataObject paletteData_;                    // 0x350  end.pam
    PaletteAnimationObject palette_;            // 0x360
    DataObject penData_;                        // 0x380  pen.dssa
    DSSAScreenObject pen_;                      // 0x390
    DataObject textureData_;                    // 0x42C  pen.tex
    TextureObject* texture_;                    // 0x43C

    EndingTheEndPart();
    ~EndingTheEndPart();
    static EndingTheEndPart* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void update();
    int isEnd();
};

extern "C" void ov004_entry(void);              // called by main right after loading the overlay


// The logo: three DSSA animations of one texture; on the DS it is drawn on
// both screens, the upper one's frames 256 pixels up (the 64 between the
// screens are the gap between them)
struct OpeningLogoPart : DemoPart {
    enum {
        STATE_WAIT = 0,
        STATE_LOGO = 1,
        STATE_TITLE = 2,
        STATE_START = 3,
        STATE_CONTINUE = 4,
        STATE_END = 5
    };

    DataObject logoData_;                       // 0x004  logo1.dssa
    OpeningLogoDSSA logo_;                      // 0x014
    DataObject logo3Data_;                      // 0x0B0  logo3.dssa
    OpeningDSSA logo3_;                         // 0x0C0
    DataObject logo4Data_;                      // 0x15C  logo4.dssa
    OpeningDSSA logo4_;                         // 0x16C
    LZDataObject textureData_;                  // 0x208  logo.tex.lz
    TextureObject* texture_;                    // 0x218
    int state_;                                 // 0x21C
    int frame_;                                 // 0x220

    OpeningLogoPart();
    ~OpeningLogoPart();
    static OpeningLogoPart* getSingleton();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void setState(int state);
};

// Not named yet (main module)
int unkfunc_dqv_020464e8();                     // the ROM's region: 1 Japan, 2 America, 3 Europe
struct DqvSaveInfo {
    int count_;                                 // 0x00  saved games?
    int unk04_;
    int unk08_;                                 // 0x08
    dss::Fix32Vector3 unk0c_;                   // 0x0C  DQV: a place (set by a script command, 0x0202EE60)
    DqvSaveInfo();                              // src/main/global/DqvSaveInfo.cpp
    ~DqvSaveInfo();
};
DqvSaveInfo* unkfunc_dqv_02043afc();
DemoPart* unkfunc_dqv_0208ae8c();
