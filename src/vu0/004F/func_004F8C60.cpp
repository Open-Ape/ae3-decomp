#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

typedef int Words __attribute__((vector_size(16)));
typedef long long Halves __attribute__((vector_size(16)));

/* matching device: read lane X through the low word. */
static inline f32 getX(V v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline V setY(V v, f32 y)
{
    Halves high = __builtin_mips5900_pcpyud((Halves)(u128)v, (Halves)(u128)v);
    Halves low;
    /* matching device: interleave the scalar with lane X. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (V)(u128)__builtin_mips5900_pcpyld(high, low);
}

/* Layout and field names inferred from the parameter copies and calls. */
struct Obj;
/* Byte-string pair as in BananaTrapEntity_interact (a u128 pair conflicts with the position load). The direction is a
   plain quadword: a vector field is alias set 0, and its load would hold the first copy store back. */
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Params {
    u8 pad00[0x80];
    Pair first;
    u8 padA0[0xA0];
    Pair second;
    u8 pad160[0x68];
    f32 gravity;
    u8 pad1CC[0x4];
    f32 bounce;
    f32 scale;
};
struct Obj {
    u8 pad00[0x60];
    u128 position;
    u8 pad70[0x10];
    u128 direction;
    V acceleration;
    V velocity;
    u8 padB0[0x80];
    f32 factor;
    u8 pad134[0x2];
    bool sent;
    u8 pad137[0x1];
    s32 count;
    Params *params;
};

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, V, f32);
s32 func_00238D48(u128, Pair *);
void Entity_kill(Obj *);

void func_004F8C60(Obj *self, V normal)
{
    V velocity = self->velocity;
    V d = __builtin_mips5900_vmul(15, normal, velocity, normal);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    V correction = __builtin_mips5900_vmulf(15, normal, getX(d) * -2.0f, normal);
    velocity = __builtin_mips5900_vadd(15, velocity, correction, velocity);
    f32 bounce = self->params->bounce;
    self->velocity = __builtin_mips5900_vmulf(15, velocity, bounce, velocity);
    ++self->count;
    f32 y = getX((V)(u128)__builtin_mips5900_prot3w((Words)(u128)self->velocity));
    if (bounce == 0.0f || self->count >= 4 || (self->count >= 2 && y < 4.0f)) {
        if (!self->sent) {
            Handle out;
            Pair pair = self->params->first;
            func_00238C80(&out, self->position, &pair, negate((V)self->direction), self->params->scale);
            pair = self->params->second;
            func_00238D48(self->position, &pair);
            self->sent = true;
        }
        Entity_kill(self);
    } else {
        self->velocity = setY(self->velocity, y + 30.0f);
        self->factor = 1.0f;
        V up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        self->acceleration = __builtin_mips5900_vmulf(15, up, -400.0f - self->params->gravity, up);
    }
}
}
