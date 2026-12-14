/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

struct ThreadParams;
struct ThreadStatus;
struct Semaphore;

CALL1(CreateThread, func_004358E0, 0x20, struct ThreadParams *, params)
CALL1(DeleteThread, func_004358F0, 0x21, int, thread)
CALL2(StartThread, func_00435900, 0x22, int, thread, void *, args)
CALL1(TerminateThread, func_00435930, 0x25, int, thread)
CALL1(iTerminateThread, func_00435940, -0x26, int, thread)
CALL2(ChangeThreadPriority, func_00435970, 0x29, int, thread, int, priority)
CALL2(iChangeThreadPriority, func_00435980, -0x2a, int, thread, int, priority)
CALL1(RotateThreadReadyQueue, func_00435990, 0x2b, int, priority)
CALL1(iRotateThreadReadyQueue, func_004359A0, -0x2c, int, priority)
CALL1(ReleaseWaitThread, func_004359B0, 0x2d, int, thread)
CALL1(iReleaseWaitThread, func_004359C0, -0x2e, int, thread)
CALL0(GetThreadId, func_004359D0, 0x2f)
CALL2(ReferThreadStatus, func_004359E0, 0x30, int, thread, struct ThreadStatus *, status)
CALL2(iReferThreadStatus, func_004359F0, -0x31, int, thread, struct ThreadStatus *, status)
CALL0(SleepThread, func_00435A00, 0x32)
CALL1(WakeupThread, func_00435A10, 0x33, int, thread)
CALL1(iWakeupThread, func_00435A20, -0x34, int, thread)
CALL1(CancelWakeupThread, func_00435A30, 0x35, int, thread)
CALL1(iCancelWakeupThread, func_00435A40, -0x36, int, thread)
CALL1(SuspendThread, func_00435A50, 0x37, int, thread)
CALL1(iSuspendThread, func_00435A60, -0x38, int, thread)
CALL1(ResumeThread, func_00435A70, 0x39, int, thread)
CALL1(iResumeThread, func_00435A80, -0x3a, int, thread)
CALL1(CreateSema, func_00435AE0, 0x40, struct Semaphore *, params)
CALL1(DeleteSema, func_00435AF0, 0x41, int, sema)
CALL1(SignalSema, func_00435B00, 0x42, int, sema)
CALL1(iSignalSema, func_00435B10, -0x43, int, sema)
CALL1(WaitSema, func_00435B20, 0x44, int, sema)
CALL1(PollSema, func_00435B30, 0x45, int, sema)
CALL1(iPollSema, func_00435B40, -0x46, int, sema)
CALL2(ReferSemaStatus, func_00435B50, 0x47, int, sema, struct Semaphore *, status)
CALL2(iReferSemaStatus, func_00435B60, -0x48, int, sema, struct Semaphore *, status)
