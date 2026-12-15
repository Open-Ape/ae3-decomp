#include "common.h"

typedef struct { u128 r[6]; } M;
typedef struct { u8 pad[0x40]; u128 r[6]; } T;
T *func_002BD474(void *, s32, s32, u128, u128);

T *func_002BD548(void *p, s32 n, u128 x, u128 y, M *m) {
    T *t = func_002BD474(p, 0, n + 0x41, x, y);
    t->r[0] = m->r[0];
    t->r[1] = m->r[1];
    t->r[2] = m->r[2];
    t->r[3] = m->r[3];
    t->r[4] = m->r[4];
    t->r[5] = m->r[5];
    return t;
}
