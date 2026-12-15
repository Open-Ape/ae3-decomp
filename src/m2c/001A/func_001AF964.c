#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si r[4]; } M;
typedef struct { u8 pad[4]; u8 a4[8]; s32 hC; } S;
void func_0020B3F4(void *, void *);

void func_001AF964(S *p, M m) {
    if (--p->hC <= 0) {
        p->hC = 0;
        func_0020B3F4(p->a4, NULL);
    }
}
