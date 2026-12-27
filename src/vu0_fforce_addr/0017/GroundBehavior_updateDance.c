/* matching device: -mvu0-use-vf1-vf31 enables VU0 subtraction and addition with -fforce-addr. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));

s128 GroundBehavior_probeGround(void *, Vec *, f32);
s128 NavWalker_move(s32, s128 *);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);

/* The model and state fields are inferred from the call sites. */
s32 GroundBehavior_updateDance(GroundBehavior *self)
{
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    void *middle = &self->link4E0;
    part = (void **)self->animation;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, &self->animation);
    part = (void **)self->link4D4;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4D4);
    part = (void **)self->link4E0;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, middle);
    part = self->link4EC;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4EC);
    Puppet_update(M2C_FIELD(self->actor, void **, 0x14));

    /* matching device: keep the lookup after the call and use t7 for the table walk. */
    while (0) {}
    register void **lookup asm("t7") = M2C_FIELD(middle, void ***, 4);
    if (M2C_FIELD(*lookup, s32 (**)(void **), 8)((void **)self->link4E0_kind) == 1)
        return 0;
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
