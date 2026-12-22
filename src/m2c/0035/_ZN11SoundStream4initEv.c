// SoundStream::init(): sets up the IOP stream memory and loads the stream header file through the static file
// manager. Retail has the prologue store in the first call's delay slot, which the C++ front end (with unwind
// info) never produces, so this is built as C under the mangled name.
#include "common.h"

typedef struct Mgr { char pad; } Mgr;

typedef struct SoundStreamData {
    s32 pad0[3];
    s32 size;        // 0x0C
    void *iopMem;    // 0x10
    s32 pad14[4];
    char name[0x40]; // 0x24
    s32 pad64[3];
    void *buf;       // 0x70
} SoundStreamData;

extern SoundStreamData D_00742C48;
extern u8 D_006354D0;
extern s8 D_0072C7A0;
extern Mgr D_00771798;
extern char D_00713DD0[];
extern char D_00713DF0[];
extern char D_00713DB0[];
s32 func_003F69D8(void);
s32 func_003F6A68(s32, s32);
void *sceSifAllocSysMemory(s32, s32, void *);
void *func_00101674(s32, s32);
void func_0049A688(Mgr *m);
s32 func_00159C20(void);
s32 func_0042BDA0(char *, s32, const char *, ...);
s32 func_001DACF8(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size, s32 b);
s32 func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
s32 func_001DB6A4(Mgr *m, s32 id, s32 *res);
s32 func_001DB798(Mgr *m, s32 id);
s32 func_001008E0(void *buf, s32 *a, s32 *b);
void free(void *);
void *func_0036EDAC(s32 size, const char *file, const char *func);

static inline Mgr *GetMgr(void)
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        *(volatile s8 *)&D_0072C7A0 = 1;
    }
    return &D_00771798;
}

static inline s32 GetRes(Mgr *m, s32 id, s32 *res) { return func_001DB6A4(m, id, res); }
static inline s32 Parse(void *buf, s32 *a, s32 *b) { return func_001008E0(buf, a, b); }

#ifdef VERSION_SCPS_15096
void _ZN11SoundStream4initEv(void)
{
    func_003F69D8();
    func_003F6A68(0, 2);
    D_00742C48.iopMem = sceSifAllocSysMemory(0, D_00742C48.size, 0);
}
#else
void _ZN11SoundStream4initEv(void)
{
    s32 id;
    s32 res;
    s32 sectors;
    s32 b;
    SoundStreamData *d;
    Mgr *m;
    void *tmp;

    func_003F69D8();
    func_003F6A68(0, 2);
    d = &D_00742C48;
    d->iopMem = sceSifAllocSysMemory(0, d->size, 0);
#ifndef VERSION_SCPS_15096
    d->buf = 0;
    if (!D_006354D0)
        return;
    tmp = func_00101674(0x40, 0x800);
    m = GetMgr();
    func_0042BDA0(d->name, 0x40, D_00713DD0, func_00159C20());
    func_001DACF8(m, &id, d->name, tmp, 0, 0x800, 0);
    func_001DA880(m, id, 1, 0);
    GetRes(m, id, &res);
    func_001DB798(m, id);
    if (res < 0 || Parse(tmp, &sectors, &b) != 0) {
        free(tmp);
        return;
    }
    free(tmp);
    d->buf = func_0036EDAC(sectors << 11, D_00713DF0, D_00713DB0);
    func_001DACF8(m, &id, d->name, d->buf, 0, sectors << 11, 0);
    func_001DA880(m, id, 1, 0);
    func_001DB798(m, id);
#endif
}
#endif
