// Dragon Quest V: from DQIV-DECOMP's src/main/dss/FollowCamera.cpp, changed to DQV's
// (Thumb; the start angles are statics, the up vector turns with angle z)
#pragma ipa file
#include "main/dss/Camera.hpp"
#include "main/dss/Matrix43.hpp"
#include "nitro/fx/fx_trig.h"

static UnkCamera camera;

// camera constants shared with the DualCamera TU (same block there), unused here
static const dss::Fix32 s_unk0(0.0625f);
static const dss::Fix32 s_unk1(150L);
static const dss::Fix32 s_unk2(4L);
static const dss::Fix32 s_unk3(4L);
static const dss::Fix32 s_unk4(-4L);

#pragma explicit_zero_data on
static short s_defaultAngleX = 0;
static short s_defaultAngleY = 0;
static short s_defaultAngleZ = 0;
short g_unkCameraUnused = 0;              // not in DQV's ROM (dropped at link), takes part in the data order
#pragma explicit_zero_data reset

THUMB UnkCamera::UnkCamera()
{
    m_pos.setFix32(0, 0, 10);
    m_up.setFix32(0, 1, 0);
    m_angle.vx = s_defaultAngleX;
    m_angle.vy = s_defaultAngleY;
    m_angle.vz = s_defaultAngleZ;
    setDistance(dss::Fix32(16L));
}

THUMB void UnkCamera::update()
{
}

THUMB void UnkCamera::calcPosition()
{
    dss::Matrix43 rotX;
    dss::Matrix43 rotY;
    dss::Matrix43 rot;
    rotX.unkfunc_02088698(m_angle.vx);
    rotY.unkfunc_020886d0(m_angle.vy);
    m_up.vx.value = -FX_SinIdx(m_angle.vz + 0x8000);
    m_up.vy.value = -FX_CosIdx(m_angle.vz + 0x8000);
    rot = rotX * rotY;
    direction_.setFix32(0, 0, -10);
    direction_ = rot * direction_;
    m_target_pos = direction_ * getDistance() + m_pos;
}
