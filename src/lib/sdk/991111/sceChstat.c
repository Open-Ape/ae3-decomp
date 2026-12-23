#include "common.h"

typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} SemaParam;

struct sce_stat {
    u32 st_mode;
    u32 st_attr;
    u32 st_size;
    u8 st_ctime[8];
    u8 st_atime[8];
    u8 st_mtime[8];
    u32 st_hisize;
    u32 st_private[6];
};

typedef struct {
    s32 sema;
    void *rbuf;
    s32 rsize;
    u32 cbit;
    struct sce_stat stat;
    u8 name[0x400];
} ChstatRpc;

extern ChstatRpc D_0076BFC0;
extern s32 D_006A181C;
extern u8 D_0076D6C0[];
extern s32 D_0076CC00[];
extern u8 D_0072B7C0[];

s32 _sceFsWaitS(s32);
s32 _sceFsSigSema(void);
s32 sceFsInit(void);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceSifWriteBackDCache(void *, s32);
s32 sceFsSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

s32 sceChstat(const u8 *name, struct sce_stat *buf, u32 cbit)
{
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;
    ChstatRpc *rd = &D_0076BFC0;

    _sceFsWaitS(0xD);
    if (D_006A181C == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        if ((rd->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
        i = 0x3FF;
    }
    rd->stat = *buf;
    rd->cbit = cbit;
    sp.max_count = 1;
    sp.option = (u32)D_0072B7C0;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->rbuf = &result;
    rd->sema = sema;
    rd->rsize = 4;
    sceSifWriteBackDCache(&D_0076BFC0, 0x450);
    if (sceFsSifCallRpc(D_0076D6C0, 0xD, 0, &D_0076BFC0, i + 0x51, D_0076CC00, 4, 0, 0, 0) < 0) {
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
