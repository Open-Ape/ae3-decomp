#include "common.h"

struct Lock;
extern "C" {
extern Lock D_006EE528;
extern void *D_00650BB0[];
s32 func_0024B820(Lock *p, s32 v) throw();
s32 func_0024B828(Lock *p) throw();
s32 func_00284178(void) throw();
void func_0052028C(void *) throw();
void func_00288798(void);
}

struct Lock {
    u8 pad[0x10];
};

static inline void LockAll() { func_0024B820(&D_006EE528, 0x80000080); }

void func_00288798(void)
{
    if (func_00284178()) {
        return;
    }
    LockAll();
    for (s32 i = 0x21; i >= 0; i--) {
        if (D_00650BB0[i]) {
            func_0052028C(D_00650BB0[i]);
        }
    }
    func_0024B828(&D_006EE528);
}
