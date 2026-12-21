// Dragon Quest V: not in DQIV. A town trigger (part 1's list, TownSystem's
// unk_1b0): after a wipe-out on a map whose carriage record allows it (flag
// bit 2), with the hero down and nobody else able to walk, the hero is
// revived where the party stands with a message (one member or more in the
// carriage) and the screen fades back in; start stops the other parts.
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

THUMB int DqvTownTrigger02129270::check()
{
    if (data_020d4678.unk_7c == 1) {
        data_020d4678.unk_7c = 0;
        data_020d46f8[0] = 0;
        status::g_Party.setPlayerMode();
        if (data_020d4718.unk_04 <= 1) {
            return 0;
        }
        if (status::g_Party.getSortIndex(1) == -1) {
            return 0;
        }
        if (status::g_Party.getPlayerStatusForPlayerIndex(1)->haveStatusInfo_.getHp() > 0) {
            return 0;
        }
        int outCount = status::g_Party.getCarriageOutCount();
        int walking = 0;
        int found = 0;
        int revive = 1;
        PlayerCarriageData::load();
        unsigned int num = PlayerCarriageData::s_table.count_;
        unsigned int n = 0;
        PlayerCarriageRecord* record = NULL;
        int mapNo = data_0209d6cc.mapNo_;
        for (; n < num; n++) {
            record = PlayerCarriageData::get(n);
            if (mapNo == record->mapNo_) {
                found = 1;
                break;
            }
        }
        if (found == 0 || !record->isRevival()) {
            revive = 0;
        }
        if (revive == 1) {
            for (int i = 0; i < outCount; i++) {
                if (i == status::g_Party.getSortIndex(1)) {
                    continue;
                }
                status::HaveStatus* status = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_;
                int type = status->type_;
                if (type == 3 || type == 4 || type == 5) {
                    continue;
                }
                if (status->getHp() == 0) {
                    continue;
                }
                walking = 1;
                break;
            }
            if (!record->isAlways() && walking == 1) {
                revive = 0;
            }
        }
        PlayerCarriageData::unload();
        if (revive == 0) {
            return 0;
        }
        status::g_Party.setAllPlayerMode();
        int hero = status::g_Party.getSortIndex(1);
        status::g_Party.getPlayerStatus(hero)->haveStatusInfo_.getHp();
        status::g_Party.setPlayerMode();
        data_020d46f8[0] = 1;
        TownWindowSystem::getSingleton()->openCommonMessage();
        if (outCount == 2) {
            TownWindowSystem::getSingleton()->addCommonMessage(0xc42a1);
        } else {
            TownWindowSystem::getSingleton()->addCommonMessage(0xc42a3);
        }
        status::g_Party.getPlayerStatus(hero)->haveStatusInfo_.revival();
        unkfunc_dqv_02034284(0);
        unkfunc_dqv_02034660();
        g_SpriteFade.state_ = GlobalFade::FADE_NONE;
        g_SpriteFade.count_ = 0;
        g_SpriteFade.frames_ = 1;
        g_SpriteFade.sprite_[0].setColor(0, 0, 0);
        g_SpriteFade.sprite_[1].setColor(0, 0, 0);
        g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
        data_020c3d30.unkfunc_dqv_02030944(0x13, 1);
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger02129270::start()
{
    DqvPartManager::getSingleton()->setExecEnable(1, 1);
    DqvPartManager::getSingleton()->setExecEnable(6, 0);
    DqvPartManager::getSingleton()->setExecEnable(4, 0);
    DqvPartManager::getSingleton()->setExecEnable(5, 0);
    DqvPartManager::getSingleton()->setExecEnable(7, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x15, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xc, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x11, 0);
    DqvPartManager::getSingleton()->setExecEnable(8, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xa, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xb, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xe, 0);
    DqvPartManager::getSingleton()->setExecEnable(0xd, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x10, 0);
    DqvPartManager::getSingleton()->setExecEnable(0x13, 0);
    DqvPartManager::getSingleton()->setExecEnable(3, 0);
}

ARM int DqvTownTrigger02129270::isEnd()
{
    return 1;
}
