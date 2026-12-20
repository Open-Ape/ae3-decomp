/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline s128 point(s128 value)
{
    /* matching device: hold 1.0f in t7. Only the low pair of the rotation is used. */
    register s32 w asm("t7") = 0x3F800000;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, value));
    return m2c_ee_pcpyld(zw, value);
}

static inline s32 changed(s128 a, s128 b)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: keep the mask inversion and the nonzero test together. */
    asm("nor %0,$0,%1\n\tsltu %0,$0,%0" : "=r"(result) : "r"(bits));
    return result;
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Layouts inferred from the hit flag, position copies and state transitions. */
struct Hit { u8 pad[0x2C]; bool active; u8 gap[3]; };
struct Body { u8 pad[0x40]; s128 position; };
struct State { u8 pad[0x4C]; s32 mode; };

extern "C" {
s32 func_0018B5E8(void *, s32);
void func_0020CCB0(State *);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
}

struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x4D4 - 0x24];
    u8 first[0x40], second[0xA8], third[0x7A8 - 0x5BC];
    s32 mode;
    u8 pad7AC[0xD70 - 0x7AC];
    s128 position, previous;
    State *state;
};

extern "C" void func_0018F10C(Self *);

extern "C" s32 func_0018F55C(Self *self)
{
    if (self->mode != 2) {
        State *state = self->state;
        if (state) {
            func_0020CCB0(state);
            if (state->mode == 4)
                func_0018F10C(self);
        }
    } else {
        s128 old = self->position;
        s128 now = point(self->body->position);
        self->previous = old;
        self->position = now;
        v4sf dest = (v4sf)now;
        v4sf delta = __builtin_mips5900_vsub(15, dest, (v4sf)old, dest);
        if (changed(now, old)) {
            v4sf unit = Normalized(delta);
            v4sf step = __builtin_mips5900_vmulf(15, unit, 5.0f, unit);
            v4sf end = __builtin_mips5900_vadd(15, dest, step, step);
            Hit result;
            func_0029023C(&result, old, (s128)end, 0, 0, 0);
            if (result.active) {
                func_0018B5E8(self->second, 2);
                func_0018B5E8(self->first, 2);
                func_0018B5E8(self->third, 2);
                func_0018F10C(self);
            }
        }
    }
    return 0;
}
