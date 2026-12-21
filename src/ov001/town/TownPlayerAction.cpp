// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownPlayerAction.cpp, changed to DQV's
// DQV keeps the actions as members (DQIV: singletons) and has 21 of them,
// starts the fall when CommonPartyInfo's unk_a0 is 11 (DQIV: g_Stage's Rura
// flag 3), drops the extra town positions and the abort position check,
// and splits DQIV's execute in two: execute runs the action, update asks it
// for the next one (TownPlayerManager calls them at different times).
// DQIV's checkAbortPos stays (removed by DQV's linker: dropped.txt).
#pragma ipa file
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"

const dss::Fix32 TownPlayerAction::collR(0x59a);
const dss::Fix32 TownPlayerAction::collRR = collR * collR;
const dss::Fix32 TownPlayerAction::coll2RR = collR * collR * 4;
const dss::Fix32 TownPlayerAction::walkSpeed(0x19a);
const dss::Fix32 TownPlayerAction::surfaceR(0x666);
const dss::Fix32 TownPlayerAction::rageSurfaceR(0x1800);
const dss::Fix32 TownPlayerAction::objectR(0x59a);
const dss::Fix32 TownPlayerAction::fixR(0x571);
const dss::Fix32 TownPlayerAction::ropeSpeed(0x19a);
const dss::Fix32 TownPlayerAction::fallH(0x1000);
const dss::Fix32 TownPlayerAction::bumpH(0x800);
const dss::Fix32 TownPlayerAction::kaidanR(0x99a);
const dss::Fix32 TownPlayerAction::shipR(0x159a);
const dss::Fix32 TownPlayerAction::shipCollR(0x1400);
const dss::Fix32 TownPlayerAction::getDownL(0x785);
const dss::Fix32 TownPlayerAction::shipSpeed(0x171);
const dss::Fix32 TownPlayerAction::ikadaR(0x948);
const dss::Fix32 TownPlayerAction::getOnOffSpeed(0x11f);
const dss::Fix32 TownPlayerAction::shipCtrLen(0x1ccd);
const dss::Fix32 TownPlayerAction::walkCtrLen(0x199a);
const dss::Fix32 TownPlayerAction::ruraSpeed(0x333);
const dss::Fix32 TownPlayerAction::talkR(0x1000);
const dss::Fix32 TownPlayerAction::talkRR(0x1000);
const dss::Fix32 TownPlayerAction::townCharaR(0x666);
const dss::Fix32 TownPlayerAction::townCharaPreR(0x800);
const dss::Fix32 TownPlayerAction::changePreR(0x948);

THUMB TownPlayerAction::TownPlayerAction()
{
}

THUMB TownPlayerAction::~TownPlayerAction()
{
}

THUMB void TownPlayerAction::setup()
{
    allShadowReset_ = 1;
    for (int i = 0; i < 21; i++) {
        action_[i] = NULL;
    }
    action_[ACTION_TYPE_WALK] = &walkAction_;
    action_[ACTION_TYPE_KAIDAN] = &kaidanAction_;
    action_[ACTION_TYPE_FALL] = &fallAction_;
    action_[ACTION_TYPE_SUBE] = &subeAction_;
    action_[ACTION_TYPE_ROPE] = &ropeAction_;
    action_[ACTION_TYPE_SHIP] = &shipAction_;
    action_[ACTION_TYPE_IKADA] = &ikadaAction_;
    action_[ACTION_TYPE_DOOR] = &doorAction_;
    action_[ACTION_TYPE_RURA] = &ruraAction_;
    action_[ACTION_TYPE_RURA_FAILED] = &ruraFailedAction_;
    action_[ACTION_TYPE_DQV_18] = &action18_;
    action_[ACTION_TYPE_HENGE] = &action14_;
    action_[ACTION_TYPE_SORATOBU] = &action13_;
    action_[ACTION_TYPE_DQV_16] = &action16_;
    action_[ACTION_TYPE_BALLON_HORN] = &action15_;
    action_[ACTION_TYPE_DQV_19] = &action19_;
    action_[ACTION_TYPE_DQV_20] = &action20_;
    actionType_ = ACTION_TYPE_WALK;
    if (data_020d4678.idoLinkOut_ == 1 && data_020d4678.idoLinkIn_ == 1) {
        g_cmnPartyInfo.position_ = data_020d4678.idoLinkPos_;
        g_cmnPartyInfo.setDirIdx(data_020d4678.idoLinkDirIdx_);
        data_020d4678.idoLinkOut_ = 0;
        data_020d4678.idoLinkIn_ = 0;
    }
    int ret = action_[ACTION_TYPE_FALL]->setup();
    if (ret != -1) {
        actionType_ = (TOWN_PLAYER_ACTION_TYPE)ret;
    }
    ret = action_[ACTION_TYPE_ROPE]->setup();
    if (ret != -1) {
        actionType_ = (TOWN_PLAYER_ACTION_TYPE)ret;
    }
    if (g_cmnPartyInfo.unk_a0 == 11) {
        dss::Fix32Vector3 position;
        if (data_0209d6cc.mapNo_ == 0x4b) {
            position.vx.value = -0x3000;
            position.vy.value = 0x2800;
            position.vz.value = 0x7000;
        } else {
            position.vx.value = 0;
            position.vy.value = dss::Fix32Vector3(g_cmnPartyInfo.startPos_).vy.value;
            position.vz.value = 0x7000;
        }
        TownCamera::getSingleton()->camera_.m_camera0.setTarget(position);
        position.vy.value = 0x5000;
        g_cmnPartyInfo.startPos_ = position;
        g_cmnPartyInfo.setDirIdx(0);
        TownCamera::getSingleton()->setCameraLock(true);
        TownPlayerManager::getSingleton()->setRemote(1);
        fallAction_.setCollFall();
        fallAction_.count_ = 3;
        fallAction_.sePlay_ = 0;
        g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
        actionType_ = ACTION_TYPE_FALL;
    }
    if (data_020d4678.unk_44 == 0) {
        g_cmnPartyInfo.setStartPosition();
        TownDamageFloor::getSingleton()->setup();
    }
    for (int i = 0; i < 21; i++) {
        if (i != ACTION_TYPE_FALL && i != ACTION_TYPE_ROPE && action_[i] != NULL) {
            int ret = action_[i]->setup();
            if (ret != -1) {
                actionType_ = (TOWN_PLAYER_ACTION_TYPE)ret;
            }
        }
    }
    switch (actionType_) {
    case ACTION_TYPE_SHIP:
        TownPlayerManager::getSingleton()->unkVirtual_28();
        TownSystem::getSingleton()->part1_.start_.active_ = 0;
        break;
    case ACTION_TYPE_IKADA:
        TownPlayerManager::getSingleton()->unkVirtual_24();
        break;
    case ACTION_TYPE_DQV_19:
        TownSystem::getSingleton()->part1_.start_.active_ = 0;
        TownPlayerManager::getSingleton()->unkVirtual_24();
        break;
    default:
        if (data_020d4678.unk_44 == 0 && g_cmnPartyInfo.unk_dqv_9c == 0 && data_020d473c == 0) {
            TownPlayerManager::getSingleton()->setStartEraseParty();
        }
        break;
    }
    if (data_020d4678.ruraFlag_ != 0) {
        fallAction_.sePlay_ = 0;
    }
    data_020d4478.unkfunc_dqv_02032440(0);
    unk_10 = actionType_;
}

THUMB void TownPlayerAction::cleanup()
{
    for (int i = 0; i < 21; i++) {
        if (action_[i] != NULL) {
            action_[i]->unkVirtual_0c();
        }
    }
}

// not in DQV: never used, its linker removed it (its table still steers the
// order of the constants above)
THUMB void TownPlayerAction::checkAbortPos()
{
    static dss::Fix32Vector3 vec[4] = {
        dss::Fix32Vector3(0.4f, 0.0f, 0.0f),
        dss::Fix32Vector3(0.0f, 0.0f, 0.4f),
        dss::Fix32Vector3(-0.4f, 0.0f, 0.0f),
        dss::Fix32Vector3(0.0f, 0.0f, -0.4f),
    };
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    if (TownCharacterManager::getSingleton()->checkAbortPlayerPos(pos) == true) {
        return;
    }
    dss::Fix32Vector3 target = pos;
    for (int i = 0; i < 4; i++) {
        target = pos + vec[i];
        dss::Fix32 retLen(0x2000);
        dss::Fix32 height;
        if (TownCharacterManager::getSingleton()->checkAbortPlayerPos(target) == true) {
            dss::Fix32Vector3 ret = TownStageManager::getSingleton()->compute(pos, target, collR, collR, collR, height);
            if (ret.vx == target.vx && ret.vz == target.vz) {
                ret.vy += height;
                TownPlayerManager::getSingleton()->setPosition(ret);
                return;
            }
        }
    }
}

THUMB void TownPlayerAction::execute()
{
    action_[actionType_]->execute();
}

THUMB void TownPlayerAction::update()
{
    unk_10 = actionType_;
    int type = action_[actionType_]->update();
    if (type != -1) {
        actionType_ = (TOWN_PLAYER_ACTION_TYPE)type;
    }
}

THUMB void TownPlayerAction::unkfunc_0213c9b0()
{
}

THUMB void TownPlayerAction::unkfunc_0213c9b4()
{
}
