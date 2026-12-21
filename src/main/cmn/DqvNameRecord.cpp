// Dragon Quest V: a 0xCC-byte record holding three strings (a manager at 0x020422E0 keeps
// 0x18 of them and one more); DQV's, not in DQIV
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvMuseum.hpp"

THUMB DqvNameRecord::DqvNameRecord()
{
}

THUMB DqvNameRecord::~DqvNameRecord()
{
}

THUMB void DqvNameRecord::clear()
{
    enable_ = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0c = 0;
    unk_0d = 0;
    for (int i = 0; i < 0x1c; i++) {
        name_[i] = 0;
    }
    for (int i = 0; i < 0x1a; i++) {
        heroName_[i] = 0;
    }
    for (int i = 0; i < 0x88; i++) {
        comment_[i] = 0;
    }
}

THUMB void DqvNameRecord::setName(const char* str)
{
    for (int i = 0; i < 0x1c; i++) {
        name_[i] = 0;
    }
    dss::strcpy_s((char*)name_, 0x1c, str);
}

THUMB void DqvNameRecord::setTitle(const char* str)
{
    for (int i = 0; i < 0x1a; i++) {
        heroName_[i] = 0;
    }
    dss::strcpy_s((char*)heroName_, 0x1a, str);
}

THUMB void DqvNameRecord::setText(const char* str)
{
    for (int i = 0; i < 0x88; i++) {
        comment_[i] = 0;
    }
    dss::strcpy_s((char*)comment_, 0x88, str);
}
