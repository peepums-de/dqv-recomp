// Dragon Quest V: not in DQIV (main 0x02042098-0x020420E4). A town's
// specialty changes (the town's script commands, ov019's request menu): the
// museum's list follows, and the town shows its mark again.
#include "main/global/DqvSaveTargets.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "ov000/town/DqvTownUnk021296d0.hpp"

THUMB void DqvUnk020f2490::Entry::unkfunc_dqv_02042098(unsigned short item)
{
    unsigned short old = unk_04;
    unk_04 = item;
    data_020f0ed8.unkfunc_dqv_020426e4();
    if (data_0209d6cc.mapNo_ != 0x3E7 && unk_00 == data_0209d6cc.mapNo_) {
        if (old) {
            DqvTownUnk021296d0::getSingleton()->hideMark(unk_02);
        }
        if (item) {
            DqvTownUnk021296d0::getSingleton()->showMark(unk_02, item);
        }
    }
}
