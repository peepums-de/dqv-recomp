// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleCamera.cpp, changed to DQV's:
// sixteen camera controls run at once (their moves add up) instead of two, the
// camera files' names come from a table, and a second camera keeps the start view
#pragma ipa file
#pragma thumb on
#include "ov003/btl/BattleCamera.hpp"

CameraControl livecamera[16];

THUMB BattleCamera::BattleCamera()
{
}

THUMB BattleCamera::~BattleCamera()
{
}

THUMB BattleCamera* BattleCamera::getSingleton()
{
    static BattleCamera m_singleton;
    return &m_singleton;
}

THUMB void BattleCamera::initialize()
{
    normalCamera_.setup();
    dss::Fix32Vector3 position(0.0f, 0.69f, 6.82f);
    normalCamera_.setPosition(position);
    normalCamera_.setFOV(0x6c3, 0xe80);
    normalCamera_.setFar(0x400000);
    normalCamera_.setFOV2(0x32);
    normalCamera_.m_noUpdate = 1;
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    normalCamera_.setScaleW(scaleW);
    reset();
    normalCamera_.applyCamera();
    setCameraAnimation(0x9b, 0, 0);

    startCamera_.setup();
    startCamera_.setPosition(position);
    startCamera_.setFOV(0x6c3, 0xe80);
    startCamera_.setFar(0x400000);
    startCamera_.setFOV2(0x32);
    startCamera_.m_noUpdate = 1;
    startCamera_.setScaleW(scaleW);
    dss::Vector3<short> angle;
    dss::Fix32Vector3 startPosition;
    livecamera[0].readCameraData("inicamera", 0);
    livecamera[0].moveCamera(startPosition, angle);
    startCamera_.setPosition(startPosition);
    startCamera_.setAngle(angle);
    startCamera_.applyCamera();
}

THUMB void BattleCamera::terminate()
{
    for (int i = 0; i < 16; i++) {
        livecamera[i].terminate();
    }
}

THUMB void BattleCamera::reset()
{
    dss::Vector3<short> angle;
    dss::Fix32Vector3 position;
    livecamera[0].readCameraData("inicamera", 0);
    livecamera[0].moveCamera(position, angle);
    normalCamera_.setPosition(position);
    normalCamera_.setAngle(angle);
    initposition_ = position;
    enable_ = 0;
}

THUMB void BattleCamera::executeForMap()
{
    dss::Vector3<short> rot;
    dss::Fix32Vector3 position;

    if (enable_ != 0) {
        for (int i = 0; i < 16; i++) {
            if (livecamera[i].isPlaying()) {
                dss::Vector3<short> angle;
                dss::Fix32Vector3 position2;
                livecamera[i].calc(position2, angle);
                dss::Vector3<short>& ini = livecamera[i].iniAngle_;
                angle.vx -= ini.vx;
                angle.vy -= ini.vy;
                angle.vz -= ini.vz;
                position2 -= livecamera[i].iniPosition_;
                rot.vx += angle.vx;
                rot.vy += angle.vy;
                rot.vz += angle.vz;
                position += position2;
            } else {
                livecamera[i].terminate();
            }
        }
    }
    normalCamera_.setAngle(rot);
    normalCamera_.setPosition(position + initposition_);
    normalCamera_.applyCamera();

    if (homing_.step_ != 0) {
        dss::Vector3short& current = normalCamera_.getAngle();
        rot.vx = current.vx;
        rot.vy = current.vy;
        rot.vz = current.vz;
        homing_.calculation(rot);
        normalCamera_.setAngle(rot);
    }
    normalCamera_.applyCamera();
}

THUMB void BattleCamera::draw()
{
}

THUMB void BattleCamera::initCamera(int wait)
{
    for (int i = 0; i < 16; i++) {
        if (!livecamera[i].isPlaying()) {
            livecamera[i].readCameraData(file_, 1);
            livecamera[i].initCameraControl(normalCamera_.getPosition(), normalCamera_.getAngle());
            livecamera[i].wait_ = 0;
            break;
        }
    }
    for (int j = 0; j < 16; j++) {
        if (!livecamera[j].isPlaying()) {
            livecamera[j].readCameraData(file2_, 1);
            livecamera[j].initCameraControl(normalCamera_.getPosition(), normalCamera_.getAngle());
            livecamera[j].wait_ = wait;
            break;
        }
    }
    enable_ = 1;
}

THUMB void BattleCamera::setCameraAnimation(unsigned short camera1, unsigned short camera2, unsigned short wait)
{
    if (camera1 >= BattleCameraFile::s_table.count_) {
        camera1 = 14;
    }
    if (camera2 >= BattleCameraFile::s_table.count_) {
        camera2 = 14;
    }
    dss::strcpy(file_, BattleCameraFile::get(camera1));
    dss::strcpy(file2_, BattleCameraFile::get(camera2));
    initCamera(wait);
}

THUMB void BattleCamera::setHomingTarget(int drawCtrlId)
{
    homing_.setup(initposition_, drawCtrlId);
}

THUMB dss::Camera* BattleCamera::getCamera()
{
    return &normalCamera_;
}
