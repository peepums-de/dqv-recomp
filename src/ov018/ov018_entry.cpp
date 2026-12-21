// Dragon Quest V: the first function of ov018 (Thumb). Main calls 0x0216F200 of
// whichever of ov018, ov019 and ov020 is loaded (DqvGlobal.hpp): ov020's returns a
// pointer, ov018's and ov019's do nothing.
#include <globaldefs.h>

THUMB void* unkfunc_dqv_ov018_0216f200()
{
#ifdef DQ5_PC  // (nothing returned on the DS: r0 as it was; the PC's callers want 0)
    return 0;
#endif
}
