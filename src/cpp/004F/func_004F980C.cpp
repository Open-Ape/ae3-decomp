#include "common.h"

struct Obj_004F980C {
    u8 pad0[0x58];
    f32 time;
    f32 duration;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 area;
    f32 x;
    f32 y;
};

extern f32 D_00635488;
extern "C" void func_0020AF68(void *);

extern "C" void func_004F980C(Obj_004F980C *self)
{
    self->time += D_00635488;
    f32 t = self->time / self->duration;
    self->x = (self->x1 - self->x0) * t + self->x0;
    self->y = (self->y1 - self->y0) * t + self->y0;
    self->area = self->x * self->y;
    if (t >= 1.0f) {
        func_0020AF68(self);
    }
}
