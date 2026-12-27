/* matching device: -mvu0-use-vf1-vf31 enables VU0 subtraction and addition. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));

s128 GroundBehavior_probeGround(void *, Vec *, f32);
s128 NavWalker_move(s32, s128 *);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getY(Vec);

/* The model and state fields are inferred from the call sites. */
s32 GroundBehavior_updateImpulse(GroundBehavior *self)
{
    s128 input, adjusted;
    Vec diff;
    s128 result;
    void **part;
    void *state, *model;

    void *middle = &self->link4E0;
    void *extra = &self->link540;
    part = (void **)self->animation;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, &self->animation);
    part = (void **)self->link4D4;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4D4);
    part = (void **)self->link4E0;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, middle);
    part = self->link4EC;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4EC);
    part = self->link510;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link510);
    part = self->link540;
    if (part)
        M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, extra);
    Puppet_update(M2C_FIELD(self->actor, void **, 0x14));
    void *first = self->actor;
    model = M2C_FIELD(first, void **, 0x14);
    input = M2C_FIELD(model, s128 *, 0x40);
    adjusted = NavWalker_move(M2C_FIELD(first, s32 *, 0x4C), &input);
    Puppet_setPosition(M2C_FIELD(self->actor, void **, 0x14), &adjusted);

    if (M2C_FIELD(*M2C_FIELD(middle, void ***, 4), s32 (**)(void **), 8)((void **)self->link4E0_kind) == 2 &&
        M2C_FIELD(*M2C_FIELD(extra, void ***, 4), s32 (**)(void **), 8)((void **)self->link540_kind) == 2) {
        void *second = self->actor;
        f32 h = M2C_FIELD(second, f32 *, 0x88);
        s128 pos = M2C_FIELD(M2C_FIELD(second, void **, 0x14), s128 *, 0x40);
        s128 shift = simd_Vector_make(0.0f, h, 0.0f, 0.0f);
        diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
        s128 moved = GroundBehavior_probeGround(self, &diff, 100.0f);
        result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
        state = self->actor;
        if (M2C_FIELD(state, _Bool *, 0x90))
            Puppet_setPosition(M2C_FIELD(state, void **, 0x14), &result);
    } else {
        void *actor = self->actor;
        if (M2C_FIELD(actor, _Bool *, 0xB6)) {
            Vec offset;
            s128 pos = M2C_FIELD(M2C_FIELD(actor, void **, 0x14), s128 *, 0x40);
            s128 shift = simd_Vector_make(0.0f, M2C_FIELD(actor, f32 *, 0x88), 0.0f, 0.0f);
            offset = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
            s128 moved = GroundBehavior_probeGround(self, &offset, 100.0f);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
            M2C_FIELD(actor, f32 *, 0x88) += simd_getY(__builtin_mips5900_vsub(15, (Vec)pos, sum, (Vec)pos));
        }
    }
    return 0;
}
