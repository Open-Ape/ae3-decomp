/* matching device: -mvu0-use-vf1-vf31 enables VU0 subtraction and addition with -fforce-addr. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

s128 func_00174998(void *, Vec *, f32);
s128 func_00186868(s32, s128 *);
void func_00276234(void *, s128 *);
void func_002782E0(void *);
s128 func_0044BD3C(f32, f32, f32, f32);

/* The model and state fields are inferred from the call sites. */
s32 func_00175928(void *self)
{
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    void *middle = self + 0x4E0;
    part = M2C_FIELD(self, void ***, 0x4B0);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, self + 0x4B0);
    part = M2C_FIELD(self, void ***, 0x4D4);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4D4);
    part = M2C_FIELD(self, void ***, 0x4E0);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, middle);
    part = M2C_FIELD(self, void ***, 0x4EC);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4EC);
    func_002782E0(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14));

    /* matching device: keep the lookup after the call and use t7 for the table walk. */
    while (0) {}
    register void **lookup asm("t7") = M2C_FIELD(middle, void ***, 4);
    if (M2C_FIELD(*lookup, s32 (**)(void **), 8)(M2C_FIELD(self, void ***, 0x4E4)) == 1)
        return 0;
    void *first = M2C_FIELD(self, void **, 8);
    model = M2C_FIELD(first, void **, 0x14);
    input = M2C_FIELD(model, s128 *, 0x40);
    adjusted = func_00186868(M2C_FIELD(first, s32 *, 0x4C), &input);
    func_00276234(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14), &adjusted);

    void *second = M2C_FIELD(self, void **, 8);
    f32 h = M2C_FIELD(second, f32 *, 0x88);
    pos = M2C_FIELD(M2C_FIELD(second, void **, 0x14), s128 *, 0x40);
    shift = func_0044BD3C(0.0f, h, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    moved = func_00174998(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    state = M2C_FIELD(self, void **, 8);
    if (M2C_FIELD(state, _Bool *, 0x90))
        func_00276234(M2C_FIELD(state, void **, 0x14), &result);
    return 0;
}
