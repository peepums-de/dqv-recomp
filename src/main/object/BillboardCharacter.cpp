// Dragon Quest V: from DQIV-DECOMP's src/main/object/BillboardCharacter.cpp, changed to DQV's
// DQV: the sprite's size is per character (width_, height_; DQIV's quads were 24x32, made once),
// the shadow scales with it, the body can be left out (FLAG_BODY_OFF)
#pragma ipa file
#define BILLBOARD_CHARACTER_TU
#include "main/object/BillboardCharacter.hpp"
#include "main/object/BillboardLiterals.hpp"
namespace dss {
template<typename T> inline Vector3<T>::Vector3() : vz(0L), vy(0L), vx(0L) {}
template<typename T> inline Vector2<T>::Vector2() : vx(0L), vy(0L) {}
}
#include "main/dss/Matrix43.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "nitro/fx/fx_atan.h"
#include "nitro/fx/fx_trig.h"
#include "nitro/os.hpp"
#include "nitro/fx.hpp"
#include "nitro/fx/fx_division.h"

#ifndef DQ5_PC  // (clang: a specialisation after use; the literals are 0, as the general constructor's)
namespace dss {
    template <>
    inline Vector3<Fix16>::Vector3() : vz(bcLiteral_Tz), vy(bcLiteral_Ty), vx(bcLiteral_Tx) {}
}
#endif


struct BillboardAnimationFrame {
    int index;
    unsigned int time;
};


// in this order: mwcc lays a file's variables out by a heap sort on size over the reversed
// order they are defined in, and DQV's layout comes out of this one
#pragma explicit_zero_data on
float bcLiteral_Scale2 = 1.927f;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
unsigned short bcLiteral_C0 = 0;
#pragma explicit_zero_data off
dss::BitFlag<unsigned char> BillboardCharacter::allFlag_(8);
#pragma explicit_zero_data on
long bcLiteral_Ey = 0;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
long bcLiteral_Ex = 0;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
static dss::Fix32 s_scale(bcLiteral_Scale);
#pragma explicit_zero_data off
#pragma explicit_zero_data on
float bcLiteral_Scale = 1.915f;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
unsigned short bcLiteral_C1 = 0;
#pragma explicit_zero_data off
static BillboardAnimationFrame s_animation[] = {
    { 0, 12 },
    { 1, 12 },
    { 2, 12 },
    { 1, 12 },
    { -1, -1 },
};
#pragma explicit_zero_data on
dss::Fix32 data_020f22c4(bcLiteral_Scale2);
#pragma explicit_zero_data off
dss::Camera* BillboardCharacter::camera_;
static int s_shadowEnable = 1;
static dss::Vector3<dss::Fix16> s_shadowVertexRightTop(1.0f, 0.0f, 1.0f);
static dss::Vector3<dss::Fix16> s_shadowVertexRightBottom(1.0f, 0.0f, -1.0f);
int BillboardCharacter::changeAngle_;
static dss::Vector3<dss::Fix16> s_shadowVertexLeftBottom(-1.0f, 0.0f, -1.0f);
static dss::Vector3<dss::Fix16> s_shadowVertexLeftTop(-1.0f, 0.0f, 1.0f);
static dss::Vector2<dss::Fix32> s_shadowTexCoordLeftTop(0, 0);
static dss::Vector2<dss::Fix32> s_shadowTexCoordLeftBottom(0, 0x20);
static dss::Vector2<dss::Fix32> s_shadowTexCoordRightBottom(0x20, 0x20);
static dss::Vector2<dss::Fix32> s_shadowTexCoordRightTop(0x20, 0);
static PolygonVertex s_shadowVertex(s_shadowVertexRightTop, s_shadowVertexRightBottom, s_shadowVertexLeftBottom,
                                    s_shadowVertexLeftTop);
static BillboardTexCoord s_shadowTexCoord(s_shadowTexCoordLeftTop, s_shadowTexCoordLeftBottom, s_shadowTexCoordRightBottom,
                                          s_shadowTexCoordRightTop);
static DataObject s_shadowData;
static void* s_shadowTexture;
int BillboardCharacter::allAnimLock;
static dss::Fix32Vector3 s_shadowScale(0.347f, 10.0f, 0.206f);
#pragma explicit_zero_data on
long bcLiteral_Tx = 0;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
unsigned short bcLiteral_C2 = 0;
#pragma explicit_zero_data off
static dss::Vector3<short> s_unused;
static dss::Vector3<dss::Fix16> s_sideVertex[4];
static dss::Fix32Vector3 s_sideDirection[32];
static PolygonVertex s_side;
static ShadowPolygon s_shadowPolygons[32];
#pragma explicit_zero_data on
long bcLiteral_Tz = 0;
#pragma explicit_zero_data off
#pragma explicit_zero_data on
long bcLiteral_Ty = 0;
#pragma explicit_zero_data off
static int s_shadowType;

ARM BillboardCharacter::BillboardCharacter() : direction_(0), flag_(0)
{
    width_ = 0x20;
    height_ = 0x20;
    flag_ = 0;
    texture_ = NULL;
    changeAngle_ = 1;
}

ARM void BillboardCharacter::setSize(int width, int height)
{
    width_ = width;
    height_ = height;
}

ARM void BillboardCharacter::setTexture(void* data)
{
    textureNum_ = getArchiveFileCount(data);
    for (int i = 0; i < textureNum_; i++) {
        textures_[i] = getArchiveFile(data, i);
    }
    OS_Wait();
    dss::Fix16 right, left, top;
    right.value = (width_ << 12) / 100;
    left.value = -right.value;
    top.value = (height_ << 12) / 100 * 2;
    dss::Vector2<dss::Fix16> leftBottom(left, bcLiteral_Ex);
    dss::Vector2<dss::Fix16> rightBottom(right, bcLiteral_Ey);
    dss::Vector2<dss::Fix16> rightTop(right, top);
    dss::Vector2<dss::Fix16> leftTop(left, top);
    dss::Vector2<dss::Fix32> texCoordLeftTop(0L, 0L);
    dss::Vector2<dss::Fix32> texCoordRightTop((long)width_, 0L);
    dss::Vector2<dss::Fix32> texCoordRightBottom((long)width_, (long)height_);
    dss::Vector2<dss::Fix32> texCoordLeftBottom(0L, (long)height_);
    BillboardVertex vertex(leftBottom, rightBottom, rightTop, leftTop);
    BillboardTexCoord texCoord(texCoordLeftBottom, texCoordRightBottom, texCoordRightTop, texCoordLeftTop);
    unkfunc_02058680(&vertex, &texCoord, textures_[0]);
    textureIndex_ = -1;
}

ARM void BillboardCharacter::resetTexture()
{
    setTexture(data_.getAddr());
    textureIndex_ = -1;
}

ARM void BillboardCharacter::freeTexture()
{
    ((TextureObject*)RenderObject::texture_)->freeVram();
}

ARM void* BillboardCharacter::getTexture(int index)
{
    if (index >= textureNum_) {
        return NULL;
    }
    return textures_[index];
}

ARM void BillboardCharacter::setup(const char* name, int a)
{
    data_.setup(name, a, 0);
    setupTexture();
}

ARM void BillboardCharacter::setupTexture()
{
    enable_ = 1;
    flag_ |= FLAG_DEFAULT;
    setTexture(data_.getAddr());
    anmIndex_ = 0;
    anmTime_ = 0;
    textureIndex_ = -1;
    preDirection_ = 5;
    setScale(s_scale);
    dss::Fix32Vector3 scale = CharacterShadow::getScale();
    shadowScale_.vx.value = scale.vx.value * width_ / 32;
    shadowScale_.vy.value = scale.vy.value * width_ / 32;
    shadowScale_.vz.value = scale.vz.value * width_ / 32;
    shadow_.setup(0);
}

ARM void BillboardCharacter::cleanup()
{
    removeRender();
    unkfunc_020586c4();
    data_.cleanup();
    shadow_.unkfunc_02049f70();
    enable_ = 0;
    flag_ = 0;
}

ARM void BillboardCharacter::draw()
{
    if (!enable_) {
        flag_ |= FLAG_DRAW_RESET;
        return;
    }
    setScale(s_scale);
    setScaleByDistance(s_scale);
    setCameraDirection(&camera_->getDirection());
    if (flag_ & FLAG_ANIM_PALLET) {
        applyTexturePaletteRgbRate((TextureObject*)texture_, &paletteRgbRate_.vx);
    }
    execute();
    if (flag_ & FLAG_SHADOW) {
        shadow_.setScale(shadowScale_);
        shadow_.draw();
    }
    if (!(flag_ & FLAG_BODY_OFF)) {
        Billboard::draw();
    }
    flag_ &= ~FLAG_DRAW_RESET;
}

ARM void BillboardCharacter::execute()
{
    if (allAnimLock == 1) {
        return;
    }
    if (flag_ & FLAG_ANIM_NEUTRAL) {
        if (!(allFlag_.flag_ & 8)) {
            return;
        }
    } else if (!(flag_ & FLAG_ANIM)) {
        return;
    }
    if (flag_ & FLAG_WRIGGLE) {
        anmTime_ += 2;
    } else {
        anmTime_ += 1;
    }
    if (anmTime_ >= s_animation[anmIndex_].time) {
        anmTime_ = 0;
        anmIndex_++;
        if (s_animation[anmIndex_].index == -1) {
            anmTime_ = 0;
            anmIndex_ = 0;
        }
    }
    startAnimation(anmIndex_);
}

ARM void BillboardCharacter::startAnimation(int index)
{
    uvOffset.vx.value = (s_animation[index].index * width_) << 12;
    texCoordOffset_.vx.value = uvOffset.vx.value;
    texCoordOffset_.vy.value = uvOffset.vy.value;
}

ARM void BillboardCharacter::setRotate(unsigned short direction)
{
    direction_ = direction;
}

ARM unsigned short BillboardCharacter::getDirection()
{
    return direction_;
}

ARM void BillboardCharacter::setTextureIndex(int index)
{
    if (textureIndex_ == index && !(flag_ & FLAG_RELOAD)) {
        return;
    }
    textureIndex_ = index;
    unkfunc_020586d4((int)textures_[index]);
    flag_ &= ~FLAG_RELOAD;
}

ARM void BillboardCharacter::setCameraDirection(const dss::Fix32Vector3* direction)
{
    if (!(flag_ & FLAG_SLEEP)) {
        if (direction_ == preDirection_ && changeAngle_ == 0 && !(flag_ & FLAG_DRAW_RESET)) {
            return;
        }
        preDirection_ = direction_;
    }
    u16 angle = FX_Atan2Idx(direction->vx.value, direction->vz.value);
    int i;
    int max;
    dispDirection_ = angle - direction_ + 0x10000;
    dispDirection_ = (u16)dispDirection_;
    if (textureNum_ == 4) {
        dispDirection_ = (u16)(dispDirection_ + 0x2000);
        for (i = 0, max = 0x4000; i < 4; i++, max += 0x4000) {
            if (dispDirection_ < max) {
                if (flag_ & FLAG_SLEEP) {
                    if (i == 0) {
                        i = 2;
                    }
                    setTextureIndex(i);
                    reverse_ = i % 2;
                } else {
                    setTextureIndex(i);
                }
                break;
            }
        }
    } else if (!(flag_ & FLAG_SLEEP)) {
        dispDirection_ = (u16)(dispDirection_ + 0x1000);
        for (i = 0; i < 8; i++) {
            if (dispDirection_ < (i << 13) + 0x2000) {
                setTextureIndex(i);
                break;
            }
        }
    } else {
        dispDirection_ = (u16)(dispDirection_ + 0x2000);
        for (i = 0; i < 4; i++) {
            if (dispDirection_ < (i << 14) + 0x4000) {
                if (i == 0) {
                    i = 2;
                }
                setTextureIndex(i * 2);
                reverse_ = i % 2;
                break;
            }
        }
    }
    if (!CharacterShadow::isEnable()) {
        return;
    }
    dss::Vector3<unsigned short> rotation;
    rotation.set(bcLiteral_C0, bcLiteral_C1, bcLiteral_C2);
    rotation.vy = angle;
    shadow_.setRotationIdx(rotation);
}

ARM void BillboardCharacter::setPosition(const dss::Fix32Vector3& position)
{
    Position::setPosition(position);
    if (flag_ & FLAG_STAY) {
        shadow_.setPosition(position_);
    }
}

ARM void BillboardCharacter::setShadowPos(const dss::Fix32Vector3* position)
{
    shadow_.setPosition(*position);
}

ARM void BillboardCharacter::setStaticShadowType(int type)
{
    CharacterShadow::setType(type);
}

ARM void BillboardCharacter::setShadowAlpha(int alpha)
{
    shadow_.setAlpha(alpha);
}

ARM void BillboardCharacter::setDisplayEnable(int flag)
{
    if (flag) {
        flag_ |= FLAG_ENABLE;
    } else {
        flag_ &= ~FLAG_ENABLE;
    }
}

ARM void BillboardCharacter::setDisplay(int flag)
{
    if (flag) {
        flag_ |= FLAG_DISPLAY;
    } else {
        flag_ &= ~FLAG_DISPLAY;
    }
}

ARM int BillboardCharacter::isDisplay()
{
    return (flag_ & FLAG_DISPLAY) ? 1 : 0;
}

ARM int BillboardCharacter::isDisplayEnable()
{
    return (flag_ & FLAG_ENABLE) ? 1 : 0;
}

ARM void BillboardCharacter::setShadowStay(int flag)
{
    if (flag) {
        flag_ |= FLAG_STAY;
    } else {
        flag_ &= ~FLAG_STAY;
    }
}

ARM void BillboardCharacter::setAnimFlag(int type)
{
    if (type == 1) {
        flag_ |= FLAG_ANIM;
        flag_ &= ~FLAG_ANIM_NEUTRAL;
    } else if (type == 2) {
        flag_ &= ~FLAG_ANIM;
        flag_ |= FLAG_ANIM_NEUTRAL;
    } else {
        flag_ &= ~FLAG_ANIM;
        flag_ &= ~FLAG_ANIM_NEUTRAL;
    }
}

ARM void BillboardCharacter::setNearFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_NEAR;
    } else {
        flag_ &= ~FLAG_NEAR;
    }
}

ARM void BillboardCharacter::setShadowFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_SHADOW;
    } else {
        flag_ &= ~FLAG_SHADOW;
    }
}

ARM void BillboardCharacter::setBoxTestOff(int off)
{
    if (off) {
        flag_ |= FLAG_BODY_OFF;
    } else {
        flag_ &= ~FLAG_BODY_OFF;
    }
}

ARM void BillboardCharacter::setSleepFlag(int flag)
{
    if (!flag) {
        flag_ &= ~FLAG_SLEEP;
        return;
    }
    anmIndex_ = 1;
    startAnimation(1);
    flag_ |= FLAG_SLEEP;
}

ARM void BillboardCharacter::setWriggleFlag(int flag)
{
    if (flag) {
        flag_ |= FLAG_WRIGGLE;
    } else {
        flag_ &= ~FLAG_WRIGGLE;
    }
}

ARM void BillboardCharacter::setScaleByDistance(dss::Fix32 scale)
{
    dss::Fix32Vector3& cameraPosition = camera_->getPosition();
    dss::Fix32 distance = cameraPosition.lengthsq(*getPosition());
    fx32 rate = FX_Sqrt(FX_Divide(distance.value, camera_->getDistanceSq().value));
    setScale(dss::Fix32(FX_Mul(scale.value, rate)));
}

ARM void BillboardCharacter::setCamera(dss::Camera* camera)
{
    camera_ = camera;
}

ARM dss::Camera* BillboardCharacter::getCamera()
{
    return camera_;
}

ARM void BillboardCharacter::setAllCharaAnim(int flag)
{
    if (flag != 0) {
        allFlag_.flag_ |= 8;
    } else {
        allFlag_.flag_ &= ~8;
    }
}

ARM bool BillboardCharacter::isAllAnimation()
{
    return allFlag_.check(8);
}

ARM void BillboardCharacter::setPaletteRgbRate(const dss::Fix32Vector3* rate)
{
    paletteRgbRate_ = *rate;
}

ARM void BillboardCharacter::setPaletteAnim(int flag)
{
    if (flag) {
        flag_ |= FLAG_ANIM_PALLET;
    } else {
        flag_ &= ~FLAG_ANIM_PALLET;
    }
}

ARM void BillboardCharacter::reload()
{
    flag_ |= FLAG_RELOAD;
    shadow_.unkfunc_02049f70();
    shadow_.setup(0);
}

ARM CharacterShadow::CharacterShadow()
{
}

ARM CharacterShadow::~CharacterShadow()
{
}

ARM void CharacterShadow::reload()
{
    unload();
    load();
}

ARM void CharacterShadow::load()
{
    s_shadowData.setup("data/common.tex", 0, 0);
    s_shadowTexture = s_shadowData.getAddr();
    ((TextureObject*)s_shadowTexture)->setupVram(1);
    dss::Matrix43 matrix;
    dss::Fix32Vector3 direction;
    dss::Fix32Vector3 work;
    direction.set(1.0f, 0.0f, 0.0f);
    s_sideDirection[0] = direction;
    for (int i = 1, angle = 0x2000; i < 9; angle += 0x2000, i++) {
        matrix.unkfunc_020886d0(angle);
        s_sideDirection[i] = matrix * direction;
    }
    for (int i = 0; i < 8; i++) {
        s_sideVertex[0].vx = s_sideDirection[i].vx;
        s_sideVertex[0].vy = s_sideDirection[i].vy;
        s_sideVertex[0].vz = s_sideDirection[i].vz;
        s_sideVertex[0].vy = -2.0f;
        s_sideVertex[1].vx = s_sideDirection[i + 1].vx;
        s_sideVertex[1].vy = s_sideDirection[i + 1].vy;
        s_sideVertex[1].vz = s_sideDirection[i + 1].vz;
        s_sideVertex[1].vy = -2.0f;
        s_sideVertex[2].vx = s_sideDirection[i + 1].vx;
        s_sideVertex[2].vy = s_sideDirection[i + 1].vy;
        s_sideVertex[2].vz = s_sideDirection[i + 1].vz;
        s_sideVertex[2].vy = 2.0f;
        s_sideVertex[3].vx = s_sideDirection[i].vx;
        s_sideVertex[3].vy = s_sideDirection[i].vy;
        s_sideVertex[3].vz = s_sideDirection[i].vz;
        s_sideVertex[3].vy = 2.0f;
        s_side.v[0] = s_sideVertex[0];
        s_side.v[1] = s_sideVertex[1];
        s_side.v[2] = s_sideVertex[2];
        s_side.v[3] = s_sideVertex[3];
        s_shadowPolygons[i].setVertex(&s_side);
        s_shadowPolygons[i].setScale(s_shadowScale);
        s_shadowPolygons[0].setVolumeVertex(i, &s_side);
    }
}

ARM void CharacterShadow::unload()
{
    ((TextureObject*)s_shadowTexture)->freeVram();
    s_shadowData.cleanup();
}

ARM void CharacterShadow::setup(int type)
{
    s_shadowType = type;
    setVertex(&s_shadowVertex);
    setTexCoord(&s_shadowTexCoord);
    texture_ = s_shadowTexture;
    setAlpha(12);
    position_.vy.value = 0x400;
    setScale(s_shadowScale);
}

ARM void CharacterShadow::unkfunc_02049f70()
{
}

ARM void CharacterShadow::draw()
{
    if (!s_shadowEnable || !alpha_) {
        return;
    }
    if (s_shadowType == 0) {
        u16 rot = rotationIdx_.vy;
        fx32 x = position_.vx.value;
        fx32 z = position_.vz.value;
        position_.vx.value += FX_SinIdx(rot) / 16;
        position_.vz.value += FX_CosIdx(rot) / 16;
        PolygonObject::draw();
        position_.vx.value = x;
        position_.vz.value = z;
        return;
    }
    s_shadowPolygons[0].setRotationIdx(rotationIdx_);
    s_shadowPolygons[0].setPosition(position_);
    s_shadowPolygons[0].drawVolume();
}

ARM void CharacterShadow::setType(int type)
{
    s_shadowType = type;
}

ARM int CharacterShadow::isEnable()
{
    return s_shadowEnable;
}

ARM dss::Fix32Vector3 CharacterShadow::getScale()
{
    return s_shadowScale;
}

ARM void CharacterShadow::setPosition(const dss::Fix32Vector3& position)
{
    position_.vx.value = position.vx.value;
    position_.vy.value = position.vy.value + 0x80;
    position_.vz.value = position.vz.value;
}
