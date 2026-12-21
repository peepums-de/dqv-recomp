#pragma once
#include <globaldefs.h>
#include "main/dss/UnkMemory.hpp"

struct DataObject {
    // vtable                                   // 0x00
    int m_flag;                                 // 0x04
    void* m_addr;                               // 0x08
    long m_size;                                // 0x0C

    DataObject();
    ~DataObject();
    virtual void setup(const char* filename, int a, int b);
    virtual void setup(void* addr);
    void cleanup();
    void* getAddr();
    long getSize();
    int read(const char* filename, int a);      // DQV: loads the file into m_addr
};

struct LZDataObject : DataObject {
    LZDataObject() {}
    ~LZDataObject() {}
    virtual void setup(const char* filename, int a, int b);
    virtual void setup(void* addr);
};

// DQV: a DataObject whose setup reads the file without the LZ check
// (setup 0x0206E2C4, vtable 0x0209C194; TownMonsterDraw's files, FldStage's m_data)
struct DqvDataObject : DataObject {
    DqvDataObject() {}
    ~DqvDataObject() {}
    virtual void setup(const char* filename, int a, int b);
    using DataObject::setup;                    // setup(void*): DataObject's in DQV's vtable (0x0206E188)
};
