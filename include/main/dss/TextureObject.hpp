#pragma once
#include <globaldefs.h>
#include "main/dss/DssCore.hpp"

// texture file of the dss engine: texture + palette (+ second palette for the types 1 and 2), loaded in VRAM
struct TextureObject {
    unsigned char unk_00[0x14];                 // 0x00
    volatile int flags_;                        // 0x14 bit 0: loaded in VRAM
    int type_;                                 // 0x18 type
    int unk_1c;                                 // 0x1C
    int texFormat_;                                 // 0x20 texture format
    int sizeS_;                                 // 0x24 width (GX size S)
    int sizeT_;                                 // 0x28 height (GX size T)
    int unk_2c;                                 // 0x2C
    unsigned int texSize_;                        // 0x30 texture size
    int texData_;                                 // 0x34 texture data (file offset, then address)
    unsigned int plttSize_;                        // 0x38 palette size
    int plttData_;                                 // 0x3C palette data (file offset, then address)
    int texVramKey_;                                 // 0x40 texture VRAM handle
    int plttVramKey_;                                 // 0x44 palette VRAM handle
    int texAddr_;                                 // 0x48 texture VRAM address
    int plttAddr_;                                 // 0x4C palette VRAM address
    unsigned int unk_50;                        // 0x50 second texture size
    int unk_54;                                 // 0x54 second texture data
    unsigned int subPlttSize_;                        // 0x58 second palette size
    int subPlttData_;                                 // 0x5C second palette data
    int unk_60;                                 // 0x60
    int subPlttVramKey_;                                 // 0x64 second palette VRAM handle
    int unk_68;                                 // 0x68
    int subPlttAddr_;                                 // 0x6C second palette VRAM address

    TextureObject();
    ~TextureObject();
    void freeVram();                    // free the VRAM
    void setupVram(int flag);        // DQV: load into VRAM once
    void relocate();                            // DQV: file offsets to addresses, sizes rounded up
    void allocVram();                    // allocate the VRAM
    void transferToVram(int flag);            // transfer to the VRAM
    void transferFrom(TextureObject* src, int flag);    // transfer the data of another texture
    int getTexAddr();                     // texture address
    int getTexData();                     // texture data
    int getPlttAddr();                     // palette address
    int getPlttData();                     // palette data
    int getPlttSize();                     // palette size
    void setTexImageParam();                    // G3 texture parameters (repeat)
    void setTexImageParamNoTransparent();                    // G3 texture parameters
    void setTexPlttBase();                    // G3 palette base
    void setSubTexImageParam();                    // G3 texture parameters of the second texture
    void setSubTexPlttBase();                    // G3 palette base of the second palette
    int getWidth();                     // width
    int getHeight();                     // height
};

void disableTexture();                        // G3 no texture
