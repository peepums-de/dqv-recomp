#pragma once
#include <globaldefs.h>
#include "nitro/fs.hpp"

namespace dss {
    struct File {
        FSFile file_;                           // 0x00
        int size_;                              // 0x48 size of the last loaded file
        int readOffset_;                             // 0x4C offset of the next read read
        int readSize_;                             // 0x50 size of the next read read

        void setup(int unused);      // init
        void loadTable();                // load the FAT/FNT table
        int read(const char* fname, void* dst, int a);  // load file into buffer
        int unkfunc_0207eaf8(const char* fname, void* dst);
        int unkfunc_0207eb10(const char* fname, void* dst);
        void* load(const char* fname, int a, int b);   // load file
        void* loadLZ(const char* fname, int a);         // DQV: load file (DqvDataObject)
        int unkfunc_0207eba0(const char* fname, int align);         // file size (align: rounded up to 0x200)
        int getSize(const char* fname, int a);  // DQV: before a read (MsgData::loadBlock)
        void* readLZ(const char* fname);  // DQV: load an LZ file, uncompressed as it is read
        int isExist(const char* fname, int a);   // DQV: a
        int unkfunc_0207ebf0();                 // last loaded size
        int readFile(const char* fname, void* dst);         // read a file
        int getFileSize(const char* fname);                    // file size
        int readRange(const char* fname, void* dst, int offset, int size, int a);  // DQV: read size bytes from offset
    };

    extern File g_File;
}
