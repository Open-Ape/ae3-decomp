#include "common.h"

typedef struct Obj25D {
    s32 key;
    s32 pad4;
    s32 ids[1];
} Obj25D;

void *func_00252E1C(void);
void *func_00252CD8(void *mgr, s32 key, s32 id);
void func_00252CF0(void *mgr, s32 on);

/* Whether slot i is set in the manager, optionally switching it on when it is not. */
s32 func_0025D878(Obj25D *self, s32 i, u8 force)
{
    s32 *id = (s32 *)(i * 4 + (s32)self->ids);
    void *mgr;

    s32 r;

    if (*id != -1) {
        mgr = func_00252E1C();
        if (func_00252CD8(mgr, self->key, *id)) {
            r = 1;
        } else if (force) {
            func_00252CF0(mgr, 1);
            r = 1;
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}
