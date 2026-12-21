// Dragon Quest V: not in DQIV. The town's trigger for waking up in the church after a
// church save was loaded (include/ov000/town/DqvTownTriggers.hpp).
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"


THUMB DqvTownTrigger02129c08::DqvTownTrigger02129c08()
{
    count_ = 30;
}

THUMB DqvTownTrigger02129c08::~DqvTownTrigger02129c08()
{
}

THUMB int DqvTownTrigger02129c08::check()
{
    if (data_020d4678.unk_54 != 0) {
        if (count_ == 30) {
            TownPlayerManager::getSingleton()->setLock(1);
            status::g_Party.setPlayerMode();
            int index = status::g_Party.getSortIndex(1);
            int hp = 999;
            if (index != -1) {
                hp = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.getHp();
            }
            if (index == -1 || hp == 0) {
                SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
            }
            data_020d4678.unk_7c = 0;
        }
        if (count_ <= 0) {
            MapChurchData::load();
            ChurchMessageData::load();
            if (!(char)(MapChurchData::get(data_020d45f8.unk_58)->flags_ & 1)) {
                if ((char)(ChurchMessageData::get(0x2a)->flags_ & 1)) {
                    ui_MsgSndSet(0x32);
                }
                TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(ChurchMessageData::get(0x2a)->priest_, 1);
                TownWindowSystem::getSingleton()->addCommonMessage(ChurchMessageData::get(0x2b)->priest_);
            } else {
                if ((char)(ChurchMessageData::get(0x2a)->flags_ & 1)) {
                    if (data_020d45f8.unk_58 == 0x20) {
                        ui_MsgSndSet(0x31);
                    } else {
                        ui_MsgSndSet(0x32);
                    }
                }
                TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(ChurchMessageData::get(0x2a)->sister_, 1);
                TownWindowSystem::getSingleton()->addCommonMessage(ChurchMessageData::get(0x2b)->sister_);
            }
            TownPlayerManager::getSingleton()->setLock(0);
            data_020d4678.unk_54 = 0;
            count_ = 30;
            ChurchMessageData::unload();
            MapChurchData::unload();
        } else {
            count_--;
        }
        return 1;
    }
    return 0;
}

THUMB int DqvTownTrigger02129c08::isEnd()
{
    return 1;
}

THUMB void DqvTownTrigger02129c08::start()
{
    unkfunc_dqv_02044690();
}
