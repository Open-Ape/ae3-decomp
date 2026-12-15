#include "common.h"

typedef struct { u128 q[2]; } L;
typedef struct { u8 pad[0x40]; u128 q40; } Y;
typedef struct { u8 pad[0x48]; Y *y; } X;
extern L D_006D47A0;
void func_001A73CC(L *, u128, f32);

void func_001ADB20(void *a, void *b, X *x) {
    u128 v = x->y->q40;
    L l = D_006D47A0;
    func_001A73CC(&l, v, 1.0f);
}
