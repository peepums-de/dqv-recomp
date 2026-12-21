// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldSystem.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005). DQV's FieldSystem holds ten parts that
// DqvPartManager runs (the stage, the player, the menus and messages, the screen
// effects, the encounters, the upper screen's maps, ...); initialize registers
// them and execute and draw run them, then call two of the overlay's managers
// and unkfunc_dqv_02045638's object. The encounter check (DQIV's execEncount)
// moved into part 8. The last function picks the field's music.
#pragma ipa file
#include "ov001/fld/FieldSystem.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/DqvUnk020a2960.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/NonBattleActionManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/StageLink.hpp"
#include "main/part/DqvPartManager.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/Status.hpp"

THUMB FieldSystem::FieldSystem()
{
}

THUMB FieldSystem* FieldSystem::getSingleton()
{
    static FieldSystem m_singleton;
    return &m_singleton;
}

THUMB void FieldSystem::initialize()
{
    data_0209d6cc.fieldType_ = data_0209d6cc.nextFieldType_;
    data_0209d6cc.updateMapType();
    cmn::GameManager::getSingleton()->initialize();
    DqvFieldUnk02130e54* player = unkfunc_dqv_ov005_02130e54();
    cmn::GameManager::getSingleton()->playerManager_ = player;
    render_.setupRender();
    SpriteCharacter::unkfunc_0204b704();
    data_020c3d30.reset();
    DqvPartManager::getSingleton()->clear();
    DqvPartManager::getSingleton()->setPart(&part1_, 1, 1, 1);
    DqvPartManager::getSingleton()->setPart(&part2_, 2, 2, 1);
    DqvPartManager::getSingleton()->setPart(&part3_, 3, 3, 1);
    DqvPartManager::getSingleton()->setPart(&part5_, 5, 5, 1);
    DqvPartManager::getSingleton()->setPart(&part4_, 4, 4, 1);
    DqvPartManager::getSingleton()->setPart(&part6_, 6, 6, 1);
    DqvPartManager::getSingleton()->setPart(&part7_, 7, 7, 1);
    DqvPartManager::getSingleton()->setPart(&part9_, 9, 9, 1);
    DqvPartManager::getSingleton()->setPart(&part8_, 8, 8, 1);
    DqvPartManager::getSingleton()->setPart(&part10_, 10, 10, 1);
    DqvPartManager::getSingleton()->initialize();
    DqvPartManager::getSingleton()->setExecEnable(8, 1);
    SoundManager::fieldPlay(unkfunc_dqv_ov005_02130d3c());
    DqvFieldUnk02134da0::getSingleton()->initialize();
    DqvFieldUnk02135124::getSingleton()->initialize();
    unkfunc_dqv_02045638()->unkfunc_dqv_0204568c();
    if (data_0209d6cc.getFieldType() == 1) {
        unkfunc_dqv_02045638()->unkfunc_dqv_020459c0(0);
    }
    cmn::g_talkSound.setup();
    g_Stage.setupField();
    encountStart_ = 0;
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
    data_020d3d40.unkfunc_dqv_02134cd8();
    exitSound_ = 0;
    if (data_020d4718.unk_04 == 2 || data_020d4718.unk_04 == 3) {
        unkfunc_dqv_02034674();
    }
}

THUMB void FieldSystem::terminate()
{
    DqvUnk020a2960::getSingleton()->unload();
    unkfunc_dqv_02045638()->unkfunc_dqv_02045c4c();
    DqvFieldUnk02135124::getSingleton()->terminate();
    DqvFieldUnk02134da0::getSingleton()->terminate();
    if (!data_0209d6cc.isNextPart(5)) {
        if (!data_0209d6cc.isNextPart(7) && !data_0209d6cc.isNextPart(8) && !data_0209d6cc.isNextPart(9) && !data_0209d6cc.isNextPart(10)) {
            data_020d43ac.clear();
            data_020d42ac.clear();
        }
        data_020d4678.unk_44 = 0;
        if (exitSound_ == 1) {
            Sound::sePlayDirect(0x131);
        }
        if (data_0209d6cc.isNextPart(4) == true) {
            int exitIndex = StageLink::getTownExitIndex();
            data_020d4478.unkfunc_dqv_02032424(exitIndex);
        }
        status::StageStatus::setToramana(0);
        unkfunc_dqv_02034924();
    } else {
        data_020d4678.unk_44 = 1;
        unkfunc_dqv_ov005_02130e54()->resetLockByEventEncount();
    }
    cmn::GameManager::getSingleton()->terminate();
    DqvPartManager::getSingleton()->terminate();
    SpriteCharacter::unkfunc_0204b744();
    render_.cleanupRender();
    data_020d4678.unk_7c = 1;
    status::Status::setFlagShopExec();
    data_020d3d40.unkfunc_dqv_02134d14();
    data_0209d6cc.partChangeFlag_ = 0;
}

THUMB void FieldSystem::execute()
{
    DqvPartManager::getSingleton()->execute();
    if (data_0209d6cc.getRanarutaFlag()) {
        cmn::NonBattleActionManager::getSingleton()->execute();
    }
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    if (!cameraLock_) {
        setLookAtPos(pos);
    }
    cmn::GameManager::getSingleton()->execute();
    DqvFieldUnk02134da0::getSingleton()->execute();
    DqvFieldUnk02135124::getSingleton()->execute();
    unkfunc_dqv_02045638()->unkfunc_dqv_02045c64();
}

THUMB void FieldSystem::draw()
{
    DqvPartManager::getSingleton()->draw();
    DqvUnk020a2960::getSingleton()->draw();
    if (data_020c33b4.isEffectDrawing()) {
        return;
    }
    render_.drawAll();
    DqvFieldUnk02134da0::getSingleton()->draw();
    DqvFieldUnk02135124::getSingleton()->draw();
    unkfunc_dqv_02045638()->unkfunc_dqv_02045ce0();
}

THUMB void FieldSystem::setLookAtPos(dss::Fix32Vector3 pos)
{
    pos.vx -= dss::Fix32(128L);
    pos.vy -= dss::Fix32(96L);
    fld::FieldStage::getSingleton()->setPosition(pos);
}

THUMB int unkfunc_dqv_ov005_02130d3c()
{
    switch (g_cmnPartyInfo.unk_a0) {
    case 0x10:
        return 0x11;
    case 0x11:
        return 0x12;
    }
    if (g_cmnPartyInfo.rideOnType_ == cmn::RIDE_ON_SHIP_IKADA) {
        return 9;
    }
    switch (data_0209d6cc.getFieldType()) {
    case 0:
        return 7;
    case 1:
    case 2:
        return 0x1b;
    case 3:
        return 0x18;
    default:
        return 7;
    }
}
