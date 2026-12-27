/* matching device: -mvu0-use-vf1-vf31 enables VU0 subtraction and addition. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));

void SightSensor_update(void *, const s128 *, const s128 *, const s128 *);
s128 GroundBehavior_probeGround(void *, Vec *, f32);
s128 NavWalker_move(s32, s128 *);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);

/* The model and state fields are inferred from the call sites. */
s32 GroundBehavior_updateProvoke(GroundBehavior *self)
{
    s128 direction;
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    void *start = self->actor;
    direction = M2C_FIELD(M2C_FIELD(start, void **, 0x14), s128 *, 0x50);
    void *last = start + 0x1A0;
    SightSensor_update(&self->sweep, start + 0x230, &direction, last);
    part = (void **)self->animation;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, &self->animation);
    Puppet_update(M2C_FIELD(self->actor, void **, 0x14));
    void *first = self->actor;
    model = M2C_FIELD(first, void **, 0x14);
    input = M2C_FIELD(model, s128 *, 0x40);
    adjusted = NavWalker_move(M2C_FIELD(first, s32 *, 0x4C), &input);
    Puppet_setPosition(M2C_FIELD(self->actor, void **, 0x14), &adjusted);

    void *second = self->actor;
    f32 h = M2C_FIELD(second, f32 *, 0x88);
    pos = M2C_FIELD(M2C_FIELD(second, void **, 0x14), s128 *, 0x40);
    shift = simd_Vector_make(0.0f, h, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    moved = GroundBehavior_probeGround(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    state = self->actor;
    if (M2C_FIELD(state, _Bool *, 0x90))
        Puppet_setPosition(M2C_FIELD(state, void **, 0x14), &result);
    return 0;
}
