#include "common.h"

struct Obj_0046A820 {
    u8 pad0[0x60];
    s32 mode;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    bool busy;
};

extern "C" void func_00104470(void *, s32);

extern "C" void func_0046A820(Obj_0046A820 *self)
{
    s32 mode = -1;
    if (!self->busy && !(0.0f < self->timer)) {
        mode = self->mode;
    }
    switch (mode) {
    case 0:
        func_00104470(self, 1);
        self->timer = 1.0f;
        break;
    case 1:
        func_00104470(self, 1);
        break;
    case -1:
        break;
    }
}
