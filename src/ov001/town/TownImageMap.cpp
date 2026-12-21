// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownImageMap.cpp, changed to DQV's
// DQV takes the map's picture and camera from dq5ds_map_camera.dat (by the map type),
// keeps the camera and the file name in the object and adds a black screen (unk_dqv_ac)
// that closeBlack fades out.
#pragma ipa file
#include "ov000/town/TownImageMap.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "main/dss/Camera.hpp"
#include "main/data/FileLoader.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"
#include "main/dss/ScreenPosition.hpp"

THUMB TownImageMap::TownImageMap()
    : isEnable_(0), frame_(0), phase_(0)
{
}

THUMB TownImageMap::~TownImageMap()
{
}

THUMB void TownImageMap::setup()
{
    checkData();
    phase_ = 0;
    if (!isEnable_) {
        return;
    }
    unk_dqv_ac.setSize(0x100, 0xc0);
    unk_dqv_ac.setAlpha(0);
    unk_dqv_ac.setSubScreen();
    unk_dqv_ac.setColor(0, 0, 0);
    unk_dqv_ac.setPolygonID(0x3f);
    mapSprite_.loadFile(mapdata_, 0);
    mapSprite_.setSubScreen();
    mapSprite_.setAlpha(0);
    mapSprite_.setPolygonID(0x3f);
    mapSprite_.sprite_.color0Opaque_ = 1;
    pointSprite_.loadFile("data/field/2d/point_s.tex", 0);
    pointSprite_.setSubScreen();
    pointSprite_.setAlpha(0);
    pointSprite_.setPolygonID(0x3d);
    pointSprite_.setDepth(0x18);
    pointSprite_.setTexCoords(0, 0, 0x10, 0x10);
    pointSprite_.setSize(0x10, 0x10);
}

THUMB void TownImageMap::cleanup()
{
    if (isEnable_) {
        mapSprite_.unload();
        pointSprite_.unload();
    }
    isEnable_ = 0;
}

THUMB void TownImageMap::execute()
{
    if (!isEnable_) {
        return;
    }
    switch (phase_) {
    case 0:
        frame_ = 0;
        break;
    case 1:
        g_screenPositionEnabled = 1;
        calcTargetPos();
        mapSprite_.setEnabled(1);
        if (frame_ >= 2) {
            pointSprite_.setEnabled(1);
            updatePointScreenPos();
        }
        if (++frame_ == 0x1f) {
            phase_ = 2;
        }
        mapSprite_.setAlpha(frame_);
        pointSprite_.setAlpha(frame_);
        break;
    case 2:
        break;
    case 3:
        frame_--;
        mapSprite_.setAlpha(frame_);
        pointSprite_.setAlpha(frame_);
        if (frame_ <= 0) {
            g_screenPositionEnabled = 0;
            mapSprite_.setEnabled(0);
            cleanup();
            phase_ = 0;
            unk_dqv_ac.setAlpha(0);
        }
        break;
    case 4:
        break;
    case 5:
        frame_--;
        unk_dqv_ac.setAlpha(0x1f - frame_);
        if (frame_ <= 0) {
            g_screenPositionEnabled = 0;
            mapSprite_.setEnabled(0);
            cleanup();
            phase_ = 0;
            mapSprite_.setAlpha(0);
            pointSprite_.setAlpha(0);
        }
        break;
    }
    int x = pointScreenPos_.vx;
    int y = pointScreenPos_.vy;
    if (x > 0xf0) {
        x = 0xf0;
    }
    if (y > 0xc0) {
        y = 0xc0;
    }
    if (y < 0x10) {
        if (y > 0) {
            y = 0x10;
        }
    }
    pointSprite_.setPosition(x, y - 0x10);
}

THUMB void TownImageMap::exitFloor()
{
    if (g_charaData.getMapCameraRecord(data_0209d6cc.prevMapNo_) >= 0) {
        data_020d4638 = TownPlayerManager::getSingleton()->getPosition();
    }
}

THUMB void TownImageMap::checkData()
{
    if (g_Stage.isMapIcon()) {
        int index = g_charaData.getMapCameraRecordByType(data_0209d6cc.mapType_);
        if (index < 0) {
            return;
        }
        dss::sprintf_s(mapdata_, 0x80, "data/2d/map/%s.tex", MapCameraData::get(index)->file);
        if (dss::g_File.isExist(mapdata_, 0)) {
            isEnable_ = 1;
        } else {
            isEnable_ = 0;
        }
    } else {
        isEnable_ = 0;
    }
}

THUMB void TownImageMap::draw()
{
    if (!isEnable_) {
        return;
    }
    setupOrtho2D();
    mapSprite_.draw();
    pointSprite_.draw();
    setupOrtho2DFine();
    unk_dqv_ac.draw();
    camera_.applyCamera();
}

THUMB void TownImageMap::open()
{
    setup();
    camera_.applyCamera();
    setupOrtho2D();
    phase_ = 1;
}

THUMB void TownImageMap::close()
{
    phase_ = 3;
}

THUMB void TownImageMap::closeBlack()
{
    phase_ = 5;
}

THUMB int TownImageMap::isOpen()
{
    return phase_ == 2;
}

THUMB int TownImageMap::isClose()
{
    return phase_ == 0;
}

THUMB void TownImageMap::calcTargetPos()
{
    dss::Fix32Vector3 pos;
    if (g_charaData.getMapCameraRecord(data_0209d6cc.mapNo_) >= 0) {
        pos = TownPlayerManager::getSingleton()->getPosition();
    } else {
        pos = dss::Fix32Vector3(data_020d4638);
    }
    setWorldPosition(2, &pos);
}

THUMB void TownImageMap::updatePointScreenPos()
{
    pointScreenPos_ = *getScreenPosition(2);
}

THUMB void TownImageMap::initialize()
{
    dss::Fix32Vector3 zero(0, 0, 0);
    dss::Fix32Vector3 rot;
    dss::Fix32 distance(0L);
    dss::Vector3<short> angle;
    dss::Fix32Vector3 target;
    dss::Camera& camera = TownCamera::getSingleton()->camera_.m_camera0;
    camera_ = camera;
    camera_.setTarget(zero);
    int index = g_charaData.getMapCameraRecordByType(data_0209d6cc.mapType_);
    if (index >= 0) {
        rot.vx = MapCameraData::get(index)->angleX;
        rot.vy = MapCameraData::get(index)->angleY;
        rot.vz = MapCameraData::get(index)->angleZ;
        distance = MapCameraData::get(index)->distance;
        target.vx = MapCameraData::get(index)->targetX;
        target.vy = MapCameraData::get(index)->targetY;
        target.vz = MapCameraData::get(index)->targetZ;
    }
    angle.vx = rot.vx.value * 0xb6 / 0x1000;
    angle.vy = rot.vy.value * 0xb6 / 0x1000;
    angle.vz = rot.vz.value * 0xb6 / 0x1000;
    camera_.setTarget(target);
    camera_.setAngle(angle);
    camera_.setDistance(distance);
}
