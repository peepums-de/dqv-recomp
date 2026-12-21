// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/CasinoStage.cpp, changed to DQV's
#pragma ipa file
#include "ov009/casino/CasinoStage.hpp"
#include "ov009/casino/CasinoPoker.hpp"
#include "ov009/casino/CasinoSlot.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov009/casino/CasinoSystem.hpp"

static char* stagePath = "data/map";

THUMB CasinoStage::CasinoStage()
{
}

THUMB CasinoStage::~CasinoStage()
{
}

THUMB CasinoStage* CasinoStage::getSingleton()
{
    static CasinoStage casinoStage;
    return &casinoStage;
}

THUMB void CasinoStage::initialize()
{
    stage_.setRender(&CasinoSystem::getSingleton()->render_);
    stage_.setPath(stagePath);
    if (data_0209d6cc.getMinigame() == 0) {
        stage_.load(CasinoPoker::getSingleton()->getStageName());
    } else {
        stage_.load(CasinoSlot::getSingleton()->getSlotStageName(data_0209d6cc.getMinigame()));
    }
    stage_.setup();
}

THUMB void CasinoStage::terminate()
{
    stage_.cleanup();
    stage_.terminate();
}

THUMB void CasinoStage::setObjectDraw(int id, int draw, int uidFlag)
{
    if (draw == 1) {
        stage_.repop(id);
    }
    stage_.animLocation(id, draw, uidFlag);
}
