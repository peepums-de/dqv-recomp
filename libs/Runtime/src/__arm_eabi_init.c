// Dragon Quest V: from DQIV-DECOMP's libs/Runtime/src/__arm_eabi_init.c (unchanged)
#include <semihosting.h>

void _ExitProcess(void) {
    sys_Exit();
}
