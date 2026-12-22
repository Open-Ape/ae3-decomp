/* matching device: -fno-optimize-sibling-calls keeps the last call and the return in this frame. */
#include "common.h"

/* Sets up an effect that starts at a point above its owner. Names are guesses from the calls and field uses. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Source {
    u8 pad[0x20];
    Vec pos;
    u8 pad30[0x2C];
    f32 height;
};

struct Owner {
    s32 pad;
    Source *source;
};

struct Action {
    u8 pad[8];
    void *effect;
    u8 pad0C[0x94];
    Owner *owner;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
void func_003547F0(void *, Vec, f32);
void func_003549FC(void *, f32);
void func_00354A08(void *, Vec, f32);
void func_00354A7C(void *, f32);
void func_00354A88(void *, Vec);
void func_00354AEC(void *, Vec, Vec, f32, f32, f32);
/* matching device: the packed result stays in a saved general register; the definition returns a float vector. */
u128 func_00359D08(void);
f32 func_0036F548(void *, f32, f32);
}

#ifdef VERSION_SCPS_15096
/* The Japanese version draws its random numbers inline; this one is between 0 and 1. */
static inline f32 randomUnit()
{
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
#endif

/* matching device: pack two floats without a memory round trip. */
static inline Words pack(f32 a, f32 b)
{
    Words result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(b), "r"(a));
    return result;
}

/* matching device: as pack, with one more use of the shared zero pair, which decides its saved register. */
static inline Words pack(f32 a, f32 b, Words shared)
{
    Words result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(b), "r"(a), "r"(shared));
    return result;
}

static inline Vec join(Words xy, Words zw) { return (Vec)__builtin_mips5900_ppacw(zw, xy); }

static inline Vec vec(f32 x, f32 y, f32 z, f32 w) { return join(pack(x, y), pack(z, w)); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((Words)v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

extern "C" void func_00593530(Action *self)
{
    Source *source = self->owner->source;
    void *effect = self->effect;

    Words none = pack(0.0f, 0.0f);
    Vec from = join(none, none);
    Vec to = join(pack(0.0f, 13.0f, none), none);
    func_003547F0(effect, from, 3.5f);
    func_003547F0(effect, to, 3.5f);
    func_003549FC(effect, 6.0f);
    func_00354A7C(effect, 5.0f);
    func_00354A88(effect, scale(add(from, to), 0.5f));

    u128 random = func_00359D08();
#ifdef VERSION_SCPS_15096
    Vec spread = vec(1.0f, 1.0f, randomUnit() * 0.5f, 0.0f);
    Vec direction = normalized(__builtin_mips5900_vmul(15, (Vec)random, spread, spread));
    randomUnit(); /* drawn, but the range is empty */
    func_00354A08(effect, direction, 0.2f);
#else
    Vec spread = vec(1.0f, 1.0f, func_0036F548(D_00698E48, 0.0f, 0.5f), 0.0f);
    Vec direction = normalized(__builtin_mips5900_vmul(15, (Vec)random, spread, spread));
    func_00354A08(effect, direction, func_0036F548(D_00698E48, 0.2f, 0.2f));
#endif

    Vec start = add(withY(source->pos, source->height), join(pack(0.0f, 2.0f), none));
    func_00354AEC(effect, start, start, D_00635488 * 20.0f, 7.0f, 0.0f);
}
