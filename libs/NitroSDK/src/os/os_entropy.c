// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_entropy.c, compiled as Thumb as in DQV
// DQV's names for DQIV-DECOMP's
#define func_02079c90 func_02088654
#include "../sdk_internal.h"
#pragma thumb on

/* NitroSDK's OSSystemWork (nitro/os/common/systemWork.h), as far as this file reads it */
typedef struct OSSystemWork {
    u8 bootCheckInfo[0x20];
    u32 resetParameter;
    u8 padding5[0x8];
    u32 romBaseOffset;
    u8 cartridgeModuleInfo[12];
    u32 vblankCount;
    u8 wmBootBuf[0x40];
    u8 nvramUserInfo[0x100];
    u8 isd_reserved1[0x20];
    u8 arenaInfo[0x48];
    u8 real_time_clock[8];
    u32 dmaClearBuf[4];
    u8 rom_header[0x160];
    u8 isd_reserved2[32];
    u32 pxiSignalParam[2];
    u32 pxiHandleChecker[2];
    u32 mic_last_address;
    u16 mic_sampling_data;
    u16 wm_callback_control;
    u16 wm_rssi_pool;
    u8 ctrdg_SetModuleInfoFlag;
    u8 ctrdg_IsExisting;
    u32 component_param;
    void* threadinfo_mainp;
    void* threadinfo_subp;
    u16 button_XY;
    u8 touch_panel[4];
} OSSystemWork;

#define HW_MAIN_MEM_SYSTEM 0x027ffc00
#define HW_BUTTON_XY_BUF 0x027fffa8
#define OS_GetSystemWork() ((OSSystemWork*)HW_MAIN_MEM_SYSTEM)
#define SIZEOF_NVRAMCONFIG 0x74 // sizeof(NVRAMConfig)

#define reg_GX_VCOUNT (*(vu16*)0x04000006)
#define reg_G3X_GXSTAT (*(vu32*)0x04000600)
#define reg_PAD_KEYINPUT (*(vu16*)0x04000130)

extern vu64 data_021144e4; // OSi_TickCounter

static inline s32 GX_GetVCount(void) {
    return reg_GX_VCOUNT;
}

/* Collects 32 bytes of weakly random data from hardware/system state. */
void OS_GetLowEntropyData(u32* buffer) {
    const OSSystemWork* work = OS_GetSystemWork();
    const u8* macAddress = (u8*)((u32)(work->nvramUserInfo) + ((SIZEOF_NVRAMCONFIG + 3) & ~0x00000003));

    buffer[0] = (u32)((GX_GetVCount() << 16) | func_02079c90());
    buffer[1] = (u32)(*(u16*)(macAddress + 4) << 16) ^ (u32)(data_021144e4);
    buffer[2] = (u32)(data_021144e4 >> 32) ^ *(u32*)macAddress ^ work->vblankCount;
    buffer[2] ^= reg_G3X_GXSTAT;
    buffer[3] = *(u32*)(&work->real_time_clock[0]);
    buffer[4] = *(u32*)(&work->real_time_clock[4]);
    buffer[5] = (((u32)work->mic_sampling_data) << 16) ^ work->mic_last_address;
    buffer[6] = (u32)((*(u16*)(&work->touch_panel[0]) << 16) | *(u16*)(&work->touch_panel[2]));
    buffer[7] = (u32)((work->wm_rssi_pool << 16) | (reg_PAD_KEYINPUT | *(vu16*)HW_BUTTON_XY_BUF));
}
#pragma thumb reset
