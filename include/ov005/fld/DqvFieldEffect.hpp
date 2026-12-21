#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/CommonEffect.hpp"
#include "main/cmn/CommonEffectResource.hpp"

// Dragon Quest V (ov005): the base of the world map effect manager's units
// (DqvFieldUnk02134da0's 16; vtable 0x02136B28). Not in DQIV; slot names from
// what the base does, placeholders where it has no body.
struct DqvFieldEffect {
    int id_;                                    // 0x04
    dss::Fix32Vector3 position_;                // 0x08
    int active_;                                // 0x14

    virtual void execute();
    virtual void draw() = 0;
    virtual void start(int id);
    virtual void stop();
    virtual int unkvirt_10() = 0;                // which pool it came from (0)
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual int isEnd() { return active_ == 0; }
    virtual void setup(cmn::CommonEffectData* data) = 0;

    DqvFieldEffect();
    ~DqvFieldEffect();
};

// a unit drawing one CommonEffectScreen (vtable 0x02136B50, 0xE4 bytes)
struct DqvFieldEffectScreen : DqvFieldEffect {
    cmn::CommonEffectScreen effect_;            // 0x18

    virtual void execute();
    virtual void draw();
    virtual void start(int id);
    virtual void stop();
    virtual int unkvirt_10() { return 0; }
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual int isEnd();
    virtual void setup(cmn::CommonEffectData* data);

    DqvFieldEffectScreen();
    ~DqvFieldEffectScreen();
};

// 16 units handed out and taken back (0x02135080-0x02135114)
struct DqvFieldEffectPool {
    DqvFieldEffectScreen unit_[16];             // 0x000
    int count_;                                 // 0xE40

    DqvFieldEffectPool();
    ~DqvFieldEffectPool();
    void clear();
    void unkfunc_dqv_021350d4();
    DqvFieldEffectScreen* get(int pool);        // a unit not running (pool 0), NULL if none
    void release(int pool);
};
