// Dragon Quest V: not in DQIV. TownPlayerAction's action 16: a travel door
// (include/ov000/town/TownPlayerAction.hpp). ScreenEffectManager's effect 3 runs,
// then the party leaves by the exit, or (reverse_) the map is set up again.
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/StageLink.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/part/DqvPartManager.hpp"

THUMB int DqvTownAction16::setup()
{
    unk_04 = 0;
    reverse_ = 0;
    exitIndex_ = 0;
    return -1;
}

THUMB void DqvTownAction16::execute()
{
    update();
}

THUMB int DqvTownAction16::update()
{
    if (isEnd() == 1) {
        if (reverse_ == 0) {
            int mapNo = StageLink::getName(data_0209d6cc.mapNo_, exitIndex_);
            TownPlayerManager::getSingleton()->resetMapLink(RESET_EXIT_LOCK_TABI);
            if ((exitIndex_ & 0xfff) >= 300) {
                data_020a10f8.unkfunc_dqv_020140d8(exitIndex_);
            } else {
                data_020a10f8.setExtraExitTown(mapNo, exitIndex_);
            }
            g_cmnPartyInfo.unkfunc_dqv_020154f4(0xc);
        } else {
            TownPlayerManager::getSingleton()->player_.actionType_ = ACTION_TYPE_WALK;
            TownPlayerManager::getSingleton()->resetMapLink(RESET_EXIT_LOCK_TABI);
            TownPlayerManager::getSingleton()->partyDraw_.requestCharacterReload();
            TownCharacterManager::getSingleton()->requestCharacterReload();
            CharacterShadow::reload();
            TownStageManager::getSingleton()->stage_.execAnime();
            DqvPartManager::getSingleton()->setExecEnable(8, 1);
            DqvPartManager::getSingleton()->setDrawEnable(2, 1);
            DqvPartManager::getSingleton()->setDrawEnable(3, 1);
            DqvPartManager::getSingleton()->setDrawEnable(4, 1);
            DqvPartManager::getSingleton()->setDrawEnable(5, 1);
            DqvPartManager::getSingleton()->setDrawEnable(6, 1);
            DqvPartManager::getSingleton()->setDrawEnable(7, 1);
            DqvPartManager::getSingleton()->setDrawEnable(8, 1);
            DqvPartManager::getSingleton()->setDrawEnable(9, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xd, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xa, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xb, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xe, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xf, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0xc, 1);
            DqvPartManager::getSingleton()->setDrawEnable(0x11, 1);
            DqvTownUnk02152b9c::getSingleton()->loadStage();
        }
        TownPlayerManager::getSingleton()->setRemote(0);
    }
    position_.vy += TownPlayerAction::collR;
    TownActionCalculate::townStageColl(position_, position_, TownPlayerAction::collR, TownPlayerAction::surfaceR, TownPlayerAction::townCharaPreR);
    position_.vy -= TownPlayerAction::collR;
    TownPlayerManager::getSingleton()->flagMapLink_ = 1;
    return -1;
}

THUMB void DqvTownAction16::unkfunc_dqv_0212fcb4(int exitIndex, int flag)
{
    data_020c33b4.startEffect(3);
    reverse_ = flag;
    if (flag == 1) {
        data_020c33b4.effect3_.setReverse(1);
    }
    TownPlayerManager::getSingleton()->setRemote(1);
    TownPlayerManager::getSingleton()->lockMapLink(EXIT_LOCK_TABI);
    unk_04 = 0;
    exitIndex_ = exitIndex;
}

THUMB int DqvTownAction16::isEnd()
{
    return data_020c33b4.isEnd();
}
