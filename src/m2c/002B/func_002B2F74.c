#include "common.h"

typedef struct { u128 q[2]; } L;
typedef struct { u8 pad[8]; s32 i8; u8 bC; u8 pad2[3]; s32 i10; } S;
extern L D_006F7350, D_006F7370;
s32 func_00362178(const L *);

void func_002B2F74(S *p, s32 n, u8 flag) {
    if (n >= 5) {
        p->i10 = 4;
    } else {
        p->i10 = n;
    }
    p->i8 = 0;
    p->bC = 1;
    L l;
    if (flag) {
        l = D_006F7350;
        func_00362178(&l);
    } else {
        l = D_006F7370;
        func_00362178(&l);
    }
}
