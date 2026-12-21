// Dragon Quest V: not in DQIV (name not known). The town stage singleton
// (include/ov000/town/DqvTownUnk02152b9c.hpp): the TownStageManager parts DQV moved
// out (townData_, mapEffect_), the darkness mask and three town objects.
// unkfunc_dqv_0212f38c pushes characters 0x5A and the player apart on map type 0x33.
#pragma ipa file
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/BattleResult.hpp"
#include "main/dss/PaletteEffect.hpp"

THUMB DqvTownUnk02152b9c::DqvTownUnk02152b9c()
{
}

THUMB DqvTownUnk02152b9c::~DqvTownUnk02152b9c()
{
}

THUMB DqvTownUnk02152b9c* DqvTownUnk02152b9c::getSingleton()
{
    static DqvTownUnk02152b9c singleton;
    return &singleton;
}

static const dss::Fix32 s_clampStartX(7.5f);
static const dss::Fix32 s_clampMinX(9.75f);
static const dss::Fix32 s_clampMaxX(13.25f);
static const dss::Fix32 s_minZ(-6.0f);
static const dss::Fix32 s_resetZ(-1.6f);

THUMB void DqvTownUnk02152b9c::initialize()
{
    loadStage();
    if (status::g_BattleResult.playerDemolitionMessage_ != 2 && data_0209d6cc.mapNo_ == 0x27) {
        data_020d42ac.set(0xe);
    }
    if (data_0209d6cc.mapNo_ == 0xa && !data_020d432c.check(0x51)) {
        unk_234.setup();
    }
    if (data_0209d6cc.mapType_ != 0x33) {
        unk_28c.enable_ = 0;
    }
    if (data_0209d6cc.mapType_ == 0x33 || data_0209d6cc.mapType_ == 0x27) {
        unk_28c.enable_ = 1;
        if (!data_020d42ac.check(0x64)) {
            for (int i = 0; i < 10; i++) {
                data_020d4478.unk_dqv_168[i] = 1;
            }
        }
    }
    if (data_0209d6cc.mapType_ == 0x2a && !data_020d42ac.check(0x65)) {
        for (int i = 0; i < 10; i++) {
            data_020d4478.unk_dqv_168[i] = 1;
        }
    }
}

THUMB void DqvTownUnk02152b9c::terminate()
{
    townData_.terminate();
    mapEffect_.cleanup();
    unk_234.terminate();
    mask_.cleanup();
    unk_270.terminate();
    unk_28c.terminate();
}

THUMB void DqvTownUnk02152b9c::execute()
{
    mask_.execute();
    unk_234.execute();
    unk_270.execute();
    unk_28c.execute();
}

THUMB void DqvTownUnk02152b9c::draw()
{
    mask_.draw();
}

THUMB void DqvTownUnk02152b9c::loadStage()
{
    townData_.loadStage();
}

THUMB void DqvTownUnk02152b9c::setRGBRate(dss::Fix32Vector3& rgb, int realTime)
{
    townData_.setRGBRate(rgb, realTime);
}

THUMB void DqvTownUnk02152b9c::setLastModelLight(int flag)
{
    unk_234.setEnable(flag == 0 ? 1 : 0);
    if (flag) {
        dss::Fix32Vector3 rate;
        rate.vx.value = 0x1000;
        rate.vy.value = 0x1000;
        rate.vz.value = 0x1000;
        applyModelPaletteRgbRate(getLastModelTexture(), rate);
    } else {
        dss::Fix32Vector3 rate;
        applyModelPaletteRgbRate(getLastModelTexture(), rate);
    }
}

THUMB void DqvTownUnk02152b9c::setMaskAroundPlayer()
{
    mask_.setup();
    mask_.unkfunc_dqv_0212e968(0x12);
    mask_.unkfunc_dqv_0212e974(1, 1, 8);
    int step = 0x20;
    int size = 0x20;
    mask_.setVisible(1);
    for (int i = 0; i < 7; i++) {
        mask_.showHole(i, &TownPlayerManager::getSingleton()->getPosition());
        mask_.hole_[i].alpha_ = i * 4 + 1;
        size += step / 2;
        step = 0x40 - size;
        mask_.hole_[i].size_ = size;
        mask_.hole_[i].color_ = 0x3084;
    }
    TownCharacterManager::getSingleton()->cleanupChara(0x4d);
}

// the size stored before the next step is computed: written the other way round, i and
// size swapped registers (docs/DECOMP.md, found by the permuter)
THUMB void DqvTownUnk02152b9c::setMaskAround(dss::Fix32Vector3* pos)
{
    mask_.setup();
    mask_.unkfunc_dqv_0212e968(0);
    mask_.unkfunc_dqv_0212e974(0, 0, 0);
    int step = 0;
    int size = 0x40;
    mask_.setVisible(1);
    for (int i = 0; i < 7; i++) {
        mask_.showHole(i, pos);
        mask_.hole_[i].alpha_ = i * 4 + 1;
        size += step / 2;
        mask_.hole_[i].size_ = size;
        step = 0x40 - size;
        mask_.hole_[i].color_ = 0x7fff;
    }
}

THUMB void DqvTownUnk02152b9c::clearMask()
{
    for (int i = 0; i < 7; i++) {
        mask_.hideHole(i);
    }
    mask_.setVisible(0);
}

THUMB void DqvTownUnk02152b9c::setMaskHoleSize(int size)
{
    int base = size - 8;
    if (base < 0) {
        base = 0;
    }
    int step = size - base;
    int s = base;
    for (int i = 0; i < 7; i++) {
        s += step / 2;
        mask_.hole_[i].size_ = s;
        step = base - s;
    }
}

THUMB void DqvTownUnk02152b9c::setMaskHoleAlpha(unsigned char alpha)
{
    for (int i = 0; i < 7; i++) {
        mask_.hole_[i].alpha_ = alpha;
    }
}

THUMB void DqvTownUnk02152b9c::setTextureScaling(fx32 scaleX, fx32 scaleY)
{
    mapEffect_.setScaleX(scaleX);
    mapEffect_.setScaleY(scaleY);
}

THUMB void DqvTownUnk02152b9c::getTextureScaling(fx32& scaleX, fx32& scaleY)
{
    scaleX = mapEffect_.scaleX_;
    scaleY = mapEffect_.scaleY_;
}

THUMB void DqvTownUnk02152b9c::setEffect(TownMapEffect::EFFECT_TYPE type)
{
    mapEffect_.setup(type);
}

THUMB void DqvTownUnk02152b9c::unkfunc_dqv_0212f38c()
{
    int count = 0;
    dss::Fix32Vector3 pos[11];
    for (int i = 0; i < TownCharacterManager::getSingleton()->getCharacterMax(); i++) {
        if (TownCharacterManager::getSingleton()->isCharacter(i)
            && TownCharacterManager::getSingleton()->getCharaIndex(i) == 0x5a) {
            pos[count] = TownCharacterManager::getSingleton()->getPosition(i);
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        if (pos[i].vy.value < -0x80) {
            pos[i].vy.value = 0;
            if (pos[i].vx.value > s_clampStartX.value) {
                if (pos[i].vx.value < s_clampMinX.value) {
                    pos[i].vx.value = s_clampMinX.value;
                }
                if (pos[i].vx.value > s_clampMaxX.value) {
                    pos[i].vx.value = s_clampMaxX.value;
                }
            }
            TownCharacterManager::getSingleton()->setPosition(i, pos[i]);
        }
    }
    dss::Fix32Vector3 player = TownPlayerManager::getSingleton()->getPosition();
    player.vy.value = 0;
    pos[count] = player;
    dss::Fix32 minLen = TownPlayerAction::townCharaR * TownPlayerAction::townCharaR + 0x400;
    for (int i = 0; i < count + 1; i++) {
        for (int j = 0; j < count + 1; j++) {
            if (i != j) {
                if ((pos[i] - pos[j]).lengthsq() < minLen) {
                    pos[i].vz.value -= TownPlayerAction::townCharaR.value * 2;
                    if (pos[i].vz.value < s_minZ.value) {
                        pos[i].vz.value = s_resetZ.value + 0x400;
                        pos[i].vx.value -= TownPlayerAction::townCharaR.value * 2;
                    }
                    if (i == count) {
                        TownPlayerManager::getSingleton()->setPosition(pos[i]);
                    } else {
                        TownCharacterManager::getSingleton()->setPosition(i, pos[i]);
                    }
                    i--;
                    break;
                }
            }
        }
    }
}
