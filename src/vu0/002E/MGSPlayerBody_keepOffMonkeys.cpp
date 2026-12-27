/* Pushes an actor away from the active characters that are at about its height and closer than four units. Returns
 * whether there was one. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Layouts inferred from the loads. */
struct Name { u128 lo, hi; };
struct Entry {
    Name name;
    u8 pad[0x40];
    s32 state;
};
struct Object {
    u8 pad[0x30];
    Vec pos;
};
struct Body {
    u8 pad[0x210];
    Vec pos;
    u8 pad220[0x20];
    Vec delta;
};

extern "C" {
extern s32 transmitters_count; /* number of entries */
Entry *transmitters_get(s32);
Object *entities_find(const Name *);
f32 Vector_dot(Vec, Vec); /* dot product */
s32 MGSPlayerBody_keepOffMonkeys(Body *);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec unit(Vec v)
{
    /* matching device: keep the reduction in the register used by the reciprocal square root. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: move the rotated low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)v)));
    return y;
}

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: put Y beside X and retain the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

s32 MGSPlayerBody_keepOffMonkeys(Body *self)
{
    s32 found = 0;
    for (s32 i = 0; i < transmitters_count; i++) {
        Entry *entry = transmitters_get(i);
        if (entry->state != 1)
            continue;

        Name name = entry->name;
        Vec other = entities_find(&name)->pos;
        f32 otherY = getY(other);
        f32 y = getY(self->pos);
        if (__builtin_fabsf(otherY - y) > 10.0f)
            continue;

        other = setY(other, y);
        Vec away = sub(self->pos, other);
        if (Vector_dot(away, away) < 16.0f) {
            Vec dir = unit(sub(self->pos, other));
            found = 1;
            self->delta = add(self->delta, setW(sub(add(other, scale(dir, 4.0f)), self->pos), 0.0f));
        }
    }
    return found;
}
