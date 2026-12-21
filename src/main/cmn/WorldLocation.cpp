// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/WorldLocation.cpp, changed to DQV's
#include "main/cmn/WorldLocation.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "ov001/fld/FieldStage.hpp"

THUMB void cmn::WorldLocation::calcWorldPos(fx32* x, fx32* y)
{
    fx32 width = fld::FieldStage::getSingleton()->getFieldData()->getMapWidth() << 16;
    fx32 height = fld::FieldStage::getSingleton()->getFieldData()->getMapHeight() << 16;

    fx32 vx = *x;
    if (vx < 0) {
        *x = vx + width;
    } else if (vx >= width) {
        *x = vx - width;
    }

    fx32 vy = *y;
    if (vy < 0) {
        *y = vy + height;
    } else if (vy >= height) {
        *y = vy - height;
    }
}

THUMB dss::Fix32Vector3 cmn::WorldLocation::calcPaletteRate(int prev, int next, dss::Fix32 ratio)
{
    dss::Fix32Vector3 c0;
    dss::Fix32Vector3 c1;
    dss::Fix32Vector3 ret;
    dss::Fix32 one;
    one.value = 0x1000;

    ClutCodeRecord* e0 = ClutCodeData::get(prev);
    c0.vx.value = e0->rPoint;
    c0.vy.value = e0->gPoint;
    c0.vz.value = e0->bPoint;

    ClutCodeRecord* e1 = ClutCodeData::get(next);
    c1.vx.value = e1->rPoint;
    c1.vy.value = e1->gPoint;
    c1.vz.value = e1->bPoint;

    ret = c0 * (one - ratio) + c1 * ratio;
    return ret;
}

THUMB dss::Fix32Vector3 cmn::WorldLocation::calcPaletteRate(int time)
{
    int next;
    int prev;
    dss::Fix32 rate;

    for (unsigned int i = 0; i < TimezoneData::s_table.count_; i++) {
        if (time <= TimezoneData::get(i)->end) {
            int start = 0;
            if (i != 0) {
                start = TimezoneData::get(i - 1)->end;
            }
            rate.value = (time - start) * 0x1000 / 60;
            prev = TimezoneData::get(i)->getPrevColor();
            next = TimezoneData::get(i)->getNextColor();
            break;
        }
    }

    return calcPaletteRate(prev, next, rate);
}

THUMB dss::Fix32Vector3 cmn::WorldLocation::calcYamiPaletteRate()
{
    return calcPaletteRate(1, 0xF, dss::Fix32(0x1000));
}

THUMB void cmn::WorldLocation::setCurrentTimeZone()
{
    int time = data_020d4478.getWorldTime();

    for (unsigned int i = 0; i < TimezoneData::s_table.count_; i++) {
        if (time <= TimezoneData::get(i)->end) {
            data_020d45f8.unk_4c[0] = TimezoneData::get(i)->getZone();
            break;
        }
    }

    data_020d4478.setWorldTime((unsigned short)time);
}

THUMB TIME_ZONE cmn::WorldLocation::getCurrentTimeZone()
{
    int time = data_020d4478.getWorldTime();

    for (unsigned int i = 0; i < TimezoneData::s_table.count_; i++) {
        if (time <= TimezoneData::get(i)->end) {
            return (TIME_ZONE)TimezoneData::get(i)->getZone();
        }
    }
    return TIME_ZONE_MORNING;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_020188b8()
{
    int time = data_020d4478.getWorldTime();

    for (unsigned int i = 0; i < TimezoneData::s_table.count_; i++) {
        if (time <= TimezoneData::get(i)->end) {
            return TimezoneData::get(i)->getUnk();
        }
    }
    return 0;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_0201892c()
{
    return 0;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_02018930()
{
    return TimezoneData::get(1)->end + 1;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_02018960()
{
    return TimezoneData::get(3)->end + 1;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_02018990()
{
    return TimezoneData::get(5)->end + 1;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_020189c0()
{
    return TimezoneData::get(7)->end + 1;
}

THUMB int cmn::WorldLocation::unkfunc_dqv_020189f0(int a)
{
    if (data_0209d6cc.getFieldType() == 0) {
        return 1;
    }
    return 0;
}
