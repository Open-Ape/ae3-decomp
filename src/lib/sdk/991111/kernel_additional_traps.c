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

int SetAlarm(u16 time, AlarmCallback callback, void *common)
{
    return setAlarm(0xfc, time, callback, common);
}

int ReleaseAlarm(u16 time, AlarmCallback callback, void *common)
{
    return setAlarm(0xfd, time, callback, common);
}

CALL1(iSetAlarm, -0xfe, int, id)
CALL1(iReleaseAlarm, -0xff, int, id)

void resumeIntrDispatch(void) __asm__("RFU005");
void resumeIntrDispatch(void) { VOID_TRAP(5); }
/* The library has no name for this call but its number; it is known as resumeT3IntrDispatch. */
void RFU008(void) { VOID_TRAP(8); }

void RFU009(u32 first, u32 second)
{
    register u32 a0 __asm__("$4") = first;
    register u32 a1 __asm__("$5") = second;
    VOID_TRAP(9, "r"(a0), "r"(a1));
}

void DisableDispatchThread(void) { VOID_TRAP(0x27); }
void EnableDispatchThread(void) { VOID_TRAP(0x28); }

/* The raw trap preserves the complete return register. */
CALL0(JoinThread, 0x3b)

/* The library has no name for this call but its number; it is known as deleteInterruptSema. */
CALL1(RFU073, 0x49, int, id)

int RFU090_iReferEventFlagStatus(void *destination, const void *source, int size)
{
    register void *a0 __asm__("$4") = destination;
    register const void *a1 __asm__("$5") = source;
    register int a2 __asm__("$6") = size;
    TRAP(-0x5a, "r"(a0), "r"(a1), "r"(a2));
}
