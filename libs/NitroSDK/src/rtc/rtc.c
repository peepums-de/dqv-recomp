// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/libraries/rtc/src/external.c
// (and internal.c/convert.c), compiled as Thumb (RtcWaitBusy as ARM) as in DQV.
#include "../sdk_internal.h"
#pragma thumb on

/* RTC results (nitro/rtc/ARM9/api.h) */
#define RTC_RESULT_SUCCESS           0
#define RTC_RESULT_BUSY              1
#define RTC_RESULT_ILLEGAL_PARAMETER 2
#define RTC_RESULT_SEND_ERROR        3
#define RTC_RESULT_INVALID_COMMAND   4
#define RTC_RESULT_ILLEGAL_STATUS    5
#define RTC_RESULT_FATAL_ERROR       6

/* PXI results (nitro/rtc/common/fifo.h) */
#define RTC_PXI_RESULT_SUCCESS         0
#define RTC_PXI_RESULT_INVALID_COMMAND 1
#define RTC_PXI_RESULT_ILLEGAL_STATUS  2
#define RTC_PXI_RESULT_BUSY            3
#define RTC_PXI_RESULT_FATAL_ERROR     4

#define RTC_PXI_COMMAND_MASK   0x00007f00
#define RTC_PXI_COMMAND_SHIFT  8
#define RTC_PXI_RESULT_MASK    0x000000ff
#define RTC_PXI_RESULT_SHIFT   0

#define RTC_PXI_COMMAND_READ_TIME   0x12
#define RTC_PXI_COMMAND_WRITE_STATUS2 0x27
#define RTC_PXI_COMMAND_INTERRUPT   0x30

#define PXI_FIFO_TAG_RTC 5
#define PXI_PROC_ARM7    1

typedef void (*RTCCallback)(s32 result, void* arg);
typedef void (*RTCInterrupt)(void);

typedef struct RTCDate {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} RTCDate;

typedef struct RTCTime {
    u32 hour;
    u32 minute;
    u32 second;
} RTCTime;

typedef struct RTCAlarmParam {
    u32 week;
    u32 hour;
    u32 minute;
    u32 enable;
} RTCAlarmParam;

typedef struct RTCRawDate {
    u32 year : 8;
    u32 month : 5;
    u32 dummy0 : 3;
    u32 day : 6;
    u32 dummy1 : 2;
    u32 week : 3;
    u32 dummy2 : 5;
} RTCRawDate;

typedef struct RTCRawTime {
    u32 hour : 6;
    u32 afternoon : 1;
    u32 dummy0 : 1;
    u32 minute : 7;
    u32 dummy1 : 1;
    u32 second : 7;
    u32 dummy2 : 9;
} RTCRawTime;

typedef struct RTCRawStatus2 {
    u16 intr_mode : 4;
    u16 dummy0 : 2;
    u16 intr2_mode : 1;
    u16 test : 1;
    u16 dummy1 : 8;
} RTCRawStatus2;

typedef struct RTCRawAlarm {
    u32 week : 3;
    u32 dummy0 : 4;
    u32 we : 1;
    u32 hour : 6;
    u32 afternoon : 1;
    u32 he : 1;
    u32 minute : 7;
    u32 me : 1;
    u32 dummy2 : 8;
} RTCRawAlarm;

typedef union RTCRawData {
    struct {
        RTCRawDate date;
        RTCRawTime time;
    } t;
    struct {
        u16 status1;
        RTCRawStatus2 status2;
        union {
            RTCRawAlarm alarm;
            u32 raw;
        } u;
    } a;
    u32 words[2];
    u16 halfs[4];
    u8 bytes[8];
} RTCRawData;

typedef struct RTCWork {
    u16 initialized;          // 0x00
    u16 unk_02;               // 0x02
    u32 unk_04;               // 0x04
    u32 unk_08;               // 0x08
    u32 lock;                 // 0x0c
    RTCCallback callback;     // 0x10
    void* buffer[2];          // 0x14
    void* callbackArg;        // 0x1c
    u32 sequence;             // 0x20
    u32 index;                // 0x24
    RTCInterrupt interrupt;   // 0x28
    s32 commonResult;         // 0x2c
} RTCWork;

RTCWork data_0211e178;

#define RTC_RAW ((RTCRawData*)0x027ffde8)

static u32 func_02077968(u32 bcd);
static s32 func_02077a0c(RTCDate* date);
void func_020779b0(s32 result, void* arg);
void func_020779bc(void);
static BOOL func_020779d4(void);
static BOOL func_020779e0(void);
static BOOL func_020779ec(u32 command);
static void func_0207764c(u32 tag, u32 data, BOOL err);

void func_020775a0(void) {
    if (data_0211e178.initialized) {
        return;
    }

    data_0211e178.initialized = 1;
    data_0211e178.lock = 0;
    data_0211e178.callback = NULL;
    data_0211e178.interrupt = NULL;
    data_0211e178.buffer[0] = NULL;
    data_0211e178.buffer[1] = NULL;

    func_0207a074();
    while (!func_0207a1cc(PXI_FIFO_TAG_RTC, PXI_PROC_ARM7)) {
    }
    func_0207a180(PXI_FIFO_TAG_RTC, func_0207764c);
}

s32 func_020775e0(RTCTime* time, RTCCallback callback, void* arg) {
    u32 enabled;

    enabled = OS_DisableIRQ();

    if (data_0211e178.lock != 0) {
        OS_RestoreIRQ(enabled);
        return RTC_RESULT_BUSY;
    }

    data_0211e178.lock = 1;
    OS_RestoreIRQ(enabled);

    data_0211e178.sequence = 1;
    data_0211e178.index = 0;
    data_0211e178.buffer[0] = time;
    data_0211e178.callback = callback;
    data_0211e178.callbackArg = arg;

    if (func_020779d4()) {
        return RTC_RESULT_SUCCESS;
    } else {
        return RTC_RESULT_SEND_ERROR;
    }
}

s32 func_02077628(RTCTime* time) {
    data_0211e178.commonResult = func_020775e0(time, func_020779b0, NULL);

    if (data_0211e178.commonResult == RTC_RESULT_SUCCESS) {
        func_020779bc();
    }

    return data_0211e178.commonResult;
}

void func_0207764c(u32 tag, u32 data, BOOL err) {
    s32 result;
    u32 pxiresult;
    u8 command;
    RTCCallback cb;

    (void)tag;

    if (err) {
        if (data_0211e178.index) {
            data_0211e178.index = 0;
        }

        if (data_0211e178.lock != 0) {
            data_0211e178.lock = 0;
        }

        if (data_0211e178.callback) {
            cb = data_0211e178.callback;
            data_0211e178.callback = NULL;
            cb(RTC_RESULT_FATAL_ERROR, data_0211e178.callbackArg);
        }

        return;
    }

    command = (u8)((data & RTC_PXI_COMMAND_MASK) >> RTC_PXI_COMMAND_SHIFT);
    pxiresult = (u32)((data & RTC_PXI_RESULT_MASK) >> RTC_PXI_RESULT_SHIFT);

    if (command == RTC_PXI_COMMAND_INTERRUPT) {
        if (data_0211e178.interrupt) {
            data_0211e178.interrupt();
        }
        return;
    }

    if (pxiresult == RTC_PXI_RESULT_SUCCESS) {
        result = RTC_RESULT_SUCCESS;
        switch (data_0211e178.sequence) {
        case 0: {
            RTCDate* pDst = (RTCDate*)data_0211e178.buffer[0];

            pDst->year = func_02077968(RTC_RAW->t.date.year);
            pDst->month = func_02077968(RTC_RAW->t.date.month);
            pDst->day = func_02077968(RTC_RAW->t.date.day);
            pDst->week = func_02077a0c(pDst);
            break;
        }
        case 1: {
            RTCTime* pDst = (RTCTime*)data_0211e178.buffer[0];

            pDst->hour = func_02077968(RTC_RAW->t.time.hour);
            pDst->minute = func_02077968(RTC_RAW->t.time.minute);
            pDst->second = func_02077968(RTC_RAW->t.time.second);
            break;
        }
        case 2: {
            RTCDate* pDst = (RTCDate*)data_0211e178.buffer[0];

            pDst->year = func_02077968(RTC_RAW->t.date.year);
            pDst->month = func_02077968(RTC_RAW->t.date.month);
            pDst->day = func_02077968(RTC_RAW->t.date.day);
            pDst->week = func_02077a0c(pDst);
            {
                RTCTime* pDst2 = (RTCTime*)data_0211e178.buffer[1];

                pDst2->hour = func_02077968(RTC_RAW->t.time.hour);
                pDst2->minute = func_02077968(RTC_RAW->t.time.minute);
                pDst2->second = func_02077968(RTC_RAW->t.time.second);
            }
            break;
        }
        case 3:
        case 4:
        case 5:
            break;
        case 6: {
            u32* pDst = (u32*)data_0211e178.buffer[0];
            RTCRawStatus2* pSrc = &RTC_RAW->a.status2;

            if (pSrc->intr_mode == 4) {
                *pDst = 1;
            } else {
                *pDst = 0;
            }
            break;
        }
        case 7: {
            u32* pDst = (u32*)data_0211e178.buffer[0];
            RTCRawStatus2* pSrc = &RTC_RAW->a.status2;

            if (pSrc->intr2_mode) {
                *pDst = 1;
            } else {
                *pDst = 0;
            }
            break;
        }
        case 8: {
            RTCAlarmParam* pDst = (RTCAlarmParam*)data_0211e178.buffer[0];
            RTCRawAlarm* pSrc = &RTC_RAW->a.u.alarm;

            pDst->week = pSrc->week;
            pDst->hour = func_02077968(pSrc->hour);
            pDst->minute = func_02077968(pSrc->minute);
            pDst->enable = 0;
            if (pSrc->we) {
                pDst->enable += 1;
            }
            if (pSrc->he) {
                pDst->enable += 2;
            }
            if (pSrc->me) {
                pDst->enable += 4;
            }
            break;
        }
        case 9:
            if (data_0211e178.index == 0) {
                RTCRawStatus2* pSrc = &RTC_RAW->a.status2;

                if (*(u32*)data_0211e178.buffer[0] == 1) {
                    if (pSrc->intr_mode != 4) {
                        data_0211e178.index++;
                        pSrc->intr_mode = 4;
                        if (!func_020779e0()) {
                            data_0211e178.index = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else {
                    if (pSrc->intr_mode != 0) {
                        data_0211e178.index++;
                        pSrc->intr_mode = 0;
                        if (!func_020779e0()) {
                            data_0211e178.index = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            } else {
                data_0211e178.index = 0;
            }
            break;
        case 10:
            if (data_0211e178.index == 0) {
                RTCRawStatus2* pSrc = &RTC_RAW->a.status2;

                if (*(u32*)data_0211e178.buffer[0] == 1) {
                    if (!pSrc->intr2_mode) {
                        data_0211e178.index++;
                        pSrc->intr2_mode = 1;
                        if (!func_020779e0()) {
                            data_0211e178.index = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else {
                    if (pSrc->intr2_mode) {
                        data_0211e178.index++;
                        pSrc->intr2_mode = 0;
                        if (!func_020779e0()) {
                            data_0211e178.index = 0;
                            result = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            } else {
                data_0211e178.index = 0;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            result = RTC_RESULT_INVALID_COMMAND;
            data_0211e178.index = 0;
            break;
        }
    } else {
        data_0211e178.index = 0;

        switch (pxiresult) {
        case RTC_PXI_RESULT_INVALID_COMMAND:
            result = RTC_RESULT_INVALID_COMMAND;
            break;
        case RTC_PXI_RESULT_ILLEGAL_STATUS:
            result = RTC_RESULT_ILLEGAL_STATUS;
            break;
        case RTC_PXI_RESULT_BUSY:
            result = RTC_RESULT_BUSY;
            break;
        case RTC_PXI_RESULT_FATAL_ERROR:
        default:
            result = RTC_RESULT_FATAL_ERROR;
            break;
        }
    }

    if (data_0211e178.index == 0) {
        if (data_0211e178.lock != 0) {
            data_0211e178.lock = 0;
        }

        if (data_0211e178.callback) {
            cb = data_0211e178.callback;
            data_0211e178.callback = NULL;
            cb(result, data_0211e178.callbackArg);
        }
    }
}

static u32 func_02077968(u32 bcd) {
    u32 hex = 0;
    s32 i;
    s32 w;

    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0x0000000f) >= 0x0a) {
            return hex;
        }
    }

    for (i = 0, w = 1; i < 8; i++, w *= 10) {
        hex += (((bcd >> (i * 4)) & 0x0000000f) * w);
    }

    return hex;
}

void func_020779b0(s32 result, void* arg) {
    (void)arg;
    data_0211e178.commonResult = result;
}

#pragma thumb reset
#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/
asm void func_020779bc(void) {
    ldr r12, =data_0211e178 + 0xc
loop:
    ldr r0, [r12, #0]
    cmp r0, #1
    beq loop
    bx lr
}
#endif
#pragma thumb on

static BOOL func_020779d4(void) {
    return func_020779ec(RTC_PXI_COMMAND_READ_TIME);
}

static BOOL func_020779e0(void) {
    return func_020779ec(RTC_PXI_COMMAND_WRITE_STATUS2);
}

static BOOL func_020779ec(u32 command) {
    if (0 > PXI_SendWordByFifo(PXI_FIFO_TAG_RTC, (command << RTC_PXI_COMMAND_SHIFT) & RTC_PXI_COMMAND_MASK, 0)) {
        return FALSE;
    }

    return TRUE;
}

static s32 func_02077a0c(RTCDate* date) {
    s32 cent;
    s32 year = (s32)(2000 + date->year);
    s32 month = (s32)date->month;
    s32 day = (s32)date->day;

    month -= 2;

    if (month < 1) {
        month += 12;
        --year;
    }

    cent = year / 100;
    year %= 100;
    return (((26 * month - 2) / 10 + day + year + year / 4 + cent / 4 + 5 * cent) % 7);
}
