// Dragon Quest V: the opening's and ending's camera (overlay 4); DQV's own,
// set up like DQIV's LogoPart's
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/Display.hpp"
#include "main/object/BillboardCharacter.hpp"

static const float s_distanceF = 39.55f;

// The statics in this order (and the class's first functions between them)
// give sp2p2's layout of DQV's .data and .bss (found by scratch/camsearch3.py)
#pragma explicit_zero_data on
static short s_angleY = 0;
static short s_angleX = -0x216c;
static const dss::Fix32Vector3 s_target(0, 0, 0);
static short s_angleZ = 0;
static short s_fov = 10;
#pragma explicit_zero_data reset

THUMB OpeningCamera::OpeningCamera()
{
}

THUMB OpeningCamera::~OpeningCamera()
{
}

THUMB OpeningCamera* OpeningCamera::getSingleton()
{
    static OpeningCamera s_instance;
    return &s_instance;
}

#pragma explicit_zero_data on
static dss::Vector3<short> s_angle(s_angleX, s_angleY, s_angleZ);
static dss::Fix32 s_distance(s_distanceF);
static short s_dirOffset = 0x5b0;
static dss::Fix32 s_offset(2L);
#pragma explicit_zero_data reset

THUMB void OpeningCamera::setup()
{
    camera_.m_camera0.setup();
    camera_.m_camera1.setup();
    camera_.setTarget(s_target, 0);
    camera_.setDistance(s_distance);
    camera_.setRotXYZ(s_angle);
    camera_.setOffset(s_offset);
    camera_.m_dirOffset = s_dirOffset;
    camera_.m_cameraNo = 1;
    camera_.unk_d0 = 0;
    camera_.unk_d4 = 0;
    int fov = s_fov;
    camera_.m_camera0.setFOV2(fov);
    camera_.m_camera1.setFOV2(fov);
    dss::Fix32 scaleW;
    scaleW.value = 0x100;
    camera_.setScaleW(scaleW);
}

THUMB void OpeningCamera::cleanup()
{
}

#ifdef DQ5_MOD
// DQ5 mod: both DS screens' views in one camera, 16:9 (the 2D animations
// fill the same picture, ModScreenDSSA). The view is 448 / 192 as tall as
// one screen's (the upper screen, the gap between them, the lower one):
// tan of its half angle 0.0875 (the map's cameras) x 448 / 192.
static const fx32 MOD_FOVY_SIN = 819, MOD_FOVY_COS = 4013, MOD_ASPECT = 4096 * 16 / 9;

static void modPerspective(dss::Camera* camera)
{
    camera->m_perspective.m_fovySin = MOD_FOVY_SIN;
    camera->m_perspective.m_fovyCos = MOD_FOVY_COS;
    camera->m_perspective.m_aspect = MOD_ASPECT;
}
#endif

THUMB void OpeningCamera::apply()
{
#ifdef DQ5_MOD
    fld::FLDObject& fld = OpeningStage::getSingleton()->stage_.m_fld;
    dss::Camera* modCamera = &camera_.m_camera0;
    if (fld.m_camera_no[0] == 0 && fld.m_camera_no[1] == 0) {
        // no map cameras (the staff credits): the default one, one screen's
        camera_.m_offset.value = 0;
        camera_.m_dirOffset = 0;
        camera_.update();
        camera_.calcPosition();
    } else {
        // halfway between the map's cameras of the two screens
        for (int i = 0; i < 3; i++) {
            (&modCamera->m_pos.vx)[i].value = ((&fld.m_x32_camera_pos[0].x)[i] + (&fld.m_x32_camera_pos[1].x)[i]) / 2;
            (&modCamera->m_up.vx)[i].value = ((&fld.m_x32_camera_vec[0].x)[i] + (&fld.m_x32_camera_vec[1].x)[i]) / 2;
            (&modCamera->m_target_pos.vx)[i].value =
                ((&fld.m_x32_camera_tag[0].x)[i] + (&fld.m_x32_camera_tag[1].x)[i]) / 2;
        }
    }
    modPerspective(modCamera);
    camera_.m_camera1 = camera_.m_camera0;
    camera_.applyG3d();
    BillboardCharacter::setCamera(modCamera);
    return;
#endif
    int no0 = OpeningStage::getSingleton()->stage_.m_fld.m_camera_no[0];
    int no1 = OpeningStage::getSingleton()->stage_.m_fld.m_camera_no[1];
    if (no0 == 0 && no1 == 0) {
        camera_.applyCamera();
        return;
    }
    // the map's camera of this frame's screen
    dss::Camera* camera;
    if ((getDisplayFrame() & 1) == 0) {
        camera = &camera_.m_camera0;
    } else {
        camera = &camera_.m_camera1;
    }
    int screen = getDisplayFrame() & 1;
    OpeningStage* stage;
    camera->m_pos.vx.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_pos[screen].x;
    camera->m_pos.vy.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_pos[screen].y;
    camera->m_pos.vz.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_pos[screen].z;
    camera->m_up.vx.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_vec[screen].x;
    camera->m_up.vy.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_vec[screen].y;
    camera->m_up.vz.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_vec[screen].z;
    camera->m_target_pos.vx.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_tag[screen].x;
    camera->m_target_pos.vy.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_tag[screen].y;
    camera->m_target_pos.vz.value = (stage = OpeningStage::getSingleton())->stage_.m_fld.m_x32_camera_tag[screen].z;
    camera_.applyG3d();
    bool upper = (getDisplayFrame() & 1) == 0;
    BillboardCharacter::setCamera(!upper ? &camera_.m_camera0 : &camera_.m_camera1);
}

