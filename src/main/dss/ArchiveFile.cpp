// Dragon Quest V: the archive functions of DQIV-DECOMP's src/main/dss/UnkMemory.cpp; DQV keeps them
// after HeapLog.cpp, apart from the heap functions
#include "main/dss/UnkMemory.hpp"

ARM int getArchiveFileCount(void* archive)
{
    return ((int*)archive)[4];
}

ARM int getArchiveFileSize(void* archive, int index)
{
    return ((int*)archive)[index * 2 + 9];
}

ARM void* getArchiveFile(void* archive, int index)
{
    return (unsigned char*)archive + (((unsigned int*)archive)[index * 2 + 8] & ~3) + (((unsigned int*)archive)[5] & ~3);
}
