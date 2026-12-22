// Preference::initialize(): loads the preference file from the memory-card/file manager once at boot.
#include "common.h"

struct Mgr { char pad; };
struct FileInfo { s32 pad0[2]; s32 size; s32 pad[13]; };

struct B_0036C308 {
    B_0036C308();
    virtual void key();
    virtual ~B_0036C308();
    s32 f4;
};
struct C_006A5BE0 : B_0036C308 {
    C_006A5BE0() { buf[0] = 0; n = 0; }
    virtual void key();
    virtual ~C_006A5BE0() {}
    char buf[0x400];
    s32 n;
};

extern "C" {
extern s32 D_00635470;
extern s32 D_0063526C;
extern char D_006CCB10[];
extern char D_006CCB28[];
extern char D_006CCAE8[];
extern s8 D_0072C7A0;
extern Mgr D_00771798;
s32 func_00159E10(void);
s32 sprintf(char *buf, const char *fmt, ...);
void func_0049A688(Mgr *m);
s32 func_00435D60(s32);
s32 func_001DA940(Mgr *m, s32 *id, const char *path, FileInfo *info);
#ifdef VERSION_SCPS_15096
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size);
#else
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size, s32 b);
#endif
s32 func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
s32 func_001DB6A4(Mgr *m, s32 id, s32 *res);
s32 func_001DB798(Mgr *m, s32 id);
void *func_0036EDAC(s32 size, const char *file, const char *func);
s32 func_0036EDE8(void *p);
s32 func_0036C3B4(B_0036C308 *self, void *buf, s32 size, s32 mode) throw();
}

static inline Mgr *GetMgr()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        *(volatile s8 *)&D_0072C7A0 = 1;
    }
    return &D_00771798;
}

static inline s32 GetRes(Mgr *m, s32 id, s32 *res) { return func_001DB6A4(m, id, res); }

struct Preference { static void initialize(); };

void Preference::initialize()
{
    char path[0x80];
    FileInfo info;
    s32 id;
    s32 res;
    void *buf;
    Mgr *m;

    if (D_00635470 != 0)
        return;
    func_00159E10();
    sprintf(path, D_006CCB10, D_0063526C);
    m = GetMgr();
    s32 *pid = &id;
    func_00435D60(0);
    if (!func_001DA940(m, pid, path, &info) || !func_001DA880(m, id, 1, 0) || !GetRes(m, id, &res))
        res = -1;
    func_001DB798(m, id);
    if (res < 0)
        return;
    buf = func_0036EDAC(info.size, D_006CCB28, D_006CCAE8);
    func_00435D60(0);
#ifdef VERSION_SCPS_15096
    if (!func_001DAC20(m, pid, path, buf, 0, info.size) || !func_001DA880(m, id, 1, 0) || !GetRes(m, id, &res))
        res = -1;
#else
    if (!func_001DAC20(m, pid, path, buf, 0, info.size, 0) || !func_001DA880(m, id, 1, 0) || !GetRes(m, id, &res))
        res = -1;
#endif
    func_001DB798(m, id);
    if (res >= 0) {
        C_006A5BE0 obj;
        func_0036C3B4(&obj, buf, info.size, 1);
    }
    func_0036EDE8(buf);
}
