#pragma once
#include <globaldefs.h>
#include "main/dss/Camera.hpp"

// camera of the monster book 
struct BookCamera {
    UnkCamera camera_;                          // 0x00  DQV (DQIV: dss::DualCamera)

    static const float s_distanceF;             // 17.35

    BookCamera();
    ~BookCamera();
    static BookCamera* getSingleton();
    void initialize();
    void terminate();
    void draw();
    dss::Camera& getCamera() { return getSingleton()->camera_; }
};
