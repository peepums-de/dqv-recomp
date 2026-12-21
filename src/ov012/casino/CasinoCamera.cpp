// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/CasinoCamera.cpp, changed to DQV's
// (Thumb; the statics declared in another order). Overlay 12 starts with a two-byte
// stub at 0x02128060 that is not this file's.
#pragma ipa file

#include "ov009/casino/CasinoCamera.hpp"

THUMB CasinoCamera::CasinoCamera()
{
}

THUMB CasinoCamera::~CasinoCamera()
{
}

THUMB CasinoCamera* CasinoCamera::getSingleton()
{
    static CasinoCamera m_singleton;
    return &m_singleton;
}

static const float CASINO_CAMERA_DISTANCE = 45.0f;
// DQV declares the statics in this order (mwcc's size sort of the file's
// objects gives DQV's .data and .bss layout only from it)
#pragma explicit_zero_data on
static short cameraAngleZ = 0;
static const dss::Fix32Vector3 position(0, 0, -4);
static short cameraAngleY = 0;
static short cameraAngleX = -13835;
#pragma explicit_zero_data reset
static short cameraDirOffset = 1456;
static dss::Vector3<short> default_angle(cameraAngleX, cameraAngleY, cameraAngleZ);
static dss::Fix32 distance(CASINO_CAMERA_DISTANCE);
static dss::Fix32 offset(2L);
static short cameraFov = 10;

THUMB void CasinoCamera::initialize()
{
    camera_.m_camera0.setup();
    camera_.m_camera1.setup();
    camera_.setTarget(position, 0);
    camera_.setDistance(distance);
    camera_.setRotXYZ(default_angle);
    camera_.setOffset(offset);
    camera_.m_dirOffset = cameraDirOffset;
    camera_.m_cameraNo = 1;
    camera_.unk_d0 = 0;
    camera_.unk_d4 = 0;
    short fov = cameraFov;
    camera_.m_camera0.setFOV2(fov);
    camera_.m_camera1.setFOV2(fov);
}

THUMB void CasinoCamera::terminate()
{
}

THUMB void CasinoCamera::draw()
{
    camera_.applyCamera();
}
