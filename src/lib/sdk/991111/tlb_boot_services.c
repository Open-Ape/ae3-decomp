/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

/* Private syscall entry points used by the SDK TLB initializer. */

int func_0043F408(u32 destination, void *source, int size)
{
    register u32 a0 __asm__("$4") = destination;
    register void *a1 __asm__("$5") = source;
    register int a2 __asm__("$6") = size;
    TRAP(0x5a, "r"(a0), "r"(a1), "r"(a2));
}

CALL1(tlbGetEntryAddress, func_0043F450, 0x5b, int, index)

void func_0043F460(int number, int handler)
{
    register int a0 __asm__("$4") = number;
    register int a1 __asm__("$5") = handler;
    VOID_TRAP(0x74, "r"(a0), "r"(a1));
}

static inline int putEntry(int number, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    register u32 a0 __asm__("$4") = pageMask;
    register u32 a1 __asm__("$5") = entryHi;
    register u32 a2 __asm__("$6") = entryLo0;
    register u32 a3 __asm__("$7") = entryLo1;
    TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}

int func_0043F538(u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    return putEntry(0x55, pageMask, entryHi, entryLo0, entryLo1);
}

int func_0043F548(u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    return putEntry(-0x55, pageMask, entryHi, entryLo0, entryLo1);
}

static inline int setEntry(int number, u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    register u32 a0 __asm__("$4") = index;
    register u32 a1 __asm__("$5") = pageMask;
    register u32 a2 __asm__("$6") = entryHi;
    register u32 a3 __asm__("$7") = entryLo0;
    register u32 a4 __asm__("$8") = entryLo1;
    TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4));
}

int func_0043F558(u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    return setEntry(0x56, index, pageMask, entryHi, entryLo0, entryLo1);
}

int func_0043F598(u32 index, u32 pageMask, u32 entryHi, u32 entryLo0, u32 entryLo1)
{
    return setEntry(-0x56, index, pageMask, entryHi, entryLo0, entryLo1);
}

static inline int getEntry(int number, u32 index, u32 *pageMask, u32 *entryHi, u32 *entryLo0, u32 *entryLo1)
{
    register u32 a0 __asm__("$4") = index;
    register u32 *a1 __asm__("$5") = pageMask;
    register u32 *a2 __asm__("$6") = entryHi;
    register u32 *a3 __asm__("$7") = entryLo0;
    register u32 *a4 __asm__("$8") = entryLo1;
    TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4));
}

int func_0043F5A8(u32 index, u32 *pageMask, u32 *entryHi, u32 *entryLo0, u32 *entryLo1)
{
    return getEntry(0x57, index, pageMask, entryHi, entryLo0, entryLo1);
}

int func_0043F5B8(u32 index, u32 *pageMask, u32 *entryHi, u32 *entryLo0, u32 *entryLo1)
{
    return getEntry(-0x57, index, pageMask, entryHi, entryLo0, entryLo1);
}

static inline int probeEntry(int number, u32 entryHi, u32 *pageMask, u32 *entryLo0, u32 *entryLo1)
{
    register u32 a0 __asm__("$4") = entryHi;
    register u32 *a1 __asm__("$5") = pageMask;
    register u32 *a2 __asm__("$6") = entryLo0;
    register u32 *a3 __asm__("$7") = entryLo1;
    TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}

int func_0043F5C8(u32 entryHi, u32 *pageMask, u32 *entryLo0, u32 *entryLo1)
{
    return probeEntry(0x58, entryHi, pageMask, entryLo0, entryLo1);
}

int func_0043F5D8(u32 entryHi, u32 *pageMask, u32 *entryLo0, u32 *entryLo1)
{
    return probeEntry(-0x58, entryHi, pageMask, entryLo0, entryLo1);
}

CALL1(tlbExpandScratchPad, func_0043F5E8, 0x59, u32, page)
