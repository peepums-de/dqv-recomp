// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/CommonEffectLocation.cpp, changed to DQV's
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov004/Opening.hpp"

THUMB cmn::CommonEffectLocation::CommonEffectLocation()
{
}

THUMB cmn::CommonEffectLocation::~CommonEffectLocation()
{
}

THUMB cmn::CommonEffectLocation* cmn::CommonEffectLocation::getSingleton()
{
    static CommonEffectLocation m_singleton;
    return &m_singleton;
}

THUMB void cmn::CommonEffectLocation::initialize()
{
    enable_ = 0;
}

THUMB void cmn::CommonEffectLocation::terminate()
{
}

THUMB void cmn::CommonEffectLocation::execute()
{
    if (enable_ != 0 && calcPaletteRate() == 0) {
        index_++;
        if (setPaletteRate(index_) == 0) {
            enable_ = 0;
        }
    }
}

THUMB void cmn::CommonEffectLocation::start(int id, int extend)
{
    for (unsigned int i = 0; i < EffectColorData::s_table.count_; i++) {
        if (id == EffectColorData::get(i)->id) {
            index_ = i;
        }
    }
    enable_ = 1;
    extend_ = extend;
    setPaletteRate(index_);
}

THUMB int cmn::CommonEffectLocation::setPaletteRate(int index)
{
    if (EffectColorData::get(index + 1)->frame == 0) {
        return 0;
    }

    prev_.vx.value = EffectColorData::get(index)->rPoint;
    prev_.vy.value = EffectColorData::get(index)->gPoint;
    prev_.vz.value = EffectColorData::get(index)->bPoint;

    next_.vx.value = EffectColorData::get(index + 1)->rPoint;
    next_.vy.value = EffectColorData::get(index + 1)->gPoint;
    next_.vz.value = EffectColorData::get(index + 1)->bPoint;

    frame_ = EffectColorData::get(index + 1)->frame;
    counter_ = 0;

    if (EffectColorData::get(index + 3)->frame == 0) {
        frame_ = frame_ + extend_;
    }

    return 1;
}

THUMB int cmn::CommonEffectLocation::calcPaletteRate()
{
    dss::Fix32Vector3 rgb;
    dss::Fix32 one;
    dss::Fix32 rate;

    if (counter_ >= frame_) {
        return 0;
    }

    if ((prev_ == next_) != 0) {
        counter_ = counter_ + 1;
        return 1;
    }

    one.value = (fx32)0x1000;
    rate.value = (fx32)((counter_ << 12) / frame_);

    rgb = prev_ * (one - rate) + next_ * rate;

    if (g_GlobalDQ4.isPartId(4) != 0) {
        DqvTownUnk02152b9c::getSingleton()->setRGBRate(rgb, 0);
    }

    if (g_GlobalDQ4.isPartId(5) != 0) {
        BattleStage::getSingleton()->setFldRGBRate(rgb);
    }

    if (g_GlobalDQ4.isPartId(0xB) != 0) {
        OpeningStage::getSingleton()->stage_.m_fld.SetRGBRate((VecFx32*)&rgb, 0);
    }

    counter_ = counter_ + 1;
    return 1;
}
