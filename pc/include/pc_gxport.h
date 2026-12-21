// PC build: the geometry engine's command ports (0x04000400-0x040005CC).
// A write to one is a command for the PC's geometry engine (PC_GxCommand),
// not a store: REG_GFX_PORT(addr) is an object whose assignment sends the
// value. `&REG_GFX_FIFO` stays the FIFO's address (the SDK copies command
// lists there; MI_Cpu*/DMA send what goes to it to the engine).
// Included by nitro/reg.h in the PC build. C files that use the ports are
// compiled as C++ (tools/configure_pc.py, CXX_FROM_C).
#ifndef PC_GXPORT_H
#define PC_GXPORT_H
#ifdef __cplusplus
extern "C++" {  // (also when included inside extern "C": tools/configure_pc.py's CXX_FROM_C)
extern "C" void PC_GxCommand(unsigned int addr, unsigned int value);
struct PcGxPort {
    unsigned int addr;
    void operator=(unsigned int v) const { PC_GxCommand(addr, v); }
    volatile unsigned int* operator&() const { return (volatile unsigned int*)addr; }
};
static inline PcGxPort PC_GxPort(unsigned int a)
{
    PcGxPort p;
    p.addr = a;
    return p;
}
#define REG_GFX_PORT(a) (PC_GxPort(a))

// VRAMCNT: a write maps a VRAM bank; the PC moves its contents (PC_VramSync)
extern "C" void PC_VramSync(void);
template <class T>
struct PcVramCnt {
    unsigned int addr;
    void operator=(unsigned int v) const {
        *(T*)addr = (T)v;
        PC_VramSync();
    }
    operator unsigned int() const { return *(T*)addr; }
};
template <class T>
static inline PcVramCnt<T> PC_VramCnt(unsigned int a)
{
    PcVramCnt<T> p;
    p.addr = a;
    return p;
}
}  // extern "C++"
#define REG_VRAMCNT(type, addr) (PC_VramCnt<type>(addr))
#else
#define REG_VRAMCNT(type, addr) (*pc_vramcnt_in_a_C_file)
// (a C file that writes a port must be compiled as C++: this fails to compile)
#define REG_GFX_PORT(a) (*pc_geometry_port_in_a_C_file)
#endif
#endif
