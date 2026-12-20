/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    /* matching device: keep the normalized direction in vf2 for the call. */
    register v4sf result asm("vf2") = __builtin_mips5900_vmulf(15, v, inv, v);
    asm("" : "+j"(result));
    return result;
}

/* Layout inferred from the timer update and paired position and direction calls. */
struct Motion {
    u8 pad[4];
    void *body;
    u8 pad8[4];
    s32 mode;
    f32 timer;
    u8 pad14[0xC];
    v4sf target;
};

extern "C" {
s32 func_0018B5E8(void *, s32);
void func_0027655C(void *, v4sf);
s32 func_00276234(void *, const v4sf *);
v4sf func_00359D08();
v4sf func_00359D80();
extern f32 D_00635488;
}

extern "C" s32 func_0017F3F4(Motion *self, void *steps)
{
    switch (self->mode) {
    case 0: {
        v4sf origin = self->target;
        v4sf random = func_00359D08();
        v4sf offset = __builtin_mips5900_vmulf(15, random, 0.5f, random);
        v4sf sum = __builtin_mips5900_vadd(15, origin, offset, offset);
        /* matching device: keep the origin live so that the sum reuses the offset register. */
        asm("" : "+j"(sum) : "j"(origin));
        v4sf pos = sum;
        func_00276234(self->body, &pos);
        break;
    }
    case 1: {
        v4sf random = func_00359D80();
        v4sf offset = __builtin_mips5900_vmulf(15, random, 0.2f, random);
        v4sf up;
        /* matching device: reserve a VU register. The two masks define all four lanes. */
        asm("" : "=j"(up));
        up = __builtin_mips5900_vsub(13, vz, vz, up);
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        v4sf dir = __builtin_mips5900_vadd(15, offset, up, offset);
        func_0027655C(self->body, Normalized(dir));
        break;
    }
    }
    self->timer -= D_00635488;
    if (self->timer <= 0.0f) {
        switch (self->mode) {
        case 0:
            func_00276234(self->body, &self->target);
            break;
        case 1:
            func_0027655C(self->body, self->target);
            break;
        }
        func_0018B5E8(steps, 2);
    }
    return 0;
}
