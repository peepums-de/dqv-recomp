// Dragon Quest V (no DQIV counterpart; the names are ours): checks of a
// name typed in (see the header)
#include "main/text/DqvNameCheck.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/MemberStore.hpp"

THUMB bool isDefaultName(const char* name)
{
    if (isNameOf(name, 2)) {
        return true;
    }
    if (isNameOf(name, 3)) {
        return true;
    }
    if (isNameOf(name, 4)) {
        return true;
    }
    if (isNameOf(name, 5)) {
        return true;
    }
    if (isNameOf(name, 6)) {
        return true;
    }
    if (isNameOf(name, 7)) {
        return true;
    }
    if (isNameOf(name, 8)) {
        return true;
    }
    if (isNameOf(name, 9)) {
        return true;
    }
    if (isNameOf(name, 10)) {
        return true;
    }
    if (isNameOf(name, 11)) {
        return true;
    }
    if (isNameOf(name, 12)) {
        return true;
    }
    if (isNameOf(name, 15)) {
        return true;
    }
    if (isNameOf(name, 0x3b)) {
        return true;
    }
    if (isNameOf(name, 0x52)) {
        return true;
    }
    return false;
}

THUMB int isNameOf(const char* name, int playerIndex)
{
    char text[0x200];
    TextAPI::extractText(text, sizeof(text), 0x50000000, playerIndex + 0x1f4);
    if (dss::strcmp(name, text) == 0) {
        return 1;
    }
    return 0;
}

THUMB bool isRepeatedChar(const char* name)
{
    if (TextAPI::m_lang != 0) {
        return false;
    }
    int count = 0;
    Utf8Iterator it;
    it.setText(name);
    unsigned short first = it.getChar();
    if (first) {
        unsigned short c;
        do {
            c = it.getChar();
            it.nextChar();
            if (c != first) {
                break;
            }
            count++;
            if (count >= 4) {
                return true;
            }
        } while (c != 0);
    }
    return false;
}

THUMB int isNameUsed(const char* name)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int used = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (dss::strcmp(g_MemberStore[status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_].name_, name) == 0) {
            used = 1;
            break;
        }
    }
    if (!used) {
        for (int i = 0; i < 0x10; i++) {
            if (isMemberStoreAtLuida(i) == 1 && dss::strcmp(g_MemberStore[i].name_, name) == 0) {
                used = 1;
                break;
            }
        }
    }
    if (!used) {
        for (int i = 0x10; i < 0x58; i++) {
            if (isMemberStoreAtJisan(i) == 1 && dss::strcmp(g_MemberStore[i].name_, name) == 0) {
                used = 1;
                break;
            }
        }
    }
    return used;
}
