// Dragon Quest V: not in DQIV. An image map of the world with two marks on the
// lower screen, shown from the town (include/ov000/town/DqvTownUnk02148084.hpp).
#pragma ipa file
#include "ov000/town/DqvTownUnk02148084.hpp"
#include "main/dss/RenderObject.hpp"

THUMB DqvTownUnk02148084::DqvTownUnk02148084()
    : isEnable_(0), frame_(0), phase_(0)
{
}

THUMB DqvTownUnk02148084::~DqvTownUnk02148084()
{
}

THUMB DqvTownUnk02148084* DqvTownUnk02148084::getSingleton()
{
    static DqvTownUnk02148084 m_singleton;
    return &m_singleton;
}

THUMB void DqvTownUnk02148084::loadMap()
{
    mapSprite_.loadFile("data/field/2d/dq5ds_wmap1.tex", 0);
    mapSprite_.setSubScreen();
    mapSprite_.setAlpha(0);
    mapSprite_.setPolygonID(0x3f);
    mapSprite_.sprite_.color0Opaque_ = 1;
}

THUMB void DqvTownUnk02148084::cleanup()
{
    if (isEnable_) {
        unloadPoints();
        mapSprite_.unload();
        pointSprite_[0].setEnabled(0);
        pointSprite_[1].setEnabled(0);
    }
}

THUMB void DqvTownUnk02148084::execute()
{
    if (!isEnable_) {
        return;
    }
    switch (phase_) {
    case 0:
        frame_ = 0;
        break;
    case 1:
        if (++frame_ == 0x1f) {
            phase_ = 2;
        }
        break;
    case 2:
        frame_ = 0x1f;
        break;
    case 3:
        if (--frame_ <= 0) {
            phase_ = 0;
            cleanup();
            isEnable_ = 0;
        }
        break;
    }
    mapSprite_.setAlpha((unsigned char)frame_);
    pointSprite_[0].setAlpha(frame_);
    pointSprite_[1].setAlpha(frame_);
}

THUMB void DqvTownUnk02148084::draw()
{
    if (!isEnable_) {
        return;
    }
    setupOrtho2D();
    mapSprite_.draw();
    pointSprite_[0].draw();
    pointSprite_[1].draw();
}

THUMB void DqvTownUnk02148084::setPoint(int x, int y, int index)
{
    if (pointSprite_[index].isLoaded()) {
        pointSprite_[index].unload();
    }
    pointSprite_[index].setEnabled(1);
    if (index == 0) {
        pointSprite_[index].loadFile("data/field/2d/point_s.tex", 0);
    } else {
        pointSprite_[index].loadFile("data/field/2d/point_s2.tex", 0);
    }
    pointSprite_[index].setSubScreen();
    pointSprite_[index].setPolygonID(0x3d);
    pointSprite_[index].setDepth(0x18);
    pointSprite_[index].setTexCoords(0, 0, 0x10, 0x10);
    pointSprite_[index].setSize(0x10, 0x10);
    pointSprite_[index].setPosition(x, y);
    unk_f8 = 0;
    unk_fc = 0;
}

THUMB void DqvTownUnk02148084::unloadPoints()
{
    if (pointSprite_[0].isLoaded()) {
        pointSprite_[0].unload();
    }
    if (pointSprite_[1].isLoaded()) {
        pointSprite_[1].unload();
    }
}

THUMB void DqvTownUnk02148084::open()
{
    isEnable_ = 1;
    phase_ = 1;
}

THUMB void DqvTownUnk02148084::close()
{
    phase_ = 3;
}

THUMB int DqvTownUnk02148084::isOpen()
{
    return phase_ == 2;
}

THUMB int DqvTownUnk02148084::isClose()
{
    return phase_ == 0;
}
