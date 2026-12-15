#include "common.h"

struct Obj_0045CEAC {
    s32 pad0;
    s32 count;
    s32 id;
    bool even;
    bool odd;
};

extern "C" f32 func_0010B0D4(s32, s32);

extern "C" void func_0045CEAC(Obj_0045CEAC *self, f32 limit)
{
    self->even = false;
    self->odd = false;
    f32 v = func_0010B0D4(self->id, self->count);
    if (v != 0.0f && v < limit) {
        s32 n = self->count;
        if ((bool)(n & 1)) {
            self->odd = true;
        } else {
            self->even = true;
        }
        self->count = n + 1;
    }
}
