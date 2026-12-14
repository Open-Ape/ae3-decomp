// func_0024CBFC: true while either of the task's two file handles is still busy in the static file manager.
#include "common.h"

struct Mgr { char pad; };

extern "C" {
void func_0049A688(Mgr *m);
extern s8 D_0072C7A0;
extern Mgr D_00771798;
bool func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
}

static inline Mgr *GetMgr()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

struct Task {
    u8 pad00[0xC];
    s32 id0C;
    s32 id10;
};

extern "C" bool func_0024CBFC(Task *t)
{
    Mgr *m = GetMgr();

    bool a;
    bool b;

    if (t->id10 >= 0) {
        a = !func_001DA880(m, t->id10, 0, 0);
    } else {
        a = false;
    }
    if (t->id0C >= 0) {
        b = !func_001DA880(m, t->id0C, 0, 0);
    } else {
        b = false;
    }

    return a || b;
}
