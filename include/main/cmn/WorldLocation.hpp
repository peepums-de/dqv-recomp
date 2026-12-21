#pragma once
#include "globaldefs.h"
#include "main/param/Param.hpp"
#include "main/dss/DssUtils.hpp"
#include "GameInfo.hpp"


namespace cmn
{
    // DQV: no instance (DQIV's singleton is gone); the time zones and the world
    // map's colours come from data/leveldata (TimezoneData, ClutCodeData)
    struct WorldLocation
    {
        static void calcWorldPos(fx32* x, fx32* y);
        static dss::Fix32Vector3 calcPaletteRate(int prev, int next, dss::Fix32 ratio);
        static dss::Fix32Vector3 calcPaletteRate(int time);
        static dss::Fix32Vector3 calcYamiPaletteRate();
        static void setCurrentTimeZone();
        static TIME_ZONE getCurrentTimeZone();
        static int unkfunc_dqv_020188b8();      // DQV: the current zone's flags bits 0-1
        static int unkfunc_dqv_0201892c();      // DQV: 0
        static int unkfunc_dqv_02018930();      // DQV: the second zone's end + 1
        static int unkfunc_dqv_02018960();      // DQV: the fourth zone's end + 1
        static int unkfunc_dqv_02018990();      // DQV: the sixth zone's end + 1
        static int unkfunc_dqv_020189c0();      // DQV: the length of the world day (the last time zone's end + 1)
        static int unkfunc_dqv_020189f0(int a);  // DQV: the field type is 0 (the world map); a is not used (FieldStage::draw passes 0)
    };
    
}