#pragma once
#include <globaldefs.h>
#include "main/object/BillboardCharacter.hpp"
#include "nitro/g3.hpp"

/* vtable 0x0209a6a8 (DQV) */
struct DisplayCharacter : BillboardCharacter {
    enum {
        FLAG_CULL_OFF = 0x4000,                 // DQV: drawn wherever the camera looks
    };

    virtual void draw();
    virtual void setAlpha(int alpha);
    virtual void setRender(Render* render);
    virtual void removeRender();

    Billboard head_;                            // 0x1B0 (DQV)
    unsigned short fadeTime_;                   // 0x264 DQV: palette fade length in frames (0: none)
    unsigned short fadeCount_;                  // 0x266 DQV
    unsigned short fadeTarget_[16];             // 0x268 DQV: the palette faded to
    unsigned short fadeSource_[16];             // 0x288 DQV: the palette faded from
    int fadeTexture_;                           // 0x2A8 DQV: the direction texture whose palette fades

    static dss::DualCameraBase* camera_;        // DQV: set by the town, for the view cone
    static int shadowType_;
    static int headEnable_;
    static dss::Fix32 workScale_;
    static dss::Fix32Vector3 boxTestRotate_;
    static dss::Fix32Vector3 boxTestScale_;
    static GXBoxTestParam boxTestParam_;
    static dss::Fix32 boxTestRate_;
    static dss::Fix32 nearBodyOffset_;
    static dss::Fix32 nearHeadOffset_;
    static dss::Fix32 sleepHeight_;
    static dss::Fix32 sleepBodyOffset_;
    static dss::Fix32 sleepHeadOffset_;
    static dss::Fix32Vector3 sleepOffset_[8];   // DQV: 8 directions

    static void setShadowType(int type);        // not linked in DQV
    static void setEnable(int enable);          // not linked in DQV
    DisplayCharacter();
    ~DisplayCharacter();
    void setTexture(void* data);
    void resetTexture();
    void setup(const char* name, int a);
    void cleanup();
    int box_testx1();                           // the DS GPU's box test says it is outside the view
    int unkfunc_dqv_02057098();                 // DQV: outside a narrow cone around the camera's direction
    void drawSleepCharacter();
    void drawQuad(dss::Fix32Vector3& position, BillboardVertex* vertex, BillboardTexCoord* texCoord);
    void exec();                                // body and head moved towards the camera, the head scaled
    void setColor(int color);
    void unkfunc_dqv_02057998(bool off);        // DQV: FLAG_CULL_OFF
    void setSleep(int sleep);
    int unkfunc_dqv_020579d0();                 // DQV: a palette fade runs
    void unkfunc_dqv_020579e8(int tone, int time);  // DQV: fade the shown direction's palette to a tone
    void unkfunc_dqv_02057acc();                // DQV: one step of the palette fade
};
