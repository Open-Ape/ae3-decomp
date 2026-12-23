#include "common.h"

extern u32 InitTLB[];
extern char *D_0063526C;
extern s32 D_00699818;
void FlushCache(s32);
s32 sceGsSyncPath(s32, s32);
s32 EIntr(void);
s32 LoadExecPS2(s32, s32, s32 *);

void func_0037041C(void) {
    s32 argv[1];
    InitTLB[0] = 0x03E00008;
    InitTLB[1] = 0;
    FlushCache(0);
    FlushCache(2);
    sceGsSyncPath(0, 0);
    argv[0] = (s32)D_0063526C;
    EIntr();
    LoadExecPS2(D_00699818, 1, argv);
}
