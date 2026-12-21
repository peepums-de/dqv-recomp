// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/card/card_common.c; Thumb in DQV, and its init sets two more words (DQV's
// addresses in the names)
#include "card_internal.h"
#pragma thumb on

BOOL          data_0210bee0;                            /* card access enabled */
UnkCardCmd    data_0210bf00 ATTRIBUTE_ALIGN(32);        /* command block shared with the ARM7 */
UnkCardCommon data_0210bf60 ATTRIBUTE_ALIGN(32);        /* card library state */
static u8     data_0210c180[0x400] ATTRIBUTE_ALIGN(32); /* card thread stack */


static inline BOOL CARDi_IsBootTypeMultiboot(void) {
    return *(vu16*)0x027FFC40 == 2;
}

/* Hands a task to the card thread and wakes it up. */
void func_02070a90(UnkCardTask task) {
    UnkCardCommon* const p = &data_0210bf60;

    func_02078af4(&p->unk_044, p->unk_108);
    p->unk_104 = &p->unk_044;
    p->unk_040 = task;
    p->unk_114 |= 8;
    OS_WakeupThreadDirect(&p->unk_044);
}

/* Acquires the card bus for one target (1 = rom, 2 = backup). */
void func_02070ac8(u16 lockId, u32 target) {
    UnkCardCommon* const p = &data_0210bf60;
    ENTER_CRITICAL_SECTION();

    if (p->unk_008 == lockId) {
        if (p->unk_018 != target) {
            OS_Terminate();
        }
    } else {
        while (p->unk_008 != -3) {
            OS_PauseThread(&p->unk_010);
        }
        p->unk_008 = lockId;
        p->unk_018 = target;
    }
    ++p->unk_00c;
    p->unk_000->unk_00 = 0;
    LEAVE_CRITICAL_SECTION();
}

/* Releases the card bus. */
void func_02070b24(u16 lockId, u32 target) {
    UnkCardCommon* const p = &data_0210bf60;
    ENTER_CRITICAL_SECTION();

    if (p->unk_008 != lockId || p->unk_00c == 0) {
        OS_Terminate();
    } else {
        s32 ref;
        if (p->unk_018 != target) {
            OS_Terminate();
        }
        ref = p->unk_00c - 1;
        p->unk_00c = ref;
        if (ref == 0) {
            p->unk_008 = -3;
            p->unk_018 = 0;
            OS_UnpauseThread(&p->unk_010);
        }
    }
    p->unk_000->unk_00 = 0;
    LEAVE_CRITICAL_SECTION();
}

void func_02070b7c(void) {
    UnkCardCommon* const p = &data_0210bf60;

    p->unk_008 = -3;
    p->unk_00c = 0;
    p->unk_018 = 0;
    p->unk_000 = &data_0210bf00;
    MI_CpuFill(0, p->unk_000, sizeof(UnkCardCmd));
    DC_PurgeRange(&data_0210bf00, sizeof(UnkCardCmd));
    p->unk_118[0] = -1;  // DQV
    p->unk_118[1] = -1;

    if (!CARDi_IsBootTypeMultiboot()) {
        MI_CpuCopyU8((void*)0x027FFE00, (void*)0x027FFA80, 0x160);
    }

    p->unk_010.tail   = NULL;
    p->unk_010.head   = NULL;
    p->unk_10c.tail   = NULL;
    p->unk_10c.head   = NULL;
    p->unk_108        = 4;
    func_020787c4(&p->unk_044, func_0205e4b0, NULL, data_0210c180 + sizeof(data_0210c180), sizeof(data_0210c180), p->unk_108);
    OS_WakeupThreadDirect(&p->unk_044);
    func_0207a180(11, func_0205e47c);

    if (CARDi_IsBootTypeMultiboot()) {
        return;
    }
    func_02070c64(TRUE);
}

BOOL func_02070c48(void) {
    return data_0210bee0;
}

void func_02070c54(void) {
    if (!func_02070c48()) {
        OS_Terminate();
    }
}

void func_02070c64(BOOL enable) {
    data_0210bee0 = enable;
}

s32 OS_LockCard(u16 lockId);  /* OS_LockCard */
s32 OS_UnlockCard(u16 lockId);  /* OS_UnlockCard */

/* DQIV-DECOMP's card_lock.c: in DQV part of this unit (it reaches data_0210bf60 as this unit's other
   functions do), as in NitroSDK's card_common.c */
BOOL func_0205d644(void) {
    UnkCardCommon* const p = &data_0210bf60;
    ENTER_CRITICAL_SECTION();
    while (p->unk_114 & 4) {
        OS_PauseThread(&p->unk_10c);
    }
    LEAVE_CRITICAL_SECTION();
    return p->unk_000->unk_00 == 0;
}

/* NitroSDK's CARDi_TryWaitAsync: TRUE when no card task is running. */
BOOL func_0205d690(void) {
    UnkCardCommon* const p = &data_0210bf60;

    return !(p->unk_114 & 4);
}

u32 CARD_GetResultCode(void) {
    return data_0210bf60.unk_000->unk_00;
}

void CARD_LockRom(u16 lockId) {
    func_02070ac8(lockId, 1);
    OS_LockCard(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    OS_UnlockCard(lockId);
    func_02070b24(lockId, 1);
}

void CARD_LockBackup(u16 lockId) {
    func_02070ac8(lockId, 2);
}

BOOL CARD_TryWaitBackupAsync(void);  /* DQV: card_backup.c (CARD_TryWaitBackupAsync) */
void CARD_CancelBackupAsync(void);  /* DQV: card_backup.c (CARD_CancelBackupAsync) */

/* DQV: waits out or cancels a pending backup access first (newer NitroSDK) */
void CARD_UnlockBackup(u16 lockId) {
    if (!CARD_TryWaitBackupAsync()) {
        CARD_CancelBackupAsync();
    }
    func_02070b24(lockId, 2);
}
#pragma thumb reset
