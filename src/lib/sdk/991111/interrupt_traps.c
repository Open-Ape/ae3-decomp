/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

typedef void (*SbusHandler)(int cause);
typedef int (*InterruptHandler)(int cause);
typedef int (*ExtendedHandler)(int cause, void *argument, void *address);

CALL2(AddSbusIntcHandler, func_00435760, 0x0a, int, cause, SbusHandler, handler)
CALL1(RemoveSbusIntcHandler, func_00435770, 0x0b, int, cause)
CALL1(Interrupt2Iop, func_00435780, 0x0c, int, cause)

#define SET_VECTOR(name, symbol, number) \
    void name(int index, void *handler) __asm__(#symbol); \
    void name(int index, void *handler) { \
        register int a0 __asm__("$4") = index; \
        register void *a1 __asm__("$5") = handler; \
        VOID_TRAP(number, "r"(a0), "r"(a1)); \
    }

SET_VECTOR(SetVTLBRefillHandler, func_00435790, 0x0d)
SET_VECTOR(SetVCommonHandler, func_004357A0, 0x0e)
SET_VECTOR(SetVInterruptHandler, func_004357B0, 0x0f)

/* Each controller offers two entry points for its registration syscall.
 * The extended form passes the caller's argument in the fourth register. */
#define ADD_HANDLER(name, symbol, number) \
    int name(int source, InterruptHandler handler, int next) __asm__(#symbol); \
    int name(int source, InterruptHandler handler, int next) { \
        register int a0 __asm__("$4") = source; \
        register InterruptHandler a1 __asm__("$5") = handler; \
        register int a2 __asm__("$6") = next; \
        TRAP(number, "r"(a0), "r"(a1), "r"(a2)); \
    }

#define ADD_EXTENDED_HANDLER(name, symbol, number) \
    int name(int source, ExtendedHandler handler, int next, void *argument) __asm__(#symbol); \
    int name(int source, ExtendedHandler handler, int next, void *argument) { \
        register int a0 __asm__("$4") = source; \
        register ExtendedHandler a1 __asm__("$5") = handler; \
        register int a2 __asm__("$6") = next; \
        register void *a3 __asm__("$7") = argument; \
        TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3)); \
    }

ADD_HANDLER(AddIntcHandler, func_004357C0, 0x10)
ADD_EXTENDED_HANDLER(AddIntcHandler2, func_004357D0, 0x10)
CALL2(RemoveIntcHandler, func_004357E0, 0x11, int, cause, int, handlerId)
ADD_HANDLER(AddDmacHandler, func_004357F0, 0x12)
ADD_EXTENDED_HANDLER(AddDmacHandler2, func_00435800, 0x12)
CALL2(RemoveDmacHandler, func_00435810, 0x13, int, channel, int, handlerId)
CALL1(_EnableIntc, func_00435820, 0x14, int, cause)
CALL1(_DisableIntc, func_00435830, 0x15, int, cause)
CALL1(_EnableDmac, func_00435840, 0x16, int, channel)
CALL1(_DisableDmac, func_00435850, 0x17, int, channel)
CALL1(_iEnableIntc, func_00435880, -0x1a, int, cause)
CALL1(_iDisableIntc, func_00435890, -0x1b, int, cause)
CALL1(_iEnableDmac, func_004358A0, -0x1c, int, channel)
CALL1(_iDisableDmac, func_004358B0, -0x1d, int, channel)
