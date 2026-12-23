/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and -fforce-addr stages the argument addresses. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

s128 func_00174998(void *, Vec *, f32);
s128 func_00186868(s32, s128 *);
void func_00276234(void *, s128 *);
void func_002782E0(void *);
s128 func_0044BD3C(f32, f32, f32, f32);

void *func_0020B468(void *);
s32 EntityHandle_isValid(void *);
void func_0017C39C(void *, s32);
extern f32 D_00635488;
f32 func_00187ED0(f32, f32, f32);

static inline u8 entryReady(void *self)
{
    void *entry = func_0020B468(M2C_FIELD(self, void **, 8) + 0x160);
    u32 ok = M2C_FIELD(entry, u32 *, 0x4C) < 2U;
    /* matching device: retain the low-byte test on the comparison result. */
    asm("" : "+r"(ok));
    return (u8)ok;
}

/* The two heights are named fields and not offsets: the compiler then knows that storing one does not change the
   other, which decides the order of the store and the loads after it in the Japanese version. */
typedef struct {
    u8 pad0[0x84];
    f32 goalHeight, height;
} Actor;

/* The model and state fields are inferred from the call sites. */
s32 func_00175DA8(void *self, void *context)
{
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    part = M2C_FIELD(self, void ***, 0x4B0);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, self + 0x4B0);
    part = M2C_FIELD(self, void ***, 0x4D4);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4D4);
    part = M2C_FIELD(self, void ***, 0x4E0);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4E0);
    part = M2C_FIELD(self, void ***, 0x4EC);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x4EC);
    part = M2C_FIELD(self, void ***, 0x510);
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, self + 0x510);
    func_002782E0(M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x14));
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

    Actor *current = M2C_FIELD(self, Actor **, 8);
    current->height = func_00187ED0(current->height, current->goalHeight, D_00635488 * 10.0f);
    Actor *done = M2C_FIELD(self, Actor **, 8);

    if (done->height == done->goalHeight) {
#ifdef VERSION_SCPS_15096
        func_0017C39C(context, 17);
#else
        if (EntityHandle_isValid((u8 *)done + 0x160) && entryReady(self))
            func_0017C39C(context, 11);
        else
            func_0017C39C(context, 17);
#endif
    }
    return 0;
}
