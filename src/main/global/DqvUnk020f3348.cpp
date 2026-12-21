// Dragon Quest V: not in DQIV (main 0x02043A30-0x02043ADC). data_020f3348,
// the save's list of ten reports from the wireless part (DqvWirelessPart)
// and the items tag mode brings.
#include "main/global/DqvSaveTargets.hpp"

DqvUnk020f3348 data_020f3348;

THUMB void DqvUnk020f3348::unkfunc_dqv_02043a30()
{
    for (int i = 0; i < 10; i++) {
        record_[i].unk_00 = 0;
        record_[i].unk_04 = 0;
    }
    unkfunc_dqv_02043a4c();
}

THUMB void DqvUnk020f3348::unkfunc_dqv_02043a4c()
{
    int items[17] = {
        0xA1, 0xA9, 0xA8, 0, 0, 0xA1, 0xA2, 0xB3, 0xB2,
        0xA9, 0xB7, 0xB9, 0xA5, 0xB6, 0xB8, 0x43, 0x87,
    };
    for (int i = 0; i < 17; i++) {
        entry_[i].unk_00 = items[i];
        entry_[i].unk_04 = 0;
    }
}

THUMB void DqvUnk020f3348::unkfunc_dqv_02043a88(int a, int b)
{
    unk_e0 = a;
    int result = 0;
    int tmp;
    for (int i = 0; i < 10; i++) {
        if (record_[i].unk_00 < a) {
            tmp = a;
            a = record_[i].unk_00;
            record_[i].unk_00 = tmp;
            tmp = b;
            b = record_[i].unk_04;
            record_[i].unk_04 = tmp;
            result = 1;
        }
        if (record_[i].unk_04 == 0) {
            tmp = a;
            a = record_[i].unk_00;
            record_[i].unk_00 = tmp;
            tmp = b;
            b = record_[i].unk_04;
            record_[i].unk_04 = tmp;
            result = 1;
        }
        if (b == 0) {
            break;
        }
    }
    unk_dc = result;
}
