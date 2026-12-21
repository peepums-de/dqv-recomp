// Dragon Quest V: the ending's last picture (main 0x0208AE38-0x0208B00A, Thumb;
// DQV's own): 181 pictures copied one after another into one texture, a new
// one every other frame.
#pragma ipa file
#pragma thumb on
#include "main/part/DqvEndingFinPart.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Render.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/TextureObject.hpp"

DemoPart* unkfunc_dqv_0208ae8c();

THUMB DqvEndingFinPart::DqvEndingFinPart()
{
}

THUMB DqvEndingFinPart::~DqvEndingFinPart()
{
}

THUMB DemoPart* unkfunc_dqv_0208ae8c()
{
    static DqvEndingFinPart s_instance;
    return &s_instance;
}

THUMB void DqvEndingFinPart::initialize()
{
    frame_ = 0;
    char name[0x80];
    dss::sprintf_s(name, sizeof(name), "data/ending/fin/fin_000.tex.lz");
    textureData_.setup(name, 0, 1);
    texture_ = (TextureObject*)textureData_.getAddr();
    texture_->setupVram(1);
    sprite_.texture_ = texture_;
    sprite_.setPosition2D(0x48, 0x20);
    sprite_.setUV(0, 0, 0x80, 0x60);
    sprite_.setSize(0x80, 0x60);
    sprite_.screens_ = 1;
    active_ = 1;
}

THUMB void DqvEndingFinPart::terminate()
{
    picture_.cleanup();
    texture_->freeVram();
    textureData_.cleanup();
}

THUMB void DqvEndingFinPart::execute()
{
    update();
}

THUMB void DqvEndingFinPart::draw()
{
    setupOrtho2D();
    sprite_.draw();
}

THUMB void DqvEndingFinPart::update()
{
    if (active_ && (getDisplayFrame() & 1)) {
        if (picture_.getAddr()) {
            picture_.cleanup();
        }
        char name[0x80];
        dss::sprintf_s(name, sizeof(name), "data/ending/fin/fin_%03d.tex.lz", frame_);
        picture_.setup(name, 0, 1);
        pictureTexture_ = (TextureObject*)picture_.getAddr();
        dss::memcpy((void*)texture_->getTexData(), (char*)pictureTexture_ + pictureTexture_->getTexData(), 0x1800);
        texture_->transferToVram(0);
        if (++frame_ == 181) {
            active_ = 0;
        }
    }
}

THUMB int DqvEndingFinPart::isEnd()
{
    if (active_ == 0) {
        return 1;
    }
    return 0;
}
