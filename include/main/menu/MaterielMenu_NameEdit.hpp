#pragma once
#include "main/menu/MenuBase.hpp"
#include "ov016/NameEditKeyboard/NameEditKeyboard.hpp"

// DQV: the name and message entry (DQIV's, with DQV's layout; ov019's object at 0x02185B98)
struct MaterielMenu_NameEdit : menu::MenuBase
{
    enum INPUT_TYPE {
        TYPE_NAME_EDIT = 0,
        TYPE_TOWN_NAME = 1,
        TYPE_MESSAGE = 2,
        TYPE_NULL = 3
    };
    // DQV: g_nameEditState, what the entry ended with
    enum STATE {
        STATE_NONE = 0,
        STATE_EDITING = 1,
        STATE_CANCEL = 2,
        STATE_NG = 3,
        STATE_OK = 4
    };

    menu::MenuItem menuItem_;           /* 0x1C */
    int language_;                      /* 0x80 */
    INPUT_TYPE inputType_;              /* 0x84 */
    int unk_88;                         /* 0x88 */
    int unk_8c;                         /* 0x8C */
    int blinkCount_;                    /* 0x90 */
    NameEditKeyboard keyboard_;         /* 0x94 */
    int closed_;                        /* 0xA8  DQV: set, the menu closes at its next update */
    int keepOnEmptyCancel_;             /* 0xAC  DQV: B with an empty name does not leave */

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setTownNameMode();
    void setMessageMode();
    void buildKeyLabels();
    int getPromptMessage();
    void drawMessageInput(int message);
    void drawNameInput(int message);
    void unkfunc_dqv_0202a7a0();                    // DQV: the input (DQIV's menuUpdate)
    void appendChar(int index, int code);
    void unkfunc_dqv_0202a8e4(int index, int code); // DQV: replaces the last character
    void deleteLastChar();
    int validateName();
    void onSpecialKey();
    void finishNameEdit(int state);
    void clearName();
    char* getNameUTF8();
    void buildNameLabels(int* label);
    int unpackCharCode(unsigned int code, char* buffer);
    void unkfunc_dqv_0202ac30(const char* text);    // DQV: the text to start from
    void unkfunc_dqv_0202ac90(int code);            // DQV: appends a character code
    int unkfunc_dqv_0202acc0();                     // DQV: a name's length (4 in Japan, else 8)
};

extern int g_nameEditState;                                     /* name edit: STATE */
extern int g_nameEditLength;                                    /* name edit: current length */
extern int g_nameEditMaxLength;                                 /* name edit: max length */
extern int g_nameEditLabels[];                                  /* name edit: characters */
