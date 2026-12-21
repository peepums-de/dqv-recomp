// Dragon Quest V: not in DQIV (name not known). The lights of map 0xA
// (include/ov000/town/DqvTownUnk02152b9c.hpp): at three times of a 0xB3-frame
// cycle the last model's palette runs through the frames of light.dat or light2.dat
// and character 0x4D fades out with it.
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/dss/VramManager.hpp"
#include "main/sound/SoundManager.hpp"

static int s_startFrame[3] = { 0x33, 0x5c, 0x63 };
static int s_count[3] = { 0x28, 6, 0x28 };

THUMB DqvTownUnk0214df7c::DqvTownUnk0214df7c()
    : frame_(0), running_(0), enable_(0)
{
}

THUMB DqvTownUnk0214df7c::~DqvTownUnk0214df7c()
{
}

THUMB void DqvTownUnk0214df7c::setup()
{
    rateStart_ = 0x1000;
    rateEnd_ = 0;
    enable_ = 1;
    frame_ = 0;
    TownStageManager::getSingleton()->setObjectDraw(0x204, 1, 1);
    char path[128];
    dss::sprintf_s(path, sizeof(path), "data/light/light.dat");
    light_.setup(path, 0, 0);
    dss::sprintf_s(path, sizeof(path), "data/light/light2.dat");
    light2_.setup(path, 0, 0);
}

THUMB void DqvTownUnk0214df7c::start(int count)
{
    step_ = 0;
    count_ = count;
    running_ = 1;
}

THUMB void DqvTownUnk0214df7c::terminate()
{
    light_.cleanup();
    light2_.cleanup();
    enable_ = 0;
    running_ = 0;
}

// the lights' palette fade (the source pointer taken per branch, the offset
// added after it, the rate's first product as step_ * rateEnd_: DQV's order)
THUMB void DqvTownUnk0214df7c::execute()
{
    if (!enable_ || (getDisplayFrame() & 1)) {
        return;
    }
    frame_++;
    if (!running_) {
        NNSG3dResTex* tex = getLastModelTexture();
        unsigned int size = tex->plttInfo.sizePltt << 3;
        unsigned int address = (tex->plttInfo.vramKey & 0xffff) << 3;
        char* src = (char*)light_.getAddr() + size * 0x27;
        g_VramTransfer.transferToVram(1, src, address, size, 0);
        TownCharacterManager::getSingleton()->setCharaAlpha(0x4d, 0);
    } else {
        NNSG3dResTex* tex = getLastModelTexture();
        unsigned int size = tex->plttInfo.sizePltt << 3;
        unsigned int address = (tex->plttInfo.vramKey & 0xffff) << 3;
        char* src;
        if (count_ == 0x28) {
            src = (char*)light_.getAddr();
        } else {
            src = (char*)light2_.getAddr();
        }
        src += size * step_;
        g_VramTransfer.transferToVram(1, src, address, size, 0);
        int rate = (step_ * rateEnd_ + (count_ - step_) * rateStart_) / count_;
        TownCharacterManager::getSingleton()->setCharaAlpha(0x4d, rate * 0x1f / 0x1000);
        if (step_ == 0) {
            SoundManager::playSub(0x68, 0);
        }
        if (++step_ == count_) {
            running_ = 0;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (frame_ == s_startFrame[i]) {
            start(s_count[i]);
        }
    }
    if (frame_ == 0xb3) {
        frame_ = 0;
    }
}

THUMB void DqvTownUnk0214df7c::setEnable(int flag)
{
    enable_ = flag;
    if (flag) {
        TownStageManager::getSingleton()->setObjectDraw(0x204, 1, 1);
    } else {
        TownStageManager::getSingleton()->setObjectDraw(0x204, 0, 1);
    }
}
