/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

void setOsdConfig(void *config) __asm__("func_00435B80");
void setOsdConfig(void *config)
{
    register void *a0 __asm__("$4") = config;
    VOID_TRAP(0x4a, "r"(a0));
}

void getOsdConfig(void *config) __asm__("func_00435B90");
void getOsdConfig(void *config)
{
    register void *a0 __asm__("$4") = config;
    VOID_TRAP(0x4b, "r"(a0));
}

void setExtendedOsdConfig(void *config, int size, int offset) __asm__("func_00435DE0");
void setExtendedOsdConfig(void *config, int size, int offset)
{
    register void *a0 __asm__("$4") = config;
    register int a1 __asm__("$5") = size;
    register int a2 __asm__("$6") = offset;
    VOID_TRAP(0x6e, "r"(a0), "r"(a1), "r"(a2));
}

void getExtendedOsdConfig(void *config, int size, int offset) __asm__("func_00435DF0");
void getExtendedOsdConfig(void *config, int size, int offset)
{
    register void *a0 __asm__("$4") = config;
    register int a1 __asm__("$5") = size;
    register int a2 __asm__("$6") = offset;
    VOID_TRAP(0x6f, "r"(a0), "r"(a1), "r"(a2));
}
