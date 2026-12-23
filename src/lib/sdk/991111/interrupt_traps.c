/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

typedef void (*SbusHandler)(int cause);
typedef int (*InterruptHandler)(int cause);
typedef int (*ExtendedHandler)(int cause, void *argument, void *address);

CALL2(AddSbusIntcHandler, 0x0a, int, cause, SbusHandler, handler)
CALL1(RemoveSbusIntcHandler, 0x0b, int, cause)
CALL1(Interrupt2Iop, 0x0c, int, cause)

#define SET_VECTOR(name, number) \
    void name(int index, void *handler) { \
        register int a0 __asm__("$4") = index; \
        register void *a1 __asm__("$5") = handler; \
        VOID_TRAP(number, "r"(a0), "r"(a1)); \
    }

SET_VECTOR(SetVTLBRefillHandler, 0x0d)
SET_VECTOR(SetVCommonHandler, 0x0e)
SET_VECTOR(SetVInterruptHandler, 0x0f)

/* Each controller offers two entry points for its registration syscall.
 * The extended form passes the caller's argument in the fourth register. */
#define ADD_HANDLER(name, number) \
    int name(int source, InterruptHandler handler, int next) { \
        register int a0 __asm__("$4") = source; \
        register InterruptHandler a1 __asm__("$5") = handler; \
        register int a2 __asm__("$6") = next; \
        TRAP(number, "r"(a0), "r"(a1), "r"(a2)); \
    }

#define ADD_EXTENDED_HANDLER(name, number) \
    int name(int source, ExtendedHandler handler, int next, void *argument) { \
        register int a0 __asm__("$4") = source; \
        register ExtendedHandler a1 __asm__("$5") = handler; \
        register int a2 __asm__("$6") = next; \
        register void *a3 __asm__("$7") = argument; \
        TRAP(number, "r"(a0), "r"(a1), "r"(a2), "r"(a3)); \
    }

ADD_HANDLER(AddIntcHandler, 0x10)
ADD_EXTENDED_HANDLER(AddIntcHandler2, 0x10)
CALL2(RemoveIntcHandler, 0x11, int, cause, int, handlerId)
ADD_HANDLER(AddDmacHandler, 0x12)
ADD_EXTENDED_HANDLER(AddDmacHandler2, 0x12)
CALL2(RemoveDmacHandler, 0x13, int, channel, int, handlerId)
CALL1(_EnableIntc, 0x14, int, cause)
CALL1(_DisableIntc, 0x15, int, cause)
CALL1(_EnableDmac, 0x16, int, channel)
CALL1(_DisableDmac, 0x17, int, channel)
CALL1(_iEnableIntc, -0x1a, int, cause)
CALL1(_iDisableIntc, -0x1b, int, cause)
CALL1(_iEnableDmac, -0x1c, int, channel)
CALL1(_iDisableDmac, -0x1d, int, channel)
