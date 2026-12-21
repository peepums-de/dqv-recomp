// Dragon Quest V: not in DQIV (name not known). The booby traps
// (include/ov000/town/DqvTownUnk02152b9c.hpp): a floor polygon of BoobyTrapData drops
// rocks; the party flashes as they pass, and a wipeout ends at the church with half
// the gold. Its helpers are in DqvTownUnk0212dc04.cpp.
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/PartyStatus.hpp"

THUMB DqvTownUnk0212d9d8::DqvTownUnk0212d9d8()
{
    enable_ = 0;
}

THUMB DqvTownUnk0212d9d8::~DqvTownUnk0212d9d8()
{
}

THUMB void DqvTownUnk0212d9d8::terminate()
{
    enable_ = 0;
}

THUMB int DqvTownUnk0212d9d8::unkfunc_dqv_0212d9ec()
{
    if (state_ == 2 && surface_ != TownStageManager::getSingleton()->coll_.unk_dqv_15c) {
        state_ = 0;
    }
    if (state_ == 0) {
        int index = getTrapIndex();
        if (index >= 0) {
            state_ = 1;
            TownPlayerManager::getSingleton()->setRemote(1);
            setTrap(index);
            surface_ = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
            if (flashFrame_ != 0) {
                damageParty();
            }
            counter_ = 0;
            return 1;
        }
    }
    return 0;
}

THUMB void DqvTownUnk0212d9d8::execute()
{
    if (!enable_) {
        return;
    }
    switch (state_) {
    case 1:
        counter_++;
        if (flashFrame_ != 0) {
            if (flashFrame_ == counter_) {
                for (int i = 0; i < TownPlayerManager::getSingleton()->getPartyCount(); i++) {
                    int color = TownPlayerManager::getSingleton()->getDamageColor(2);
                    TownPlayerManager::getSingleton()->partyDraw_.partyCharacter_[i].setColor(color);
                }
            }
            if (flashFrame_ + 4 == counter_) {
                for (int i = 0; i < TownPlayerManager::getSingleton()->getPartyCount(); i++) {
                    int color = TownPlayerManager::getSingleton()->getDamageColor(3);
                    TownPlayerManager::getSingleton()->partyDraw_.partyCharacter_[i].setColor(color);
                }
            }
        }
        if (TownRiseupManager::getSingleton()->isFinish(riseupId_)) {
            for (int i = 0; i < TownPlayerManager::getSingleton()->getPartyCount(); i++) {
                int color = TownPlayerManager::getSingleton()->getDamageColor(3);
                TownPlayerManager::getSingleton()->partyDraw_.partyCharacter_[i].setColor(color);
            }
            if (isPartyDead()) {
                state_ = 3;
                return;
            }
            state_ = 2;
            TownPlayerManager::getSingleton()->setRemote(0);
        }
        break;
    case 2:
        break;
    case 3:
        if (status::g_Party.getCount() == 1) {
            TownWindowSystem::getSingleton()->openMessage(0xc3c7a, 1);
        } else {
            TownWindowSystem::getSingleton()->openMessage(0xc3c7d, 1);
        }
        state_ = 4;
        break;
    case 4:
        if (!TownWindowSystem::getSingleton()->isOpen()) {
            data_020d432c.set(0x140);
            data_020d4478.unkfunc_dqv_02032078();
            status::g_Party.setGold(status::g_Party.gold_ / 2);
            state_ = 2;
        }
        break;
    }
}
