#include "common.h"

typedef struct { u8 b[0x80]; } E;
typedef struct { s32 n; u8 b4; u8 pad[0xB]; E e[1]; } S;
s32 func_00108F0C(E *);

void func_00108DE8(S *p) {
    s32 i;
    p->b4 = 0;
    for (i = 0; i < p->n; i++) {
        if (func_00108F0C(&p->e[i]) != 0) {
            p->b4 = 1;
        }
    }
    p->n = 0;
}
