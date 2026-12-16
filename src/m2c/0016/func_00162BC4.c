#include "common.h"

typedef struct { u128 r[4]; } M;
typedef struct { M m; u128 pos; } X;
void func_00441F40(M *);
void func_0015E060(void *, M *);
M *func_00441F70(M *, X *, M *);

void func_00162BC4(u8 *p, X *a, X *out) {
    u8 *q = p + 0x130;
    M m0, m1;
    func_00441F40(&m1);
    func_0015E060(q, &m1);
    func_00441F40(&m0);
    func_00441F70(&m0, a, &m1);
    /* matching device: copy the matrix before loading the trailing position. */
    __builtin_memcpy(&out->m, &m0, sizeof(M));
    out->pos = a->pos;
}
