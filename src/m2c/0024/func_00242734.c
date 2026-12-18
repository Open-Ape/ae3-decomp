#include "common.h"

typedef struct {
    s32 f0;
    void *f4;
    s32 f8;
    u8 pad[0x54];
    void *resource;
    s32 f64, f68, f6C;
    s32 *f70;
} Source;

typedef struct {
    u8 pad[0x10];
    void *f10;
    s32 f14, f18;
} Target;

typedef struct {
    void *resource;
    s32 *f4;
    s32 *f8;
    s32 fC;
    s32 (*callback)(void *, s32, u16 *, s32, f32 *, f32 *);
    s32 adjustment;
    void *target;
} Binding;

extern u8 D_006490D0;
s32 func_003A8340(void *, s32);
s32 func_00242284(void *, s32, u16 *, s32, f32 *, f32 *);

void func_00242734(Binding *self, Source *src, Target *target)
{
    void *resource = src->resource;
    self->resource = resource;
    func_003A8340(resource, D_006490D0);
    self->target = target;
    self->fC = src->f68;
    s32 value = src->f8;
    self->f4 = src->f70;
    self->f8 = &src->f64;
    target->f10 = src->f4;
    target->f18 = value;
    self->callback = func_00242284;
    self->adjustment = 0;
}
