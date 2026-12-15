#include "common.h"

typedef struct Obj2C8 {
    u8 pad0[0x23C];
    f32 timer;
    u8 pad240[0x48];
    s32 state;
} Obj2C8;

extern u32 D_00649714;
void func_002C773C(Obj2C8 *self, s32 mask, f32 t);
void func_002C6108(Obj2C8 *self);

/* Updates, then picks the next state from the pressed buttons. */
void func_002C8774(Obj2C8 *self)
{
    u32 pad;

    func_002C773C(self, 0x03030303, 0.3f);
    func_002C6108(self);
    pad = D_00649714;
    if (pad & 4) {
        self->timer = 0.0f;
        self->state = 0x1A;
    } else if (pad & 8) {
        self->timer = 0.0f;
        self->state = 0x1D;
    } else if (pad & 0x20) {
        self->timer = 0.0f;
        self->state = 0x14;
    } else if (pad & 0x10) {
        self->timer = 0.0f;
        self->state = 0x17;
    }
}
