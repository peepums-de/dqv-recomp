// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/riseup/TownRiseupManager.cpp, changed to DQV's
// DQV runs 32 at a time and cleans one up as soon as it ends (no garbage flag); new setups
// for the 3D effect, the icon cells and a sprite whose flag goes to unkVirtual_1c.
#include "ov000/town/riseup/TownRiseup.hpp"
#include "ov000/town/TownCamera.hpp"

int TownRiseupManager::riseupCounter_;

THUMB TownRiseupManager::TownRiseupManager()
{
}

THUMB TownRiseupManager::~TownRiseupManager()
{
}

THUMB TownRiseupManager* TownRiseupManager::getSingleton()
{
    static TownRiseupManager m_singleton;
    return &m_singleton;
}

THUMB void TownRiseupManager::initialize()
{
    riseupStorage_.initialize();
    riseupResourece_.initialize();
    effectResourece_.initialize();
    for (int i = 0; i < 32; i++) {
        riseup_[i] = NULL;
    }
    TownRiseupBase::setCamera(&TownCamera::getSingleton()->camera_.m_camera0);
    riseupCounter_ = 0;
}

THUMB void TownRiseupManager::terminate()
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] != NULL) {
            cleanup(i);
        }
    }
    riseupStorage_.terminate();
    riseupResourece_.terminate();
    effectResourece_.terminate();
}

THUMB int TownRiseupManager::setup(int type, dss::Fix32Vector3 pos)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(0);
            riseup_[i]->setResource(riseupResourece_.getResource(type));
            riseup_[i]->setup(type);
            riseup_[i]->setPosition(pos);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupMedal(dss::Fix32Vector3 pos)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(4);
            riseup_[i]->setResource(effectResourece_.getResource(0x38c));
            riseup_[i]->setup(0x38c);
            riseup_[i]->setPosition(pos);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupSpriteNear(int type, dss::Fix32Vector3 pos, int flag, int wait)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(1);
            riseup_[i]->setResource(effectResourece_.getResource(type));
            riseup_[i]->setStartWait(wait);
            riseup_[i]->setup(type);
            riseup_[i]->setPosition(pos);
            riseup_[i]->setupNear(flag);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupSprite(int type, dss::Fix32Vector3 pos, int flag, int wait)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(1);
            riseup_[i]->setResource(effectResourece_.getResource(type));
            riseup_[i]->setStartWait(wait);
            riseup_[i]->setup(type);
            riseup_[i]->setPosition(pos);
            riseup_[i]->unkVirtual_1c(flag);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupScript(int type, dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(3);
            riseup_[i]->setResource(riseupResourece_.getResource(type));
            riseup_[i]->setup(type);
            riseup_[i]->setScriptData(start, end, frame, 0);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupSpriteMove(int type, dss::Fix32Vector3 start, dss::Fix32Vector3 end, int frame, int wait)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(1);
            riseup_[i]->setResource(effectResourece_.getResource(type));
            riseup_[i]->setup(type);
            riseup_[i]->setScriptData(start, end, frame, wait);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setup3DEffect(int type, dss::Fix32Vector3 pos)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(2);
            riseup_[i]->setResource(effectResourece_.getResource(type));
            riseup_[i]->setPosition(pos);
            riseup_[i]->setup(type);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupSpriteFade(int type, dss::Fix32Vector3 pos, int frame, int flag)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(1);
            riseup_[i]->setResource(effectResourece_.getResource(type));
            riseup_[i]->setup(type);
            riseup_[i]->setScriptFade(pos, frame, flag);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB int TownRiseupManager::setupIcon(int icon, dss::Fix32Vector3 pos)
{
    for (int i = 0; i < 32; i++) {
        if (riseup_[i] == NULL) {
            riseup_[i] = riseupStorage_.getContainer(5);
            riseup_[i]->setResource(riseupResourece_.getResource(2000));
            riseup_[i]->setup(2000);
            riseup_[i]->setPosition(pos);
            riseup_[i]->setIcon(icon);
            riseupCounter_++;
            return i;
        }
    }
    return 0;
}

THUMB void TownRiseupManager::setStartWait(int index, int a)
{
    riseup_[index]->setStartWait(a);
}

THUMB void TownRiseupManager::setEndWait(int index, int a)
{
    riseup_[index]->setEndWait(a);
}

THUMB void TownRiseupManager::setRiseupPosition(int index, dss::Fix32Vector3 pos)
{
    if (riseup_[index] != NULL) {
        riseup_[index]->setPosition(pos);
    }
}

THUMB void TownRiseupManager::cleanup(int index)
{
    riseupStorage_.restoreContainer(riseup_[index]->getType());
    if (riseup_[index]->getResorceType() == 0) {
        riseupResourece_.restoreResource(riseup_[index]->index_);
    } else {
        effectResourece_.restoreResource(riseup_[index]->index_);
    }
    riseup_[index]->cleanup();
    riseup_[index] = NULL;
    riseupCounter_--;
}

THUMB void TownRiseupManager::draw()
{
    if (riseupCounter_ != 0) {
        for (int i = 0; i < 32; i++) {
            if (riseup_[i] != NULL) {
                riseup_[i]->draw();
                if (riseup_[i]->enable_ == 0) {
                    cleanup(i);
                }
            }
        }
    }
}

THUMB void TownRiseupManager::execute()
{
    if (riseupCounter_ != 0) {
        for (int i = 0; i < 32; i++) {
            if (riseup_[i] != NULL) {
                riseup_[i]->execute();
                if (riseup_[i]->enable_ == 0) {
                    cleanup(i);
                }
            }
        }
    }
}

THUMB bool TownRiseupManager::isFinish(int index)
{
    if (riseup_[index] == NULL) {
        return true;
    }
    return riseup_[index]->isFinish();
}

THUMB bool TownRiseupManager::isUsed(int index)
{
    return riseup_[index] != NULL;
}
