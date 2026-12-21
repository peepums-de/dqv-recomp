// Dragon Quest V: the text extractor's hook (DQV's own, ARM): macro 0x50000000's
// members by their record (0x1F4 + the member store index: the name, with its voice
// as the macro's state), the bag's name (0x24E) and the message numbers of the
// macros 16-87.
#pragma ipa file
#include "main/text/DqvTextHook.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"

DqvTextExtractorHook data_020ef2e0;

ARM int DqvTextExtractorHook::extract(char* dst, int size, int type, unsigned int no)
{
    if (type == 0x50000000 && no < 500) {
        int stat;
        switch (no) {
        case 1:
            stat = 1;
            break;
        case 2:
            stat = 1;
            break;
        case 3:
            stat = 2;
            break;
        case 4:
            stat = 2;
            break;
        case 5:
            stat = 2;
            break;
        case 6:
            stat = 1;
            break;
        case 7:
            stat = 1;
            break;
        case 8:
            stat = 2;
            break;
        case 9:
            stat = 2;
            break;
        case 10:
            stat = 2;
            break;
        case 11:
            stat = 1;
            break;
        case 12:
            stat = 1;
            break;
        case 13:
            stat = 1;
            break;
        case 14:
            stat = 2;
            break;
        case 15:
            stat = 1;
            break;
        default:
            stat = unkfunc_dqv_0203f064(no);
            break;
        }
        TextAPI::setMacroStat(stat | 0x10);
        dss::memcpy(dst, g_MemberStore[no].name_, size);
        return 1;
    }
    if (type == 0x50000000 && no == 0x24e) {
        dss::memcpy(dst, status::g_Party.haveItemSack_.name_, size);
        return 1;
    }
    if (type == 0x50000000) {
        int message;
        switch (no) {
        case 16: message = 0x65; break;
        case 17: message = 0x6f; break;
        case 18: message = 0x79; break;
        case 19: message = 0x7d; break;
        case 20: message = 0x81; break;
        case 21: message = 0x85; break;
        case 22: message = 0x89; break;
        case 23: message = 0x8d; break;
        case 24: message = 0x91; break;
        case 25: message = 0x95; break;
        case 26: message = 0x99; break;
        case 27: message = 0x9d; break;
        case 28: message = 0xa1; break;
        case 29: message = 0xa5; break;
        case 30: message = 0xa9; break;
        case 31: message = 0xad; break;
        case 32: message = 0xb1; break;
        case 33: message = 0xb5; break;
        case 34: message = 0xb9; break;
        case 35: message = 0xbd; break;
        case 36: message = 0xc1; break;
        case 37: message = 0xc5; break;
        case 38: message = 0xc9; break;
        case 39: message = 0xcd; break;
        case 40: message = 0xd1; break;
        case 41: message = 0xd5; break;
        case 42: message = 0xd9; break;
        case 43: message = 0xdd; break;
        case 44: message = 0xe1; break;
        case 45: message = 0xe5; break;
        case 46: message = 0xe9; break;
        case 47: message = 0xed; break;
        case 48: message = 0xf1; break;
        case 49: message = 0xf5; break;
        case 50: message = 0xf9; break;
        case 51: message = 0xfd; break;
        case 52: message = 0x101; break;
        case 53: message = 0x105; break;
        case 54: message = 0x109; break;
        case 55: message = 0x10d; break;
        case 56: message = 0x111; break;
        case 57: message = 0x115; break;
        case 60: message = 0x119; break;
        case 61: message = 0x11d; break;
        case 62: message = 0x121; break;
        case 63: message = 0x125; break;
        case 64: message = 0x129; break;
        case 65: message = 0x12d; break;
        case 66: message = 0x131; break;
        case 67: message = 0x135; break;
        case 68: message = 0x139; break;
        case 69: message = 0x13d; break;
        case 70: message = 0x141; break;
        case 71: message = 0x145; break;
        case 72: message = 0x149; break;
        case 73: message = 0x14d; break;
        case 74: message = 0x151; break;
        case 75: message = 0x155; break;
        case 76: message = 0x159; break;
        case 77: message = 0x15d; break;
        case 78: message = 0x161; break;
        case 79: message = 0x165; break;
        case 80: message = 0x169; break;
        case 81: message = 0x16d; break;
        case 83: message = 0x171; break;
        case 84: message = 0x175; break;
        case 85: message = 0x179; break;
        case 86: message = 0x17d; break;
        case 87: message = 0x181; break;
        default: message = -1; break;
        }
        if (message == -1) {
            return 0;
        }
        return TextAPI::extractText(dst, size, type, message);
    }
    return 0;
}

// a member record's unk_20 as a text macro bit (0: 1, 1: 2, else 0; 0 outside 1-0xE7)
ARM int unkfunc_dqv_0203f064(int playerIndex)
{
    if (playerIndex > 0xe7) {
        return 0;
    }
    if (playerIndex < 1) {
        return 0;
    }
    MemberStore* member = &g_MemberStore[playerIndex];
    int value = member->unk_20;
    if (value == 0) {
        return 1;
    }
    if (value == 1) {
        return 2;
    }
    return 0;
}
