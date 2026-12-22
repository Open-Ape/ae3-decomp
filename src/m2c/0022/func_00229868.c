#include "common.h"

typedef struct {
    s32 id;
    s32 pad;
    u8 list[4];
} Mgr;

s32 func_004ED1D8(void *, void *);
s32 func_004ED220(Mgr *, s32);
void *func_00252E1C(void);
void func_00252CA4(void *, s32, s32);
void func_0048C0C0(void *, s32 *);

void func_00229868(Mgr **self, s32 key) {
    Mgr *m = *self;
    if (func_004ED1D8(m, key) != 0)
        return;
    if (func_004ED220(m, key) != 0)
        return;
    func_00252CA4(func_00252E1C(), m->id, key);
    func_0048C0C0(m->list, &key);
}
