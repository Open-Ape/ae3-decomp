/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

typedef void (*TimerHandler)(void);

#define VOID_CALL1(name, symbol, number, type, param) \
    void name(type param) __asm__(#symbol); \
    void name(type param) { \
        register type a0 __asm__("$4") = param; \
        VOID_TRAP(number, "r"(a0)); \
    }

#define UINT_CALL1(name, symbol, number, type, param) \
    unsigned name(type param) __asm__(#symbol); \
    unsigned name(type param) { \
        register type a0 __asm__("$4") = param; \
        TRAP(number, "r"(a0)); \
    }

VOID_CALL1(EnableIntcHandler, func_00435CA0, 0x5c, unsigned, cause)
VOID_CALL1(iEnableIntcHandler, func_00435CB0, -0x5c, unsigned, cause)
VOID_CALL1(DisableIntcHandler, func_00435CC0, 0x5d, unsigned, cause)
VOID_CALL1(iDisableIntcHandler, func_00435CD0, -0x5d, unsigned, cause)
VOID_CALL1(EnableDmacHandler, func_00435CE0, 0x5e, unsigned, channel)
VOID_CALL1(iEnableDmacHandler, func_00435CF0, -0x5e, unsigned, channel)
VOID_CALL1(DisableDmacHandler, func_00435D00, 0x5f, unsigned, channel)
VOID_CALL1(iDisableDmacHandler, func_00435D10, -0x5f, unsigned, channel)
VOID_CALL1(KSeg0, func_00435D20, 0x60, int, mode)
CALL1(EnableCache, func_00435D30, 0x61, int, cache)
CALL1(DisableCache, func_00435D40, 0x62, int, cache)
UINT_CALL1(GetCop0, func_00435D50, 0x63, int, reg)
VOID_CALL1(FlushCache, func_00435D60, 0x64, int, operation)
UINT_CALL1(CpuConfig, func_00435D70, 0x66, unsigned, config)
UINT_CALL1(iGetCop0, func_00435D80, -0x67, int, reg)
VOID_CALL1(iFlushCache, func_00435D90, -0x68, int, operation)
UINT_CALL1(iCpuConfig, func_00435DA0, -0x6a, unsigned, config)
VOID_CALL1(SetCPUTimerHandler, func_00435DC0, 0x6c, TimerHandler, handler)
VOID_CALL1(SetCPUTimer, func_00435DD0, 0x6d, int, compare)
