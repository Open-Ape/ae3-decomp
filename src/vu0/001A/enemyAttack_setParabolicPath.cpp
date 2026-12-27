/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Layout inferred from the two end points and the parabola through them. */
struct Arc {
    u128 from, to;
    u8 pad20[0x10];
    Vec direction;
    u8 pad40[0x28];
    f32 length, curve, slope, height, time, step;
};

extern "C" {
extern f32 game_pictureRate;
f32 enemyAttack_evaluateParabola(f32, f32, f32);
}

/* The end points are read as plain quadwords, so the height store can pass the second read. */
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 lowWord(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(lowWord(d));
}

/* The result replaces the input vector. */
static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 laneY(Vec v) { return lowWord((Vec)__builtin_mips5900_prot3w((Words)v)); }

/* Fits the parabola through both end points with the given height, then rescales it to the peak. */
extern "C" void enemyAttack_setParabolicPath(Arc *self, const u128 *from, const u128 *to, f32 speed, f32 height)
{
    self->from = *from;
    self->to = *to;
    Vec flat = withY(sub((Vec)*to, (Vec)*from), 0.0f);
    self->direction = unitVector(flat);
    f32 distance = length(flat);
    f32 rise = laneY(sub((Vec)*to, (Vec)*from));
    f32 square = distance * distance;
    self->length = distance;
    self->height = height;
    f32 drop = -height;
    self->curve = height * 4.0f / square;
    self->slope = (rise - self->curve * square) / distance;
    f32 duration = distance / speed;
    f32 peak = enemyAttack_evaluateParabola(self->curve, self->slope, -self->slope / (self->curve + self->curve));
    self->curve *= drop / peak;
    self->slope = (self->curve * square - rise) / -distance;
    self->time = 0.0f;
    self->step = game_pictureRate * duration;
}
