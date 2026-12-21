// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MaterielMenuOverlay.cpp, changed to DQV's
#include "main/menu/MaterielMenuOverlay.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"

OverlaySlot g_MaterielOverlaySlot;
// DQV: a second slot, for the overlays the field and town parts load
static OverlaySlot s_partOverlaySlot;

THUMB void loadMaterielMenuOverlay(int menu)
{
    switch (menu) {
        case 0:
            break;
        case 1:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_23_ID);
            break;
        case 2:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_26_ID);
            break;
        case 3:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_27_ID);
            break;
        case 4:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_29_ID);
            break;
        case 5:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_30_ID);
            break;
        case 6:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_25_ID);
            break;
        case 7:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_31_ID);
            break;
        case 8:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_32_ID);
            break;
        case 9:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_33_ID);
            break;
        case 10:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_28_ID);
            break;
        case 13:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_24_ID);
            break;
        case 11:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_34_ID);
            break;
        case 12:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_35_ID);
            break;
        case 14:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_36_ID);
            break;
        case 15:
            g_MaterielOverlaySlot.unkfunc_0208753c((int)&OVERLAY_37_ID);
            break;
    }
}

THUMB void unkfunc_dqv_02018e6c(int a)
{
    switch (a) {
        case 1:
            s_partOverlaySlot.unkfunc_0208753c((int)&OVERLAY_19_ID);
            break;
        case 2:
            s_partOverlaySlot.unkfunc_0208753c((int)&OVERLAY_18_ID);
            break;
        case 3:
            s_partOverlaySlot.unkfunc_0208753c((int)&OVERLAY_20_ID);
            break;
    }
}

THUMB void unkfunc_dqv_02018eac()
{
    s_partOverlaySlot.unkfunc_02087564();
}
