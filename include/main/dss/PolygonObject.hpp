#pragma once
#include <globaldefs.h>
#include "main/dss/RenderObject3D.hpp"

struct PolygonVertex {
    dss::Vector3<dss::Fix16> v[4];

    PolygonVertex() {}
    PolygonVertex(const dss::Vector3<dss::Fix16>& v0, const dss::Vector3<dss::Fix16>& v1,
                  const dss::Vector3<dss::Fix16>& v2, const dss::Vector3<dss::Fix16>& v3)
    {
        v[0] = v0;
        v[1] = v1;
        v[2] = v2;
        v[3] = v3;
    }
};

/* vtable 0x020c4440 */
struct PolygonObject : RenderObject3D {
    virtual void draw();                        // 0x0208383c

    PolygonVertex vertex_;                      // 0x48
    BillboardTexCoord texCoord_;                // 0x60
    dss::Vector3<char> color_;                  // 0x80 color (r, g, b)

    ~PolygonObject() {}                         // inline (ov001's sugoroku board inlines it)

    void setVertex(const PolygonVertex* vertex);         // setVertex
    void setTexCoord(const BillboardTexCoord* texCoord);   // setTexCoord
    void drawPolygon();                                    // draw the textured quad
};

// shadow volume: quad (draw) or 8 quads (drawVolume) drawn as shadow polygons
/* vtable 0x020c447c */
struct ShadowPolygon : PolygonObject {
    virtual void draw();                        // 0x020839bc
    virtual void drawVolume();            // draw volumeVertex_

    PolygonVertex volumeVertex_[8];                    // 0x84

    void setVolumeVertex(int index, const PolygonVertex* vertex);
};

#ifndef RENDER_OBJECT_TU
#include "main/dss/Billboard.hpp"
#endif
