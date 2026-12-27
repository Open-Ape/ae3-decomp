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

extern "C" void **AimTarget_getEntity(void *);
extern "C" void PlayerEffects_vibrate(void *, s32, f32);
extern "C" f32 Random_float(void *, f32, f32);
extern "C" u8 gameRandom[];

/* matching device: share the tail call across all four scale choices. */
static inline void Set(u8 *owner, s32 index, f32 scale)
{
    /* matching device: prepare the scale in the argument register. */
    register f32 amount asm("$f12") = scale;
    u8 *p = owner;
    /* matching device: form the adjusted owner pointer only after loading the scale. */
    asm("" : "+r"(p) : "f"(amount));
    PlayerEffects_vibrate(p + 0x3D0, index, amount);
}

/* Applies a catch request to a live target, records the resulting catch kind and vibrates the controller according to
 * the request and rank. */
extern "C" void CatchTarget_giveResult(State *self, s32 kind, s32 value)
{
    if (self->status == 1 || !AimTarget_getEntity(self))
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
        f32 scale = Random_float(gameRandom, 0.0f, 0.05f) + 0.97f;
        Set(self->owner, 14, scale <? 1.0f);
    }
}
