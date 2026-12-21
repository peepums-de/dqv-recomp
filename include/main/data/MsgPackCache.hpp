#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"

// DQV: a message-pack file (entries found with findMessage), either loaded
// whole or read entry by entry into a small cache (the least recently used
// slot is replaced). The name is ours.
struct MsgPackCache {
    const char* residentName_;                  // 0x00  loaded whole into data_
    DataObject data_;                           // 0x04
    const char* streamName_;                    // 0x14  read entry by entry
    int slotSize_;                              // 0x18
    int slotCount_;                             // 0x1C
    int* keys_;                                 // 0x20  the entry in each slot (-1: none)
    int* ages_;                                 // 0x24  when each slot was filled
    char* slots_;                               // 0x28
    char* index_;                               // 0x2C  the file's header (its entry table)

    void setup(const char* name);
    void setup(const char* residentName, const char* streamName, int slotSize, int slotCount);
    void* get(int index);
    void clearCache();
    void initCache(int slotSize, int slotCount);
    void* findCache(int index);
};

