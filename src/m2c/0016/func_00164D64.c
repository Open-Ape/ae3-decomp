#include "common.h"

typedef struct { void *o; s32 h4; } E;
typedef struct { E *e; } T;
typedef struct { T *t; } S;
s32 func_00164CEC(S *, s32);
void func_00163C14(void *, s32);

s32 func_00164D64(S *p, s32 k, s32 m) {
    s32 id = (u16)k;
    u32 index = id;
    s32 r;
    if (m == 3) {
        return func_00164CEC(p, id);
    }
    r = 0x8000;
    if (index < 128) {
        E *entry = &p->t->e[id];
        void *o = entry->o;
        if (o != NULL) {
            func_00163C14(o, m);
            r = 0;
        }
    }
    return r;
}
