#pragma once
#include "globaldefs.h"
#include "main/data/DataObject.hpp"
#include "main/object/DSSAObject.hpp"

struct TextureObject;

// DQV: the lottery's draw in town (data/fukubiki): ov031's lottery menu
// starts it with the prize; a ball animation (fukubiki_%02d.dssa) plays,
// then the prize's (fukubiki_1%d.dssa). ov001 0x0214E4EC-0x0214E7F4.
struct DqvTownUnk0214e56c {
    DataObject textureData_;                    // 0x000
    TextureObject* texture_;                    // 0x010
    DataObject ballData_;                       // 0x014
    DSSAScreenObject ball_;                     // 0x024
    DataObject prizeData_;                      // 0x0C0
    DSSAScreenObject prize_;                    // 0x0D0
    int end_;                                   // 0x16C  1 while not drawing
    int enable_;                                // 0x170  the objects are set up
    int prizeNo_;                               // 0x174
    int counter_;                               // 0x178  frames since the start (up to 0x31)
    int waitCounter_;                           // 0x17C  frames the prize has shown
    int se_;                                    // 0x180

    DqvTownUnk0214e56c();
    ~DqvTownUnk0214e56c();
    void start(int prize);       // starts it (ov031)
    void execute();                // a frame (TownStageManager::execute)
    void loadTexture();
    void setupObjects(int prize);
    void cleanupObjects();
    void unloadTexture();
    void draw();
};
DqvTownUnk0214e56c* unkfunc_dqv_0214e56c();     // a singleton
