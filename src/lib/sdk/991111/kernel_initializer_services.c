/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

/* Private entry points linked with the SDK table, program and alarm initializers. */
static inline int copyBytes(u32 destination, const void *source, u32 count)
{
    register u32 a0 __asm__("$4") = destination;
    register const void *a1 __asm__("$5") = source;
    register u32 a2 __asm__("$6") = count;
    TRAP(0x5a, "r"(a0), "r"(a1), "r"(a2));
}

static inline int setEntry(u32 index, u32 value)
{
    register u32 a0 __asm__("$4") = index;
    register u32 a1 __asm__("$5") = value;
    TRAP(0x74, "r"(a0), "r"(a1));
}

static inline int getEntry(u32 index)
{
    register u32 a0 __asm__("$4") = index;
    TRAP(0x5b, "r"(a0));
}

s32 Copy_0043FC78(void *destination, void *source, s32 count)
{
    return copyBytes((u32)destination, source, count);
}

u32 FindAddress(u32 start, u32 end, void *value)
{
    register u32 a0 __asm__("$4") = start;
    register u32 a1 __asm__("$5") = end;
    register void *a2 __asm__("$6") = value;
    TRAP(0x83, "r"(a0), "r"(a1), "r"(a2));
}

s32 setup_0043FE48(u32 index, u32 value)
{
    return setEntry(index, value);
}

void setup_0043FEB0(u32 index, u32 value)
{
    setEntry(index, value);
}

void Copy_0043FEC0(u32 destination, void *source, u32 count)
{
    copyBytes(destination, source, count);
}

u32 GetEntryAddress_0043FF08(u32 index)
{
    return getEntry(index);
}

s32 Copy_00440030(void *destination, const void *source, s32 count)
{
    return copyBytes((u32)destination, source, count);
}

s32 setup_00440070(s32 index, s32 value)
{
    return setEntry(index, value);
}

void setup_004402D0(s32 index, void *handler)
{
    setEntry(index, (u32)handler);
}

int Copy_004402E0(u32 destination, void *source, s32 count)
{
    return copyBytes(destination, source, count);
}

void *GetEntryAddress_00440328(s32 index)
{
    return (void *)getEntry(index);
}
