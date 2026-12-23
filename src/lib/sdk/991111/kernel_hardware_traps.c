/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

typedef void (*TimerHandler)(void);

#define VOID_CALL1(name, number, type, param) \
    void name(type param) { \
        register type a0 __asm__("$4") = param; \
        VOID_TRAP(number, "r"(a0)); \
    }

#define UINT_CALL1(name, number, type, param) \
    unsigned name(type param) { \
        register type a0 __asm__("$4") = param; \
        TRAP(number, "r"(a0)); \
    }

VOID_CALL1(EnableIntcHandler, 0x5c, unsigned, cause)
VOID_CALL1(iEnableIntcHandler, -0x5c, unsigned, cause)
VOID_CALL1(DisableIntcHandler, 0x5d, unsigned, cause)
VOID_CALL1(iDisableIntcHandler, -0x5d, unsigned, cause)
VOID_CALL1(EnableDmacHandler, 0x5e, unsigned, channel)
VOID_CALL1(iEnableDmacHandler, -0x5e, unsigned, channel)
VOID_CALL1(DisableDmacHandler, 0x5f, unsigned, channel)
VOID_CALL1(iDisableDmacHandler, -0x5f, unsigned, channel)
VOID_CALL1(KSeg0, 0x60, int, mode)
CALL1(EnableCache, 0x61, int, cache)
CALL1(DisableCache, 0x62, int, cache)
UINT_CALL1(GetCop0, 0x63, int, reg)
VOID_CALL1(FlushCache, 0x64, int, operation)
UINT_CALL1(CpuConfig, 0x66, unsigned, config)
UINT_CALL1(iGetCop0, -0x67, int, reg)
VOID_CALL1(iFlushCache, -0x68, int, operation)
UINT_CALL1(iCpuConfig, -0x6a, unsigned, config)
VOID_CALL1(SetCPUTimerHandler, 0x6c, TimerHandler, handler)
VOID_CALL1(SetCPUTimer, 0x6d, int, compare)
