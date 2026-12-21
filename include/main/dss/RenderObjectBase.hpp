#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/dss/Position.hpp"
#include "main/dss/Render.hpp"
#include "main/dss/TextureObject.hpp"

/* vtable 0x020c43c4 */
struct RenderObject {
    virtual void draw() {}                      // slot 0, 0x0204a044 (weak copy kept from the BillboardCharacter TU)
    virtual void setPolygonID(int id);          // slot 1
    virtual void setAlpha(int alpha);           // slot 2
    virtual void setRender(Render* render);     // slot 3
    virtual void removeRender();                // slot 4
    virtual Render* getRender();                // slot 5

    Render* render_;                            // 0x04
    void* texture_;                             // 0x08
    unsigned char polygonID_;                   // 0x0C
    unsigned char alpha_;                       // 0x0D
    int enable_;                                // 0x10

    RenderObject();                             // C2 0x02083658
    void setPolygonAttr();                    // polygon attributes
    void setShadowMaskAttr();                    // shadow mask polygon attributes
    void setShadowVolumeAttr();                    // shadow polygon attributes
};
