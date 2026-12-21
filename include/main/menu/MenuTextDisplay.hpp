#pragma once
#include <globaldefs.h>
#include "main/menu/MenuDisplay.hpp"
#include "main/dss/BgBuffer.hpp"

// One line of text drawn as sprites (g_MenuDisplays.texts_: message window lines and name plate)
struct MenuTextDisplay : MenuDisplay {
    // offsets: DQV's (DQIV has no charCodes_ or text_, its counts follow charWidths_)
    unsigned char charWidths_[0x100];           // 0x030
    unsigned short charCodes_[0x100];           // 0x130  DQV: the characters, filled by setText
    char text_[0x62];                           // 0x330  DQV: the text (UTF-8), kept by setText
    int unk_dqv_394;                            // 0x394  DQV: statePrint's print delay stops below this count
    int textOffset_;                            // 0x398  DQV: x shift of a centred text
    int visibleWidth_;                          // 0x39C
    int visibleCount_;                          // 0x3A0
    int width_;                                 // 0x3A4
    int count_;                                 // 0x3A8
    int xlu_;                                   // 0x3AC
    BgCharBuffer char_;                         // 0x3B0
    char charData_[0x800];                      // 0x3C0
    int frame_;                                 // 0xBC0  draw the frame
    int frameWidth_;                            // 0xBC4
    int unk_95c;                                // 0xBC8  (DQIV 0x95C)
    int palette_;                               // 0xBCC
    int priority_;                              // 0xBD0
    int timer_;                                 // 0xBD4
    // size 0xBD8

    MenuTextDisplay();
    virtual void setup(int id);
    virtual void update(OamBuffer* main, OamBuffer* sub);
    virtual void execute(OamBuffer* main, OamBuffer* sub);
    virtual void draw(OamBuffer* main, OamBuffer* sub);
    void drawHiddenMask(OamBuffer* oam, int x, int y, int width, int height);
    void setText(int font, const char* text, int x, int y, int clear, int center);  // DQV: center in 240 px
    int setFramedText(int font, const char* text, int priority, int flag);
    void setVisibleCount(int count);
    void setVisibleWidth(int width);
    int getVisibleCount();
    int getCharCount();
    int getTextWidth();
    void clearScrolledLines(int scroll);
    void setTranslucent(int flag);
    void drawFrameSprite32(OamBuffer* oam, int x, int y, int chr);
    void drawFrameSprite16(OamBuffer* oam, int x, int y, int chr);
    void drawFrameSprite8x16(OamBuffer* oam, int x, int y, int chr);  // DQV
    void keepText(const char* text);            // DQV: copy into text_
};

