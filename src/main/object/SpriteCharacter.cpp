// Dragon Quest V: from DQIV-DECOMP's src/main/object/SpriteCharacter.cpp, changed to DQV's: Thumb,
// the frame size given to setup, a reload flag, the stay flag and display getters, the
// shadow texture's re-upload
#pragma ipa file
#include "main/object/SpriteCharacter.hpp"
#include "main/cmn/CommonEffectData.hpp"
#include "main/script/sys/ScriptParam.hpp"

dss::BitFlag<unsigned char> SpriteCharacter::allFlag_(SpriteCharacter::FLAG_ANIM);
static void* s_shadowTexture;
static DataObject s_commonTex;
static int s_shadowDraw = 1;

THUMB SpriteCharacter::SpriteCharacter()
{
}

THUMB SpriteCharacter::~SpriteCharacter()
{
}

THUMB void SpriteCharacter::setup(const char* name, int width, int height, int arg)
{
    DataObject* data = &data_;  // DQV: through the vtable
    data->setup(name, arg, 0);
    unkfunc_0204b25c(width, height);
}

THUMB void SpriteCharacter::unkfunc_0204b25c(int width, int height)
{
    textureNum_ = getArchiveFileCount(data_.getAddr());
    for (int i = 0; i < textureNum_; i++) {
        textures_[i] = getArchiveFile(data_.getAddr(), i);
    }
    dispTexture_ = textures_[0];
    ((TextureObject*)dispTexture_)->setupVram(1);
    texture_ = dispTexture_;
    setPosition2D(0, 0);
    anmIndex_ = 0;
    direction_ = -1;
    dispDirection_ = 0;
    frameWidth_ = width;
    frameHeight_ = height;
    unkfunc_0204b33c();
    shadow_.unkfunc_0204b768();
    flag_.flag_ |= FLAG_DEFAULT;
}

THUMB void SpriteCharacter::cleanup()
{
    ((TextureObject*)dispTexture_)->freeVram();
    data_.cleanup();
    shadow_.unkfunc_0204b7e4();
}

THUMB void SpriteCharacter::unkfunc_0204b33c()
{
    setSize(frameWidth_, frameHeight_);
    setUV(0, 0, frameWidth_, frameHeight_);
    screens_ = 1;
}

THUMB void SpriteCharacter::setAlpha(int alpha)
{
    RenderObject::setAlpha(alpha);
    shadow_.setAlpha((unsigned char)((unsigned int)alpha >> 1));
}

THUMB void SpriteCharacter::draw()
{
    if (flag_.check(FLAG_DISPLAY) == false) {
        return;
    }
    execute();
    Sprite2D::draw();
    if (flag_.check(FLAG_SHADOW)) {
        shadow_.draw();
    }
}

THUMB void SpriteCharacter::execute()
{
    if (flag_.check(FLAG_ANIM_NEUTRAL)) {
        if (!(allFlag_.flag_ & FLAG_ANIM)) {
            return;
        }
    } else if (!flag_.check(FLAG_ANIM)) {
        return;
    }
    switch (anmIndex_ / 12) {
    case 0:
        setUV(0, 0, frameWidth_, frameHeight_);
        break;
    case 1:
        setUV(frameWidth_, 0, frameWidth_ * 2, frameHeight_);
        break;
    case 2:
        setUV(frameWidth_ * 2, 0, frameWidth_ * 3, frameHeight_);
        break;
    case 3:
        setUV(frameWidth_, 0, frameWidth_ * 2, frameHeight_);
        break;
    }
    anmIndex_++;
    anmIndex_ = dss::loop(anmIndex_, 0, 0x30);
}

THUMB void SpriteCharacter::reload(int dir)
{
    if (dispDirection_ == dir && !flag_.check(FLAG_RELOAD)) {
        return;
    }
    ((TextureObject*)dispTexture_)->transferFrom((TextureObject*)textures_[dir], 0);
    dispDirection_ = dir;
}

// DQV: the next reload loads the direction's texture even when it is shown
THUMB void SpriteCharacter::setReload()
{
    flag_.flag_ |= FLAG_RELOAD;
}

THUMB void SpriteCharacter::setPosition(int x, int y)
{
    setPosition2D(x - frameWidth_ / 2, y - frameHeight_);
    if (flag_.check(FLAG_STAY)) {
        shadow_.setPosition(x, y);
    }
}

THUMB void SpriteCharacter::setPosition(dss::Vector2<int> pos)
{
    setPosition2D(pos.vx - frameWidth_ / 2, pos.vy - frameHeight_);
    if (flag_.check(FLAG_STAY)) {
        shadow_.setPosition(pos.vx, pos.vy);
    }
}

THUMB void SpriteCharacter::setDirection(unsigned short dir)
{
    if (textureNum_ == 4) {
        direction_ = dir / 2;
        reload(direction_);
    } else {
        direction_ = dir;
        reload(direction_);
    }
}

THUMB void SpriteCharacter::setDisplayEnable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_DISPLAY;
    } else {
        flag_.flag_ &= ~FLAG_DISPLAY;
    }
}

// DQV
THUMB int SpriteCharacter::isDisplayEnable()
{
    return flag_.check(FLAG_DISPLAY) ? 1 : 0;
}

// DQV: the shadow follows the character (setPosition)
THUMB void SpriteCharacter::setStayFlag(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_STAY;
    } else {
        flag_.flag_ &= ~FLAG_STAY;
    }
}

THUMB void SpriteCharacter::setAnimFlag(int flag)
{
    if (flag == 1) {
        flag_.flag_ |= FLAG_ANIM;
        flag_.flag_ &= ~FLAG_ANIM_NEUTRAL;
    } else if (flag == 2) {
        flag_.flag_ |= FLAG_ANIM_NEUTRAL;
    } else {
        flag_.flag_ &= ~FLAG_ANIM;
        flag_.flag_ &= ~FLAG_ANIM_NEUTRAL;
    }
}

THUMB void SpriteCharacter::setShadowFlag(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_SHADOW;
    } else {
        flag_.flag_ &= ~FLAG_SHADOW;
    }
}

THUMB void SpriteCharacter::setAllCharaAnim(int flag)
{
    if (flag) {
        allFlag_.flag_ |= FLAG_ANIM;
    } else {
        allFlag_.flag_ &= ~FLAG_ANIM;
    }
}

THUMB int SpriteCharacter::getAllCharaAnim()
{
    return (allFlag_.flag_ & FLAG_ANIM) ? true : false;
}

// DQV
THUMB bool SpriteCharacter::isAllCharaAnim()
{
    if (!allFlag_.check(FLAG_ANIM)) { return false; } return true;
}

THUMB SpriteShadow::SpriteShadow()
{
}

THUMB SpriteShadow::~SpriteShadow()
{
}

THUMB void SpriteCharacter::unkfunc_0204b704()
{
    s_commonTex.setup("data/common.tex", 0, 0);
    s_shadowTexture = s_commonTex.getAddr();
    ((TextureObject*)s_shadowTexture)->setupVram(1);
}

THUMB void SpriteCharacter::unkfunc_0204b744()
{
    ((TextureObject*)s_shadowTexture)->freeVram();
    s_commonTex.cleanup();
}

// DQV: the shadow's texture to the VRAM again
THUMB void SpriteCharacter::unkfunc_dqv_02058754()
{
    if (s_shadowTexture) {
        ((TextureObject*)s_shadowTexture)->transferToVram(0);
    }
}

THUMB void SpriteShadow::unkfunc_0204b768()
{
    texture_ = s_shadowTexture;
    setPosition2D(0, 0);
    setSize(0x12, 0xc);
    setUV(0, 0, 0x20, 0x20);
    screens_ = 1;
    depth_ = 4;
    setAlpha(15);
}

THUMB void SpriteShadow::unkfunc_0204b7e4()
{
}

THUMB void SpriteShadow::draw()
{
    if (s_shadowDraw) {
        Sprite2D::draw();
    }
}

THUMB void SpriteShadow::setPosition(int x, int y)
{
    setPosition2D(x - 9, y - 8);
}
