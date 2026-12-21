// Dragon Quest V: a debug record of the worst draw times and the least free
// heap and VRAM, per map (main 0x02045EEC-0x02046388, Thumb; DQV's own).
// Its prints are gone: only the map names are still looked up.
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/debug/DqvDrawStats.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/VramManager.hpp"
#include "main/fld/FldCollision.hpp"
#include "main/fld/FldStage.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"

THUMB DqvMapValue::DqvMapValue()
{
    reset();
}

THUMB void DqvMapValue::reset()
{
    mapNo_ = -1;
    value_ = -1;
}

THUMB void DqvMapValue::set(int mapNo, int value)
{
    mapNo_ = mapNo;
    value_ = value;
}

THUMB int DqvMapValue::getMapNo()
{
    return mapNo_;
}

THUMB int DqvMapValue::getValue()
{
    return value_;
}

THUMB void unkfunc_dqv_02045f14(DqvMapValue* records, int count, int mapNo, int value)
{
    int max = -1;
    int found = -1;
    for (int i = 0; i < count; i++) {
        int v = records[i].getValue();
        if (v == -1) {
            found = i;
            break;
        }
        if (value < v && v > max) {
            max = v;
            found = i;
        }
    }
    if (found != -1) {
        records[found].set(mapNo, value);
    }
}

THUMB void unkfunc_dqv_02045f74(DqvMapValue* records, int count, int mapNo, int value)
{
    int min = -1;
    int found = -1;
    for (int i = 0; i < count; i++) {
        int v = records[i].getValue();
        if (v == -1) {
            found = i;
            break;
        }
        if (value > v && v < min) {
            min = v;
            found = i;
        }
    }
    if (found != -1) {
        records[found].set(mapNo, value);
    }
}

THUMB void unkfunc_dqv_02045fd4(DqvMapValue* records, int count)
{
    for (int n = count - 1; n >= 1; n--) {
        for (int i = 0; i < n; i++) {
            if (records[i].getValue() < records[i + 1].getValue()) {
                int mapNo = records[i].getMapNo();
                int value = records[i].getValue();
                records[i].set(records[i + 1].getMapNo(), records[i + 1].getValue());
                records[i + 1].set(mapNo, value);
            }
        }
    }
}

THUMB void unkfunc_dqv_02046050(DqvMapValue* records, int count)
{
    for (int n = count - 1; n >= 1; n--) {
        for (int i = 0; i < n; i++) {
            if (records[i].getValue() > records[i + 1].getValue()) {
                int mapNo = records[i].getMapNo();
                int value = records[i].getValue();
                records[i].set(records[i + 1].getMapNo(), records[i + 1].getValue());
                records[i + 1].set(mapNo, value);
            }
        }
    }
}

THUMB void unkfunc_dqv_020460cc(DqvMapValue* record, const char* label)
{
    char name[0x80];
    data_0209d6cc.getMapNameOf(name, record->mapNo_);
}

THUMB void DqvDrawStats::initialize()
{
    printed_ = 0;
    active_ = 0;
    for (int i = 0; i < 16; i++) {
        tick0Maps_[i].reset();
        tick1Maps_[i].reset();
        unk10Maps_[i].reset();
        unk18Maps_[i].reset();
        heapMaps_[i].reset();
        vramMaps_[i].reset();
    }
    tick0_ = 0;
    tick1_ = 0;
    unk_10 = 0;
    unk_18 = 0;
    heapFree_ = 0;
    vramFree_ = 0;
}

THUMB void DqvDrawStats::update()
{
    if (active_ && g_GlobalFade.isFadeEnd()) {
        if (wait_) {
            wait_--;
            return;
        }
        measure();
    }
}

THUMB void DqvDrawStats::start()
{
    active_ = 1;
    wait_ = 2;
    tick0_ = 0;
    tick1_ = 0;
    unk_10 = 0;
    unk_18 = 0;
    heapFree_ = 0x7fffffff;
    vramFree_ = 0x7fffffff;
}

THUMB void DqvDrawStats::stop()
{
    active_ = 0;
    int mapNo = data_0209d6cc.mapNo_;
    unkfunc_dqv_02045f74(tick0Maps_, 16, mapNo, tick0_);
    unkfunc_dqv_02045f74(tick1Maps_, 16, mapNo, tick1_);
    unkfunc_dqv_02045f74(unk10Maps_, 16, mapNo, unk_10);
    unkfunc_dqv_02045f74(unk18Maps_, 16, mapNo, unk_18);
    unkfunc_dqv_02045f14(heapMaps_, 16, mapNo, heapFree_);
    unkfunc_dqv_02045f14(vramMaps_, 16, mapNo, vramFree_);
}

THUMB void DqvDrawStats::print()
{
    unkfunc_dqv_02045fd4(tick0Maps_, 16);
    unkfunc_dqv_02045fd4(tick1Maps_, 16);
    unkfunc_dqv_02045fd4(unk10Maps_, 16);
    unkfunc_dqv_02045fd4(unk18Maps_, 16);
    unkfunc_dqv_02046050(heapMaps_, 16);
    unkfunc_dqv_02046050(vramMaps_, 16);
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&tick0Maps_[i], "");
    }
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&tick1Maps_[i], "");
    }
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&unk10Maps_[i], "");
    }
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&unk18Maps_[i], "");
    }
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&heapMaps_[i], "");
    }
    for (int i = 0; i < 16; i++) {
        unkfunc_dqv_020460cc(&vramMaps_[i], "");
    }
    printed_ = 1;
}

THUMB void DqvDrawStats::measure()
{
    if (getDisplayFrame() & 1) {
        int tick = FldStage::getDrawTick();
        int other = func_02068a58();
        if (tick0_ < tick) {
            tick0_ = tick;
        }
        if (unk_10 < other) {
            unk_10 = other;
        }
    } else {
        int tick = FldStage::getDrawTick();
        int other = func_02068a58();
        if (tick1_ < tick) {
            tick1_ = tick;
        }
        if (unk_18 < other) {
            unk_18 = other;
        }
    }
    int heap = (int)getAppHeapFreeSize(&g_appHeap) / 1024;
    int vram = (int)g_VramTransfer.unk_08 / 1024;
    if (heapFree_ > heap) {
        heapFree_ = heap;
    }
    if (vramFree_ > vram) {
        vramFree_ = vram;
    }
}
