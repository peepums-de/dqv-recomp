// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MaterielMenu_NameEdit.cpp, changed to DQV's
// (DQV's layout and keyboard; the entry no longer opens the next menu itself: it closes and leaves
// g_nameEditState for the menu that opened it; a name can start from a text (unkfunc_dqv_0202ac30)
// and comes out through the text iterators with DQV's special characters)
#pragma ipa file
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/UnkLanguage.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/status/GameStatus.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDrawExtra.hpp"

int g_nameEditMaxLength;
int g_nameEditLength;
int s_nameEditCharCodes[45];
int s_nameEditIndices[45];
int g_nameEditLabels[45];
int s_nameEditKeyLabels[66];
int g_nameEditState;
char s_nameEditUtf8Buffer[0x8c];
char s_nameEditOutBuffer[0x8c];
char s_nameEditLabelBuffer[0xb8];
char s_nameEditKeyLabelBuffer[0x14c];

THUMB void MaterielMenu_NameEdit::menuSetup()
{
    g_nameEditState = STATE_NONE;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    keyboard_.init();
    unk_88 = 0;
    language_ = status::g_Game.language;
    inputType_ = TYPE_NAME_EDIT;
    g_nameEditMaxLength = unkfunc_dqv_0202acc0();
    closed_ = 0;
    keepOnEmptyCancel_ = 0;
}

THUMB void MaterielMenu_NameEdit::setTownNameMode()
{
    inputType_ = TYPE_TOWN_NAME;
    g_nameEditMaxLength = 9;
}

THUMB void MaterielMenu_NameEdit::setMessageMode()
{
    inputType_ = TYPE_MESSAGE;
    g_nameEditMaxLength = 45;
}

THUMB void MaterielMenu_NameEdit::menuExecute()
{
    if (closed_ == 0) {
        if (inputType_ == TYPE_MESSAGE) {
            MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP_MESSAGE(&menuItem_);
        } else {
            MenuTemplate_materiel::MATERIEL_KEYBOARD_JAP(&menuItem_);
        }
    }
}

THUMB void MaterielMenu_NameEdit::menuDraw()
{
    if (closed_ != 0) {
        return;
    }
    if (g_TownMenuMessage.isOpen()) {
        return;
    }
    buildNameLabels(g_nameEditLabels);
    int message = getPromptMessage();
    int type;
    if (inputType_ == TYPE_MESSAGE) {
        type = 1;
    } else {
        type = 0;
    }
    if (type) {
        drawMenuFrame(0, 0x48, 0x100, 0x78, 0x60);
        drawMessageInput(message);
    } else {
        drawMenuFrame(0x38, 0x10, 0xa0, 0x20, -1);
        drawNameInput(message);
    }
    if (redraw_) {
        for (int i = 0; i < 66; i++) {
            s_nameEditKeyLabels[i] = 0;
        }
        buildKeyLabels();
        drawNameEditCharTable(s_nameEditKeyLabels, type);
    }
    menuItem_.drawActive();
}

THUMB void MaterielMenu_NameEdit::buildKeyLabels()
{
    int pos = 0;
    int i;
    int* label = s_nameEditKeyLabels;
    for (i = 0; i < 66; i++) {
        char* buffer = &s_nameEditKeyLabelBuffer[pos];
        *label = (int)buffer;
        if (keyboard_.isTextKey(i)) {
            pos += unpackCharCode(keyboard_.getKeyChar(i), buffer);
            s_nameEditKeyLabelBuffer[pos] = 0;
            pos++;
        } else {
            *label = keyboard_.getKeyChar(i);
        }
        label++;
    }
}

THUMB int MaterielMenu_NameEdit::getPromptMessage()
{
    switch (inputType_) {
    case TYPE_MESSAGE:
        return 0xe00003c4;
    case TYPE_NAME_EDIT:
        return 0xe00002d0;
    case TYPE_TOWN_NAME:
        return 0xe00003c1;
    }
    return 0;
}

THUMB void MaterielMenu_NameEdit::drawMessageInput(int message)
{
    drawNameEditCommentField(g_nameEditLabels, g_nameEditLength);
    drawMenuFrame(0, 0, 0x100, 0x48, -1);
    drawCenteredMessage(&message, 8, 0x4a, 0xf0, 0x58);
}

THUMB void MaterielMenu_NameEdit::drawNameInput(int message)
{
    int blink = 0;
    if (blinkCount_ > 30) {
        blinkCount_ = 0;
    }
    if (blinkCount_ >= 15) {
        blink = 1;
    }
    blinkCount_++;
    drawNameEditField(language_, g_nameEditLabels, g_nameEditLength, g_nameEditMaxLength, blink, 0);
    drawMenuFrame(0, 0x30, 0x100, 0x78, 0x48);
    drawCenteredMessage(&message, 8, 0x4a, 0xf0, 0x2c);
}

THUMB void MaterielMenu_NameEdit::menuUpdate()
{
    if (closed_ != 0) {
        close();
        return;
    }
    if (g_nameEditState == STATE_NONE) {
        g_nameEditState = STATE_EDITING;
    }
    if (g_nameEditState == STATE_EDITING && !g_TownMenuMessage.isOpen()) {
        unkfunc_dqv_0202a7a0();
    }
}

THUMB void MaterielMenu_NameEdit::unkfunc_dqv_0202a7a0()
{
    int active = menuItem_.active_;
    int result = menuItem_.execInput();
    if (result != menu::MenuItem::MENUITEM_RESULT_NONE) {
        if (result == menu::MenuItem::MENUITEM_RESULT_OK) {
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            int code = keyboard_.pressKey();
            int index = keyboard_.index_;
            if (code & 0x80000000) {
                onSpecialKey();
            } else {
                appendChar(index, code);
            }
            redraw_ = 1;
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_CANCEL || result == menu::MenuItem::MENUITEM_RESULT_SUPERCANCEL) {
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            if (g_nameEditLength == 0) {
                if (keepOnEmptyCancel_ == 0) {
                    finishNameEdit(STATE_CANCEL);
                }
            } else {
                deleteLastChar();
                redraw_ = 1;
            }
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_CHANGE) {
            int move = active - menuItem_.active_;
            if (move == -1) {
                result = menu::MenuItem::MENUITEM_RESULT_RIGHT;
            }
            if (move == 1) {
                result = menu::MenuItem::MENUITEM_RESULT_LEFT;
            }
            if (move < -1) {
                result = menu::MenuItem::MENUITEM_RESULT_DOWN;
            }
            if (move > 1) {
                result = menu::MenuItem::MENUITEM_RESULT_UP;
            }
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_UP) {
            menuItem_.active_ = keyboard_.moveUp();
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_DOWN) {
            menuItem_.active_ = keyboard_.moveDown();
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_LEFT) {
            menuItem_.active_ = keyboard_.moveLeft();
        }
        if (result == menu::MenuItem::MENUITEM_RESULT_RIGHT) {
            menuItem_.active_ = keyboard_.moveRight();
        }
    } else if (dss::g_Pad.edge() & 8) {
        if (g_nameEditLength > 0) {
            menuItem_.active_ = keyboard_.setCursorToKey(0x41);
        }
    }
}

THUMB void MaterielMenu_NameEdit::appendChar(int index, int code)
{
    int max = g_nameEditMaxLength;
    if (g_nameEditLength < max) {
        g_nameEditLength++;
    }
    int length = g_nameEditLength;
    s_nameEditCharCodes[length - 1] = code;
    s_nameEditIndices[length - 1] = index;
    if (length == max) {
        menuItem_.active_ = keyboard_.setCursorToKey(0x41);
    }
}

THUMB void MaterielMenu_NameEdit::unkfunc_dqv_0202a8e4(int index, int code)
{
    int length = g_nameEditLength;
    if (length > 0) {
        s_nameEditCharCodes[length - 1] = code;
        s_nameEditIndices[length - 1] = index;
    } else {
        s_nameEditCharCodes[0] = code;
        s_nameEditIndices[0] = index;
    }
    if (length == g_nameEditMaxLength) {
        menuItem_.active_ = keyboard_.setCursorToKey(0x41);
    }
}

THUMB void MaterielMenu_NameEdit::deleteLastChar()
{
    if (g_nameEditLength > 0) {
        g_nameEditLength--;
        s_nameEditCharCodes[g_nameEditLength] = 0;
        s_nameEditIndices[g_nameEditLength] = 0;
    }
}

THUMB int MaterielMenu_NameEdit::validateName()
{
    int space = 1;
    int ng = 0;
    for (int i = 0; i < g_nameEditLength; i++) {
        getNameUTF8();
        int code = s_nameEditCharCodes[i];
        if (code != keyboard_.spaceCode_) {
            space = 0;
        }
    }
    if (space) {
        clearName();
        menuItem_.active_ = 0;
        keyboard_.setCursorToKey(0);
        return 0;
    }
    if (CheckBadWord(getNameUTF8())) {
        ng = 1;
    }
    if (inputType_ == TYPE_NAME_EDIT) {
        if (isNameTooWide(getNameUTF8())) {
            ng = 1;
        }
    }
    if (ng) {
        finishNameEdit(STATE_NG);
        return 0;
    }
    if (g_nameEditLength > 0) {
        return 1;
    }
    return 0;
}

THUMB void MaterielMenu_NameEdit::onSpecialKey()
{
    int code = s_nameEditCharCodes[0];
    int index = s_nameEditIndices[0];
    if (g_nameEditLength > 0) {
        code = s_nameEditCharCodes[g_nameEditLength - 1];
        index = s_nameEditIndices[g_nameEditLength - 1];
    }
    switch (keyboard_.unkfunc_dqv_0202b74c()) {
    case 1:
        deleteLastChar();
        break;
    case 5:
        if (validateName()) {
            finishNameEdit(STATE_OK);
        }
        break;
    case 2:
    case 3:
        if (g_nameEditLength > 0) {
            int newCode = keyboard_.unkfunc_dqv_0202b0f4(index, code);
            int newIndex = keyboard_.unkfunc_dqv_0202b1c4(index);
            if (newCode != -1) {
                unkfunc_dqv_0202a8e4(newIndex, newCode);
            }
        }
        break;
    }
}

THUMB void MaterielMenu_NameEdit::finishNameEdit(int state)
{
    keyboard_.unkfunc_dqv_0202ad28();
    close();
    g_nameEditState = state;
}

THUMB void MaterielMenu_NameEdit::clearName()
{
    for (int i = 0; i < 45; i++) {
        s_nameEditCharCodes[i] = (int)"@\x81\x40";
        s_nameEditIndices[i] = 0;
        g_nameEditLabels[i] = 0;
    }
    g_nameEditLength = 0;
}

THUMB char* MaterielMenu_NameEdit::getNameUTF8()
{
    int pos = 0;
    for (int i = 0; i < g_nameEditLength; i++) {
        pos += unpackCharCode(s_nameEditCharCodes[i], &s_nameEditUtf8Buffer[pos]);
    }
    s_nameEditUtf8Buffer[pos] = 0;
    convertUtf8ToSjisWork(s_nameEditUtf8Buffer);
    Utf8Iterator src;
    src.setText(s_nameEditUtf8Buffer);
    Utf8Iterator dst;
    dst.initBuffer(s_nameEditOutBuffer, 0x89);
    for (;;) {
        int c = src.getChar();
        src.nextChar();
        if (c == 0) {
            break;
        }
        switch (c) {
        case 0x24d5:
            c = 0x80;
            break;
        case 0x24d6:
            c = 0x81;
            break;
        case 0x24d7:
            c = 0x82;
            break;
        case 0x24d8:
            c = 0x83;
            break;
        case 0x24d9:
            c = 0x84;
            break;
        case 0x24c6:
            c = 0x85;
            break;
        }
        dst.putChar(c);
    }
    return s_nameEditOutBuffer;
}

THUMB void MaterielMenu_NameEdit::buildNameLabels(int* label)
{
    int pos = 0;
    for (int i = 0; i < g_nameEditLength; i++) {
        label[i] = (int)&s_nameEditLabelBuffer[pos];
        pos += unpackCharCode(s_nameEditCharCodes[i], &s_nameEditLabelBuffer[pos]);
        s_nameEditLabelBuffer[pos] = 0;
        pos++;
    }
}

THUMB int MaterielMenu_NameEdit::unpackCharCode(unsigned int code, char* buffer)
{
    int length = 0;
    for (int i = 3; i >= 0; i--) {
        unsigned char c = code >> (i * 8);
        if (c != 0) {
            buffer[length] = c;
            length++;
        }
    }
    return length;
}

THUMB void MaterielMenu_NameEdit::unkfunc_dqv_0202ac30(const char* text)
{
    const unsigned char* str = (const unsigned char*)text;
    int code = 0;
    int bytes = 0;
    for (int i = 0; str[i] != 0; i++) {
        unsigned char c = str[i];
        if ((c | 0x3f) == 0x3f) {
            bytes = 0;
        }
        if ((c | 0x1f) == 0xdf) {
            bytes = 1;
        }
        if ((c | 0xf) == 0xef) {
            bytes = 2;
        }
        if (bytes == 0) {
            code |= c;
        } else {
            code |= c << (bytes * 8);
        }
        if (--bytes < 0) {
            unkfunc_dqv_0202ac90(code);
            code = 0;
            bytes = 0;
        }
    }
    keyboard_.page_ = 0;
}

THUMB void MaterielMenu_NameEdit::unkfunc_dqv_0202ac90(int code)
{
    s_nameEditCharCodes[g_nameEditLength] = code;
    s_nameEditIndices[g_nameEditLength] = keyboard_.unkfunc_dqv_0202b040(code);
    g_nameEditLength++;
}

THUMB int MaterielMenu_NameEdit::unkfunc_dqv_0202acc0()
{
    if (unkfunc_dqv_020464e8() == 1) {
        return 4;
    }
    return 8;
}
