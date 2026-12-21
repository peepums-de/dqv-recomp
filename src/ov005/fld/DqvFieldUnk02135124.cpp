// Dragon Quest V: not in DQIV. The world map's 3D camera (Thumb, ov005): a
// DualCamera set from s_param (the angle, its FOV 10 and direction offset
// 0x5B0), 39.55 away, offset 2; each frame it looks at the player's map
// position divided by 32 (x, 0, y).
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/global/DqvGlobal.hpp"

// The distance is a class constant (created at its declaration), the other
// statics follow in this order and the singleton's static after them: that
// is the sequence mwcc's size sort turns into DQV's .data and .bss order
// (docs/DECOMP.md, "object order").
const float DqvFieldUnk02135124::s_distanceF = 39.55f;
static const dss::Fix32Vector3 s_target(0, 0, 0);
static short s_param[6] = {0, -0x216c, 0, 10, 0x5b0, 0};
static dss::Vector3<short> s_angle(s_param[1], s_param[0], s_param[2]);
static dss::Fix32 s_distance(DqvFieldUnk02135124::s_distanceF);
static dss::Fix32 s_offset(2L);

THUMB DqvFieldUnk02135124::DqvFieldUnk02135124()
{
}

THUMB DqvFieldUnk02135124::~DqvFieldUnk02135124()
{
}

THUMB DqvFieldUnk02135124* DqvFieldUnk02135124::getSingleton()
{
    static DqvFieldUnk02135124 instance;
    return &instance;
}

THUMB void DqvFieldUnk02135124::initialize()
{
    camera_.m_camera0.setup();
    camera_.m_camera1.setup();
    camera_.setTarget(s_target, 0);
    camera_.setDistance(s_distance);
    camera_.setRotXYZ(s_angle);
    camera_.setOffset(s_offset);
    camera_.m_dirOffset = s_param[4];
    camera_.m_cameraNo = 1;
    camera_.unk_d0 = 0;
    camera_.unk_d4 = 0;
    int fov = s_param[3];
    camera_.m_camera0.setFOV2(fov);
    camera_.m_camera1.setFOV2(fov);
    dss::Fix32 scaleW;
    scaleW.value = 0x100;
    camera_.setScaleW(scaleW);
}

THUMB void DqvFieldUnk02135124::terminate()
{
}

THUMB void DqvFieldUnk02135124::execute()
{
}

THUMB void DqvFieldUnk02135124::draw()
{
    dss::Fix32Vector3 target;
    target = unkfunc_dqv_ov005_02130e54()->getPosition();
    target.vx.value = target.vx.value / 32;
    target.vz.value = target.vy.value / 32;
    target.vy.value = 0;
    camera_.m_camera0.setTarget(target);
    camera_.applyCamera();
    camera_.m_camera1.calcViewDir();
}
