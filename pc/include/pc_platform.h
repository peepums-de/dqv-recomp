// PC build: what the game's side (the SDK's PC parts in pc/sdk/) asks of
// the PC host (pc/host/). See docs/PC.md. C linkage, DS types only.
#ifndef PC_PLATFORM_H
#define PC_PLATFORM_H

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int pc_u32;
typedef unsigned short pc_u16;
typedef unsigned char pc_u8;

// ---- the CPU's status bits the game keeps (the DS's CPSR: I 0x80, F 0x40, mode 0x1F)
extern pc_u32 g_PcCpsr;
// service the interrupts that are requested and enabled (IME, IE & IF, the I bit clear)
void PC_IrqService(void);
// request interrupts (IF |= mask) and service them if they may run now
void PC_IrqRaise(pc_u32 mask);
// the CPU waits for an interrupt (OS_Halt): the frame boundary on the PC
void PC_Halt(void);
// run fn as an interrupt handler at the next point interrupts are taken
// (the end of an asynchronous transfer: the ROM, an ARM7 reply)
void PC_IrqDefer(void (*fn)(void));
void PC_CardReadDone(void);  // (card_rom.c, DQ5_PC)
// a DMA channel's registers were written (pc/sdk/mi_dma_pc.c)
void PC_DmaStart(pc_u32 dmaNo);

// ---- thread contexts (fibers): OS_InitContext, OS_SaveContext, OS_LoadContext
void PC_CtxInit(void* context, void (*func)(void*), pc_u32 sp);
int PC_CtxSave(void* context);   // 0 (a later switch back resumes the caller of PC_CtxLoad)
void PC_CtxLoad(void* context);  // runs the context's thread

// ---- the geometry engine: a write of `value` to the register at `addr`
// (the FIFO 0x04000400 or a command port 0x04000440-0x040005CC)
void PC_GxCommand(pc_u32 addr, pc_u32 value);
// a packed command list sent to the FIFO (DMA or CPU copy), `count` words
void PC_GxFifo(const void* words, pc_u32 count);
// G3X_GetClipMtx / G3X_GetVectorMtx: the matrix into dst (16 / 9 words)
void PC_GxClipMatrix(void* dst);
void PC_GxVectorMatrix(void* dst);

// ---- VRAM: the banks' mapping (VRAMCNT) applied (moves each bank's contents):
// PC_VramSync, declared in pc_gxport.h

// ---- the cartridge: ROM bytes (the game's FS reads)
void PC_CardReadRom(pc_u32 rom_offset, void* dst, pc_u32 size);

// ---- the ARM7: a word to it over the PXI FIFO (tag bits 0-4, data from bit 6,
// error bit 5 as the SDK packs it); 0: taken, else the FIFO is full
int PC_PxiSend(pc_u32 word);
// a word from it for the receive FIFO; 0: empty
int PC_PxiRecv(pc_u32* word);
// PXI_Init's handshake (pxi_fifo.c, DQ5_PC): the ARM7 is up and has
// registered its services (their ready bits in the system area)
void PC_PxiStart(void);

// ---- overlays: an overlay's image is in RAM; set up its globals and run its constructors
void PC_OverlayStart(pc_u32 target, pc_u32 id);

// ---- the display's current line (0-262; 192 at the frame boundary)
unsigned short PC_VCount(void);

// ---- time: the DS's 33.514 MHz bus clock since boot
unsigned long long PC_BusCycles(void);

// ---- the PC's own memory: true for an address in the program's image (its
// string constants) or in the game's stack. The game tells a text pointer from
// a message number by its top bits being 0, true of DS addresses only.
int PC_IsHostAddress(pc_u32 address);

// ---- the Thor build's cheats that change a test in the game's code (the Thor
// patches the ARM code, runtime/src/enhance.cpp; here the test asks): on or off
// (PC_CHEAT_FIRST, PC_CHEAT_WALLS: only in the builds from source, 2026-11-12)
enum { PC_CHEAT_FLEE, PC_CHEAT_DROP, PC_CHEAT_JOIN, PC_CHEAT_FIRST, PC_CHEAT_WALLS };
int PC_CheatOn(int which);

// ---- the app's settings in the game (the title menu's Settings row,
// Misc > Settings): the host's Settings pages open at the next frame boundary
void PC_OpenSettings(void);
// The game's own three settings for those pages (OptionStatus.cpp): which 0
// battle speed, 1 music volume, 2 sound volume; each 0-4; value -1 reads
int PC_GameOption(int which, int value);
// A message of the game's (its text, UTF-8) for those pages; 0: none
int PC_GameText(int msg_id, char* dst, int size);

#ifdef __cplusplus
}
#endif
#endif
