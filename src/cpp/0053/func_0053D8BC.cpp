#include "common.h"

struct Obj_0053D8BC {
    void *node;
    s32 pad4;
    f32 cur;
    f32 target;
};

extern s32 D_0073FF28;
extern "C" void func_0038EBB8(void *, f32, f32);

extern "C" void func_0053D8BC(Obj_0053D8BC *self, u8 snap)
{
    f32 t = (f32)D_0073FF28 * 0.078f;
    self->target = t;
    if (snap) {
        self->cur = t;
    } else if (self->cur < t) {
        self->cur = self->cur + (t - self->cur) * 0.16666666f;
    } else if (t < self->cur) {
        self->cur = self->cur - (self->cur - t) * 0.16666666f;
    }
    func_0038EBB8(self->node, -self->cur, 0.0f);
}
