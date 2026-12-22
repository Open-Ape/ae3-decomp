#include "common.h"

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad[0xD0];
    f32 value;
#else
    u8 pad[0xDC];
    volatile f32 value; /* matching device: volatile, retail reloads it after the timer store */
    s32 timer;
#endif
} Obj;

typedef struct {
    u8 pad[0x18];
    Obj *obj;
} Self;

f32 func_001E74AC(Self *self, f32 value) {
    Obj *obj = self->obj;
    f32 old;
#ifndef VERSION_SCPS_15096
    if (value != obj->value)
        obj->timer = 0;
#endif
    old = obj->value;
    obj->value = value;
    return old;
}
