/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and -fforce-addr stages the argument addresses. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

void SightSensor_update(void *, const s128 *, const s128 *, const s128 *);
s128 GroundBehavior_probeGround(void *, Vec *, f32);
s128 NavWalker_move(s32, s128 *);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);

void *EntityHandle_get(void *);
void zak_gnd_Machine_dispatch(void *, s32);
void *getPlayer(void);
void *EntityHandle_assign(void *, void *);
void *Puppet_getMatrix(void *);
s32 enemyEffect_updateMatrix(void *, void *);

/* The model and state fields are inferred from the call sites. */
s32 GroundBehavior_updateApproach(void *self, void *context)
{
    s128 direction;
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    void *entry = EntityHandle_get(M2C_FIELD(self, void **, 8) + 0x168);
    u32 ok = M2C_FIELD(entry, u32 *, 0x4C) < 2U;
    /* matching device: retain the low-byte test on the comparison result. */
    asm("" : "+r"(ok));
    if (!(u8)ok) {
        EntityHandle_assign(M2C_FIELD(self, void **, 8) + 0x168, getPlayer());
        zak_gnd_Machine_dispatch(context, 11);
        return 0;
    }
    enemyEffect_updateMatrix(self + 0x660, Puppet_getMatrix(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14)));
    void *start = M2C_FIELD(self, void **, 8);
    direction = M2C_FIELD(M2C_FIELD(start, void **, 0x14), s128 *, 0x50);
    void *last = start + 0x1A0;
    SightSensor_update(self + 0x580, start + 0x230, &direction, last);
    part = M2C_FIELD(self, void ***, 0x4B0);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, self + 0x4B0);
    part = M2C_FIELD(self, void ***, 0x4D4);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4D4);
    Puppet_update(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14));
    void *first = M2C_FIELD(self, void **, 8);
    model = M2C_FIELD(first, void **, 0x14);
    input = M2C_FIELD(model, s128 *, 0x40);
    adjusted = NavWalker_move(M2C_FIELD(first, s32 *, 0x4C), &input);
    Puppet_setPosition(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14), &adjusted);

    void *second = M2C_FIELD(self, void **, 8);
    f32 h = M2C_FIELD(second, f32 *, 0x88);
    pos = M2C_FIELD(M2C_FIELD(second, void **, 0x14), s128 *, 0x40);
    shift = simd_Vector_make(0.0f, h, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    moved = GroundBehavior_probeGround(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    state = M2C_FIELD(self, void **, 8);
    if (M2C_FIELD(state, _Bool *, 0x90))
        Puppet_setPosition(M2C_FIELD(state, void **, 0x14), &result);
    return 0;
}
