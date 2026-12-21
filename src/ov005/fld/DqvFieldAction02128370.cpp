// Dragon Quest V: not in DQIV. The world map's Ranaruta (Thumb, ov005): the field
// menu's trigger for request 4 (data_020ef2f0.unk_18), and the player's move type
// 3, which runs ScreenEffectManager's Ranaruta effect and swaps the time zone
// (night 4 <-> day 2) when it ends.
#pragma ipa file
#include "ov005/fld/FieldAction.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "main/effect/ScreenEffectManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/window/MenuControl.hpp"

THUMB int DqvFieldTrigger02128330::check()
{
    if (data_020ef2f0.unk_18 == 4) {
        data_020ef2f0.unk_18 = 0;
        window::g_MenuControl.unkfunc_dqv_02018f60();
        return 1;
    }
    return 0;
}

THUMB void DqvFieldTrigger02128330::start()
{
    unkfunc_dqv_02044408();
}

THUMB int DqvFieldTrigger02128330::isEnd()
{
    if (window::g_MenuControl.state_ == 7) {
        return 1;
    }
    return 0;
}

THUMB int DqvFieldAction02128370::setup()
{
    unk_14 = 0;
    unk_18 = 0;
    return -1;
}

THUMB void DqvFieldAction02128370::execute()
{
    update();
}

THUMB int DqvFieldAction02128370::update()
{
    if (isEnd() == 1) {
        unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(0);
        data_020a10f8.setRanaLink();
        if (data_020d4478.getTimeZone() == 4) {
            data_020d4478.unkfunc_dqv_02031ed8(2);
        } else {
            data_020d4478.unkfunc_dqv_02031ed8(4);
        }
        return next_;
    }
    return -1;
}

THUMB void DqvFieldAction02128370::start(int next)
{
    unkfunc_dqv_ov005_02130e54()->setRanarutaEffect(1);
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(3);
    data_020c33b4.startEffect(5);
    if (data_020d4478.getTimeZone() == 4) {
        data_020c33b4.effect5_.isNight_ = 1;
    } else {
        data_020c33b4.effect5_.isNight_ = 0;
    }
    next_ = next;
    unk_14 = 0;
    unk_18 = 1;
}

THUMB int DqvFieldAction02128370::isEnd()
{
    return data_020c33b4.isEnd();
}
