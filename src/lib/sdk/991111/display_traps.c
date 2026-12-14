/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

void SetGsCrt(int interlace, int videoMode, int field) __asm__("func_004356E0");
void SetGsCrt(int interlace, int videoMode, int field)
{
    register int a0 __asm__("$4") = interlace;
    register int a1 __asm__("$5") = videoMode;
    register int a2 __asm__("$6") = field;
    VOID_TRAP(0x02, "r"(a0), "r"(a1), "r"(a2));
}

void GetGsHParam(void *first, void *second, void *third) __asm__("func_00435BA0");
void GetGsHParam(void *first, void *second, void *third)
{
    register void * a0 __asm__("$4") = first;
    register void * a1 __asm__("$5") = second;
    register void * a2 __asm__("$6") = third;
    VOID_TRAP(0x4c, "r"(a0), "r"(a1), "r"(a2));
}

CALL0(GetGsVParam, func_00435BB0, 0x4d)

void SetGsHParam(void *first, void *second, void *third, void *fourth) __asm__("func_00435BC0");
void SetGsHParam(void *first, void *second, void *third, void *fourth)
{
    register void * a0 __asm__("$4") = first;
    register void * a1 __asm__("$5") = second;
    register void * a2 __asm__("$6") = third;
    register void * a3 __asm__("$7") = fourth;
    VOID_TRAP(0x4e, "r"(a0), "r"(a1), "r"(a2), "r"(a3));
}

void SetGsVParam(int value) __asm__("func_00435BD0");
void SetGsVParam(int value)
{
    register int a0 __asm__("$4") = value;
    VOID_TRAP(0x4f, "r"(a0));
}

u64 GsGetIMR(void) __asm__("func_00435E00");
u64 GsGetIMR(void)
{
    register int service __asm__("$3") = 0x70;
    register u64 result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) :  : "memory");
    return result;
}

u64 iGsGetIMR(void) __asm__("func_00435E10");
u64 iGsGetIMR(void)
{
    register int service __asm__("$3") = -0x70;
    register u64 result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) :  : "memory");
    return result;
}

u64 GsPutIMR(u64 mask) __asm__("func_00435E20");
u64 GsPutIMR(u64 mask)
{
    register u64 a0 __asm__("$4") = mask;
    register int service __asm__("$3") = 0x71;
    register u64 result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : "r"(a0) : "memory");
    return result;
}

u64 iGsPutIMR(u64 mask) __asm__("func_00435E30");
u64 iGsPutIMR(u64 mask)
{
    register u64 a0 __asm__("$4") = mask;
    register int service __asm__("$3") = -0x71;
    register u64 result __asm__("$2");
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : "r"(a0) : "memory");
    return result;
}

void SetPgifHandler(void *handler) __asm__("func_00435E40");
void SetPgifHandler(void *handler)
{
    register void * a0 __asm__("$4") = handler;
    VOID_TRAP(0x72, "r"(a0));
}

void SetVSyncFlag(u32 *flag, u64 *stamp) __asm__("func_00435E50");
void SetVSyncFlag(u32 *flag, u64 *stamp)
{
    register u32 * a0 __asm__("$4") = flag;
    register u64 * a1 __asm__("$5") = stamp;
    VOID_TRAP(0x73, "r"(a0), "r"(a1));
}
