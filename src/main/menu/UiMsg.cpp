// Dragon Quest V: from DQIV-DECOMP's src/main/menu/UiMsg.cpp, changed to DQV's
#include "main/menu/UiMsg.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuDisplays.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/DssUtils.hpp"

// declared in this order so sp2p2 lays them out as DQV has them
static unsigned char s_msgSndDefault;  // DQV: the sound once the queue is used up
static int s_windowType;
static int s_lang;
static int s_msgCur;
int s_msgCount;
MessageWindow* s_draw;
static int s_msgSndCur;
static int s_msgQue[16];
static unsigned char s_msgSndQue[33];

THUMB void ui_MsgSystemInit()
{
    s_draw = &g_MenuDisplays.message_;
    ui_MsgSndSet(0x39);
}

THUMB void ui_MsgSetup(eMessageWindow type, int lang)
{
    if (type != TALK_MESSAGE_WINDOW) {
        ui_MsgSndSet(0x39);
    }
    s_windowType = type;
    s_lang = lang;
    s_msgCur = 0;
    s_msgCount = 0;
    for (int i = 0; i < 16; i++) {
        s_msgQue[i] = 0;
    }
}

THUMB void ui_MsgAdd(int strNo)
{
    ui_MsgAddId(strNo);
}

THUMB int ui_MsgAddSerial(int no)  // DQV: returns how many were added
{
    int count = 0;
    if (ui_MsgIsQueued(no) != 0) {
        return count;
    }
    ui_MsgAddId(no);
    ui_MsgAddWaitTrigger();
    no++;
    count++;
    while (1) {
        if (TextAPI::isExistMessage(no) == 0) {
            break;
        }
        if (ui_MsgIsQueued(no) == 0) {
            ui_MsgAddId(no);
            ui_MsgAddWaitTrigger();
        }
        no++;
        count++;
    }
    return count;
}

THUMB void ui_MsgAdd(const char* str)
{
    char buf[0x400];
    char name[0x80];
    s_msgQue[s_msgCount++] = 99999999;
    int snd = ui_MsgSndGet();
    buf[0] = 0x1b;
    buf[1] = '0';
    name[0] = 0;
    if (*(const unsigned char*)str == '@') {
        convertSjisToUtf8(buf + 2, 0x3fe, str + 1);
    } else {
        dss::strcpy_s(buf + 2, 0x3fe, (char*)str);
    }
    TextAPI::getMessageSound();
    if (snd == 0x39) {
        snd = '0';
    }
    buf[1] = snd;
    if (s_msgCur == 0) {
        s_draw->openWindow(s_windowType, name, buf);
    } else {
        s_draw->addText(buf);
    }
    s_msgCur++;
}

THUMB void ui_MsgAddWaitTrigger()
{
    ui_MsgOpenIfFirst();
    s_draw->addWaitKey();
}

THUMB void ui_MsgAddWait()
{
    ui_MsgOpenIfFirst();
    s_draw->addWaitProg();
}

THUMB void ui_MsgDrawYesNo()
{
    g_MenuDisplays.yesNo_.setEnable(1);
}

THUMB void ui_MsgSetYesNoCursor(int cursor)
{
    g_MenuDisplays.yesNo_.setCursor(cursor);
}

THUMB void ui_MsgAddId(int strNo)
{
    char buf[0x400];
    char name[0x80];
    s_msgQue[s_msgCount++] = strNo;
    int snd = ui_MsgSndGet();
    buf[0] = 0x1b;
    buf[1] = '0';
    TextAPI::getMessage(buf + 2, 0x400, name, 0x80, strNo);
    TextAPI::getMessageSound();
    if (snd == 0x39) {  // DQV: no voice chosen by the speaker's name
        snd = '0';
    }
    buf[1] = snd;
    if (s_msgCur == 0) {
        s_draw->openWindow(s_windowType, "", "");
        s_draw->addText("\x1b" "A");
        s_draw->addText(buf);
        s_draw->clearNames();
    } else {
        s_draw->addText("\x1b" "A");
        s_draw->addText(buf);
    }
    s_draw->addName(name);
    s_msgCur++;
}

THUMB void ui_MsgOpenIfFirst()
{
    if (s_msgCur == 0) {
        s_draw->openWindow(s_windowType, "", "");
        s_msgCur++;
    }
}

THUMB int ui_MsgIsQueued(int no)
{
    for (int i = 0; i < s_msgCount; i++) {
        if (no == s_msgQue[i]) {
            return 1;
        }
    }
    return 0;
}

THUMB void ui_MsgSndSet(int no)
{
    s_msgSndCur = 0;
    for (int i = 0; i < 32; i++) {
        s_msgSndQue[i] = no;
    }
    s_msgSndQue[32] = 0x39;
    s_msgSndDefault = no;  // DQV
}

THUMB void ui_MsgSndSet(int* pms)
{
    int i = 0;
    while (*pms != 0x39) {
        s_msgSndQue[i++] = *pms++;
    }
    s_msgSndQue[i] = 0x39;
    s_msgSndCur = 0;
}

THUMB int ui_MsgSndGet()
{
    int snd = s_msgSndQue[s_msgSndCur];
    if (snd != 0x39) {
        s_msgSndCur++;
        return snd;
    }
    return s_msgSndDefault;  // DQV
}
