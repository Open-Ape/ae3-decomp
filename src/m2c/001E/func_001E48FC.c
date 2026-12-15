#include "common.h"

typedef struct { u128 q[2]; } L;
typedef struct { u8 pad[0x210]; L l; } X;
typedef struct { u8 pad[0x18]; X *x; } S;

void func_001E48FC(S *p, L l) {
    p->x->l = l;
}
