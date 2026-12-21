// Dragon Quest V: from DQIV-DECOMP's src/main/object/DSSACharacter.cpp, changed to DQV's
// DQV: 17 animations, the texture's own loading (setupData), streamed .dssa runs (setupTexture
// with a name), the special motion 0x26
#pragma ipa file
#include "main/object/DSSACharacter.hpp"
#include "main/script/sys/ScriptParam.hpp"
#include <stdio.h>

// The streamed .dssa files: loaded in turn into two data objects, shown through animations 0 and 1
struct DSSAStream {
    int next;                                   // the next file's number
    int last;                                   // the last one's
    int slot;                                   // the animation (and data object) shown
};
static DSSAStream s_stream;
static char s_streamName[0x20];                 // the name's format (a %d in it)
static DataObject s_streamData[2];

ARM DSSACharacter::DSSACharacter()
{
    flag_.clear();
    currentAnimationIndex_ = 0;
}

ARM DSSACharacter::~DSSACharacter()
{
}

ARM void DSSACharacter::setupData(DqvDataObject* texture, DqvDataObject* anim)
{
    TextureObject* object = (TextureObject*)((DataObject*)texture)->getAddr();
    object->setupVram(1);
    textureLoaded_ = 1;
    setupTexture(object, anim);
}

ARM void DSSACharacter::setupTexture(TextureObject* texture, DataObject* anim)
{
    flag_.clear();
    texture_ = texture;
    palette_.unkfunc_02086ccc(texture, 0);
    dataObject_ = anim;
    currentAnimationIndex_ = -1;
    for (int i = 0; i < getArchiveFileCount(dataObject_->getAddr()); i++) {
        if (isEnable(i)) {
            if (currentAnimationIndex_ == -1) {
                currentAnimationIndex_ = i;
                firstAnimationIndex_ = i;
            }
            dssaObject_[i].setup(getArchiveFile(dataObject_->getAddr(), i));
            dssaObject_[i].setTexture(texture_);
            dssaObject_[i].setPalette(&palette_);
        }
    }
}

ARM void DSSACharacter::setupTexture(TextureObject* texture, const char* name, int last)
{
    char path[32];
    flag_.clear();
    texture_ = texture;
    palette_.unkfunc_02086ccc(texture, 0);
    flag_.flag_ |= 0x40;
    dss::strcpy(s_streamName, name);
    sprintf(path, s_streamName, 0);
    s_streamData[0].setup(path, 0, 0);
    dssaObject_[0].setup(s_streamData[0].getAddr());
    dssaObject_[0].setTexture(texture_);
    dssaObject_[0].setPalette(&palette_);
    sprintf(path, s_streamName, 1);
    s_streamData[1].setup(path, 0, 0);
    dssaObject_[1].setup(s_streamData[1].getAddr());
    dssaObject_[1].setTexture(texture_);
    dssaObject_[1].setPalette(&palette_);
    s_stream.slot = 0;
    s_stream.next = 2;
    s_stream.last = last;
    currentAnimationIndex_ = 0;
    firstAnimationIndex_ = 0;
    nextAnimationIndex_ = -1;
}

ARM void DSSACharacter::cleanup()
{
    palette_.unkfunc_02086d4c();
    if (textureLoaded_ != 0) {
        texture_->freeVram();
    }
    for (int i = 0; i < 17; i++) {
        if (dssaObject_[i].isEnable()) {
            dssaObject_[i].cleanup();
        }
    }
    if (flag_.check(0x40)) {
        flag_.flag_ &= ~0x40;
        s_streamData[0].cleanup();
        s_streamData[1].cleanup();
    }
    textureLoaded_ = 0;
    dataObject_ = 0;
}

ARM void DSSACharacter::unkfunc_dqv_02052754()
{
    char path[32];
    if (!(flag_.flag_ & 0x40)) {
        return;
    }
    if (s_stream.next > s_stream.last) {
        return;
    }
    if (!dssaObject_[s_stream.slot].isEnd()) {
        return;
    }
    if (s_stream.next < s_stream.last) {
        sprintf(path, s_streamName, s_stream.next);
        s_streamData[s_stream.slot].cleanup();
        s_streamData[s_stream.slot].setup(path, 0, 0);
    }
    s_stream.slot = s_stream.slot == 0 ? 1 : 0;
    currentAnimationIndex_ = s_stream.slot;
    dssaObject_[s_stream.slot].cleanup();
    dssaObject_[s_stream.slot].setup(s_streamData[s_stream.slot].getAddr());
    dssaObject_[s_stream.slot].setTexture(texture_);
    dssaObject_[s_stream.slot].setPalette(&palette_);
    s_stream.next++;
}

ARM void DSSACharacter::draw()
{
    dssaObject_[currentAnimationIndex_].setPosition(position_);
    dssaObject_[currentAnimationIndex_].draw();
    dssaObject_[currentAnimationIndex_].execute();
    unkfunc_dqv_02052754();
    if (nextAnimationIndex_ != -1 && dssaObject_[currentAnimationIndex_].isEnd()) {
        start(nextAnimationIndex_, 0);
        if (flag_.check(0x20)) {
            dssaObject_[nextAnimationIndex_].setAlpha(dss::Fix32(0L));
        }
    }
    if (flag_.check(1)) {
        dss::Fix32 alpha(0x1f - flagCount_);
        alpha /= 0x1f;
        dssaObject_[currentAnimationIndex_].setAlpha(alpha);
        flagCount_++;
        flagCount_ = dss::clamp<int>(flagCount_, 0, 0x1f);
        if (flagCount_ == 0x1f) {
            flagCount_ = 0;
            flag_.flag_ &= ~1;
            dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0L));
        }
    }
    if (flag_.check(8)) {
        dss::Fix32 alpha(flagCount_);
        alpha /= 0x1f;
        dssaObject_[currentAnimationIndex_].setAlpha(alpha);
        flagCount_++;
        flagCount_ = dss::clamp<int>(flagCount_, 0, 0x1f);
        if (flagCount_ == 0x1f) {
            flagCount_ = 0;
            flag_.flag_ &= ~8;
            dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
    }
    if (flag_.check(2)) {
        if (flagCount_ & 4) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0L));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
        } else {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
        if (++flagCount_ == 0x19) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
            flagCount_ = 0;
            flag_.flag_ &= ~2;
        }
    }
    if (flag_.check(4)) {
        if (flagCount_ & 4) {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0L));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
        } else {
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        }
        if (++flagCount_ >= 0x18) {
            flagCount_ = 0;
            flag_.flag_ &= ~4;
            dssaObject_[flagIndex_].setAlpha(dss::Fix32(0x1000));
            dssaObject_[firstAnimationIndex_].setAlpha(dss::Fix32(0L));
            currentAnimationIndex_ = firstAnimationIndex_;
        }
    }
}

ARM bool DSSACharacter::start(int index, int loop)
{
    if (index == 0x1e) {
        return true;
    }
    if (index == 0x22) {
        specialIndex_ = 0x22;
        flag_.flag_ |= 4;
        flagCount_ = 0;
        flagIndex_ = currentAnimationIndex_;
        return true;
    }
    if (index == 0x23) {
        specialIndex_ = 0x23;
        flag_.flag_ |= 2;
        flagIndex_ = currentAnimationIndex_;
        flagCount_ = 0;
        return true;
    }
    if (index == 0x24) {
        specialIndex_ = 0x24;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (index == 0x26) {
        specialIndex_ = 0x26;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        dssaObject_[nextAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (index == 0x25) {
        specialIndex_ = 0x25;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
        return true;
    }
    if (index == 0x1f) {
        specialIndex_ = 0x1f;
        flag_.flag_ |= 1;
        flagCount_ = 0;
        return true;
    }
    if (index == 0x20) {
        specialIndex_ = 0x20;
        flag_.flag_ |= 8;
        flagCount_ = 0;
        return true;
    }
    if (index == 0x21) {
        specialIndex_ = 0x21;
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0));
        return true;
    }
    if (!isEnable(index)) {
        return false;
    }
    if (specialIndex_ == 0x20 && flagCount_ > 0x18 && currentAnimationIndex_ == 0) {
        dssaObject_[currentAnimationIndex_].setAlpha(dss::Fix32(0x1000));
    }
    currentAnimationIndex_ = index;
    nextAnimationIndex_ = !loop ? firstAnimationIndex_ : -1;
    dssaObject_[currentAnimationIndex_].start(0);
    return true;
}

ARM void DSSACharacter::setAlpha(int alpha)
{
    dss::Fix32 value;
    value.value = (alpha << 12) / 31;
    dssaObject_[currentAnimationIndex_].setAlpha(value);
}

ARM bool DSSACharacter::isEnable(int index)
{
    if (dataObject_ == 0) {
        return false;
    }
    if (getArchiveFileSize(dataObject_->getAddr(), index) != 0) {
        return true;
    }
    return false;
}

ARM int DSSACharacter::getCurrentFrame()
{
    return dssaObject_[currentAnimationIndex_].frame_;
}

ARM int DSSACharacter::getMaxFrame()
{
    return dssaObject_[currentAnimationIndex_].dssaData_.frame_;
}

ARM dss::Fix32Vector3 DSSACharacter::getNullPosition(int index, int type)
{
    return dssaObject_[index].getNullPosition(type);
}

ARM void DSSACharacter::setCurrentFrame(int index, int frame)
{
    dssaObject_[index].setCurrentFrame(frame);
}

ARM void DSSACharacter::setScale(dss::Fix32 scale)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].setScale(scale);
    }
}

ARM void DSSACharacter::setCameraType(DSSAObjectWithCamera::CameraType type)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].type_ = type;
    }
}

ARM void DSSACharacter::pause(bool pause)
{
    for (int i = 0; i < 17; i++) {
        dssaObject_[i].pause(pause);
    }
}
