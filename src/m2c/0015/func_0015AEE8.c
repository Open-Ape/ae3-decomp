#include "common.h"

extern u8 D_006354FF;
extern s32 D_00635480;

typedef struct {
    u8 disp[0x50];
    u8 draw0[0xF0];
    u8 draw1[0xF0];
} DBuff_0015AEE8;

s32 sceGsResetPath(void);
s32 sceGsResetGraph(s16, s16, s16, s16);
s32 sceGsSetDefDBuff(void *, s16, s16, s16, s16, s16, s16);
void FlushCache(s32);
s32 sceGsSyncV(s32);
s32 sceGsPutDrawEnv(void *);
s32 sceGsSyncPath(s32, u16);

void func_0015AEE8(void) {
    DBuff_0015AEE8 db;
    s16 h;

    sceGsResetPath();
    if (D_006354FF) {
        sceGsResetGraph(0, 0, 0x50, 0);
    } else if (!D_00635480) {
        sceGsResetGraph(0, 1, 2, 0);
    } else {
        sceGsResetGraph(0, 1, 3, 0);
    }
    h = 0x1C0;
    if (D_00635480) {
        h = 0x200;
    }
    sceGsSetDefDBuff(&db, 0, 0x200, h, 2, 0x31, 1);
    FlushCache(0);
    sceGsSyncV(0);
    sceGsPutDrawEnv(db.draw0);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(db.draw1);
    sceGsSyncPath(0, 0);
}
