#include "common.h"

typedef struct {
    u8 pad[8];
    u8 kind;
    f32 scale;
} Obj;

void func_00199BB0(Obj *self, s32 kind, u8 reset) {
    self->kind = kind;
    if (reset)
        self->scale = 1.0f;
}
