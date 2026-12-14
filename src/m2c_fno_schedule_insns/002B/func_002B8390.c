#include "common.h"

typedef struct {
    u8 pad[0x84];
    f32 value;
    f32 scale;
    _Bool active;
} Obj;

void func_002B8390(Obj *self, f32 value) {
    self->value = value;
    self->active = 1;
    self->scale = 1.0f;
}
