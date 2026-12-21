// Dragon Quest V: a class of its own (not in DQIV), decompiled from DQV
#include "main/data/MsgPackCache.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/MessageFind.hpp"
#include "main/dss/UnkMemory.hpp"

THUMB void MsgPackCache::setup(const char* name)
{
    setup(name, NULL, 0, 0);
}

THUMB void MsgPackCache::setup(const char* residentName, const char* streamName, int slotSize, int slotCount)
{
    residentName_ = residentName;
    streamName_ = streamName;
    if (residentName) {
        data_.setup(residentName, 1, 0);
    }
    if (streamName) {
        initCache(slotSize, slotCount);
    }
}

THUMB void* MsgPackCache::get(int index)
{
    void* p = NULL;
    if (residentName_) {
        p = findMessage((char*)data_.getAddr(), index);
    }
    if (p) {
        return p;
    }
    if (streamName_) {
        p = findCache(index);
        if (p) {
            return p;
        }
        char* entry = findMessage(index_, index);
        if (entry) {
            int newest = 0;
            int oldest = 99999999;
            int slot = -1;
            for (int i = 0; i < slotCount_; i++) {
                int age = ages_[i];
                if (age > newest) {
                    newest = age;
                }
                if (age < oldest) {
                    oldest = age;
                    slot = i;
                }
            }
            dss::g_File.readRange(streamName_, slots_ + slot * slotSize_, entry - index_, g_lastFoundMsgSize, 0);
            p = slots_ + slot * slotSize_;
            keys_[slot] = index;
            ages_[slot] = newest + 1;
        }
    }
    if (!p) {
        p = NULL;
    }
    return p;
}

THUMB void MsgPackCache::clearCache()
{
    if (streamName_) {
        for (int i = 0; i < slotCount_; i++) {
            keys_[i] = -1;
            ages_[i] = -1;
        }
    }
}

THUMB void MsgPackCache::initCache(int slotSize, int slotCount)
{
    slotSize_ = slotSize;
    slotCount_ = slotCount;
    keys_ = (int*)allocAppHeap(&g_appHeap, slotCount * 4, 0x20);
    ages_ = (int*)allocAppHeap(&g_appHeap, slotCount * 4, 0x20);
    slots_ = (char*)allocAppHeap(&g_appHeap, slotSize * slotCount, 0x20);
    clearCache();
    DataObject header;
    header.setup(streamName_, 1, 0);
    int* h = (int*)header.getAddr();
    int size = h[5] + h[6];
    header.cleanup();
    index_ = (char*)allocAppHeap(&g_appHeap, size, 0x20);
    dss::g_File.readRange(streamName_, index_, 0, size, 0);
}

THUMB void* MsgPackCache::findCache(int index)
{
    for (int i = 0; i < slotCount_; i++) {
        if (index == keys_[i]) {
            return slots_ + i * slotSize_;
        }
    }
    return NULL;
}
