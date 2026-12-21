// Dragon Quest V (no DQIV counterpart; the file name is ours): StatusChangeOne's
// records. 0x020164f8 selects a status kind's record from dq5ds_action_type.dat;
// 0x0201652c the messages for a kind and an action from dq5ds_effect_message.dat,
// falling back to the kind's own (action 0), then to any of the kind's, then to
// the first record. The second and third passes read each record once more
// than they use (DQV's code does).
#include "main/status/StatusChangeOne.hpp"

DqvStatusChangeRecords data_020a163c;

THUMB void unkfunc_dqv_020164f8(int status)
{
    data_020a163c.type_ = ActionTypeData::get(status);
}

THUMB int unkfunc_dqv_0201652c(int status, int actionIndex)
{
    unsigned int i;

    for (i = 0; i < EffectMessageData::s_table.count_; i++) {
        if (status == EffectMessageData::get(i)->status && actionIndex == EffectMessageData::get(i)->actionIndex) {
            data_020a163c.message_ = EffectMessageData::get(i);
            return i;
        }
    }
    for (i = 0; i < EffectMessageData::s_table.count_; i++) {
        EffectMessageRecord* record = EffectMessageData::get(i);
        if (status == EffectMessageData::get(i)->status && EffectMessageData::get(i)->actionIndex == 0) {
            data_020a163c.message_ = EffectMessageData::get(i);
            return i;
        }
    }
    for (i = 0; i < EffectMessageData::s_table.count_; i++) {
        EffectMessageRecord* record = EffectMessageData::get(i);
        if (status == EffectMessageData::get(i)->status) {
            data_020a163c.message_ = EffectMessageData::get(i);
            return i;
        }
    }
    data_020a163c.message_ = EffectMessageData::get(0);
    return 0;
}
