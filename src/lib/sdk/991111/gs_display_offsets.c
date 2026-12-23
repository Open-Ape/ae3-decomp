/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

/* The GS display environment uses the CRT mode to request offsets and dimensions. */
int _GetGsDxDyOffset(int mode, int *dx, int *dy, int *dw, int *dh)
{
    register int a0 __asm__("$4") = mode;
    register int *a1 __asm__("$5") = dx;
    register int *a2 __asm__("$6") = dy;
    register int *a3 __asm__("$7") = dw;
    register int *a4 __asm__("$8") = dh;
    TRAP(0x80, "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4));
}
