#include "common.h"

typedef struct { s32 pad, count; f32 time; } State;
extern State D_00649910;
extern u8 func_00207F84(void);
extern s32 func_00236634(void);

s32 func_004D6EEC(void)
{
    State *p = &D_00649910;
    if (func_00207F84())
        return 0;
    if (func_00236634() == 0)
        return p->count <= 0 && p->time <= 0.f;
    if (func_00236634() == 3)
        return p->time <= 0.f;
    return 0;
}
