// Dragon Quest V: not in DQIV. A 32-pixel cell of data/rise/exhibit.tex shown over a map
// object, fading in and out (the riseup manager's type 5; include/ov000/town/riseup/TownRiseup.hpp).
// It draws itself a little nearer the camera than TownRiseupBase::calcNearPos does; its
// vertices are BillboardItem's (DQIV's riseup/BillboardItem.cpp).
#pragma ipa file
#include "main/dss/DssVectorDefault.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"

static dss::Vector2<dss::Fix16> s_vertexLeftBottom(-0.48f, -0.0f);
static dss::Vector2<dss::Fix16> s_vertexRightBottom(0.48f, -0.0f);
static dss::Vector2<dss::Fix16> s_vertexRightTop(0.48f, 0.96f);
static dss::Vector2<dss::Fix16> s_vertexLeftTop(-0.48f, 0.96f);
static BillboardVertex s_vertex(s_vertexLeftBottom, s_vertexRightBottom, s_vertexRightTop, s_vertexLeftTop);

THUMB DqvTownRiseup02129858::DqvTownRiseup02129858()
    : phase_(0)
{
}

THUMB DqvTownRiseup02129858::~DqvTownRiseup02129858()
{
}

THUMB void DqvTownRiseup02129858::setup(int type)
{
    TownRiseupBase::setup(type);
}

THUMB void DqvTownRiseup02129858::setResource(void* resource)
{
    item_ = (BillboardItem*)resource;
}

THUMB void DqvTownRiseup02129858::setStartWait(int a)
{
    fadeInFrame_ = a;
    phase_ = 1;
    counter_ = 0;
}

THUMB void DqvTownRiseup02129858::setEndWait(int a)
{
    fadeOutFrame_ = a;
    phase_ = 2;
    counter_ = 0;
}

THUMB void DqvTownRiseup02129858::execute()
{
    if (enable_ != 0) {
        if (phase_ == 1) {
            alpha_ = counter_ * 31 / fadeInFrame_;
            if (counter_ == fadeInFrame_) {
                phase_ = 0;
            } else {
                counter_++;
            }
        } else if (phase_ == 2) {
            alpha_ = 31 - counter_ * 31 / fadeOutFrame_;
            if (counter_ == fadeOutFrame_) {
                phase_ = 0;
                enable_ = 0;
            } else {
                counter_++;
            }
        }
    }
}

THUMB void DqvTownRiseup02129858::draw()
{
    if (enable_ != 0) {
        dss::Fix32Vector3 scale = *item_->getScale();
        dss::Fix32Vector3 pos = position_;
        dss::Fix32 rate = scale.vx;
        dss::Fix32Vector3 camera = getCamera()->getPosition();
        dss::Fix32Vector3 position = pos;
        dss::Fix32Vector3 dir = camera - position;
        dss::Fix32 length = dir.length();
        dir.normalize();
        position += dir * 3 / 4;
        dss::Fix32 near = length - dss::Fix32(1L);
        rate = rate * near / length;
        pos = position;
        item_->setPosition(pos);
        item_->setScale(rate);
        item_->setVertex(&s_vertex);
        item_->setTexCoord(&texCoord_);
        item_->setAlpha(alpha_);
        item_->draw();
        item_->setScale(scale);
    }
}

THUMB bool DqvTownRiseup02129858::isFinish()
{
    return phase_ == 0;
}

THUMB void DqvTownRiseup02129858::setIcon(int a)
{
    icon_ = a;
    long u = ((a - 0xd0) % 8) * 32;
    long v = ((a - 0xd0) / 8) * 32;
    dss::Vector2<dss::Fix32> leftTop(u, v);
    dss::Vector2<dss::Fix32> rightTop(u + 32, v);
    dss::Vector2<dss::Fix32> rightBottom(u + 32, v + 32);
    dss::Vector2<dss::Fix32> leftBottom(u, v + 32);
    texCoord_.set(leftBottom, rightBottom, rightTop, leftTop);
}

