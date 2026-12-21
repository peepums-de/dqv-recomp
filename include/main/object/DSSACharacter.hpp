#pragma once
#include <globaldefs.h>
#include "main/dss/Position.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/CharacterPalette.hpp"

struct DSSACharacterData {
    LZDataObject textureData_;                  // 0x00
    LZDataObject animationData_;                // 0x10

    DSSACharacterData();
    ~DSSACharacterData();
    void setup(void* texture, void* animation) {
        textureData_.setup(texture);
        animationData_.setup(animation);
    }
    void cleanup() {
        animationData_.cleanup();
        textureData_.cleanup();
    }
};

// DQV: 17 animations (DQIV 14); the town's monster companions and the battle
// monsters. A run of numbered .dssa files can be streamed through slots 0
// and 1 (setupTexture with a name, unkfunc_dqv_02052754).
/* vtable 0x0209a478 (DQV) */
struct DqvDataObject;
struct DSSACharacter : Position {
    virtual void setScale(dss::Fix32 scale);    // DQV: every animation's

    int textureLoaded_;                         // 0x034
    int currentAnimationIndex_;                 // 0x038  0: the motion is over (the town)
    int nextAnimationIndex_;                    // 0x03C
    int firstAnimationIndex_;                   // 0x040
    DSSAObjectWithCamera dssaObject_[17];       // 0x044
    TextureObject* texture_;                    // 0xAE4
    CharacterPalette palette_;                  // 0xAE8
    DataObject* dataObject_;                    // 0xEFC
    dss::Flag flag_;                            // 0xF00
    long flagCount_;                            // 0xF04
    int flagIndex_;                             // 0xF08
    int specialIndex_;                          // 0xF0C

    DSSACharacter();
    ~DSSACharacter();
    void setupData(DqvDataObject* texture, DqvDataObject* anim);        // DQV: the texture loaded first
    void setupTexture(TextureObject* texture, DataObject* anim);       // DQIV setup
    void setupTexture(TextureObject* texture, const char* name, int last);  // DQV: streamed .dssa files
    void cleanup();
    void unkfunc_dqv_02052754();                // DQV: the next streamed file once one ends
    void draw();
    bool start(int index, int loop);
    void setAlpha(int alpha);
    bool isEnable(int index);
    int getCurrentFrame();
    int getMaxFrame();
    dss::Fix32Vector3 getNullPosition(int index, int type);
    void setCurrentFrame(int index, int frame);
    void setCameraType(DSSAObjectWithCamera::CameraType type);
    static void setCamera(dss::Camera* camera) { DSSAObjectWithCamera::setCamera(camera); }
    void pause(bool pause);
};
