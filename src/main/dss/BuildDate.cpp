// Dragon Quest V: from DQIV-DECOMP's src/main/dss/BuildDate.cpp, changed to DQV's
// (Thumb; only the constructor is left)
#pragma ipa file
#include "main/dss/BuildDate.hpp"
#include <string.h>

// The original used __DATE__ / __TIME__ (build of Oct 24 2008, 21:40:29).
THUMB BuildDate::BuildDate()
{
    date_ = "Oct 24 2008";
    strcpy(time_, "21:40:29");
    strcpy(dateString_, "Oct 24 2008");
}
