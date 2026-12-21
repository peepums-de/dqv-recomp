// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleStage.cpp, changed to DQV's
#include "ov003/btl/BattleStage.hpp"
#include "ov003/btl/BattleSystem2.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/param/BattleMap.hpp"

static char* btlMapPath = "data/btlmap";

THUMB BattleStage::BattleStage()
{
    dss::strcpy(mapName_, "btl_pl_d");
}

THUMB BattleStage::~BattleStage()
{
}

THUMB BattleStage* BattleStage::getSingleton()
{
    static BattleStage m_singleton;
    return &m_singleton;
}

// DQV: one battle map (the stage's), the backdrop colour from the stage
THUMB void BattleStage::initialize()
{
    stage_.setRender(&btl::BattleSystem2::getSingleton()->render_);
    stage_.setPath(btlMapPath);
    if (stage_.isExist(g_Stage.getBtlMapName())) {
        stage_.load(g_Stage.getBtlMapName());
    } else {
        stage_.load("btl_pl_d");
    }
    stage_.setup();
    frame_ = 0;
    counter_ = 1;
    MenuAPI::setBattleBackDrop(g_Stage.getBattleBackDrop());
    g_Stage.getBattleBackDrop();  // (read again, unused: a removed debug print?)
}

THUMB void BattleStage::terminate()
{
    MenuAPI::setBattleBackDrop(0);
    stage_.cleanup();
    stage_.terminate();
}

THUMB void BattleStage::execute()
{
    dss::Fix32 rate;
    rate.value = 0x6000;
    setRGBRate(rate, rate, rate);
    execFade();
}

THUMB void BattleStage::execFade()
{
    dss::Fix32Vector3 rgb;
    dss::Fix32 one;
    dss::Fix32 t;

    if (isFade()) {
        one.value = 0x1000;
        t.value = (counter_ << 12) / frame_;
        rgb = prev_ * (one - t) + next_ * t;
        setFldRGBRate(rgb);
        counter_++;
    }
}

THUMB int BattleStage::isFade()
{
    if (counter_ < frame_) {
        return 1;
    }
    return 0;
}

THUMB void BattleStage::setRGBRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b)
{
    stage_.m_fld.setScale(r.value, g.value, b.value);
}
