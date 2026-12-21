// Dragon Quest V: from DQIV-DECOMP's src/ov016/NameEditKeyboard/NameEditKeyboard.cpp, rewritten for
// DQV (in main, Thumb): the keys and characters are read from the dq5ds_keytable/keydata files,
// two pages each (hiragana/katakana in Japan, else the alphabet and a second page), and the
// Japanese pages have dakuten and handakuten keys
#include "ov016/NameEditKeyboard/NameEditKeyboard.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/UnkLanguage.hpp"

THUMB void NameEditKeyboard::init()
{
    index_ = 0;
    keyCount_ = 0x42;
    page_ = 0;
    int japanese;
    if (unkfunc_dqv_020464e8() == 1) {
        japanese = 1;
    } else {
        japanese = 0;
    }
    japanese_ = japanese;
    if (japanese_) {
        KeydataJhData::load();
        KeydataJkData::load();
        KeytableJhData::load();
        KeytableJkData::load();
        spaceCode_ = 0xe38080;
    } else {
        KeydataArphaData::load();
        KeydataDireData::load();
        KeytableArphaData::load();
        KeytableDireData::load();
        spaceCode_ = 0x20;
    }
}

THUMB void NameEditKeyboard::unkfunc_dqv_0202ad28()
{
    if (japanese_) {
        KeydataJhData::unload();
        KeydataJkData::unload();
        KeytableJhData::unload();
        KeytableJkData::unload();
    } else {
        KeydataArphaData::unload();
        KeydataDireData::unload();
        KeytableArphaData::unload();
        KeytableDireData::unload();
    }
}

THUMB int NameEditKeyboard::pressKey()
{
    switch (getKeyAction(index_)) {
    case 0:
        return getCurrentChar();
    case 4:
        return togglePage();
    }
    return 0x80000000;
}

THUMB int NameEditKeyboard::getCurrentChar()
{
    if (japanese_) {
        if (page_ == 0) {
            return KeydataJhData::get(index_)->code_;
        } else {
            return KeydataJkData::get(index_)->code_;
        }
    } else {
        if (page_ == 0) {
            return KeydataArphaData::get(index_)->code_;
        } else {
            return KeydataDireData::get(index_)->code_;
        }
    }
}

THUMB int NameEditKeyboard::getCharCode(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeydataJhData::get(index)->code_;
        } else {
            return KeydataJkData::get(index)->code_;
        }
    } else {
        if (page_ == 0) {
            return KeydataArphaData::get(index)->code_;
        } else {
            return KeydataDireData::get(index)->code_;
        }
    }
}

THUMB unsigned short NameEditKeyboard::getCharId(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeydataJhData::get(index)->id_;
        } else {
            return KeydataJkData::get(index)->id_;
        }
    } else {
        if (page_ == 0) {
            return KeydataArphaData::get(index)->id_;
        } else {
            return KeydataDireData::get(index)->id_;
        }
    }
}

THUMB unsigned int NameEditKeyboard::getCharCount()
{
    if (japanese_) {
        if (page_) {
            return KeydataJkData::s_table.count_;
        } else {
            return KeydataJhData::s_table.count_;
        }
    } else {
        if (page_) {
            return KeydataDireData::s_table.count_;
        } else {
            return KeydataArphaData::s_table.count_;
        }
    }
}

THUMB int NameEditKeyboard::getCodeById(int id)
{
    int count = getCharCount();
    for (int i = 0; i < count; i++) {
        if (id == getCharId(i)) {
            return getCharCode(i);
        }
    }
    return -1;
}

THUMB int NameEditKeyboard::getIndexById(int id)
{
    unsigned int count = getCharCount();
    for (unsigned int i = 0; i < count; i++) {
        if (id == getCharId(i)) {
            return i;
        }
    }
    return -1;
}

THUMB int NameEditKeyboard::unkfunc_dqv_0202b040(int code)
{
    unsigned int count = getCharCount();
    for (unsigned int i = 0; i < count; i++) {
        if (code == getCharCode(i)) {
            return i;
        }
    }
    togglePage();
    count = getCharCount();
    for (unsigned int i = 0; i < count; i++) {
        if (code == getCharCode(i)) {
            return i;
        }
    }
    return -1;
}

THUMB int NameEditKeyboard::isTextKey(int code)
{
    int text = 0;
    if (getKeyType(code) == 0 || getKeyChar(code) == getSpaceCode() || getKeyType(code) == 2 || getKeyType(code) == 3) {
        text = 1;
    }
    return text;
}

THUMB int NameEditKeyboard::getMarkedId(int id)
{
    if (unkfunc_dqv_0202b74c() == 2) {
        id += 100;
    }
    if (unkfunc_dqv_0202b74c() == 3) {
        id += 200;
    }
    return id;
}

THUMB int NameEditKeyboard::unkfunc_dqv_0202b0f4(int index, int code)
{
    if (japanese_ == 0) {
        return -1;
    }
    int toggled = 0;
    if (code != getCharCode(index)) {
        toggled = 1;
        togglePage();
    }
    int id = getUnmarkedId(index);
    if (id == -1) {
        if (toggled) {
            togglePage();
        }
        return id;
    }
    id = getCodeById(getMarkedId(id));
    if (toggled) {
        togglePage();
    }
    return id;
}

THUMB int NameEditKeyboard::getUnmarkedId(int index)
{
    int id = getCharId(index);
    if (japanese_ == 0) {
        return id;
    }
    switch (unkfunc_dqv_0202b74c()) {
    case 2:
        if (getCharId(index) > 200) {
            id -= 200;
        } else if (getCharId(index) > 100) {
            return -1;
        }
        break;
    case 3:
        if (getCharId(index) > 200) {
            return -1;
        }
        if (getCharId(index) > 100) {
            id -= 100;
        }
        break;
    }
    return id;
}

THUMB int NameEditKeyboard::unkfunc_dqv_0202b1c4(int index)
{
    if (japanese_ == 0) {
        return -1;
    }
    return getIndexById(getMarkedId(getUnmarkedId(index)));
}

THUMB int NameEditKeyboard::togglePage()
{
    if (page_ != 0) {
        page_ = 0;
    } else {
        page_ = 1;
    }
    return 0x80000000;
}

THUMB int NameEditKeyboard::moveUp()
{
    return moveCursor(0);
}

THUMB int NameEditKeyboard::moveDown()
{
    return moveCursor(1);
}

THUMB int NameEditKeyboard::moveLeft()
{
    return moveCursor(2);
}

THUMB int NameEditKeyboard::moveRight()
{
    return moveCursor(3);
}

THUMB int NameEditKeyboard::moveCursor(int direction)
{
    int i = 0;
    while (!isNeighbourKey(direction, i)) {
        i++;
    }
    index_ = i;
    return getKeyCode(i);
}

THUMB int NameEditKeyboard::getKeyId(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->id_;
        } else {
            return KeytableJkData::get(index)->id_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->id_;
        } else {
            return KeytableDireData::get(index)->id_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyUp(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->up_;
        } else {
            return KeytableJkData::get(index)->up_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->up_;
        } else {
            return KeytableDireData::get(index)->up_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyDown(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->down_;
        } else {
            return KeytableJkData::get(index)->down_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->down_;
        } else {
            return KeytableDireData::get(index)->down_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyLeft(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->left_;
        } else {
            return KeytableJkData::get(index)->left_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->left_;
        } else {
            return KeytableDireData::get(index)->left_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyRight(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->right_;
        } else {
            return KeytableJkData::get(index)->right_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->right_;
        } else {
            return KeytableDireData::get(index)->right_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyKind(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->type_;
        } else {
            return KeytableJkData::get(index)->type_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->type_;
        } else {
            return KeytableDireData::get(index)->type_;
        }
    }
}

THUMB int NameEditKeyboard::getKeyCode(int index)
{
    if (japanese_) {
        if (page_ == 0) {
            return KeytableJhData::get(index)->code_;
        } else {
            return KeytableJkData::get(index)->code_;
        }
    } else {
        if (page_ == 0) {
            return KeytableArphaData::get(index)->code_;
        } else {
            return KeytableDireData::get(index)->code_;
        }
    }
}

THUMB int NameEditKeyboard::unkfunc_dqv_0202b74c()
{
    return getKeyAction(index_);
}

THUMB int NameEditKeyboard::getKeyAction(int index)
{
    switch (getKeyKind(index)) {
    case 1:
        return 0;
    case 5:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 6:
        return 5;
    case 4:
        return 4;
    }
    return 6;
}

THUMB int NameEditKeyboard::isNeighbourKey(int direction, int index)
{
    switch (direction) {
    case 0:
        if (getKeyUp(index_) == getKeyId(index)) {
            return 1;
        }
        return 0;
    case 1:
        if (getKeyDown(index_) == getKeyId(index)) {
            return 1;
        }
        return 0;
    case 2:
        if (getKeyLeft(index_) == getKeyId(index)) {
            return 1;
        }
        return 0;
    case 3:
        if (getKeyRight(index_) == getKeyId(index)) {
            return 1;
        }
        return 0;
    }
    return 0;
}

THUMB int NameEditKeyboard::setCursorToKey(int code)
{
    for (int i = 0; i < 0x42; i++) {
        if (code == getKeyCode(i)) {
            index_ = i;
            return code;
        }
    }
    return 0;
}

THUMB int NameEditKeyboard::getKeyChar(int code)
{
    for (int i = 0; i < keyCount_; i++) {
        if (code == getKeyCode(i)) {
            return getCharCode(i);
        }
    }
    return 0;
}

THUMB int NameEditKeyboard::getKeyType(int code)
{
    for (int i = 0; i < keyCount_; i++) {
        if (code == getKeyCode(i)) {
            return getKeyAction(i);
        }
    }
    return 6;
}
