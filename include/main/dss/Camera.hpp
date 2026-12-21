#pragma once
#include "main/dss/DssUtils.hpp"
#include "nitro/g3.hpp"
#include "nnsys/g3d.hpp"

namespace dss {
    struct DualCameraBase;

    struct CameraPerspective {
        unsigned int m_fovySin;                 // 0x00
        unsigned int m_fovyCos;                 // 0x04
        int m_aspect;                           // 0x08
        int m_near;                             // 0x0C
        int m_far;                              // 0x10
    };

    struct Camera {
        Vector3<short> m_angle;                 // 0x04
        Fix32Vector3 m_target_pos;               // 0x0C
        Fix32Vector3 m_pos;                      // 0x18
        Fix32Vector3 direction_;                 // 0x24
        Fix32Vector3 m_up;                       // 0x30
        Fix32Vector3 viewDir_;                   // 0x3C  DQV: target - position, normalized (DQV's Camera is 0x70 long)
        Fix32 m_distance;                        // 0x48
        Fix32 m_distanceSq;                      // 0x4C
        int m_fov2;                             // 0x50
        Fix32 m_scaleW;                          // 0x54
        CameraPerspective m_perspective;        // 0x58
        int m_noUpdate;                             // 0x6C

        Camera();
        virtual void update();
        virtual void calcPosition();
        void setup();
        void setPosition(const Fix32Vector3& pos);
        Fix32Vector3& getPosition();
        void setTarget(const Fix32Vector3& target);
        Fix32Vector3& getTarget();
        void setAngle(const Vector3short& angle);
        Vector3<short>& getAngle();
        void setDistance(const Fix32& distance);
        Fix32& getDistance();
        Fix32& getDistanceSq();
        Fix32Vector3& getDirection();
        void setFOV(unsigned int sin, unsigned int cos);
        void setFOV2(int fovy);
        int getFOV2();                          // DQV
        void calcViewDir();                     // DQV
        void setScaleW(Fix32 scaleW);
        void setNear(int value);
        void setFar(int value);
        void applyCamera();
    };

}

// dss::Camera subclass whose target follows position + angle (main 0x02057b88); idk the real name yet
struct UnkCamera : dss::Camera {
    UnkCamera();
    virtual void update();
    virtual void calcPosition();
};

extern short g_cameraDefaultAngle[4];


extern int g_cameraFovSinCosTable[40][2];

namespace dss {
    struct DualCameraBase {
        // vtable                               // 0x00
        Camera m_camera0;                         // 0x04
        Camera m_camera1;                         // 0x74
        int m_cameraNo;                         // 0xE4

        DualCameraBase();
        virtual void update();
        virtual void calcPosition();
        void updateCameraNo();
        void applyCamera();
        void applyG3d();
        Fix32Vector3& getPosition(int no);
        void setTarget(const Fix32Vector3& target, int no);
        Fix32Vector3& getTarget(int no);
    };

    struct DualCamera : DualCameraBase {
        int unk_d0;                             // 0xE8
        int unk_d4;                             // 0xEC
        Fix32 m_offset;                          // 0xF0
        short m_dirOffset;                      // 0xF4
        Vector3<short> unk_de;                  // 0xF6
        Vector3<short> unk_e4;                  // 0xFC
        char unk_ea[0x108 - 0x102];
        int m_pursue;                           // 0x108 (DQV's DualCamera is 0x10C long)

        DualCamera();
        virtual void update();
        virtual void calcPosition();

        void setRotXYZ(Vector3short angle) { m_camera0.setAngle(angle); }
        void setDistance(Fix32 distance)
        {
            m_camera0.setDistance(distance);
            m_camera1.setDistance(distance);
        }
        void setNear(const int& value)
        {
            m_camera0.setNear(value);
            m_camera1.setNear(value);
        }
        void setScaleW(Fix32 scaleW)
        {
            m_camera0.setScaleW(scaleW);
            m_camera1.setScaleW(scaleW);
        }
        void setOffset(Fix32 offset) { m_offset = offset; }
    };
}
