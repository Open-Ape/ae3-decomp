#include "common.h"

/* Inferred from the virtual call and the fields at 0x6C through 0x7C. */
struct State {
    struct Vtable {
        void *pad[8];
        s32 (*update)(State *, s32);
    } *vt;
    u8 pad[0x68];
    u8 *owner;
    s32 result, status, value, mode;
};

extern "C" void **func_00352868(void *);
extern "C" void func_00349EC8(void *, s32, f32);
extern "C" f32 func_0036F548(void *, f32, f32);
extern "C" u8 D_00698E48[];

/* matching device: share the tail call across all four scale choices. */
static inline void Set(u8 *owner, s32 index, f32 scale)
{
    /* matching device: prepare the scale in the argument register. */
    register f32 amount asm("$f12") = scale;
    u8 *p = owner;
    /* matching device: form the adjusted owner pointer only after loading the scale. */
    asm("" : "+r"(p) : "f"(amount));
    func_00349EC8(p + 0x3D0, index, amount);
}

extern "C" void func_0034ACCC(State *self, s32 kind, s32 value)
{
    if (self->status == 1 || !func_00352868(self))
        return;
    self->value = value;
    self->result = self->vt->update(self, kind);
    if (self->mode == 3) {
        Set(self->owner, 14, 0.7f);
    } else if (kind == 1) {
        Set(self->owner, 14, 0.5f);
    } else if (self->mode == 2) {
        Set(self->owner, 15, 1.0f);
    } else {
        f32 scale = func_0036F548(D_00698E48, 0.0f, 0.05f) + 0.97f;
        Set(self->owner, 14, scale <? 1.0f);
    }
}
