// Dragon Quest V: the particles over a map (main 0x02044D14-0x02045EEC, ARM;
// DQV's own): snow, petals, stars, leaves, the last scene's sparkles. Up to
// 196 billboards drift in a box around the camera's target, wrap round its
// sides and fade in and out; DqvUnk02045638 (a singleton) runs them.
#pragma ipa file
#include "main/dss/Billboard.hpp"
#include "main/dss/DssVectorDefault.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/Display.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "nitro/fx.hpp"
#include "nitro/fx/fx_trig.h"


// DQV: one particle
struct DqvParticle : Billboard {
    int frame_;                                 // 0xB4  frames on the animation's picture
    int anim_;                                  // 0xB8  the animation's picture
    int texIndex_;                              // 0xBC  which texture
    dss::Fix32Vector3 velocity_;                // 0xC0
    int unk_cc;                                 // 0xCC
    int state_;                                 // 0xD0  0 shown, 1 fading in, 2/3 wrapping, 4 fading out, 5 gone

    DqvParticle();
    ~DqvParticle();
    void setup();
    void resetAnim();
    void move();
    void animate();
    void fade();
    void wrap(dss::Camera* camera);
    int isVisible(dss::Camera* camera);
    void terminate();
};

// in DQV's order: the static initializer constructs them as defined, and with
// `#pragma ipa file` this order also gives DQV's .bss and .data layout
static dss::Vector2<dss::Fix16> s_corner0(-0.24f, -0.24f);
static dss::Vector2<dss::Fix16> s_corner1(0.24f, -0.24f);
static dss::Vector2<dss::Fix16> s_corner2(0.24f, 0.24f);
static dss::Vector2<dss::Fix16> s_corner3(-0.24f, 0.24f);
static BillboardVertex s_vertex(s_corner0, s_corner1, s_corner2, s_corner3);
static TextureObject* s_texture[3];
static DataObject s_textureData[3];
static int s_frameCount[3];                     // pictures - 1 per texture (0: none)
static int s_animWait = 8;                      // frames per picture
static int s_width = 0xffff;
static int s_texCount;                          // textures - 1
static int s_minX = -s_width / 2;
static int s_maxX = s_width / 2;
static int s_height = 0xffff;
static int s_minY = -s_height * 7 / 8;
static int s_depth = 0xffff;
static int s_maxY = s_height / 8;
static int s_minZ = -s_depth / 2;
static int s_maxZ = s_depth / 2;
static dss::Fix32 s_cosFov(0xfc2);              // a particle further from the view direction is not drawn
static dss::Fix32Vector3* s_viewDir;            // the camera's view direction (the frame's screen)
static BillboardTexCoord s_texCoord[8];         // the pictures of a 128x16 texture

ARM DqvParticle::DqvParticle()
{
}

ARM DqvParticle::~DqvParticle()
{
}

// the box's width (x)
ARM void unkfunc_dqv_02044d60(int width)
{
    s_width = width;
    s_minX = -width / 2;
    s_maxX = width / 2;
}

// its height (y): most of it below the target
ARM void unkfunc_dqv_02044d94(int height)
{
    s_height = height;
    s_minY = -height * 7 / 8;
    s_maxY = height / 8;
}

// its depth (z)
ARM void unkfunc_dqv_02044dd4(int depth)
{
    s_depth = depth;
    s_minZ = -depth / 2;
    s_maxZ = depth / 2;
}

ARM void unkfunc_dqv_02044e08(int type)
{
    switch (type) {
    case 0:
        s_textureData[0].setup("data/particle/mcyuki1.tex", 0, 0);
        s_frameCount[0] = 0;
        s_texCount = 0;
        break;
    case 1:
        s_textureData[0].setup("data/particle/hanab01.tex", 0, 0);
        s_frameCount[0] = 5;
        s_texCount = 0;
        break;
    case 2:
        s_textureData[0].setup("data/particle/djhosi1.tex", 0, 0);
        s_frameCount[0] = 0;
        s_texCount = 0;
        break;
    case 3:
        s_textureData[0].setup("data/particle/leaves1.tex", 0, 0);
        s_textureData[1].setup("data/particle/leaves2.tex", 0, 0);
        s_textureData[2].setup("data/particle/leaves3.tex", 0, 0);
        s_frameCount[0] = 6;
        s_frameCount[1] = 3;
        s_frameCount[2] = 6;
        s_texCount = 2;
        break;
    default:
        s_textureData[0].setup("data/particle/lastkira.tex", 0, 0);
        s_frameCount[0] = 7;
        s_texCount = 0;
        break;
    }
    for (int i = 0; i < s_texCount + 1; i++) {
        s_texture[i] = (TextureObject*)s_textureData[i].getAddr();
        s_texture[i]->setupVram(1);
    }
}

ARM void unkfunc_dqv_02044fb0()
{
    for (int i = 0; i < s_texCount + 1; i++) {
        s_texture[i]->freeVram();
        s_textureData[i].cleanup();
    }
}

ARM void DqvParticle::setup()
{
    texIndex_ = 0;
    for (int i = 0; i < 8; i++) {
        dss::Vector2<dss::Fix32> topLeft((long)(i * 16), 0L);
        dss::Vector2<dss::Fix32> topRight((long)((i + 1) * 16), 0L);
        dss::Vector2<dss::Fix32> bottomRight((long)((i + 1) * 16), 16L);
        dss::Vector2<dss::Fix32> bottomLeft((long)(i * 16), 16L);
        s_texCoord[i].set(bottomLeft, bottomRight, topRight, topLeft);
    }
    setVertex(&s_vertex);
    setTexCoord(s_texCoord);
    setPolygonID(0x3c);
    if (s_texCount) {
        texIndex_ = dssrand::rand(s_texCount);
    }
    texture_ = s_texture[texIndex_];
    setAlpha(0);
    alpha_ = 0;
    frame_ = 0;
    anim_ = 0;
    state_ = 1;
}

ARM void DqvParticle::resetAnim()
{
    frame_ = 0;
    if (s_frameCount[texIndex_] == 0) {
        anim_ = 0;
        return;
    }
    anim_ = dssrand::rand(s_frameCount[texIndex_]);
}

ARM void DqvParticle::move()
{
    position_.vx.value += velocity_.vx.value;
    position_.vy.value += velocity_.vy.value;
    position_.vz.value += velocity_.vz.value;
    animate();
    fade();
}

ARM void DqvParticle::animate()
{
    int count = s_frameCount[texIndex_];
    if (count == 0) {
        return;
    }
    if (frame_ >= s_animWait) {
        anim_ = (anim_ + 1) % (count + 1);
        frame_ = 0;
        setTexCoord(&s_texCoord[anim_]);
    }
    frame_++;
}

ARM void DqvParticle::fade()
{
    switch (state_) {
    case 1:
        alpha_++;
        if (alpha_ > 0x1f) {
            alpha_ = 0x1f;
            state_ = 0;
        }
        return;
    case 2:
        if (alpha_ >= 1) {
            alpha_--;
            return;
        }
        alpha_ = 0;
        state_ = 3;
        return;
    case 3:
        state_ = 1;
        return;
    case 4:
        if (alpha_ <= 1) {
            alpha_ = 0;
            state_ = 5;
            return;
        }
        alpha_--;
        setAlpha(alpha_);
        return;
    }
}

ARM void DqvParticle::wrap(dss::Camera* camera)
{
    dss::Fix32Vector3& target = camera->getTarget();
    if (state_ == 3) {
        int d = target.vx.value - position_.vx.value;
        if (d < s_minX) {
            position_.vx.value -= s_width;
        } else if (d > s_maxX) {
            position_.vx.value += s_width;
        }
        d = target.vy.value - position_.vy.value;
        if (d < s_minY) {
            position_.vy.value -= s_height;
        } else if (d > s_maxY) {
            position_.vy.value += s_height;
        }
        d = target.vz.value - position_.vz.value;
        if (d < s_minZ) {
            position_.vz.value -= s_depth;
        } else if (d > s_maxZ) {
            position_.vz.value += s_depth;
        }
        return;
    }
    if (state_ == 2) {
        return;
    }
    int d = target.vx.value - position_.vx.value;
    if (d < s_minX) {
        state_ = 2;
    } else if (d > s_maxX) {
        state_ = 2;
    }
    d = target.vy.value - position_.vy.value;
    if (d < s_minY) {
        state_ = 2;
    } else if (d > s_maxY) {
        state_ = 2;
    }
    d = target.vz.value - position_.vz.value;
    if (d < s_minZ) {
        state_ = 2;
    } else if (d > s_maxZ) {
        state_ = 2;
    }
}

ARM PC_HOOKABLE int DqvParticle::isVisible(dss::Camera* camera)
{
    dss::Fix32Vector3& eye = camera->getPosition();
    VecFx32 dir;
    dir.x = position_.vx.value - eye.vx.value;
    dir.y = position_.vy.value - eye.vy.value;
    dir.z = position_.vz.value - eye.vz.value;
    func_020630ec(&dir, &dir);
    if (func_02062fcc((VecFx32*)s_viewDir, &dir) >= s_cosFov.value) {
        return 1;
    }
    return 0;
}

ARM void DqvParticle::terminate()
{
}

ARM DqvUnk02045638::DqvUnk02045638() : unk_04(0), unk_08(0)
{
}

ARM DqvUnk02045638::~DqvUnk02045638()
{
}

ARM DqvUnk02045638* unkfunc_dqv_02045638()
{
    static DqvUnk02045638 s_instance;
    return &s_instance;
}

ARM void DqvUnk02045638::unkfunc_dqv_0204568c()
{
    if (g_GlobalDQ4.isPartId(4)) {
        camera_ = &TownCamera::getSingleton()->camera_;
    } else {
        camera_ = &DqvFieldUnk02135124::getSingleton()->camera_;
    }
    s_cosFov.value = FX_SinCosTable_[(((camera_->m_camera0.getFOV2() << 16) / 360) >> 4) * 2 + 1];
}

ARM void DqvUnk02045638::unkfunc_dqv_02045710(int type)
{
    switch (type) {
    case 0:
        scaleMax_ = dss::Fix32(0.7f);
        scaleMin_ = dss::Fix32(0.25f);
        count_ = 0x50;
        height_.value = 0x10000;
        velocityBase_.set(0.0f, -0.02f, 0.0f);
        velocityRange_.set(0.0149f, 0.001f, 0.0149f);
        unkfunc_dqv_02044d94(0xffff);
        break;
    case 1:
        scaleMax_.value = 0x1000;
        scaleMin_ = dss::Fix32(0.3f);
        count_ = 0;
        height_.value = 0x10000;
        velocityBase_.set(-0.0146f, -0.02f, -0.0049f);
        velocityRange_.set(0.0188f, 0.001f, 0.0068f);
        unkfunc_dqv_02044d94(0xffff);
        break;
    case 2:
        scaleMax_.value = 0x1000;
        scaleMin_.value = 0x4cc;
        count_ = 0x80;
        height_.value = -0x10000;
        velocityBase_.set(0.001f, 0.0063f, 0.001f);
        velocityRange_.set(0.0198f, 0.0098f, 0.0198f);
        unkfunc_dqv_02044d94(0xa000);
        break;
    case 3:
        scaleMax_ = dss::Fix32(0.9f);
        scaleMin_ = dss::Fix32(0.4f);
        count_ = 0x28;
        height_.value = 0x10000;
        velocityBase_.set(0.0f, -0.02f, 0.0f);
        velocityRange_.set(0.0149f, 0.001f, 0.0149f);
        unkfunc_dqv_02044d94(0x7000);
        break;
    default:
        scaleMax_ = dss::Fix32(1.0f);
        scaleMin_ = dss::Fix32(0.5f);
        count_ = 0;
        height_.value = -0x10000;
        velocityBase_.set(-0.0127f, -0.0115f, 0.0f);
        velocityRange_.set(0.0198f, 0.0098f, 0.0198f);
        unkfunc_dqv_02044d60(0xe000);
        unkfunc_dqv_02044d94(0x10000);
        unkfunc_dqv_02044dd4(0xa000);
        break;
    }
}

ARM void DqvUnk02045638::unkfunc_dqv_020459c0(int type)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 velocity;
    dss::Fix32 scale;
    unkfunc_dqv_02044e08(type);
    unkfunc_dqv_02045710(type);
    unk_08 = 0;
    unk_04 = 1;
    DqvParticle particle;
    particles_ = (DqvParticle*)dssAlloc(&g_appHeap, sizeof(DqvParticle) * 196, 0x20);
    for (int i = 0; i < 196; i++) {
        dss::memcpy(&particles_[i], &particle, sizeof(DqvParticle));
        particles_[i].setup();
        unkfunc_dqv_02045a8c(i);
    }
}

ARM void DqvUnk02045638::unkfunc_dqv_02045a8c(int index)
{
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 velocity;
    dss::Fix32 scale;
    int width = s_width;
    pos.vx.value = dssrand::rand(width) - width / 2;
    int depth = s_depth;
    pos.vz.value = dssrand::rand(depth) - depth / 2;
    pos.vy.value = dssrand::rand(absInt(height_.value));
    scale.value = scaleMin_.value + dssrand::rand(scaleMax_.value - scaleMin_.value);
    if (velocityRange_.vx.value > 0) {
        velocity.vx.value = velocityBase_.vx.value + dssrand::rand(velocityRange_.vx.value) - velocityRange_.vx.value / 2;
    }
    if (velocityRange_.vy.value > 0) {
        velocity.vy.value = velocityBase_.vy.value + dssrand::rand(velocityRange_.vy.value) - velocityRange_.vy.value / 2;
    }
    if (velocityRange_.vz.value > 0) {
        velocity.vz.value = velocityBase_.vz.value + dssrand::rand(velocityRange_.vz.value) - velocityRange_.vz.value / 2;
    }
    particles_[index].setPosition(pos);
    particles_[index].setScale(scale);
    particles_[index].velocity_ = velocity;
    particles_[index].resetAnim();
}

ARM void DqvUnk02045638::unkfunc_dqv_02045c00()
{
    for (int i = 0; i < 196; i++) {
        particles_[i].terminate();
    }
    dssFree(&g_appHeap, particles_);
    unkfunc_dqv_02044fb0();
    unk_04 = 0;
}

ARM void DqvUnk02045638::unkfunc_dqv_02045c4c()
{
    if (unk_04) {
        unkfunc_dqv_02045c00();
    }
}

ARM void DqvUnk02045638::unkfunc_dqv_02045c64()
{
    if (!unk_04) {
        return;
    }
    if (unk_08) {
        return;
    }
    int gone = 0;
    for (int i = 0; i < count_; i++) {
        particles_[i].move();
        if (particles_[i].state_ == 5) {
            gone++;
        }
    }
    count_ -= gone;
}

ARM void DqvUnk02045638::unkfunc_dqv_02045ce0()
{
    int drawn = 0;
    if (!unk_04) {
        return;
    }
    int screen;
    if (g_GlobalDQ4.isPartId(4)) {
        screen = !(getDisplayFrame() & 1);
    } else {
        screen = getDisplayFrame() & 1;
    }
    s_viewDir = &(screen == 0 ? camera_->m_camera0 : camera_->m_camera1).viewDir_;
    for (int i = 0; i < count_; i++) {
        particles_[i].wrap(&camera_->m_camera0);
    }
    for (int i = 0; i < count_; i++) {
        if (particles_[i].isVisible(screen == 0 ? &camera_->m_camera0 : &camera_->m_camera1)) {
            particles_[i].setPolygonID(drawn & 0x3f);
            particles_[i].draw();
            drawn++;
        }
    }
}

ARM void DqvUnk02045638::unkfunc_dqv_02045dfc(int count)
{
    if (count_ > count) {
        for (int i = count; i < count_; i++) {
            particles_[i].state_ = 4;
        }
        return;
    }
    for (int i = count; i < count_; i++) {
        particles_[i].state_ = 1;
    }
    count_ = count;
}
