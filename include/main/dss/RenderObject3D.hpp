#pragma once
#include <globaldefs.h>
#include "main/dss/RenderObjectBase.hpp"

/* vtable 0x020c1c88 */
struct RenderObject3D : RenderObject, Position {
#if !defined(RENDER_OBJECT_TU)
    virtual void draw();                        // never defined: key function so the vtable is only emitted by RenderObject.cpp (DQV)
#endif
    ~RenderObject3D() {}
};

struct BillboardVertex {
    dss::Vector2<dss::Fix16> v[4];

    BillboardVertex() {}
    BillboardVertex(const dss::Vector2<dss::Fix16>& v0, const dss::Vector2<dss::Fix16>& v1,
                    const dss::Vector2<dss::Fix16>& v2, const dss::Vector2<dss::Fix16>& v3)
    {
        v[0] = v0;
        v[1] = v1;
        v[2] = v2;
        v[3] = v3;
    }
};

struct BillboardTexCoord {
    dss::Vector2<dss::Fix32> v[4];

    BillboardTexCoord() {}
    BillboardTexCoord(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
                      const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
    {
        v[0] = v0;
        v[1] = v1;
        v[2] = v2;
        v[3] = v3;
    }
    void set(const dss::Vector2<dss::Fix32>& v0, const dss::Vector2<dss::Fix32>& v1,
             const dss::Vector2<dss::Fix32>& v2, const dss::Vector2<dss::Fix32>& v3)
    {
        v[0] = v0;
        v[1] = v1;
        v[2] = v2;
        v[3] = v3;
    }
};
