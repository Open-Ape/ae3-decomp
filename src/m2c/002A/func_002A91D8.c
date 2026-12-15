#include "common.h"

typedef struct {
    u8 pad[8];
    f32 v;
} T_002A91D8;

typedef struct {
    u8 pad0[0x2C];
    f32 a;
    f32 b;
    u8 pad34[0x54];
    T_002A91D8 **t;
} S_002A91D8;

S_002A91D8 *func_002A8FFC(void);
void func_002A8930(S_002A91D8 *, s32);

S_002A91D8 *func_002A91D8(void)
{
    S_002A91D8 *o = func_002A8FFC();

    if (o != 0) {
        f32 k;
        func_002A8930(o, 1);
        k = 1.0f;
        o->b = (*o->t)->v - k;
        o->a = k;
    }
    return o;
}
