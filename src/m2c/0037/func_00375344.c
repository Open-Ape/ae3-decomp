#include "common.h"
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x40];
    s128 position;
    s32 mode;
    f32 start, time;
    u8 pad5C[8];
    f32 range;
    u8 active;
} Object;
extern void *D_00649D60;
extern u8 D_00698E48[];
extern f32 D_00699828;
s32 func_0027240C(void *, void *);
f32 func_0036F548(void *, f32, f32);

void func_00375344(Object *p)
{
    f32 dt;
    void *src = (void *)func_0027240C(D_00649D60, p);
    p->position = M2C_FIELD(src, s128 *, 0x20);
    f32 range = p->range;
    p->time = p->start;
    dt = func_0036F548(D_00698E48, 0, range);
    p->time += dt + D_00699828;
    if (p->mode == 1)
        p->active = 1;
}
