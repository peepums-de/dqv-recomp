// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/CasinoSystem.cpp, changed to DQV's (ov012, Thumb;
// no overlayEntry here, the casino music given to townPlay)
#pragma ipa file
#include "ov009/casino/CasinoSystem.hpp"
#include "ov009/casino/CasinoSlot.hpp"
#include "ov009/casino/CasinoPoker.hpp"
#include "ov009/casino/CasinoCamera.hpp"
#include "ov009/casino/CasinoStage.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"

THUMB CasinoSystem::CasinoSystem()
{
}

THUMB CasinoSystem::~CasinoSystem()
{
}

THUMB CasinoSystem* CasinoSystem::getSingleton()
{
    static CasinoSystem casinoSystem;
    return &casinoSystem;
}

THUMB void CasinoSystem::initialize()
{
    render_.setupRender();
    if (data_0209d6cc.getMinigame() == 0) {  // DQV: DqvGlobal
        minigame = CasinoPoker::getSingleton();
    } else {
        minigame = CasinoSlot::getSingleton();
    }
    minigame->render_ = &render_;
    CasinoCamera::getSingleton()->initialize();
    CasinoStage::getSingleton()->initialize();
    minigame->initialize();
    SoundManager::townPlay(8);  // DQV: the casino music
}

THUMB void CasinoSystem::terminate()
{
    minigame->terminate();
    CasinoStage::getSingleton()->terminate();
    CasinoCamera::getSingleton()->terminate();
    render_.cleanupRender();
}

THUMB void CasinoSystem::execute()
{
    minigame->execute();
}

THUMB void CasinoSystem::draw()
{
    CasinoCamera::getSingleton()->draw();
    minigame->draw();
    render_.drawAll();
}
