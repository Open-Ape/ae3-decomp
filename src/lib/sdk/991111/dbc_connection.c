#include "common.h"

typedef struct { s32 connection[16]; } DbcConnections;
extern DbcConnections liveConnections __asm__("D_00757D40");
extern DbcConnections snapshot __asm__("D_00757DC0");
s32 func_004363D8(void *, void *);
s32 DIntr(void);
s32 func_0043FBF0(void);

s32 sceDbcGetConnection(s32 socket)
{
    func_004363D8(&liveConnections, (u8 *)&liveConnections + 0x80);
    DIntr();
    snapshot = liveConnections;
    func_0043FBF0();
    return snapshot.connection[socket] == 1 ? 1 : 3;
}
