// Dragon Quest V: not in DQIV. The sugoroku board's panels (sgpall.tex), die (dice.pack)
// and arrows (arrow.tex), the parts DqvTownUnk0214baa8 draws (ov001,
// include/ov000/town/DqvTownUnk0214baa8.hpp).
#pragma ipa file
#include "ov000/town/DqvTownUnk0214baa8.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"
#include "main/menu/MenuPartsDraw.hpp"

THUMB DqvSugorokuPanels::DqvSugorokuPanels()
{
}

THUMB DqvSugorokuPanels::~DqvSugorokuPanels()
{
}

// sgpall.tex holds the panels' pictures by rows of 32 pixels
THUMB void DqvSugorokuPanels::load(const PolygonVertex& vertex)
{
    data_.setup("data/sugoroku/sgpall.tex", 0, 0);
    texture_ = (TextureObject*)data_.getAddr();
    texture_->setupVram(1);
    int columns = texture_->getWidth() / 32;
    dss::Vector2<dss::Fix32> lt;
    dss::Vector2<dss::Fix32> rt;
    dss::Vector2<dss::Fix32> rb;
    dss::Vector2<dss::Fix32> lb;
    for (int i = 0; i < 70; i++) {
        int column = i % columns;
        int row = i / columns;
        lt.vx.value = column * 32 * 0x1000;
        lt.vy.value = row * 32 * 0x1000;
        rt.vx.value = (column + 1) * 32 * 0x1000;
        rt.vy.value = row * 32 * 0x1000;
        rb.vx.value = (column + 1) * 32 * 0x1000;
        rb.vy.value = (row + 1) * 32 * 0x1000;
        lb.vx.value = column * 32 * 0x1000;
        lb.vy.value = (row + 1) * 32 * 0x1000;
        texCoord_[i].set(lb, rb, rt, lt);
    }
    vertex_ = vertex;
    polygon_.texture_ = texture_;
    polygon_.setVertex(&vertex_);
}

THUMB void DqvSugorokuPanels::drawPanel(int panel, const dss::Fix32Vector3& pos)
{
    polygon_.setTexCoord(&texCoord_[panel]);
    polygon_.setPosition(pos);
    polygon_.draw();
}

THUMB void DqvSugorokuPanels::cleanup()
{
    texture_->freeVram();
    data_.cleanup();
}

THUMB DqvSugorokuDice::DqvSugorokuDice()
{
}

THUMB DqvSugorokuDice::~DqvSugorokuDice()
{
}

THUMB void DqvSugorokuDice::load()
{
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/sugoroku/dice.pack");
    data_.setup(path, 0, 0);
    texture_ = (TextureObject*)getArchiveFile(data_.getAddr(), 0);
    texture_->setupVram(1);
    for (int i = 0; i < 12; i++) {
        anim_[i].setup(getArchiveFile(data_.getAddr(), i + 1));
        anim_[i].setTexture(texture_);
    }
    playing_ = 0;
}

THUMB void DqvSugorokuDice::start(int number)
{
    playing_ = 1;
    number_ = number;
    anim_[number - 1].start(0);
}

THUMB void DqvSugorokuDice::execute()
{
    if (playing_ == 0) {
        return;
    }
    if (!anim_[number_ - 1].isEnd()) {
        if (getDisplayFrame() & 1) {
            anim_[number_ - 1].draw();
        }
        anim_[number_ - 1].execute();
    } else {
        playing_ = 0;
    }
}

// the number shown after the roll (animations 6-11)
THUMB void DqvSugorokuDice::drawNumber(int number)
{
    if (getDisplayFrame() & 1) {
        anim_[number + 5].draw();
    }
}

THUMB void DqvSugorokuDice::cleanup()
{
    for (int i = 0; i < 12; i++) {
        anim_[i].cleanup();
    }
    texture_->freeVram();
    data_.cleanup();
}

THUMB DqvSugorokuArrow::DqvSugorokuArrow()
{
}

THUMB DqvSugorokuArrow::~DqvSugorokuArrow()
{
}

// arrow.tex: six frames of 16 pixels side by side
THUMB void DqvSugorokuArrow::load(const PolygonVertex& vertex)
{
    data_.setup("data/sugoroku/arrow.tex", 0, 0);
    texture_ = (TextureObject*)data_.getAddr();
    texture_->setupVram(1);
    dss::Vector2<dss::Fix32> lt;
    dss::Vector2<dss::Fix32> rt;
    dss::Vector2<dss::Fix32> rb;
    dss::Vector2<dss::Fix32> lb;
    for (int i = 0; i < 6; i++) {
        lt.vx.value = i * 16 * 0x1000;
        lt.vy.value = 0;
        rt.vx.value = (i + 1) * 16 * 0x1000;
        rt.vy.value = 0;
        rb.vx.value = (i + 1) * 16 * 0x1000;
        rb.vy.value = 16 * 0x1000;
        lb.vx.value = i * 16 * 0x1000;
        lb.vy.value = 16 * 0x1000;
        texCoord_[i].set(lb, rb, rt, lt);
    }
    vertex_ = vertex;
    polygon_.texture_ = texture_;
    polygon_.setVertex(&vertex_);
    frame_ = 0;
    speed_ = 8;
}

THUMB void DqvSugorokuArrow::draw(const dss::Fix32Vector3& pos)
{
    polygon_.setRotationIdx(rot_);
    polygon_.setTexCoord(&texCoord_[frame_ / speed_ % 6]);
    polygon_.setPosition(pos);
    polygon_.draw();
    frame_++;
}

THUMB void DqvSugorokuArrow::cleanup()
{
    texture_->freeVram();
    data_.cleanup();
}

THUMB void DqvSugorokuArrow::setDirection(unsigned short dir)
{
    rot_.vy = dir;
}

// The vectors' default constructors (main/dss/DssVectorDefault.hpp has them with the
// members the other way round): DQV's three 0L temporaries of this file are made vx,
// vy, vz (their order in .data); the casino files need the reverse. Where DQV's own
// dss headers define them is not known.
namespace dss {
    template <typename T>
    inline Vector3<T>::Vector3() : vx(0L), vy(0L), vz(0L) {}
    template <typename T>
    inline Vector2<T>::Vector2() : vx(0L), vy(0L) {}
}
