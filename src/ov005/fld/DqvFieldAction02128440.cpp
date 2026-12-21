// Dragon Quest V: not in DQIV. A world map player action (Thumb, ov005; at
// FieldPlayer + 0x114): ScreenEffectManager's travel door effect (3), forwards
// or backwards. Forwards it ends in a map change (data_020a10f8, 0x157,
// 0x7012C); backwards the field's textures and sprites are loaded again and
// the stage, the player and the upper screen's maps drawn again.
#pragma ipa file
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB int DqvFieldAction02128440::setup()
{
    unk_10 = 0;
    reverse_ = 0;
    next_ = 0;
    return -1;
}

THUMB void DqvFieldAction02128440::execute()
{
    update();
}

THUMB int DqvFieldAction02128440::update()
{
    if (isEnd() == 1) {
        if (reverse_ == 0) {
            data_020a10f8.setExtraExitTown(0x157, 0x7012c);
            g_cmnPartyInfo.unkfunc_dqv_020154f4(0xc);
        } else {
            fld::FieldStage::getSingleton()->fieldData.unkfunc_dqv_0212e7ac();
            unkfunc_dqv_ov005_02130e54()->partyDraw_.reloadSprites();
            FieldSystem::getSingleton()->part10_.imageMap_.load();
            DqvPartManager::getSingleton()->setDrawEnable(6, 1);
            DqvPartManager::getSingleton()->setDrawEnable(7, 1);
            DqvPartManager::getSingleton()->setDrawEnable(10, 1);
            DqvPartManager::getSingleton()->setDrawEnable(1, 1);
        }
        reverse_ = 0;
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        return 0;
    }
    return -1;
}

THUMB void DqvFieldAction02128440::start(int next, int reverse)
{
    reverse_ = reverse;
    data_020c33b4.startEffect(3);
    if (reverse == 1) {
        data_020c33b4.effect3_.setReverse(1);
    }
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    unk_10 = 0;
    next_ = next;
}

THUMB int DqvFieldAction02128440::isEnd()
{
    return data_020c33b4.isEnd();
}

THUMB int DqvFieldAction02128440::unkvirt_14()
{
    return 0;
}
