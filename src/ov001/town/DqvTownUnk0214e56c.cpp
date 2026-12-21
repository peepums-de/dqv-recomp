// Dragon Quest V: not in DQIV. The lottery's draw shown in town: ov031's
// lottery menu starts it with the prize (start) and
// TownStageManager::execute runs it a frame at a time. After 0x30 frames a
// ball animation plays, then the prize's; it ends 0xB4 frames later or on
// a button.
#pragma ipa file
#include "ov000/town/DqvTownUnk0214e56c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/sound/SoundManager.hpp"

THUMB DqvTownUnk0214e56c::DqvTownUnk0214e56c()
{
    enable_ = 0;
    end_ = 1;
    counter_ = 0;
    waitCounter_ = 0;
}

THUMB DqvTownUnk0214e56c::~DqvTownUnk0214e56c()
{
}

THUMB DqvTownUnk0214e56c* unkfunc_dqv_0214e56c()
{
    static DqvTownUnk0214e56c fukubiki;
    return &fukubiki;
}

THUMB void DqvTownUnk0214e56c::start(int prize)
{
    end_ = 0;
    counter_ = 0;
    waitCounter_ = 0;
    loadTexture();
    setupObjects(prize);
    TownStageManager::getSingleton()->setObjectDraw(0x12f2, 2, 1);
}

THUMB void DqvTownUnk0214e56c::execute()
{
    if (end_ == 1) {
        return;
    }
    if (counter_ > 0x30) {
        draw();
        if (counter_ == 0x31) {
            SoundManager::stopSeWithIndex(0x15d, 0);
            counter_++;
        }
        if (waitCounter_ < 0x78) {
            if (waitCounter_ == 0x23) {
                SoundManager::playSe(0x15e, 0);
            }
            waitCounter_++;
            return;
        }
        if (waitCounter_ > 0xb4 || data_020d4274.checkBottun() == 1) {
            cleanupObjects();
            unloadTexture();
            end_ = 1;
            BillboardCharacter::setAllCharaAnim(1);
            return;
        }
        waitCounter_++;
        return;
    }
    if (counter_ == 0) {
        se_ = SoundManager::playSe(0x15d, 0);
    }
    counter_++;
}

THUMB void DqvTownUnk0214e56c::loadTexture()
{
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/fukubiki/fukubiki.tex");
    textureData_.setup(path, 0, 0);
    texture_ = (TextureObject*)textureData_.getAddr();
    texture_->setupVram(1);
}

THUMB void DqvTownUnk0214e56c::setupObjects(int prize)
{
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/fukubiki/fukubiki_%02d.dssa", prize);
    ballData_.setup(path, 0, 0);
    ball_.setup(ballData_.getAddr());
    ball_.setTexture(texture_);
    dss::sprintf_s(path, sizeof(path), "data/fukubiki/fukubiki_1%d.dssa", prize);
    prizeData_.setup(path, 0, 0);
    prize_.setup(prizeData_.getAddr());
    prize_.setTexture(texture_);
    enable_ = 1;
    prizeNo_ = prize;
    ball_.start(0);
}

THUMB void DqvTownUnk0214e56c::cleanupObjects()
{
    ball_.cleanup();
    prize_.cleanup();
    ballData_.cleanup();
    prizeData_.cleanup();
    enable_ = 0;
}

THUMB void DqvTownUnk0214e56c::unloadTexture()
{
    texture_->freeVram();
    textureData_.cleanup();
}

THUMB void DqvTownUnk0214e56c::draw()
{
    if (enable_ == 0) {
        return;
    }
    if (!ball_.isEnd()) {
        if (getDisplayFrame() & 1) {
            ball_.draw();
        }
        ball_.execute();
    } else {
        if (getDisplayFrame() & 1) {
            prize_.draw();
        }
    }
}
