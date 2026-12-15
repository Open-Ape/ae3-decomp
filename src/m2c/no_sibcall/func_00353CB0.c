#include "common.h"

typedef struct { u128 a; u128 b; } Pair;
typedef struct { u128 *a; u128 *b; } Refs;
typedef struct {
    u8 pad[0x10];
    u8 f10[0x40];
    s32 f50;
    u8 pad54[0x8C];
    Pair *fE0;
    u8 padE4[0x2C];
    Refs *f110;
} S;

void func_00353794(void *, u128, u128);

void func_00353CB0(S *p) {
    u128 a, b;
    if (p->f50 != 0) {
        if (p->fE0 != NULL) {
            a = p->fE0->a;
            b = p->fE0->b;
        } else {
            a = *p->f110->a;
            b = *p->f110->b;
        }
        func_00353794(p->f10, a, b);
    }
}
