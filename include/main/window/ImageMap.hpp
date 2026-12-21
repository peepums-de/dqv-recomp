#pragma once
#include <globaldefs.h>

namespace window {
    struct ImageMap {
        ImageMap();
        ~ImageMap();
        virtual void open() = 0;
        virtual void close() = 0;
        virtual int isOpen() = 0;
        virtual int isClose() = 0;
        virtual int isEnable();
        virtual void openBlack();               // DQV: defined in ImageMap.cpp (DQIV: inline)
        virtual void closeBlack();
        virtual void cleanup();
    };
}
