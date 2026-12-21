#pragma once
#include "main/window/InputControl.hpp"
#include "main/window/ImageMap.hpp"
#include "main/window/ShoplistControl.hpp"

namespace window {
    struct MapControl : InputControl {
        enum {
            TOWNMAP_WAIT_OPEN = 0,
            TOWNMAP_VIEWING = 1,
            TOWMMAP_WAIT_CLOSE = 2,
            TOWNMAP_MESSAGE = 3,
        };
        // DQV's states: the map opens a few frames after setup and the
        // control ends in MAP_CLOSED instead of handing over to a phase
        enum {
            MAP_DELAY = 0,
            MAP_WAIT_OPEN = 1,
            MAP_VIEWING = 2,
            MAP_WAIT_CLOSE = 3,
            MAP_MESSAGE = 4,
            MAP_CLOSED = 5,
        };

        ImageMap* imageMap_;                    // 0x08
        int openDelay_;                         // 0x0C DQV: frames before the map opens

        virtual void execute();
        virtual int getPhase();
        virtual void setup();
        void initialize();
        void registImageMap(ImageMap* imageMap);
        void openMap();
        void closeMap();
        void showMapMessage();
        void closeMapMessage();
        bool isClosed();                        // DQV
        ~MapControl();
    };
}

extern window::MapControl data_020dc02c;        // DQV: the town map's control
extern window::ShoplistControl data_020dc048;    // DQV: the town's shop list control
