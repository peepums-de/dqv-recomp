// Dragon Quest V: from DQIV-DECOMP's libs/NitroSDK/src/os/os_ownerinfo.c, compiled as Thumb (its asm as ARM) as in DQV
#include "../sdk_internal.h"
#include <nitro/os/os_owner.h>
#pragma thumb on

typedef struct UnkNvramUserInfo {
    u8 unk_00;
    u8 unk_01;
    u8 favoriteColor : 4;
    u8 : 4;
    u8 birthMonth;
    u8 birthDay;
    u8 unk_05;
    u16 nickName[10];
    u8 nickNameLength;
    u8 unk_1b;
    u16 comment[26];
    u8 commentLength;
    u8 unk_51;
    u8 unk_52[0x12];
    u16 language : 3;
    u16 : 13;
} UnkNvramUserInfo;

#define NVRAM_USER_INFO ((UnkNvramUserInfo*)0x027ffc80)

/* Copies the 6-byte MAC address. */
void OS_GetMacAddress(u8* mac) {
    MI_CpuCopyU8((void*)0x027ffcf4, mac, 6);
}

/* Fills the owner info from the firmware user settings. */
void OS_GetOwnerInfo(OSOwnerInfo* info) {
    UnkNvramUserInfo* src = NVRAM_USER_INFO;

    info->language = src->language;
    info->favoriteColor = src->favoriteColor;
    info->birthday.month = src->birthMonth;
    info->birthday.day = src->birthDay;
    info->nickNameLength = src->nickNameLength;
    info->messageLength = src->commentLength;
    MI_CpuCopyU16(src->nickName, info->nickName, 10 * sizeof(u16));
    MI_CpuCopyU16(src->comment, info->message, 26 * sizeof(u16));
    info->nickName[10] = 0;
    info->message[26] = 0;
}
#pragma thumb reset
