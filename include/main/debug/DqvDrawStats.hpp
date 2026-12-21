#pragma once
#include <globaldefs.h>

// Dragon Quest V: a debug record of the worst draw times, the least free
// heap and VRAM, kept per map (src/main/debug/DqvDrawStats.cpp, main
// 0x02045EEC-0x02046388; its owner is DqvFloorTour, DqvPhaseTask.hpp)

// DQV: a map and a value (-1, -1: empty)
struct DqvMapValue {
    int mapNo_;                                 // 0x00
    int value_;                                 // 0x04

    DqvMapValue();
    void reset();
    void set(int mapNo, int value);
    int getMapNo();
    int getValue();
};

// DQV: value at mapNo into the first empty record, else in place of the
// largest value above it (02045f14, the free memory) or the least below
// it (02045f74, the draw times)
void unkfunc_dqv_02045f14(DqvMapValue* records, int count, int mapNo, int value);
void unkfunc_dqv_02045f74(DqvMapValue* records, int count, int mapNo, int value);
void unkfunc_dqv_02045fd4(DqvMapValue* records, int count);   // sorted by value, largest first
void unkfunc_dqv_02046050(DqvMapValue* records, int count);   // least first
void unkfunc_dqv_020460cc(DqvMapValue* record, const char* label);   // the map's name (the print is gone)

struct DqvDrawStats {
    int printed_;                               // 0x00
    int active_;                                // 0x04
    int wait_;                                  // 0x08  frames left before measuring
    int tick0_;                                 // 0x0C  the worst draw tick, odd frames
    int unk_10;                                 // 0x10  the worst of func_02068a58, odd frames
    int tick1_;                                 // 0x14  even frames
    int unk_18;                                 // 0x18
    int heapFree_;                              // 0x1C  the least free heap (KB)
    int vramFree_;                              // 0x20  the least free VRAM (KB)
    DqvMapValue tick0Maps_[16];                // 0x24
    DqvMapValue tick1Maps_[16];                // 0xA4
    DqvMapValue unk10Maps_[16];                // 0x124
    DqvMapValue unk18Maps_[16];                // 0x1A4
    DqvMapValue heapMaps_[16];                 // 0x224
    DqvMapValue vramMaps_[16];                 // 0x2A4

    void initialize();                          // 0x020460E4
    void update();                              // 0x0204616C
    void start();                               // 0x02046198
    void stop();                                // 0x020461B8: the values go to the map's records
    void print();                               // 0x02046228
    void measure();                             // 0x02046310
};
