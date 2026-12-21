// Dragon Quest V: DqvUnk020ef2f0 (data_020ef2f0, DQV's own, ARM): what the scripts,
// menus and the town keep between commands (main/global/DqvUnk020ef330.hpp)
#include <globaldefs.h>
#include "main/global/DqvUnk020ef330.hpp"

DqvUnk020ef2f0 data_020ef2f0;

ARM void DqvUnk020ef2f0::clear()
{
    unk_0c = 0x30;
    unk_10 = 0;
    unk_18 = 0;
    unk_14 = 0;
    unk_1c = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_3c = 0;
    unk_40.unk_17 = 0;
    unk_40.unk_16 = 0;
    unk_40.unk_10 = 0;
    unk_40.unk_12 = 0;
    unk_40.unk_14 = 0;
    unk_40.unk_18 = 0;
    unk_40.unk_19 = 0;
    unk_40.unk_1a = 0;
    unk_40.unk_1b = 0;
    unk_40.unk_1c = 0;
    unk_40.unk_1d = 0;
    for (int i = 0; i < 3; i++) {
        unk_20[i] = 0;
        unk_00[i] = 0x30;
    }
    for (int i = 0; i < 8; i++) {
        unk_40.unk_00[i] = 0;
    }
}

ARM void DqvUnk020ef2f0::setActions(short* actions, int count)
{
    for (int i = 0; i < count; i++) {
        unk_40.unk_00[i] = actions[i];
    }
}

ARM int DqvUnk020ef2f0::unkfunc_dqv_0203f170(int action)
{
    for (int i = 0; i < 8; i++) {
        if (action == unk_40.unk_00[i]) {
            unk_40.unk_14 = unk_40.unk_00[i];
            return 1;
        }
    }
    return 0;
}

ARM void DqvUnk020ef2f0::unkfunc_dqv_0203f1a0()
{
    for (int i = 0; i < 8; i++) {
        unk_40.unk_00[i] = 0;
    }
}

ARM DqvUnk020ef2f0::~DqvUnk020ef2f0()
{
}
