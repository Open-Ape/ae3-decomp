#include "common.h"

#include "ee_kernel_traps.h"

/* matching device: EE syscall service register and result via TRAP */
int RFU084_ClearEventFlag(void)
{
    TRAP(0x54);
}
