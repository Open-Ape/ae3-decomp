#include "common.h"

struct Mgr { char pad; };

struct File24F {
    s32 id;
    s8 path[1];
};

extern "C" {
extern s8 D_0072C7A0;
extern Mgr D_00771798;
void func_0049A688(Mgr *m);
s32 func_0024F5F8(File24F *f, s32 z);
s32 func_001DB240(Mgr *m, s8 *path, s32 id, s32 a, s32 b);
}

static inline Mgr *GetMgr()
{
    s8 *g = &D_0072C7A0;
    if (!*g) {
        func_0049A688(&D_00771798);
        *g = 1;
    }
    return &D_00771798;
}

/* Ready-checks the file, then hands it to the static file manager. */
extern "C" s32 func_0024F74C(File24F *self, s32 a, s32 b)
{
    if (func_0024F5F8(self, 0)) {
        return func_001DB240(GetMgr(), self->path, self->id, a, b) != 0;
    }
    return 0;
}
