#include "common.h"

typedef struct {
    u8 pad[0xDC];
    volatile f32 value; /* matching device: volatile, retail reloads it after the timer store */
    s32 timer;
} Obj;

typedef struct {
    u8 pad[0x18];
    Obj *obj;
} Self;

f32 func_001E74AC(Self *self, f32 value) {
    Obj *obj = self->obj;
    f32 old;
    if (value != obj->value)
        obj->timer = 0;
    old = obj->value;
    obj->value = value;
    return old;
}
