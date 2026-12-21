#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Camera.hpp"
#include "main/CameraControl/CameraControl.hpp"
#include "main/data/LevelData.hpp"
#include "ov003/btl/BattleCameraHoming.hpp"

// DQV: the battle's camera (src/ov000/btl/BattleCamera.cpp). Its moves are
// camera files run by up to sixteen camera controls at once, their moves added
// to the start position.
struct BattleCamera {
    UnkCamera normalCamera_;            // 0x000
    UnkCamera startCamera_;             // 0x070 DQV: the start view ("inicamera")
    dss::Fix32Vector3 initposition_;    // 0x0E0
    int enable_;                        // 0x0EC
    int camera1;                        // 0x0F0 (not used in DQV)
    int camera2;                        // 0x0F4 (not used in DQV)
    char file_[16];                     // 0x0F8
    char file2_[16];                    // 0x108
    BattleCameraHoming homing_;         // 0x118

    BattleCamera();
    ~BattleCamera();
    static BattleCamera* getSingleton();
    void initialize();
    void terminate();
    void reset();
    void executeForMap();
    void draw();
    void initCamera(int wait);
    void setCameraAnimation(unsigned short camera1, unsigned short camera2, unsigned short wait);
    void setHomingTarget(int drawCtrlId);
    dss::Camera* getCamera();

    // inline helper: the argument is evaluated before getSingleton() (matches BattleEffectUnit::setTarget)
    void setHomingRotateTime(int time) { homing_.setRotateTime(time); }
    void setHomingWaitTime(int time) { homing_.setWaitTime(time); }
};

// DQV: the camera files' names by the effects' camera numbers (a LevelDataTable)
struct BattleCameraFile {
    static LevelDataTable s_table;
    static void* s_buffer;
    static int s_arg;
    static const char* s_file;
    static unsigned int s_storage[0x100];

    static void load();                     // ExcelParamBis::setupBattle

    static char* get(int index) { return (char*)s_table.get(index, s_buffer, s_file, s_arg); }
};
