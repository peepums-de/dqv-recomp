// Dragon Quest V: from DQIV-DECOMP's src/main/object/DisplayCharacter.cpp, changed to DQV's
// DQV: a narrow view cone besides the box test (both skipped with FLAG_CULL_OFF), sleeping
// characters in 8 directions, and a palette fade of the shown direction's texture
#pragma ipa file
#include "main/object/DisplayCharacter.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/VramManager.hpp"
#include "main/fld/FldStage.hpp"
#include "nitro/fx.hpp"
#include "nitro/fx/fx_trig.h"
#include "nitro/fx/fx_division.h"

// in this order (the heap sort of docs/DECOMP.md "Statics order"); the float constants are
// named so they can be placed
extern float dcLiteral_Scale, dcLiteral_SleepBody, dcLiteral_NearBody, dcLiteral_SleepHeight, dcLiteral_NearHead,
    dcLiteral_SleepHead;
int DisplayCharacter::headEnable_ = 1;
int DisplayCharacter::shadowType_ = 0xe10000;
dss::Fix32 DisplayCharacter::workScale_(dcLiteral_Scale);
dss::DualCameraBase* DisplayCharacter::camera_;
float dcLiteral_Scale = 2.0f;
float dcLiteral_SleepBody = 0.27f;
dss::Fix32Vector3 DisplayCharacter::boxTestRotate_;
float dcLiteral_NearBody = 0.375f;
dss::Fix32Vector3 DisplayCharacter::boxTestScale_(1.25f, 2.5f, 1.25f);  // DQV: twice as tall
dss::Fix32 DisplayCharacter::boxTestRate_(FX32_ONE);
float dcLiteral_SleepHeight = 0.194f;
dss::Fix32 DisplayCharacter::nearBodyOffset_(dcLiteral_NearBody);
dss::Fix32 DisplayCharacter::nearHeadOffset_(dcLiteral_NearHead);
dss::Fix32 DisplayCharacter::sleepHeight_(dcLiteral_SleepHeight);
dss::Fix32 DisplayCharacter::sleepBodyOffset_(dcLiteral_SleepBody);
float dcLiteral_NearHead = 0.28f;
dss::Fix32 DisplayCharacter::sleepHeadOffset_(dcLiteral_SleepHead);
GXBoxTestParam DisplayCharacter::boxTestParam_;
float dcLiteral_SleepHead = 0.173f;
// DQV gives 7 of the 8 directions: the last stays (0, 0, 0)
dss::Fix32Vector3 DisplayCharacter::sleepOffset_[8] = {
    dss::Fix32Vector3(0.0f, 0.0f, 0.5f),
    dss::Fix32Vector3(0.35f, 0.0f, 0.35f),
    dss::Fix32Vector3(0.5f, 0.0f, 0.0f),
    dss::Fix32Vector3(0.35f, 0.0f, -0.35f),
    dss::Fix32Vector3(0.0f, 0.0f, -0.5f),
    dss::Fix32Vector3(-0.35f, 0.0f, -0.35f),
    dss::Fix32Vector3(-0.5f, 0.0f, 0.0f),
};

ARM void DisplayCharacter::setShadowType(int type)
{
    shadowType_ = type;
}

ARM void DisplayCharacter::setEnable(int enable)
{
    headEnable_ = enable;
}

ARM DisplayCharacter::DisplayCharacter()
{
}

ARM DisplayCharacter::~DisplayCharacter()
{
}

ARM void DisplayCharacter::setTexture(void* data)
{
    BillboardCharacter::setTexture(data);
    head_.texture_ = RenderObject::texture_;
}

ARM void DisplayCharacter::resetTexture()
{
    BillboardCharacter::resetTexture();
    head_.texture_ = RenderObject::texture_;
}

ARM void DisplayCharacter::setup(const char* name, int a)
{
    BillboardCharacter::setup(name, a);

    BillboardVertex vertex = *getVertex();
    BillboardTexCoord texCoord = *getTexCoord();
    vertex.v[0].vy = vertex.v[3].vy * 7 / 16;
    vertex.v[1].vy = vertex.v[2].vy * 7 / 16;
    texCoord.v[0].vy = texCoord.v[0].vy * 9 / 16;
    texCoord.v[1].vy = texCoord.v[1].vy * 9 / 16;
    head_.setVertex(&vertex);
    head_.setTexCoord(&texCoord);
    head_.texture_ = RenderObject::texture_;
    head_.setScale(workScale_);
    head_.setPolygonID(1);

    BillboardVertex bodyVertex = *getVertex();
    BillboardTexCoord bodyTexCoord = *getTexCoord();
    bodyVertex.v[3].vy = bodyVertex.v[3].vy * 1 / 2;
    bodyVertex.v[2].vy = bodyVertex.v[2].vy * 1 / 2;
    bodyTexCoord.v[2].vy = bodyTexCoord.v[0].vy * 1 / 2;
    bodyTexCoord.v[3].vy = bodyTexCoord.v[1].vy * 1 / 2;
    setVertex(&bodyVertex);
    setTexCoord(&bodyTexCoord);
    RenderObject::setPolygonID(1);

    boxTestParam_.x = 0;
    boxTestParam_.y = 0;
    boxTestParam_.z = 0;
    boxTestParam_.width = FX32_ONE;
    boxTestParam_.height = FX32_ONE;
    boxTestParam_.depth = FX32_ONE;
    fadeTime_ = 0;
}

ARM void DisplayCharacter::cleanup()
{
    BillboardCharacter::cleanup();
}

ARM void DisplayCharacter::setRender(Render* render)
{
    RenderObject::setRender(render);
}

ARM void DisplayCharacter::removeRender()
{
    RenderObject::removeRender();
}

ARM void DisplayCharacter::setAlpha(int alpha)
{
    RenderObject::setAlpha(alpha);
    head_.setAlpha(alpha);
    setShadowAlpha((unsigned char)(alpha * 12 / 31));
}

ARM int DisplayCharacter::box_testx1()
{
    dss::Fix32Vector3 position = *getPosition();
    position.vx.value -= 0x800;
    fldBoxTest((VecFx32*)&position, (VecFx32*)&boxTestRotate_, (VecFx32*)&boxTestScale_, (VecFx32*)&boxTestParam_, &boxTestRate_);
    int result;
    while (G3_GetBoxTestResult(&result)) {
    }
    return result == 0;
}

// the camera of the screen being drawn: the upper one on even frames
static inline dss::Camera& cameraOf(dss::DualCameraBase* dual, int no)
{
    return no == 0 ? dual->m_camera0 : dual->m_camera1;
}
ARM PC_HOOKABLE int DisplayCharacter::unkfunc_dqv_02057098()
{
    dss::Fix32Vector3& camera = cameraOf(camera_, (getDisplayFrame() & 1) == 0).getPosition();
    VecFx32 distance;
    distance.x = position_.vx.value - camera.vx.value;
    distance.y = position_.vy.value - camera.vy.value;
    distance.z = position_.vz.value - camera.vz.value;
    fx32 dot = func_02062fcc((VecFx32*)&cameraOf(camera_, (getDisplayFrame() & 1) == 0).viewDir_, &distance);
    return dot <= (fx32)(((fx64)func_0206308c(&distance) * 0xfc2u + 0x800) >> FX32_SHIFT);
}

ARM void DisplayCharacter::draw()
{
    if (!isDisplayEnable() || !isDisplay() || !enable_ || !alpha_) {
        flag_ |= FLAG_DRAW_RESET;
        return;
    }
    unkfunc_dqv_02057acc();
    if (!(flag_ & FLAG_CULL_OFF)) {
        if (unkfunc_dqv_02057098()) {
            if (!((flag_ & FLAG_SLEEP) ? 1 : 0)) {
                execute();
            }
            flag_ |= FLAG_DRAW_RESET;
            return;
        }
        if (box_testx1()) {
            if (!((flag_ & FLAG_SLEEP) ? 1 : 0)) {
                execute();
            }
            flag_ |= FLAG_DRAW_RESET;
            return;
        }
    }
    dss::Fix32Vector3 position = *getPosition();
    exec();
    if (flag_ & FLAG_SLEEP) {
        startAnimation(1);
        drawSleepCharacter();
    } else {
        BillboardCharacter::draw();
        if (headEnable_ && !(flag_ & FLAG_BODY_OFF)) {
            head_.setTexCoordOffset(&uvOffset);
            head_.draw();
        }
    }
    setPosition(position);
}

ARM void DisplayCharacter::drawSleepCharacter()
{
    if (!enable_) {
        return;
    }
    setScale(data_020f22c4);
    setScaleByDistance(data_020f22c4);
    setCameraDirection(&getCamera()->getDirection());
    for (int i = 0; i < 8; i++) {
        sleepOffset_[i].vy = sleepHeight_;
    }
    dss::Fix32Vector3 position = *head_.getPosition() + sleepOffset_[(direction_ / 0x2000) & 7];

    BillboardVertex* vertex = getVertex();
    BillboardTexCoord texCoord = *getTexCoord();
    dss::Vector2<dss::Fix32> offset = uvOffset;
    for (int i = 0; i < 4; i++) {
        texCoord.v[i].vx += offset.vx;
        texCoord.v[i].vy += offset.vy;
    }
    drawQuad(position, vertex, &texCoord);

    BillboardVertex* headVertex = head_.getVertex();
    BillboardTexCoord headTexCoord = *head_.getTexCoord();
    dss::Vector2<dss::Fix32> headOffset = uvOffset;
    for (int i = 0; i < 4; i++) {
        headTexCoord.v[i].vx += headOffset.vx;
        headTexCoord.v[i].vy += headOffset.vy;
    }
    drawQuad(position, headVertex, &headTexCoord);
}

ARM void DisplayCharacter::drawQuad(dss::Fix32Vector3& position, BillboardVertex* vertex, BillboardTexCoord* texCoord)
{
    G3_PushMtx();
    G3_Translate(position.vx.value, position.vy.value, position.vz.value);
    loadBillboardMatrix();
    G3_Scale(scale_.vx.value, scale_.vx.value, scale_.vx.value);
    if (RenderObject::texture_) {
        ((TextureObject*)RenderObject::texture_)->setTexImageParam();
        ((TextureObject*)RenderObject::texture_)->setTexPlttBase();
    } else {
        disableTexture();
    }
    setPolygonAttr();
    updateDrawVertex();
    G3_PushMtx();
    unsigned short angle = 0xa000 - dispDirection_;
    G3_RotZ(FX_SinIdx(angle), FX_CosIdx(angle));
    if (reverse_) {
        G3_Begin(1);
        G3_Color(0x7fff);
        for (int i = 0; i < 4; i++) {
            G3_TexCoord(texCoord->v[i].vx.value, texCoord->v[i].vy.value);
            G3_Vtx(vertex->v[i].vx.value, vertex->v[i].vy.value, 0);
        }
        G3_End();
    } else {
        G3_Begin(1);
        G3_Color(0x7fff);
        for (int i = 0; i < 4; i++) {
            G3_TexCoord(texCoord->v[i].vx.value, texCoord->v[i].vy.value);
            G3_Vtx(vertex->v[i].vx.value, vertex->v[i].vy.value, 0);
        }
        G3_End();
    }
    G3_PopMtx(1);
    G3_PopMtx(1);
}

ARM void DisplayCharacter::exec()
{
    dss::Fix32Vector3& camera = getCamera()->getPosition();
    VecFx32 distance;
    distance.x = camera.vx.value - position_.vx.value;
    distance.y = camera.vy.value - position_.vy.value;
    distance.z = camera.vz.value - position_.vz.value;
    fx32 length = func_0206308c(&distance);
    func_020630ec(&distance, &distance);
    fx32 offset = (flag_ & FLAG_SLEEP) ? sleepBodyOffset_.value : nearBodyOffset_.value;
    position_.vx.value += FX_Mul(distance.x, offset);
    position_.vy.value += FX_Mul(distance.y, offset);
    position_.vz.value += FX_Mul(distance.z, offset);
    fx32 headOffset = (flag_ & FLAG_SLEEP) ? sleepHeadOffset_.value : nearHeadOffset_.value;
    dss::Fix32Vector3 headPosition;
    headPosition.vx.value = position_.vx.value + FX_Mul(distance.x, headOffset);
    headPosition.vy.value = position_.vy.value + FX_Mul(distance.y, headOffset);
    headPosition.vz.value = position_.vz.value + FX_Mul(distance.z, headOffset);
    head_.setPosition(headPosition);
    workScale_ = FX_Divide(FX_Mul(getScale()->vx.value, length - headOffset), length);
    head_.setScale(workScale_);
}

ARM void DisplayCharacter::setColor(int color)
{
    Billboard::setColor(color);
    head_.setColor(color);
}

ARM void DisplayCharacter::unkfunc_dqv_02057998(bool off)
{
    if (off) {
        flag_ |= FLAG_CULL_OFF;
    } else {
        flag_ &= ~FLAG_CULL_OFF;
    }
}

ARM void DisplayCharacter::setSleep(int sleep)
{
    setNearFlag(sleep);
    setSleepFlag(sleep);
}

ARM int DisplayCharacter::unkfunc_dqv_020579d0()
{
    return fadeTime_ != 0;
}

static inline unsigned short* paletteOf(TextureObject* texture)
{
    if (texture->flags_ & 1) {
        return (unsigned short*)texture->getPlttData();
    }
    return (unsigned short*)((char*)texture + texture->getPlttData());
}

ARM void DisplayCharacter::unkfunc_dqv_020579e8(int tone, int time)
{
    for (int i = 0; i < 8; i++) {
        TextureObject* texture = (TextureObject*)getTexture(i);
        if (!texture) {
            break;
        }
        unsigned short* palette = paletteOf(texture);
        if (i != textureIndex_) {
            applyPaletteTone(palette, texture->getPlttSize(), tone);
        } else {
            dss::memcpy(fadeSource_, palette, texture->getPlttSize());
            dss::memcpy(fadeTarget_, palette, texture->getPlttSize());
            applyPaletteTone(fadeTarget_, texture->getPlttSize(), tone);
        }
    }
    fadeTexture_ = textureIndex_;
    fadeTime_ = time;
    fadeCount_ = 0;
}

ARM void DisplayCharacter::unkfunc_dqv_02057acc()
{
    if (fadeTime_ == 0) {
        return;
    }
    if (fadeCount_ > fadeTime_) {
        fadeTime_ = 0;
        return;
    }
    if (fadeTexture_ == -1) {
        fadeTime_ = 0;
        return;
    }
    unsigned short* palette = paletteOf((TextureObject*)getTexture(fadeTexture_));
    dss::Fix32 rate;
    dss::Fix32 rest;
    rate.value = (fadeCount_ << 12) / fadeTime_;
    rest.value = FX32_ONE - rate.value;
    for (int i = 0; i < 16; i++) {
        int r = (rate.value * (fadeTarget_[i] & 0x1f) + rest.value * (fadeSource_[i] & 0x1f)) / FX32_ONE;
        int g = (rate.value * ((fadeTarget_[i] & 0x3e0) >> 5) + rest.value * ((fadeSource_[i] & 0x3e0) >> 5)) / FX32_ONE;
        int b = (rate.value * ((fadeTarget_[i] & 0x7c00) >> 10) + rest.value * ((fadeSource_[i] & 0x7c00) >> 10)) / FX32_ONE;
        palette[i] = r + (g << 5) + (b << 10);
    }
    DC_CleanAll();
    g_VramTransfer.transferToVram(1, palette, ((TextureObject*)getTexture(0))->getPlttAddr(),
                                  ((TextureObject*)getTexture(0))->getPlttSize(), 0);
    fadeCount_++;
}
