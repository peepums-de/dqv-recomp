// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownSystem.cpp, changed to DQV's
// DQV's TownSystem holds the town's parts (the render, the stage, the
// player, the characters, the windows, ...) and DqvPartManager runs them:
// initialize registers and sets them up, execute and draw run them, terminate
// ends them. What DQIV's TownSystem did itself is in the parts. The last
// function picks the town's music by the time of day.
#pragma ipa file
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/DqvUnk020a2960.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/part/DqvPartManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/Status.hpp"

THUMB void DqvTownRenderPart::initialize()
{
    setupRender();
}

THUMB void DqvTownRenderPart::terminate()
{
    cleanupRender();
}

THUMB void DqvTownRenderPart::execute()
{
}

THUMB void DqvTownRenderPart::draw()
{
    drawAll();
}

THUMB TownSystem::TownSystem()
{
}

THUMB TownSystem* TownSystem::getSingleton()
{
    static TownSystem m_singleton;
    return &m_singleton;
}

THUMB TownSystem::~TownSystem()
{
}

THUMB void TownSystem::initialize()
{
    cmn::GameManager::getSingleton()->initialize();
    TownPlayerManager* player = TownPlayerManager::getSingleton();
    cmn::GameManager::getSingleton()->playerManager_ = player;
    BillboardCharacter::allAnimLock = 0;
    data_0209d6cc.updateMapType();
    data_020d3d40.unkfunc_dqv_0214e1a4();
    CharacterShadow::load();
    data_020c3d30.reset();
    DqvPartManager::getSingleton()->clear();
    DqvPartManager::getSingleton()->setPart(&renderPart_, 2, 7, 1);
    DqvPartManager::getSingleton()->setPart(&part3_, 3, 1, 1);
    DqvPartManager::getSingleton()->setPart(&part1_, 1, 3, 1);
    DqvPartManager::getSingleton()->setPart(&part6_, 6, 6, 1);
    DqvPartManager::getSingleton()->setPart(&part4_, 4, 4, 1);
    DqvPartManager::getSingleton()->setPart(&part5_, 5, 5, 1);
    DqvPartManager::getSingleton()->setPart(&windowPart_, 0x15, 0x15, 1);
    DqvPartManager::getSingleton()->setPart(&part7_, 7, 0x10, 1);
    DqvPartManager::getSingleton()->setPart(&part12_, 0xc, 0xb, 1);
    DqvPartManager::getSingleton()->setPart(&part17_, 0x11, 2, 1);
    DqvPartManager::getSingleton()->setPart(&part10_, 0xa, 0xe, 1);
    DqvPartManager::getSingleton()->setPart(&part11_, 0xb, 0xc, 1);
    DqvPartManager::getSingleton()->setPart(&part14_, 0xe, 8, 1);
    DqvPartManager::getSingleton()->setPart(&part8_, 8, 0xa, 1);
    DqvPartManager::getSingleton()->setPart(&part9_, 9, 0xd, 1);
    DqvPartManager::getSingleton()->setPart(&part13_, 0xd, 9, 1);
    DqvPartManager::getSingleton()->setPart(&eventCount_, 0x10, 0x11, 1);
    DqvPartManager::getSingleton()->setPart(&part15_, 0xf, 0x12, 1);
    DqvPartManager::getSingleton()->setPart(&part18_, 0x12, 0xf, 1);
    DqvPartManager::getSingleton()->setPart(&part19_, 0x13, 0x13, 1);
    DqvPartManager::getSingleton()->setPart(&part20_, 0x14, 0x14, 1);
    DqvPartManager::getSingleton()->initialize();
    cmn::g_talkSound.setup();
    SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
    int id;
    if (data_020d4678.ruraFlag_ == 0) {
        id = StageLink::getTownExitIndex();
    } else {
        id = -1;
    }
    if (id != -1) {
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        cmn::PartyTalk::getSingleton()->setExitNo(id);
    }
    cmn::CommonEffectLocation::getSingleton()->initialize();
    data_020d3d40.unkfunc_dqv_0214e1c8();
    dss::Fix32 value;
    value.value = 0x122b;
    DSSAObject::unkfunc_dqv_02053a18(value);
    value.value = 0x87;
    DSSAObject::setDefaultScale(value);
    DSSAObject::setPriority(8);
    DisplayCharacter::camera_ = &TownCamera::getSingleton()->camera_;
    if (g_Stage.unkfunc_dqv_020395a8() == true && data_020d4678.unk_54 == 0) {
        if (data_020d4718.unk_04 == 1 && data_0209d6cc.mapNo_ == 0x82) {
            unkfunc_dqv_02034284(0);
        }
        if (data_020d4718.unk_04 == 2 || data_020d4718.unk_04 == 3) {
            unkfunc_dqv_02034284(0);
        }
        g_Stage.unkfunc_dqv_0203958c(0);
    }
    if (data_0209d6cc.mapType_ == 0x33) {
        DqvTownUnk02152b9c::getSingleton()->unkfunc_dqv_0212f38c();
    }
}

THUMB void TownSystem::terminate()
{
    DSSAObject::unkfunc_dqv_02053a08(0);
    data_020d46f8[1] = 0;
    dss::Fix32 value;
    value.value = 0x1000;
    DSSAObject::unkfunc_dqv_02053a18(value);
    cmn::CommonEffectLocation::getSingleton()->terminate();
    DqvUnk020a2960::getSingleton()->unload();
    if (dss::strcmp(data_0209d6cc.getMapName(), "field") == 0) {
        data_020d4478.unkfunc_dqv_02031e58();
    }
    if (!data_0209d6cc.isNextPart(5)) {
        if (!data_0209d6cc.isNextPart(7) && !data_0209d6cc.isNextPart(8) && !data_0209d6cc.isNextPart(9) && !data_0209d6cc.isNextPart(10)) {
            data_020d43ac.clear();
        }
        if (data_0209d6cc.isAreaChange()) {
            if (!data_0209d6cc.isNextPart(7) && !data_0209d6cc.isNextPart(8) && !data_0209d6cc.isNextPart(9) && !data_0209d6cc.isNextPart(10)) {
                data_020d42ac.clear();
            }
            data_020d4478.unkfunc_dqv_02031e58();
            data_020d45f8.unk_70 = data_0209d6cc.prevMapNo_;
            data_020d45f8.unk_6c = StageLink::getTownExitIndex();
            g_Stage.unkfunc_dqv_02039454(0);
            TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212bf64();
            TownCamera::getSingleton()->resetAngle();
        }
        data_020d4478.unkfunc_dqv_02031ec4();
        status::StageStatus::setToramana(0);
        unkfunc_dqv_02034924();
    } else {
        data_020d4678.unk_44 = 1;
    }
    data_020d4678.unk_7c = 1;
    DqvPartManager::getSingleton()->terminate();
    CharacterShadow::unload();
    status::Status::setFlagShopExec();
    data_020d3d40.unkfunc_dqv_0214e1c8();
    data_0209d6cc.partChangeFlag_ = 0;
    cmn::GameManager::getSingleton()->terminate();
}

THUMB void TownSystem::execute()
{
    DqvPartManager::getSingleton()->execute();
    cmn::GameManager::getSingleton()->execute();
}

THUMB void TownSystem::draw()
{
    DqvPartManager::getSingleton()->draw();
}

THUMB void TownSystem::unkfunc_dqv_0213cdcc()
{
}

THUMB int unkfunc_dqv_ov001_0213cdd0()
{
    DqvMapRecord* rec = unkfunc_dqv_020398e0(data_0209d6cc.mapNo_);
    if (unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c584()) {
        return 0x1c;
    }
    if (data_020d4478.getTimeZone() == 1) {
        return rec->bgm_[0];
    }
    if (data_020d4478.getTimeZone() == 2) {
        return rec->bgm_[0];
    }
    if (data_020d4478.getTimeZone() == 3) {
        return rec->bgm_[0];
    }
    if (data_020d4478.getTimeZone() == 4) {
        return rec->bgm_[1];
    }
    return 0;
}
