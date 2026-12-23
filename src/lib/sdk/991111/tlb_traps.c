/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

int RFU085_iClearEventFlag(u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    register u32 a0 __asm__("$4") = pageMask;
    register u32 a1 __asm__("$5") = entryHi;
    register u32 a2 __asm__("$6") = entryLo0;
    register u32 a3 __asm__("$7") = entryLo1;
    TRAP(-0x55, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}

int RFU086_WaitEvnetFlag(u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    register u32 a0 __asm__("$4") = index;
    register u32 a1 __asm__("$5") = pageMask;
    register u32 a2 __asm__("$6") = entryHi;
    register u32 a3 __asm__("$7") = entryLo0;
    register u32 a4 __asm__("$8") = entryLo1;
    TRAP(0x56, "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4));
}

int RFU087_PollEvnetFlag(u32 index, u32 *pageMask, u32 *entryHi, u32 *entryLo0, u32 *entryLo1)
{
    register u32 a0 __asm__("$4") = index;
    register u32 * a1 __asm__("$5") = pageMask;
    register u32 * a2 __asm__("$6") = entryHi;
    register u32 * a3 __asm__("$7") = entryLo0;
    register u32 * a4 __asm__("$8") = entryLo1;
    TRAP(0x57, "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4));
}

int RFU088_iPollEvnetFlag(u32 entryHi, u32 *pageMask, u32 *entryLo0, u32 *entryLo1)
{
    register u32 a0 __asm__("$4") = entryHi;
    register u32 * a1 __asm__("$5") = pageMask;
    register u32 * a2 __asm__("$6") = entryLo0;
    register u32 * a3 __asm__("$7") = entryLo1;
    TRAP(-0x58, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}
