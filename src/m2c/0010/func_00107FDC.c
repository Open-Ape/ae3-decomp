#include "common.h"

typedef struct { u128 r[4]; } M;
typedef struct { u8 pad[0x90]; M m; } S;

void func_00107FDC(S *p, M m) {
    p->m = m;
}
