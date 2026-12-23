/* matching device: syscall asm with argument register pins */
#include "ee_kernel_traps.h"

struct ThreadParams;
struct ThreadStatus;
struct Semaphore;

CALL1(CreateThread, 0x20, struct ThreadParams *, params)
CALL1(DeleteThread, 0x21, int, thread)
CALL2(_StartThread, 0x22, int, thread, void *, args)
CALL1(TerminateThread, 0x25, int, thread)
CALL1(iTerminateThread, -0x26, int, thread)
CALL2(ChangeThreadPriority, 0x29, int, thread, int, priority)
CALL2(iChangeThreadPriority, -0x2a, int, thread, int, priority)
CALL1(RotateThreadReadyQueue, 0x2b, int, priority)
CALL1(_iRotateThreadReadyQueue, -0x2c, int, priority)
CALL1(ReleaseWaitThread, 0x2d, int, thread)
CALL1(iReleaseWaitThread, -0x2e, int, thread)
CALL0(GetThreadId, 0x2f)
CALL2(ReferThreadStatus, 0x30, int, thread, struct ThreadStatus *, status)
CALL2(iReferThreadStatus, -0x31, int, thread, struct ThreadStatus *, status)
CALL0(SleepThread, 0x32)
CALL1(WakeupThread, 0x33, int, thread)
CALL1(_iWakeupThread, -0x34, int, thread)
CALL1(CancelWakeupThread, 0x35, int, thread)
CALL1(iCancelWakeupThread, -0x36, int, thread)
CALL1(SuspendThread, 0x37, int, thread)
CALL1(_iSuspendThread, -0x38, int, thread)
CALL1(ResumeThread, 0x39, int, thread)
CALL1(iResumeThread, -0x3a, int, thread)
CALL1(CreateSema, 0x40, struct Semaphore *, params)
CALL1(DeleteSema, 0x41, int, sema)
CALL1(SignalSema, 0x42, int, sema)
CALL1(iSignalSema, -0x43, int, sema)
CALL1(WaitSema, 0x44, int, sema)
CALL1(PollSema, 0x45, int, sema)
CALL1(iPollSema, -0x46, int, sema)
CALL2(ReferSemaStatus, 0x47, int, sema, struct Semaphore *, status)
CALL2(iReferSemaStatus, -0x48, int, sema, struct Semaphore *, status)
