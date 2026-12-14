/* matching device: syscall asm with argument register pins */
#include "common.h"
#include "ee_kernel_traps.h"

/* Retail preserves the signed service selectors shown below. */
typedef void (*AlarmCallback)(int id, u16 time, void *common);

static inline int setAlarm(int number, u16 time, AlarmCallback callback, void *common)
{
    register u16 a0 __asm__("$4") = time;
    register AlarmCallback a1 __asm__("$5") = callback;
    register void *a2 __asm__("$6") = common;
    TRAP(number, "r"(a0), "r"(a1), "r"(a2));
}

int func_00435860(u16 time, AlarmCallback callback, void *common)
{
    return setAlarm(0xfc, time, callback, common);
}

int func_00435870(u16 time, AlarmCallback callback, void *common)
{
    return setAlarm(0xfd, time, callback, common);
}

CALL1(releaseAlarm, func_004358C0, -0xfe, int, id)
CALL1(releaseInterruptAlarm, func_004358D0, -0xff, int, id)

void resumeIntrDispatch(void) __asm__("func_00435710");
void resumeIntrDispatch(void) { VOID_TRAP(5); }
void resumeT3IntrDispatch(void) __asm__("func_00435740");
void resumeT3IntrDispatch(void) { VOID_TRAP(8); }

void func_00435750(u32 first, u32 second)
{
    register u32 a0 __asm__("$4") = first;
    register u32 a1 __asm__("$5") = second;
    VOID_TRAP(9, "r"(a0), "r"(a1));
}

void disableDispatchThread(void) __asm__("func_00435950");
void disableDispatchThread(void) { VOID_TRAP(0x27); }
void enableDispatchThread(void) __asm__("func_00435960");
void enableDispatchThread(void) { VOID_TRAP(0x28); }

/* The raw trap preserves the complete return register. */
CALL0(reservedService59, func_00435A90, 0x3b)

CALL1(deleteInterruptSema, func_00435B70, 0x49, int, id)

int func_00435C80(void *destination, const void *source, int size)
{
    register void *a0 __asm__("$4") = destination;
    register const void *a1 __asm__("$5") = source;
    register int a2 __asm__("$6") = size;
    TRAP(-0x5a, "r"(a0), "r"(a1), "r"(a2));
}
