#include "common.h"
typedef struct { void *obj; s32 data[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    u8 pad[0x14];
    Timer timer;
    u8 pad44;
    u8 played;
    s32 index;
} Action;
typedef struct { const char *name; f32 time; const char *sound; } Step;
extern const Step D_006B0C58[];
s32 func_00313A88(void **);
f32 func_00313B20(void *);
Name Octaword_fromText(const char *);
Timer func_003138C4(void *, Name *, f32);
s32 func_00362178(const Name *);

s32 func_005595D4(Action *self)
{
    Timer tmp;
    Name name;
    Timer *timer = &self->timer;
    if (timer->obj && func_00313A88(&timer->obj)) {
        ++self->index;
        if (!D_006B0C58[self->index].name)
            return 2;
        timer->obj = 0;
    }
    const Step *step = &D_006B0C58[self->index];
    if (!self->timer.obj) {
        void *model = self->actor->model;
        name = Octaword_fromText(step->name);
        tmp = func_003138C4(model, &name, step->time);
        *timer = tmp;
        self->played = 0;
    } else if (step->sound && !self->played && func_00313B20(timer) > 0.2f) {
        name = Octaword_fromText(step->sound);
        func_00362178(&name);
        self->played = 1;
    }
    return 0;
}
