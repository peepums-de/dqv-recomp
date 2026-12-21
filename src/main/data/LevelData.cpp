// Dragon Quest V: tables of fixed-size records (data/leveldata/*.dat), read
// a page of records at a time into a buffer (DQV only)
#include "main/data/LevelData.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/UnkMemory.hpp"
#include <mem.h>

ARM void LevelDataTable::setBufferSize(unsigned int size)
{
    pageStart_ = -1;
    if (size < pageCount_ * recordSize_) {
        pageCount_ = size / recordSize_;
    }
}

ARM void* LevelDataTable::allocBuffer()
{
    void* buffer = alloc(pageCount_);
    pageStart_ = -1;
    return buffer;
}

ARM void LevelDataTable::freeBuffer(void* buffer)
{
    free(buffer);
}

ARM void* LevelDataTable::get(int index, void* buffer, const char* file, int arg)
{
    if (pageStart_ >= 0 && index >= pageStart_ && index < pageStart_ + pageCount_) {
        return (char*)buffer + (index - pageStart_) * recordSize_;
    }
    clearBuffer(buffer);
    readPage(buffer, file, index, pageCount_, arg);
    return (char*)buffer + (index - pageStart_) * recordSize_;
}

ARM void LevelDataTable::readHeader(const char* file, int arg)
{
    LevelDataTable header;
    dss::g_File.readRange(file, &header, 0, sizeof(LevelDataTable), arg);
    unk00_ = header.unk00_;
    count_ = header.count_;
    recordSize_ = header.recordSize_;
    pageCount_ = header.pageCount_;
    pageStart_ = header.pageStart_;
}

ARM void* LevelDataTable::alloc(int count)
{
    return dssAlloc(&g_appHeap, count * recordSize_, 0x20);
}

ARM void LevelDataTable::free(void* buffer)
{
    dssFree(&g_appHeap, buffer);
}

ARM void LevelDataTable::readPage(void* buffer, const char* file, int start, int count, int arg)
{
    if (start + count >= count_) {
        start = count_ - count;
    }
    pageStart_ = start;
    dss::g_File.readRange(file, buffer, start * recordSize_ + sizeof(LevelDataTable), count * recordSize_, arg);
}

ARM void LevelDataTable::clearBuffer(void* buffer)
{
    memset(buffer, 0, recordSize_ * pageCount_);
}
