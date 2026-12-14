#include "common.h"

typedef struct {
    u8 pad[0x18];
    f32 b[4];
    f32 a[4];
    u8 pad38[0x120 - 0x38];
    f32 c;
    s32 d;
} Obj;

extern s32 D_0064998C;

void func_002B69B0(Obj *self) {
    self->d = 0;
    self->a[D_0064998C] = 0.23f;
    self->b[D_0064998C] = 1.6f;
    self->c = 1.36f;
}
