#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec vz asm("vf0");

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec SetY(Vec a, f32 y)
{
    Words xy;
    /* matching device: replace the second lane with the low word of y. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(a));
    Pair zw = __builtin_mips5900_pcpyud((Pair)a, (Pair)a);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 Y(Vec v)
{
    f32 y;
    Words rot = __builtin_mips5900_prot3w((Words)v);
    /* matching device: take the low word after rotating y into x. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rot));
    return y;
}

typedef struct {
    u8 pad[0x60];
    Vec pos, ground, size, rotation, velocity;
    u8 padB0[8];
    s32 flags;
} MGSDogTagEntity;

void MGSDogTagEntity_update(MGSDogTagEntity *o)
{
    s32 flags = o->flags;
    if (flags & 4) {
        f32 angle = Y(o->rotation);
        angle += 0.052359875f;
        if (angle > 3.1415927f)
            angle -= 6.2831855f;
        o->rotation = SetY(o->rotation, angle);
        return;
    }
    if (flags & 2) {
        /* The two masked operations together define all four lanes. */
        Vec up;
        up = __builtin_mips5900_vsub(13, vz, vz, up);
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        o->size = Add(o->size, Scale(up, 0.2f));
        if (Y(o->size) > 2.0f)
            o->flags = flags | 4;
    } else {
        o->pos = Add(o->pos, o->velocity);
        o->velocity = Add(o->velocity, Pack(0.0f, -0.1f, 0.0f, 0.0f));
        if (Y(Sub(o->pos, o->ground)) < 0.0f) {
            o->pos = o->ground;
            o->flags = flags | 1;
            o->velocity = Pack(0.0f, Y(o->velocity) * -0.5f, 0.0f, 0.0f);
            if (Y(o->velocity) < 0.2f)
                o->flags = flags | 3;
        }
    }
}
