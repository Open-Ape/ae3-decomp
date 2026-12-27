#include "common.h"
#include "name_compare.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the vertical unit vector. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Handle { u8 bytes[4]; };
struct Matrix { Vec x, y, z, pos; };
struct Name {
    u128 lo, hi;
};
struct Effect { u8 pad[0x30]; u128 position; };
struct Model { u8 pad[0x1C0]; Name name; };
/* Embedded in the object of MonkeyBodyState_construct at +0xE0. */
struct Mark { Model *model; Handle handle; };

extern "C" {
extern const Name D_00706530, D_00706550, D_00706570;
extern s8 D_0072D4F8;
extern u128 D_007727B0;
Name *Puppet_getMotionName(void *, s32);
Matrix Puppet_markMatrixByName(void *, const Name *);
f32 monkey_getWaterHeight(Vec);
s32 EffectHandle_isAlive(Handle *);
Effect *EffectHandle_placement(Handle *);
void effects_playScaled(Handle *, Name *, u128, u128);
void EffectHandle_remove(Handle *);
void MonkeySwimRipple_update(Mark *self, void *body, s32 mode);
}

static inline bool same(const Name *a, const Model *m)
{
    return sameName(a->lo, m->name.lo) && sameName(a->hi, m->name.hi);
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec upAxis()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline u128 setY(u128 p, f32 y)
{
    u128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 setW(u128 v, f32 w)
{
    Words t;
    /* matching device: set W while preserving the position lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)v);
}

/* matching device: pack the low words of two lanes. */
static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    u128 r = (u128)__builtin_mips5900_ppacw(zw, xy);
    return r;
}

/* Function-local static: guard byte and value. */
static inline u128 &markColor(f32 one)
{
    if (!D_0072D4F8) {
        D_007727B0 = pack(1.25f, 1.25f, 1.25f, one);
        *(volatile s8 *)&D_0072D4F8 = 1;
    }
    return D_007727B0;
}

/* Shows or removes the ripple of a swimming monkey: between two named marks of its model, at the height of the water. */
void MonkeySwimRipple_update(Mark *self, void *body, s32 mode)
{
    bool visible = false;
    s32 hidden = mode ^ 1;
    visible = !hidden && same(Puppet_getMotionName(body, 0), self->model);
    if (visible) {
        Matrix m;
        Name key;
        const f32 one = 1.0f;
        key = D_00706530;
        new (&m) Matrix(Puppet_markMatrixByName(body, &key));
        u128 first = (u128)m.pos;
        key = D_00706550;
        new (&m) Matrix(Puppet_markMatrixByName(body, &key));
        Vec weighted = scale((Vec)first, 0.75f);
        Vec up = upAxis();
        Vec middle = add(scale(m.pos, 0.25f), weighted);
        Vec low = sub(middle, scale(up, 10.0f));
        u128 above = (u128)middle;
        u128 point = setY(above, monkey_getWaterHeight(low));
        if (EffectHandle_isAlive(&self->handle)) {
            EffectHandle_placement(&self->handle)->position = setW(point, one);
        } else {
            Handle handle;
            u128 &color = markColor(one);
            Name name;
            key = D_00706570;
            name = key;
            effects_playScaled(&handle, &name, point, color);
            self->handle = handle;
        }
    } else {
        EffectHandle_remove(&self->handle);
    }
}
