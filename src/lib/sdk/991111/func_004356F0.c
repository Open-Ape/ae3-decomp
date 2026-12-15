#include "common.h"

#include "ee_kernel_traps.h"

/* matching device: EE syscall service register and result via TRAP */
int func_004356F0(void)
{
    TRAP(0x03);
}
