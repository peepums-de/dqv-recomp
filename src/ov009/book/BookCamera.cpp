// Dragon Quest V: from DQIV-DECOMP's src/ov006/book/BookCamera.cpp, changed to DQV's (one
// UnkCamera, the target 3.0 away; initialize sets literal values, the file
// statics are still built).
// The distance is a class constant (created at its declaration) and the
// statics are in this order with the singleton's static between them: the
// sequence mwcc's size sort turns into DQV's .data and .bss order
// (docs/DECOMP.md, "object order").
#pragma ipa file
#include "ov006/BookCamera.hpp"

const float BookCamera::s_distanceF = 17.35f;

#pragma explicit_zero_data on
static short s_angleY = 0;
static short s_angleX = -0x216c;
static short s_angleZ = 0;
static const dss::Fix32Vector3 s_target(3.0f, 0.0f, 0.0f);
#pragma explicit_zero_data reset
static dss::Vector3<short> s_angle(s_angleX, s_angleY, s_angleZ);

THUMB BookCamera::BookCamera()
{
}

THUMB BookCamera::~BookCamera()
{
}

THUMB BookCamera* BookCamera::getSingleton()
{
    static BookCamera m_singleton;
    return &m_singleton;
}

static dss::Fix32 s_distance(BookCamera::s_distanceF);
static dss::Fix32 s_offset(2L);

THUMB void BookCamera::initialize()
{
    camera_.setup();
    camera_.setFOV(0x6c3, 0xe80);
    camera_.setFar(0x400000);
    camera_.setFOV2(50);
    camera_.m_noUpdate = 1;
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    camera_.setScaleW(scaleW);
    dss::Fix32Vector3 pos;
    dss::Vector3<short> angle;
    pos.vx.value = 0x3800;
    pos.vy.value = 0x3200;
    pos.vz.value = 0xfc80;
    angle.vx = -0x80;
    camera_.setPosition(pos);
    camera_.setAngle(angle);
}

THUMB void BookCamera::terminate()
{
}

THUMB void BookCamera::draw()
{
    camera_.applyCamera();
}
