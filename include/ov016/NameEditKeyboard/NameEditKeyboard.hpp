#pragma once
#include "globaldefs.h"

// one key of the name entry keyboard: neighbour keys for the d-pad and what the key does (DQIV's)
struct NameEditKey {
    int id_;            // 0x00
    int up_;            // 0x04
    int down_;          // 0x08
    int left_;          // 0x0C
    int right_;         // 0x10
    int type_;          // 0x14  0: character, 2: change page, 6: none
    int code_;          // 0x18
};

// character written by a key of the current keyboard page (DQIV's)
struct NameEditChar {
    int id_;            // 0x00
    int code_;          // 0x04  UTF-8 bytes
};

// d-pad cursor of the name entry keyboard (MaterielMenu_NameEdit + 0x94), DQV's: the keys and
// characters come from the dq5ds_keytable/keydata files (Japanese: hiragana and katakana pages,
// else the alphabet and a second page)
struct NameEditKeyboard {
    int index_;                     // 0x00
    int page_;                      // 0x04
    int japanese_;                  // 0x08  the Japanese ROM
    int keyCount_;                  // 0x0C  66
    int spaceCode_;                 // 0x10  0x20, or the full-width space in Japan

    void init();
    void unkfunc_dqv_0202ad28();                    // when the entry ends: unloads the files
    int pressKey();
    int getCurrentChar();
    int getCharCode(int index);
    unsigned short getCharId(int index);
    unsigned int getCharCount();
    int getCodeById(int id);
    int getIndexById(int id);
    int unkfunc_dqv_0202b040(int code);             // the key index of a character code
    int isTextKey(int code);                        // labelled with its text
    int getMarkedId(int id);
    int unkfunc_dqv_0202b0f4(int index, int code);  // the code after a (han)dakuten key, or -1
    int getUnmarkedId(int index);
    int unkfunc_dqv_0202b1c4(int index);            // the key index after it
    int togglePage();
    int moveUp();
    int moveDown();
    int moveLeft();
    int moveRight();
    int moveCursor(int direction);
    int getKeyId(int index);
    int getKeyUp(int index);
    int getKeyDown(int index);
    int getKeyLeft(int index);
    int getKeyRight(int index);
    int getKeyAction(int index);
    int getKeyCode(int index);
    int unkfunc_dqv_0202b74c();                     // what the current key does (1 delete, 2/3 marks, 5 end)
    int getKeyKind(int index);
    int isNeighbourKey(int direction, int index);
    int setCursorToKey(int code);
    int getKeyChar(int code);
    int getKeyType(int code);
    int getSpaceCode() { return spaceCode_; }
};
