#pragma once
#include <globaldefs.h>
#include "main/global/DemoPart.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/Sprite2D.hpp"

struct TextureObject;

// DQV: the ending's last picture, played as 181 pictures
// data/ending/fin/fin_000.tex.lz to fin_180, one every other frame (src/main/part/DqvEndingFinPart.cpp,
// main 0x0208AE38-0x0208B00A; a singleton, unkfunc_dqv_0208ae8c)
struct DqvEndingFinPart : DemoPart {
    int active_;                                // 0x04
    int frame_;                                 // 0x08  the next picture
    LZDataObject picture_;                      // 0x0C  the picture loaded
    Sprite2D sprite_;                           // 0x1C
    TextureObject* pictureTexture_;             // 0x54
    LZDataObject textureData_;                  // 0x58  the texture shown (the first picture's)
    TextureObject* texture_;                    // 0x68

    DqvEndingFinPart();
    ~DqvEndingFinPart();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
    void update();                              // the next picture into the texture
    int isEnd();                                // 0x0208AFFC (the ending's script command waits for it)
};
