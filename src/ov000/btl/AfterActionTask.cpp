// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/AfterActionTask.cpp, changed to DQV's
// DQV: a DqvTask (start/end/update/isEnd) with the action in a static; actions 0x1D2,
// 0x103 and 0x1DE skip the countdown; a status wearing off clears the release flag;
// Astoron (0x12) ending reloads the monster's palette animation; the status macro is
// set again before the message.
#include "ov003/btl/AfterActionTask.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/btl/BattleActorMacro.hpp"
#include "ov003/btl/BattleMessage.hpp"
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseActionMacro.hpp"

status::UseActionParam* btl::AfterActionTask::s_useActionParam;

THUMB bool btl::AfterActionTask::isStatusChangeEnable()
{
    return true;
}

THUMB void btl::AfterActionTask::start()
{
    int actionIndex = s_useActionParam->actionIndex_;
    if (actionIndex == 0x1d2 || actionIndex == 0x103 || actionIndex == 0x1de) {
        return;
    }
    if (!isStatusChangeEnable()) {
        return;
    }

    status::StatusChange* statusChange = &s_useActionParam->actorCharacterStatus_->haveStatusInfo_.statusChange_;
    statusChange->print();
    statusChange->execEndOfTurn();
    if (s_useActionParam->actorCharacterStatus_ != 0) {
        s_useActionParam->actorCharacterStatus_->haveStatusInfo_.setStatusChangeRelease(false);
    }

    message_ = isMessageStatusChangeRelease();
}

THUMB void btl::AfterActionTask::end()
{
}

THUMB void btl::AfterActionTask::update()
{
}

// 2026-10-30: all orders of its three declarations tried: no change (125).
// DQV's frame (result sp+8, actor sp+0, release sp+4) comes from this declaration
// order; the actor's status change through one reference for its two calls: as two
// member paths the offset was hoisted above the actor's load (docs/DECOMP.md)
THUMB int btl::AfterActionTask::isMessageStatusChangeRelease()
{
    int result = 0;
    int releaseStatus;
    status::CharacterStatus* actor;

    actor = s_useActionParam->actorCharacterStatus_;
    status::StatusChange& change = actor->haveStatusInfo_.statusChange_;
    releaseStatus = change.isRelease();
    int death = s_useActionParam->actorCharacterStatus_->haveStatusInfo_.isDeath();
    int battleCount = g_monster.getBattleCount();

    if (releaseStatus != 0 && death == 0 && battleCount != 0) {
        btl::BattleActorMacro::setMacroActor(s_useActionParam->actorCharacterStatus_, 0);
        status::UseActionMacro::setStatusChangeMacro(s_useActionParam->actorCharacterStatus_);

        if (releaseStatus == status::StatusChange::StatusDragoram) {
            btl::BattleActorMacro::setMacroTarget(s_useActionParam->actorCharacterStatus_, 0, 0);
            s_useActionParam->actorCharacterStatus_->haveBattleStatus_.changeMonsterReverse();
        }

        if (releaseStatus == status::StatusChange::StatusMosyasu) {
            s_useActionParam->actorCharacterStatus_->setMosyasRelease();
            btl::BattleActorMacro::setMacroTarget(s_useActionParam->actorCharacterStatus_, 0, 0);
            btl::BattleActorAnimation::setMosyasReverse(s_useActionParam->actorCharacterStatus_);
        }

        if (releaseStatus == status::StatusChange::StatusTimeStop) {
            status::g_Party.setBattleMode();
            int count = status::g_Party.getCount();
            for (int i = 0; i < count; i++) {
                status::PlayerStatus* chara = status::g_Party.getPlayerStatus(i);
                status::StatusChange* statusChange = &chara->haveStatusInfo_.statusChange_;
                if (statusChange->isEnable(status::StatusChange::StatusTimeStop)) {
                    statusChange->release(status::StatusChange::StatusTimeStop);
                }
            }

            int monsterCount = g_monster.getCount();
            for (int j = 0; j < monsterCount; j++) {
                status::MonsterStatus* monster = g_monster.getMonsterStatus(j);
                status::StatusChange* statusChange = &monster->haveStatusInfo_.statusChange_;
                if (statusChange->isEnable(status::StatusChange::StatusTimeStop)) {
                    statusChange->release(status::StatusChange::StatusTimeStop);
                }
            }
        }

        if (releaseStatus == status::StatusChange::StatusAstoron) {
            int ctrlId = actor->haveStatusInfo_.drawCtrlId_;
            btl::BattleMonsterDraw2::getSingleton()->monsters_[ctrlId].loadPaletteAnim(0);
        }

        status::UseActionMacro::setStatusChangeMacro(s_useActionParam->actorCharacterStatus_);
        int message = change.getReleaseMessage();
        btl::BattleMessage::setMessage(message, 0, 0, 0);
        if (message != 0) {
            result = 1;
        }
    }

    return result;
}

THUMB int btl::AfterActionTask::isEnd()
{
    if (message_ == 0) {
        return 1;
    }
    if (BattleAutoFeed::isEndMessage()) {
        message_ = isMessageStatusChangeRelease();
        if (message_ == 0) {
            return 1;
        }
    }
    return 0;
}
