#include "common.h"

typedef struct { s128 a, b; } Name;
/* The owner supplies a model at 0x14. The action compares two time fields. */
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *owner;
    u8 pad[8];
    f32 step;
    u8 gap[8];
    f32 duration, time;
} Action;
extern const Name D_007069D0;
void func_002767F4(void *);
s32 func_00276B68(void *, const Name *, s32, s32, f32);
void func_00277118(void *, u32, f32);
f32 func_002773D4(void *, s32, s32);

s32 func_005660BC(Action *p)
{
    f32 time = p->time;
    void *model = p->owner->model;
    if (time < 0.0f) {
        p->time = 0.0f;
        Name name = D_007069D0;
        if (func_00276B68(model, &name, 0, 0, 0.0f))
            func_002767F4(model);

        p->duration = func_002773D4(model, 0, 0) * 0.5f;
        func_00277118(model, 0, 2.0f);
    } else {
        p->time = time + p->step;
    }
    f32 now = p->time;
    f32 duration = p->duration;
    return duration <= now ? 2 : 0;
}
