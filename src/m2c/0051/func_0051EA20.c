#include "common.h"

typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} CdClock;

typedef struct {
    s32 w;
    s32 h;
    f32 aspect;
} Shot;

typedef struct {
    char *name;
    s32 res;
} Capture;

typedef struct Mgr Mgr;

extern s32 D_00649DC4;
extern s32 D_00649DC8;
extern s32 D_0063526C;
extern f32 D_006EE194;
extern f32 D_006EE198;
extern char D_006EE158[];
extern char D_006EE160[];
extern char D_006EE168[];
extern char D_006EE170[];

s32 sprintf(char *buf, const char *fmt, ...);
s32 sceCdReadClock(CdClock *c);
Mgr *func_0051EF34(void);
#ifdef VERSION_SCPS_15096
s32 func_001DAF20(Mgr *m, s32 *id, const char *path, s32 mode, s32 perm, s32 size);
#else
s32 func_001DAF20(Mgr *m, s32 *id, const char *path, s32 mode, s32 perm, s32 size, s32 a, s32 b);
#endif
s32 func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
s32 func_001DB6A4(Mgr *m, s32 id, s32 *res);
s32 func_001DB798(Mgr *m, s32 id);
s32 func_0051EF7C(void *dst, void *src, s32 n);

#ifdef VERSION_SCPS_15096
void func_0049A688(Mgr *m);
void func_JP_00511A00(char *path, const char *name, u8 high);
extern s8 D_0072C7A0;
extern Mgr D_00771798;

/* The file manager is a function-local static here, constructed on the first use. */
static inline Mgr *Manager(void)
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

/* An older form: another function makes the path. */
void func_0051EA20(Capture *cap, u8 high)
{
    Shot s;
    char path[0x80];
    s32 id;
    s32 size;
    s32 n;
    s32 *pid;
    s32 n3;
    s32 total;
    char *p;
    Mgr *m;

    s.h = D_00649DC4;
    s.w = 0x200;
    s.aspect = *(D_00649DC8 == 0 ? &D_006EE194 : &D_006EE198);
    n = s.w * s.h;
    n3 = n * 3;
    size = high ? n * 0x30 : n3;
    total = size + 0xC;
    m = Manager();
    p = path;
    func_JP_00511A00(p, cap->name, high);
    pid = &id;
    if (!func_001DAF20(m, pid, p, 0x602, 0x1FF, total) || !func_001DA880(m, id, 1, 0) ||
        !func_001DB6A4(m, id, &cap->res) || cap->res < 0)
        cap->res = -1;
    func_001DB798(m, id);
    func_0051EF7C(cap, &s, 0xC);
}
#else
void func_0051EA20(Capture *cap, u8 high)
{
    Shot s;
    char path[0x80];
    CdClock clk;
    s32 id;
    s32 size;
    s32 n;
    s32 *pid;
    char *ext;
    s32 n3;
    s32 total;
    char *name;
    char *p;
    Mgr *m;

    s.h = D_00649DC4;
    s.w = 0x200;
    s.aspect = *(D_00649DC8 == 0 ? &D_006EE194 : &D_006EE198);
    n = s.w * s.h;
    n3 = n * 3;
    size = high ? n * 0x30 : n3;
    total = size + 0xC;
    p = path;
    name = cap->name;
    if (name != NULL) {
        sprintf(p, D_006EE160, name, high ? D_006EE158 : D_006EE168);
    } else {
        sceCdReadClock(&clk);
        name = (char *)D_0063526C;
        ext = high ? D_006EE158 : D_006EE168;
        sprintf(p, D_006EE170, name, clk.month, clk.day, clk.hour, clk.minute, clk.second, ext);
    }
    m = func_0051EF34();
    pid = &id;
    if (!func_001DAF20(m, pid, p, 0x602, 0x1FF, total, 0, 0) || !func_001DA880(m, id, 1, 0) ||
        !func_001DB6A4(m, id, &cap->res) || cap->res < 0)
        cap->res = -1;
    func_001DB798(m, id);
    func_0051EF7C(cap, &s, 0xC);
}
#endif
