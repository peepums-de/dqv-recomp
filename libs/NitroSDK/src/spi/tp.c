// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/spi/tp.c, compiled as Thumb as in DQV
#include "../sdk_internal.h"
#pragma thumb on

typedef void (*UnkTpCallback)(u32 command, u8 result, u16 index);

typedef struct UnkTpData {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} UnkTpData;

typedef union UnkTpRawData {
    struct {
        u32 x : 12;
        u32 y : 12;
        u32 touch : 1;
        u32 validity : 2;
        u32 dummy : 5;
    } e;
    u16 half[2];
    u32 raw;
} UnkTpRawData;

typedef struct UnkCalibrateParam {
    s16 x0;       // 0x00
    s16 y0;       // 0x02
    s16 xDotSize; // 0x04
    s16 yDotSize; // 0x06
} UnkCalibrateParam;

typedef struct UnkCalibrateWork {
    s32 x0;          // 0x00
    s32 xDotSize;    // 0x04
    s32 xDotSizeInv; // 0x08
    s32 y0;          // 0x0c
    s32 yDotSize;    // 0x10
    s32 yDotSizeInv; // 0x14
} UnkCalibrateWork;

typedef struct UnkTpWork {
    u16 initialized;            // 0x00
    u16 unk_02;
    UnkTpCallback callback;     // 0x04
    UnkTpData sample;           // 0x08
    u16 index;                  // 0x10
    u16 unk_12;
    UnkTpData* samplingBufs;    // 0x14
    u16 bufSize;                // 0x18
    u16 unk_1a;
    UnkCalibrateWork calibrate; // 0x1c
    u16 calibrate_flg;          // 0x34
    u16 state;                  // 0x36
    u16 errorFlags;             // 0x38
    vu16 busyFlags;             // 0x3a
} UnkTpWork;

UnkTpWork data_02116104;

#define TP_RAW_DATA ((vu16*)0x027fffaa)

/* DQV's user settings block, read directly instead of via OS_GetSystemWork() */
typedef struct UnkNvramConfig {
    u8 unk_00[0x58];
    u16 calib_data[6]; /* 0x58: raw x1, y1, packed dx1/dy1, x2, y2, packed dx2/dy2 */
} UnkNvramConfig;

#define TP_RAW_MAX 0x1000
#define TP_LCD_SIZE_X 0x100
#define TP_LCD_SIZE_Y 0xc0

#define TP_CALIBRATE_DOT_SCALE_SHIFT 8
#define TP_CALIBRATE_ORIGIN_SCALE_SHIFT 2
#define TP_CALIBRATE_DOT_INV_SCALE_SHIFT (28 - TP_CALIBRATE_DOT_SCALE_SHIFT)

#define REG_TP_DIVCNT (*(vu16*)0x04000280)
#define REG_TP_DIV_NUMER (*(vu32*)0x04000290)
#define REG_TP_DIV_DENOM (*(vu64*)0x04000298)
#ifdef DQ5_PC  // computed from the operands when read (pc/host)
unsigned long long PC_DivResult(void);
#define REG_TP_DIV_RESULT ((u32)PC_DivResult())
#else
#define REG_TP_DIV_RESULT (*(vu32*)0x040002a0)
#endif

static inline void TP_SetDiv32_32(u32 numer, u32 denom) {
    REG_TP_DIVCNT = 0;
    REG_TP_DIV_NUMER = numer;
    REG_TP_DIV_DENOM = denom;
}

static inline s32 TP_GetDivResult32(void) {
    while (REG_TP_DIVCNT & 0x8000) {
    }
    return (s32)REG_TP_DIV_RESULT;
}

static inline BOOL TPi_SamplingNow(void) {
    if (PXI_SendWordByFifo(6, 0x03000000, 0) < 0) {
        return FALSE;
    }
    return TRUE;
}

u32 func_020788f4(UnkCalibrateParam* calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                  u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2);
void TP_GetCalibratedPoint(UnkTpData* disp, const UnkTpData* raw);
u32 func_020788a4(UnkTpData* result);
void func_02078b20(u32 command_flgs);

void func_0207b488(u32 tag, u32 data, BOOL err) {
    u16 result = (u16)data;
    u32 tpResult;
    u16 command = (u16)((result & 0x7f00) >> 8);

    if (err) {
        data_02116104.errorFlags |= 1 << command;
        if (data_02116104.callback) {
            data_02116104.callback(command, 4, 0);
        }
        return;
    }

    if (command == 0x10) {
        UnkTpRawData raw;
        UnkTpData* buf;

        data_02116104.index++;
        if (data_02116104.index >= data_02116104.bufSize) {
            data_02116104.index = 0;
        }
        buf = &data_02116104.samplingBufs[data_02116104.index];  /* DQV: the buffer first */
        raw.half[0] = TP_RAW_DATA[0];
        raw.half[1] = TP_RAW_DATA[1];
        buf->x = raw.e.x;
        buf->y = raw.e.y;
        buf->touch = (u8)raw.e.touch;
        buf->validity = (u8)raw.e.validity;
        if (data_02116104.callback) {
            data_02116104.callback(command, 0, (u8)data_02116104.index);
        }
        return;
    }

    if (!(data & 0x1000000)) {
        return;
    }

    switch ((u8)result) {
    case 0:
        switch (command) {
        case 0: {
            UnkTpRawData raw;
            raw.half[0] = TP_RAW_DATA[0];
            raw.half[1] = TP_RAW_DATA[1];
            data_02116104.sample.x = raw.e.x;
            data_02116104.sample.y = raw.e.y;
            data_02116104.sample.touch = (u8)raw.e.touch;
            data_02116104.sample.validity = (u8)raw.e.validity;
            data_02116104.state = 0;
            break;
        }
        case 1:
            data_02116104.state = 2;
            break;
        case 2:
            data_02116104.state = 0;
            break;
        }
        data_02116104.busyFlags &= ~(1 << command);
        if (data_02116104.callback) {
            data_02116104.callback(command, 0, 0);
        }
        return;
    case 4:
        tpResult = 3;
        break;
    case 2:
        tpResult = 1;
        break;
    case 3:
        tpResult = 2;
        break;
    default:
        goto terminate;
    }

    data_02116104.errorFlags |= 1 << command;
    data_02116104.busyFlags &= ~(1 << command);
    if (data_02116104.callback) {
        data_02116104.callback(command, (u8)tpResult, 0);
    }
    return;

terminate:
    OS_Terminate();
}

void TP_Init(void) {
    if (data_02116104.initialized) {
        return;
    }
    data_02116104.initialized = TRUE;
    func_0207a074();

    data_02116104.index = 0;
    data_02116104.callback = NULL;
    data_02116104.samplingBufs = NULL;
    data_02116104.state = 0;
    data_02116104.calibrate_flg = 0;
    data_02116104.busyFlags = 0;
    data_02116104.errorFlags = 0;

    while (!func_0207a1cc(6, 1)) {
    }
    func_0207a180(6, func_0207b488);
}

BOOL TP_GetUserInfo(UnkCalibrateParam* calibrate) {
    UnkNvramConfig* info = (UnkNvramConfig*)0x027ffc80;
    u16 x1, y1, x2, y2, dx1, dy1, dx2, dy2;

    x1 = info->calib_data[0];
    y1 = info->calib_data[1];
    dx1 = *(u8*)&info->calib_data[2];
    dy1 = ((u8*)&info->calib_data[2])[1];
    x2 = info->calib_data[3];
    y2 = info->calib_data[4];
    dx2 = *(u8*)&info->calib_data[5];
    dy2 = ((u8*)&info->calib_data[5])[1];

    if ((x1 == 0 && x2 == 0 && y1 == 0 && y2 == 0) ||
        func_020788f4(calibrate, x1, y1, dx1, dy1, x2, y2, dx2, dy2) != 0) {
        calibrate->x0 = 0;
        calibrate->y0 = 0;
        calibrate->xDotSize = 0;
        calibrate->yDotSize = 0;
        return TRUE;
    }

    return TRUE;
}

void TP_SetCalibrateParam(const UnkCalibrateParam* param) {
    u32 enabled;

    if (param == NULL) {
        data_02116104.calibrate_flg = FALSE;
        return;
    }

    enabled = OS_DisableIRQ();

    if (param->xDotSize != 0) {
        TP_SetDiv32_32(0x10000000, (u32)param->xDotSize);

        data_02116104.calibrate.x0 = param->x0;
        data_02116104.calibrate.xDotSize = param->xDotSize;
        data_02116104.calibrate.xDotSizeInv = TP_GetDivResult32();
    } else {
        data_02116104.calibrate.x0 = 0;
        data_02116104.calibrate.xDotSize = 0;
        data_02116104.calibrate.xDotSizeInv = 0;
    }

    if (param->yDotSize != 0) {
        TP_SetDiv32_32(0x10000000, (u32)param->yDotSize);

        data_02116104.calibrate.y0 = param->y0;
        data_02116104.calibrate.yDotSize = param->yDotSize;
        data_02116104.calibrate.yDotSizeInv = TP_GetDivResult32();
    } else {
        data_02116104.calibrate.y0 = 0;
        data_02116104.calibrate.yDotSize = 0;
        data_02116104.calibrate.yDotSizeInv = 0;
    }

    OS_RestoreIRQ(enabled);
    data_02116104.calibrate_flg = TRUE;
}

void TP_RequestSamplingAsync(void) {
    u32 enabled = OS_DisableIRQ();

    if (TPi_SamplingNow() == FALSE) {
        OS_RestoreIRQ(enabled);
        data_02116104.errorFlags |= 1;
        if (data_02116104.callback) {
            data_02116104.callback(0, 4, 0);
        }
        return;
    }

    data_02116104.busyFlags |= 1;
    data_02116104.errorFlags &= ~1;
    OS_RestoreIRQ(enabled);
}

u32 func_020788a4(UnkTpData* result) {
    if (data_02116104.errorFlags & 1) {
        return 1;
    }

    *result = data_02116104.sample;
    TP_GetCalibratedPoint(result, result);
    return 0;
}

u32 TP_GetCalibratedResult(UnkTpData* result) {
    func_02078b20(1);
    return func_020788a4(result);
}

u16 TP_GetLatestIndexInAuto(void) {
    return data_02116104.index;
}

u32 func_020788f4(UnkCalibrateParam* calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                  u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2) {
    s32 rx_width, dx_width, ry_width, dy_width;
    s32 tmp32;
    u32 enabled;

    if (raw_x1 >= TP_RAW_MAX || raw_y1 >= TP_RAW_MAX || raw_x2 >= TP_RAW_MAX ||
        raw_y2 >= TP_RAW_MAX) {
        return 1;
    }
    if (dx1 >= TP_LCD_SIZE_X || dx2 >= TP_LCD_SIZE_X || dy1 >= TP_LCD_SIZE_Y ||
        dy2 >= TP_LCD_SIZE_Y) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2) {
        return 1;
    }

    rx_width = raw_x1 - raw_x2;
    dx_width = dx1 - dx2;

    enabled = OS_DisableIRQ();

    TP_SetDiv32_32((u32)rx_width << TP_CALIBRATE_DOT_SCALE_SHIFT, (u32)dx_width);

    ry_width = raw_y1 - raw_y2;
    dy_width = dy1 - dy2;

    tmp32 = TP_GetDivResult32();
    TP_SetDiv32_32((u32)ry_width << TP_CALIBRATE_DOT_SCALE_SHIFT, (u32)dy_width);

    if (!(tmp32 < 0x8000 && tmp32 >= -0x8000)) {
        OS_RestoreIRQ(enabled);
        return 1;
    }

    calibrate->xDotSize = (s16)tmp32;
    tmp32 = (s16)((((s32)(raw_x1 + raw_x2) << TP_CALIBRATE_DOT_SCALE_SHIFT) -
                   ((s32)(dx1 + dx2) * calibrate->xDotSize)) >>
                  (TP_CALIBRATE_DOT_SCALE_SHIFT - TP_CALIBRATE_ORIGIN_SCALE_SHIFT + 1));
    if (!(tmp32 < 0x8000 && tmp32 >= -0x8000)) {
        OS_RestoreIRQ(enabled);
        return 1;
    }

    calibrate->x0 = (s16)tmp32;

    tmp32 = TP_GetDivResult32();
    OS_RestoreIRQ(enabled);

    if (!(tmp32 < 0x8000 && tmp32 >= -0x8000)) {
        return 1;
    }

    calibrate->yDotSize = (s16)tmp32;
    tmp32 = (s16)((((s32)(raw_y1 + raw_y2) << TP_CALIBRATE_DOT_SCALE_SHIFT) -
                   ((s32)(dy1 + dy2) * calibrate->yDotSize)) >>
                  (TP_CALIBRATE_DOT_SCALE_SHIFT - TP_CALIBRATE_ORIGIN_SCALE_SHIFT + 1));
    if (!(tmp32 < 0x8000 && tmp32 >= -0x8000)) {
        return 1;
    }

    calibrate->y0 = (s16)tmp32;
    return 0;
}

void TP_GetCalibratedPoint(UnkTpData* disp, const UnkTpData* raw) {
    UnkCalibrateWork* cal;

    if (!data_02116104.calibrate_flg) {
        *disp = *raw;
        return;
    }

    cal = &data_02116104.calibrate;

    disp->touch = raw->touch;
    disp->validity = raw->validity;

    if (raw->touch == 0) {
        disp->x = 0;
        disp->y = 0;
        return;
    }

    disp->x = (u16)((((s64)(raw->x << TP_CALIBRATE_ORIGIN_SCALE_SHIFT) - cal->x0) *
                     cal->xDotSizeInv) >>
                    (TP_CALIBRATE_DOT_INV_SCALE_SHIFT + TP_CALIBRATE_ORIGIN_SCALE_SHIFT));

    if ((s16)disp->x < 0) {
        disp->x = 0;
    } else if ((s16)disp->x > TP_LCD_SIZE_X - 1) {
        disp->x = TP_LCD_SIZE_X - 1;
    }

    disp->y = (u16)((((s64)(raw->y << TP_CALIBRATE_ORIGIN_SCALE_SHIFT) - cal->y0) *
                     cal->yDotSizeInv) >>
                    (TP_CALIBRATE_DOT_INV_SCALE_SHIFT + TP_CALIBRATE_ORIGIN_SCALE_SHIFT));

    if ((s16)disp->y < 0) {
        disp->y = 0;
    } else if ((s16)disp->y > TP_LCD_SIZE_Y - 1) {
        disp->y = TP_LCD_SIZE_Y - 1;
    }
}

void func_02078b20(u32 command_flgs) {
    while ((data_02116104.busyFlags & command_flgs) != 0) {
#ifdef DQ5_PC  // the ARM7's answer is an interrupt: taken here
        PC_IrqService();
#endif
    }
}

#pragma thumb reset
