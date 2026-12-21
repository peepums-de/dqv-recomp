// Dragon Quest V: not in DQIV. The town's darkness mask with holes of light
// (include/ov000/town/DqvTownUnk0212e7fc.hpp); like the battle's BattleMonsterMask. Thumb
// from the top: the compiler's destructor for s_sprite is Thumb in DQV.
#include "ov000/town/DqvTownUnk0212e7fc.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/ScreenPosition.hpp"

#pragma thumb on

static MenuSprite s_sprite[2];

THUMB DqvTownUnk0212e690::DqvTownUnk0212e690()
    : enable_(0), x_(0), y_(0)
{
}

THUMB DqvTownUnk0212e690::~DqvTownUnk0212e690()
{
}

THUMB void DqvTownUnk0212e690::show(int index, dss::Fix32Vector3* position)
{
    index_ = index;
    enable_ = 1;
    position_ = position;
    size_ = 0x40;
    alpha_ = 1;
}

THUMB void DqvTownUnk0212e690::hide()
{
    enable_ = 0;
    position_ = NULL;
}

THUMB void DqvTownUnk0212e690::loadSprites()
{
    s_sprite[0].loadFile("data/mask/en02.tex", 0);
    s_sprite[1].loadFile("data/mask/en01.tex", 0);
    for (int i = 0; i < 2; i++) {
        s_sprite[i].setBothScreens();
        s_sprite[i].setPolygonID(0x3e);
        s_sprite[i].setDepth(0);
        s_sprite[i].setPosition(0, 0);
        s_sprite[i].setSize(0, 0);
        s_sprite[i].setAlpha(1);
        s_sprite[i].setPolygonID(0x3c);
    }
}

THUMB void DqvTownUnk0212e690::unloadSprites()
{
    for (int i = 0; i < 2; i++) {
        s_sprite[i].unload();
    }
}

THUMB void DqvTownUnk0212e690::draw(int sprite)
{
    if (enable_ && x_ >= 0 && y_ >= 0) {
        s_sprite[sprite].setPosition(x_ / 2, y_ * 2 / 3);
        s_sprite[sprite].setSize(size_ / 2, size_ * 2 / 3);
        s_sprite[sprite].setAlpha(alpha_);
        s_sprite[sprite].setColor(color_);
        s_sprite[sprite].draw();
    }
}

THUMB void DqvTownUnk0212e690::updateScreenPosition()
{
    if (enable_) {
        setWorldPosition(index_, position_);
        dss::Vector2<int>* pos = getScreenPosition(index_);
        x_ = pos->vx - size_ / 2;
        y_ = pos->vy - size_ * 2 / 3;
    }
}

THUMB DqvTownUnk0212e7fc::DqvTownUnk0212e7fc()
    : visible_(0)
{
}

THUMB DqvTownUnk0212e7fc::~DqvTownUnk0212e7fc()
{
}

THUMB void DqvTownUnk0212e7fc::setup()
{
    cleanup();
    sprite_.screens_ = 3;
    sprite_.setPolygonID(0x3e);
    sprite_.depth_ = 0;
    sprite_.setAlpha(0x1e);
    sprite_.setPosition2D(0, 0);
    sprite_.setSize(0x80, 0x80);
    sprite_.setColor(0, 0, 0);
    sprite_.setPolygonID(0x3c);
    DqvTownUnk0212e690::loadSprites();
    loaded_ = 1;
}

THUMB void DqvTownUnk0212e7fc::showHole(int index, dss::Fix32Vector3* position)
{
    hole_[index].show(index + 8, position);
}

THUMB void DqvTownUnk0212e7fc::hideHole(int index)
{
    hole_[index].hide();
}

THUMB void DqvTownUnk0212e7fc::cleanup()
{
    if (loaded_) {
        DqvTownUnk0212e690::unloadSprites();
        loaded_ = 0;
        setVisible(0);
        for (int i = 0; i < 8; i++) {
            hideHole(i);
        }
    }
}

THUMB void DqvTownUnk0212e7fc::execute()
{
    if (visible_) {
        for (int i = 0; i < 8; i++) {
            hole_[i].updateScreenPosition();
        }
    }
}

THUMB void DqvTownUnk0212e7fc::draw()
{
    if (visible_) {
        setupOrtho2DFine();
        for (int j = 0; j < 2; j++) {
            for (int i = 0; i < 8; i++) {
                hole_[i].draw(j);
            }
        }
        sprite_.draw();
    }
}

THUMB void DqvTownUnk0212e7fc::setVisible(int visible)
{
    g_screenPositionEnabled = visible;
    visible_ = visible;
}

THUMB void DqvTownUnk0212e7fc::unkfunc_dqv_0212e968(unsigned char alpha)
{
    sprite_.setAlpha(alpha);
}

THUMB void DqvTownUnk0212e7fc::unkfunc_dqv_0212e974(int r, int g, int b)
{
    sprite_.setColor(r, g, b);
}
