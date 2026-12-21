// Dragon Quest V: the last task of an action at a target (DqvActionTaskList's 7th):
// arms the Megante ring (one party member's at most) and the Megazaru ring
// (item 0xB8) for BattleRound to run them.
#include "ov003/btl/BattleActor2.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

status::UseActionParam* btl::DqvActionTask0213c7c0::s_useActionParam;

THUMB void btl::DqvActionTask0213c7c0::start()
{
    if (s_useActionParam->actorCharacterStatus_ == 0) {
        return;
    }

    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int found = 0;
    if (g_monster.getAliveCount() != 0) {
        for (int i = 0; i < count; i++) {
            if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.unkfunc_dqv_02010318()) {
                if (found) {
                    status::g_Party.getPlayerStatus(i)->haveStatusInfo_.unkfunc_dqv_020102ec(false);
                }
                status::HaveStatusInfo::setGlbMeganteRing(true);
                found = 1;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.isItem(0xb8) &&
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.unkfunc_dqv_02010260()) {
            status::HaveStatusInfo::unkfunc_dqv_02010360(true);
        }
    }
}

THUMB void btl::DqvActionTask0213c7c0::end()
{
}

THUMB void btl::DqvActionTask0213c7c0::update()
{
}
