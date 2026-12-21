// Dragon Quest V: from DQIV-DECOMP's src/main/dss/DssCore.cpp, changed to DQV's (the debug console Thumb; the loaders: offset reads, LZ streaming, no roundUp)
#include "main/dss/DssCore.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/data/FileLoader.hpp"
#include "nitro/os.hpp"
#include "nitro/gx.h"
#include <stdio.h>

DssDebugConsole g_DebugConsole;

// DQV: NitroSDK's streaming LZ uncompression (MI_InitUncompContextLZ, MI_ReadUncompLZ)
struct UncompContext {
    unsigned char unk_00[0x14];
};
extern "C" void func_020708d4(UncompContext* context, void* dst, const void* header);
extern "C" int func_020708fc(UncompContext* context, const void* src, unsigned int size);
// DQV: 0x20 bytes nothing in the game reads, before the read buffer (what they were is unknown)
unsigned char data_dqv_020f6fa4[0x20];
static unsigned char s_readBuffer[0x1400] ATTRIBUTE_ALIGN(32);

THUMB void unkfunc_0207e7e0()
{
}

THUMB void unkfunc_0207e7e4()
{
}

THUMB int getTick()
{
    return OS_GetTick();
}

THUMB void debugPrintfStub(const char* format, ...)
{
}

THUMB void DssDebugConsole::unkfunc_0207e800()
{
}

THUMB void DssDebugConsole::setup()
{
    clear();
}

THUMB void DssDebugConsole::clear()
{
    clearScreenBuffer(getDebugScreenBuffer(), -1);
}

THUMB void DssDebugConsole::clearRect(int x, int y, int w, int h)
{
    clearScreenBufferRect(getDebugScreenBuffer(), x, y, w, h, -1);
}

THUMB void DssDebugConsole::drawText(int x, int y, const char* str)
{
    drawScreenBufferText(getDebugScreenBuffer(), x, y, str);
}

THUMB void DssDebugConsole::printf(int x, int y, const char* format, ...)
{
    char buf[0x41];
    va_list args;
    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    drawScreenBufferText(getDebugScreenBuffer(), x, y, buf);
}

ARM void DssDebugConsole::unkfunc_0207e8e0(int x, int y, int w, int h)
{
    clearRect(x, y, w, h);
}

ARM void DssDebugConsole::unkfunc_0207e8f4(int x, int y)
{
    unkfunc_0208066c(getDebugScreenBuffer(), x, y, -1);
}

ARM void dssVBlankIntr()
{
    *(volatile unsigned int*)((unsigned int)data_027e0000 + 0x3ff8) |= 1;
}

ARM void initSystem(int exArena)
{
    if (exArena != 0) {
        OS_EnableMainExArena();
        g_mainExArenaEnabled = 1;
    }
    OS_InitAllSystems();
    TP_Init();
    func_0206366c();
    GX_SetPower(GX_POWER_ALL);
    GX_Init();
    func_02063920(2);
    func_02079b10();
    OS_InitThread();
    GX_DispOff();
    GXS_DispOff();
    OS_SetIrqFunction(1, dssVBlankIntr);
    OS_EnableIrqMask(1);
    OS_EnableIrq();
    func_02060ddc(3);
    GX_VBlankIntr(TRUE);
    func_0207315c();
}

ARM void clearVram()
{
    GX_SetBankForLcdc(GX_VRAM_ALL);
    MI_CpuFill(0, (void*)0x06800000, 0xa4000);
    GX_DisableBankForLcdc();
    MI_CpuFill(0xc0, (void*)0x07000000, 0x400);
    MI_CpuFill(0xc0, (void*)0x07000400, 0x400);
    MI_CpuFill(0, (void*)0x05000000, 0x400);
    MI_CpuFill(0, (void*)0x05000400, 0x400);
}

ARM void dss::File::setup(int)
{
    loadTable();
    readOffset_ = 0;
    readSize_ = 0;
}

ARM void dss::File::loadTable()
{
    unsigned int size = FS_TryLoadTable(NULL, 0);
    FS_TryLoadTable(allocAppHeap(&g_appHeap, size, 0x20), size);
}

ARM int dss::File::read(const char* fname, void* dst, int a)
{
    int size;
    if (a == 0) {
        size = unkfunc_0207eaf8(fname, dst);
        readOffset_ = 0;
    } else {
        size = unkfunc_0207eb10(fname, dst);
        readOffset_ = 0;  // DQV: after an offset read too
    }
    DC_CleanAll();
    return size;
}

ARM int dss::File::readRange(const char* fname, void* dst, int offset, int size, int a)
{
    readOffset_ = offset;
    readSize_ = size;
    return read(fname, dst, a);
}

ARM int dss::File::unkfunc_0207eaf8(const char* fname, void* dst)
{
    int size = readFile(fname, dst);
    DC_CleanAll();
    return size;
}

ARM int dss::File::unkfunc_0207eb10(const char* fname, void* dst)
{
    int size = readFile(fname, dst);
    DC_CleanAll();
    return size;
}

ARM void* dss::File::load(const char* fname, int a, int b)
{
    char* archive = 0;
    int size = 0;
    if (archive == 0) {
        size = getFileSize(fname);
    }
    size_ = size;
    void* p;
    if (a != 0) {
        p = dssAlloc(&g_appHeap, size, -0x20);
    } else {
        p = dssAlloc(&g_appHeap, size, 0x20);
    }
    read(fname, p, 0);
    return p;
}

ARM void* dss::File::loadLZ(const char* fname, int a)
{
    void* p = 0;
    if (p == 0) {
        p = readLZ(fname);
    }
    return p;
}

ARM int dss::File::getSize(const char* fname, int a)
{
    char* archive = 0;  // DQV: no archive here, the file's own size
    int size = 0;
    if (archive == 0) {
        size = getFileSize(fname);
    }
    return size;
}

ARM int dss::File::isExist(const char* fname, int a)
{
    return getSize(fname, a) != 0;
}

ARM unsigned int roundDown(unsigned int value, unsigned int align)
{
    return value & ~(align - 1);
}

ARM int dss::File::readFile(const char* fname, void* dst)
{
    func_02060e04(&file_);
    int ok = func_020610e4(&file_, fname);
    if (readOffset_ != 0) {
        func_02061280(&file_, readOffset_, 0);
    }
    if (ok) {
        size_ = file_.endRomOffset - file_.startRomOffset;
        if (readSize_ != 0) {
            size_ = readSize_;
            readSize_ = 0;
        }
        size_ = func_02061270(&file_, dst, size_);
        if (size_ == -1) {
            return 0;
        }
        func_0206112c(&file_);
    } else {
        size_ = 0;
    }
    return size_;
}

// DQV: a file compressed with LZ, uncompressed as it is read
ARM void* dss::File::readLZ(const char* fname)
{
    void* buffer = s_readBuffer;
    func_02060e04(&file_);
    func_020610e4(&file_, fname);
    func_02061270(&file_, buffer, 4);
    size_ = *(unsigned int*)buffer >> 8;  // the LZ header: the uncompressed size
    void* p = dssAlloc(&g_appHeap, size_, 0x20);
    UncompContext context;
    func_020708d4(&context, p, buffer);
    while (func_020708fc(&context, buffer, func_02061270(&file_, buffer, 0x1400)) != 0) {
    }
    DC_CleanAll();
    func_0206112c(&file_);
    return p;
}

ARM int dss::File::getFileSize(const char* fname)
{
    FSFile file;
    func_02060e04(&file);
    if (!func_020610e4(&file, fname)) {
        return 0;
    }
    return file.endRomOffset - file.startRomOffset;
}

ARM void unkfunc_0207ecf4()
{
    func_02065088();
    func_02065228();
    func_0206dfa4();
    *(volatile unsigned int*)0x04000000 &= ~0x07000000;
    *(volatile unsigned int*)0x04000000 &= ~0x38000000;
}

ARM void setMainBrightness(int brightness)
{
    func_020638f8((void*)0x0400006c, brightness);
}

ARM void setSubBrightness(int brightness)
{
    func_020638f8((void*)0x0400106c, brightness);
}

int g_mainExArenaEnabled;
// DQV: dss::g_File is defined in another file

// DQV: the static constructor is Thumb
#pragma thumb on
