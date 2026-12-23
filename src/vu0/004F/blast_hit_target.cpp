// func_004FBBC8: one target reached by a growing blast (called from ExploadeEntity_interact). Tells the target about
// the hit and, if it accepts, starts the blast's hit effect above it and its sound. Names are inferred from this
// use.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline v4sf Vec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Byte strings, as in func_004F8C60: a pair of quadwords would conflict with the direction load. */
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };

struct Params {
    u8 pad00[0x20];
    u128 name;
    u8 pad30[0x10];
    Pair effect;
    u8 pad60[0x20];
    Pair sound;
    u8 padA0[0x24];
    f32 power;
};

struct Blast {
    u8 pad00[0x80];
    u128 direction;
    u8 pad90[8];
    u64 id;
    u8 padA0[4];
    Params *params;
};

struct HitMessage {
    u128 direction;
    u128 position;
    f32 power;
    u128 name;
    u64 id;
};

struct Target;
struct TargetMethods {
    void *pad[6];
    s32 (*hit)(Target *, Blast *, s32, HitMessage *);
};
struct Target { TargetMethods *methods; };

extern "C" {
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
s32 func_00238D48(u128, Pair *);
}

extern "C" void func_004FBBC8(Blast *self, Target *target, s32 part, u128 from, u128 center)
{
    f32 power = self->params->power;
    u128 name = self->params->name;
    v4sf direction = Normalized(Sub((v4sf)center, (v4sf)from));

    HitMessage message;
    message.direction = (u128)direction;
    message.position = center;
    message.power = power;
    message.name = name;
    message.id = self->id;
    /* matching device: the xor keeps the result test in v0; the effects start when the target returns 1. */
    if ((target->methods->hit(target, self, part, &message) ^ 1) == 0) {
        if (*(s8 *)&self->params->effect) {
            Handle handle;
            v4sf up = Vec(0.0f, 5.0f, 0.0f, 0.0f);
            Pair pair = self->params->effect;
            v4sf above = Add((v4sf)center, up);
            func_00238C80(&handle, (u128)above, &pair, self->direction, 1.0f);
        }
        if (*(s8 *)&self->params->sound) {
            Pair pair = self->params->sound;
            func_00238D48(center, &pair);
        }
    }
}
