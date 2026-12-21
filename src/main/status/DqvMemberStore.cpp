// Dragon Quest V: the members' saved records (main 0x0203E4B4-0x0203EAA4, DQV's own;
// the file name is ours). g_MemberStore holds 232 records: the people
// (1-15) and three for each of the 72 monster kinds that can join
// (0x10-0x57). Per kind a counter byte (data_020ef1dc: the next copy in its
// high nibble, the copies in use as bits below) picks the record a joining
// monster gets; per record a flag byte says it is in use, kept or waiting.
// The function names are ours, from what they do (extern "C" as the callers
// declare them); "Luida" is the bar's flag (2), "Jisan" the monster keeper's (4).
#pragma ipa file
#include <globaldefs.h>
// the inline functions the headers give (the flags' constructor) and the
// array constructor and destructor are Thumb
THUMB
#include "main/status/MemberStore.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/DqvNameCheck.hpp"

extern unsigned char data_020ef1dc[0x58];       // the counters, by kind

// MemberStore's, not named yet (main 0x02032770-)


MemberStore g_MemberStore[0xe8];
dss::BitFlag<unsigned char> data_020df6d4[0xe8];   // per record: 1 in use, 2 and 4 the bar's and the keeper's

THUMB void unkfunc_dqv_0203e4b4(int reload)
{
    for (int i = 0; i < 0x58; i++) {
        data_020ef1dc[i] = 0;
    }
    if (reload) {
        TextAPI::Init();
        TextAPI::update();
    }
    for (int i = 1; i < 0x10; i++) {
        g_MemberStore[i].setup(reload, i, i, 0);
    }
    for (int k = 0; k < 0x48; k++) {
        int kind = k + 0x10;
        int index = getMemberStoreBase(kind);
        g_MemberStore[index].setup(reload, kind, index, 0);
        g_MemberStore[index + 1].setup(reload, kind, index + 1, 1);
        g_MemberStore[index + 2].setup(reload, kind, index + 2, 2);
    }
    for (int i = 0; i < 0xe8; i++) {
        data_020df6d4[i].clear();
    }
    if (reload) {
        TextAPI::terminate();
    }
}

// the first of a kind's three records
extern "C" THUMB int getMemberStoreBase(int kind)
{
    return (kind - 0x10) * 3 + 0x10;
}

extern "C" THUMB int getMemberStoreNextCopy(int kind)
{
    return (data_020ef1dc[kind] >> 4) & 0xf;
}

extern "C" THUMB int getMemberStoreUsedCopies(int kind)
{
    return data_020ef1dc[kind] & 0xf;
}

extern "C" THUMB void setMemberStoreCounter(int kind, int next, int used)
{
    data_020ef1dc[kind] = (next << 4) + used;
}

// the record a monster of this kind would join in (-1: none free), the
// counter left as it is
extern "C" THUMB int peekMemberStoreRecord(int kind)
{
    int index = getMemberStoreBase(kind);
    int copy = 0;
    int next = getMemberStoreNextCopy(kind);
    int used = getMemberStoreUsedCopies(kind);
    for (int i = 0; i < 4; i++) {
        if (!((1 << next) & used)) {
            copy = next;
            break;
        }
        next = wrapInRange(next + 1, 0, 3);
    }
    wrapInRange(next + 1, 0, 3);
    if (!isMemberStoreInUse(index)) {
        g_MemberStore[index].setCopyName(kind, copy);
        g_MemberStore[index].setCopy(copy, 1);
        return index;
    }
    if (!isMemberStoreInUse(index + 1)) {
        g_MemberStore[index + 1].setCopyName(kind, copy);
        g_MemberStore[index + 1].setCopy(copy, 1);
        return index + 1;
    }
    if (!isMemberStoreInUse(index + 2)) {
        g_MemberStore[index + 2].setCopyName(kind, copy);
        g_MemberStore[index + 2].setCopy(copy, 1);
        return index + 2;
    }
    return -1;
}

// value, wrapped round into min-max
extern "C" THUMB unsigned int wrapInRange(unsigned int value, unsigned int min, unsigned int max)
{
    if (value > max) {
        return min;
    }
    if (value < min) {
        return max;
    }
    return value;
}

// a monster of this kind joins: its record (-1: none free), the counter
// moved on
extern "C" THUMB int takeMemberStoreRecord(int kind)
{
    int index = getMemberStoreBase(kind);
    int copy = 0;
    int next = getMemberStoreNextCopy(kind);
    int used = getMemberStoreUsedCopies(kind);
    for (int i = 0; i < 4; i++) {
        int bit = 1 << next;
        if (!(used & bit)) {
            used |= bit;
            copy = next;
            break;
        }
        next = wrapInRange(next + 1, 0, 3);
    }
    setMemberStoreCounter(kind, wrapInRange(next + 1, 0, 3), used);
    if (!isMemberStoreInUse(index)) {
        g_MemberStore[index].setCopyName(kind, copy);
        setMemberStoreInUse(index, 1);
        g_MemberStore[index].setCopy(copy, 1);
        return index;
    }
    if (!isMemberStoreInUse(index + 1)) {
        g_MemberStore[index + 1].setCopyName(kind, copy);
        setMemberStoreInUse(index + 1, 1);
        g_MemberStore[index + 1].setCopy(copy, 1);
        return index + 1;
    }
    if (!isMemberStoreInUse(index + 2)) {
        g_MemberStore[index + 2].setCopyName(kind, copy);
        setMemberStoreInUse(index + 2, 1);
        g_MemberStore[index + 2].setCopy(copy, 1);
        return index + 2;
    }
    return -1;
}

// the member leaves for good: the record is freed (and filled anew, but
// for kinds 0x10 and 0x11)
extern "C" THUMB void freeMemberStoreRecord(int index)
{
    setMemberStoreInUse(index, 0);
    int kind = g_MemberStore[index].charaIndex_;
    int next = getMemberStoreNextCopy(kind);
    int used = getMemberStoreUsedCopies(kind);
    used &= ~(1 << g_MemberStore[index].getCopy());
    setMemberStoreCounter(kind, next, used);
    g_MemberStore[index].setCopy(-1, 0);
    if (kind != 0x11 && kind != 0x10) {
        resetMemberStoreRecord(index);
    }
}

// the records in use
THUMB int countMemberStoreInUse()
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreInUse(i)) {
            count++;
        }
    }
    return count;
}

// the records in use but for kinds 0x10, 0x11, 0x52, 0x3A and 0x3B
THUMB int countMemberStoreInUseExceptStory()
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        int index = getMemberStoreBase(0x10);
        if (index == i || index + 1 == i || index + 2 == i) {
            continue;
        }
        index = getMemberStoreBase(0x11);
        if (index == i || index + 1 == i || index + 2 == i) {
            continue;
        }
        index = getMemberStoreBase(0x52);
        if (index == i || index + 1 == i || index + 2 == i) {
            continue;
        }
        index = getMemberStoreBase(0x3a);
        if (index == i || index + 1 == i || index + 2 == i) {
            continue;
        }
        index = getMemberStoreBase(0x3b);
        if (index == i || index + 1 == i || index + 2 == i) {
            continue;
        }
        if (isMemberStoreInUse(i)) {
            count++;
        }
    }
    return count;
}

// the n-th record in use (-1: none)
extern "C" THUMB int getMemberStoreInUse(int n)
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreInUse(i)) {
            if (n == count) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

// the kind's records in use
extern "C" THUMB int countMemberStoreKindInUse(int kind)
{
    int index = getMemberStoreBase(kind);
    int count = 0;
    if (isMemberStoreInUse(index)) {
        count++;
    }
    if (isMemberStoreInUse(index + 1)) {
        count++;
    }
    if (isMemberStoreInUse(index + 2)) {
        count++;
    }
    return count;
}

// the record filled anew
extern "C" THUMB void resetMemberStoreRecord(int index)
{
    g_MemberStore[index].setup(0, g_MemberStore[index].charaIndex_, index, 0);
}

extern "C" THUMB int countMemberStoreAtJisan()
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreAtJisan(i)) {
            count++;
        }
    }
    return count;
}

extern "C" THUMB int getMemberStoreAtJisan(int n)
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreAtJisan(i)) {
            if (n == count) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

extern "C" THUMB int countMemberStoreAtLuida()
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreAtLuida(i)) {
            count++;
        }
    }
    return count;
}

extern "C" THUMB int getMemberStoreAtLuida(int n)
{
    int count = 0;
    for (int i = 0; i < 0xe8; i++) {
        if (isMemberStoreAtLuida(i)) {
            if (n == count) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

extern "C" THUMB void setMemberStoreInUse(int index, int flag)
{
    if (flag) {
        data_020df6d4[index].flag_ |= 1;
    } else {
        data_020df6d4[index].flag_ &= ~1;
    }
}

extern "C" THUMB int isMemberStoreInUse(int index)
{
    return data_020df6d4[index].check(1);
}

extern "C" THUMB void setMemberStoreAtLuida(int index, int flag)
{
    if (flag) {
        data_020df6d4[index].flag_ |= 2;
    } else {
        data_020df6d4[index].flag_ &= ~2;
    }
}

THUMB int isMemberStoreAtLuida(int index)
{
    if (data_020df6d4[index].check(2)) {
        return 1;
    }
    return 0;
}

extern "C" THUMB void setMemberStoreAtJisan(int index, int flag)
{
    if (flag) {
        data_020df6d4[index].flag_ |= 4;
    } else {
        data_020df6d4[index].flag_ &= ~4;
    }
}

THUMB int isMemberStoreAtJisan(int index)
{
    if (data_020df6d4[index].check(4)) {
        return 1;
    }
    return 0;
}

