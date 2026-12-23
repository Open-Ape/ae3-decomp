#include "common.h"

typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} SemaParam;

typedef struct {
    s32 sema;
    void *rbuf;
    s32 rsize;
    void *stat;
    u8 name[0x400];
} GetstatRpc;

extern GetstatRpc D_0076BFC0;
extern s32 D_006A181C;
extern u8 D_0076D6C0[];
extern s32 D_0076CC00[];
extern u8 D_0072B7A8[];

s32 _sceFsWaitS(s32);
s32 _sceFsSigSema(void);
s32 sceFsInit(void);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceFsSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

s32 sceGetstat(const u8 *name, void *stat) {
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;
    GetstatRpc *p = &D_0076BFC0;

    _sceFsWaitS(0xC);
    if (D_006A181C == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        if ((p->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        p->name[0x3FF] = 0;
        i = 0x3FF;
    }
    p->stat = stat;
    sp.max_count = 1;
    sp.option = (u32)D_0072B7A8;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    p->sema = sema;
    p->rbuf = &result;
    p->rsize = 4;
    if (sceFsSifCallRpc(D_0076D6C0, 0xC, 0, &D_0076BFC0, i + 0x11, D_0076CC00, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)D_0076CC00 | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
