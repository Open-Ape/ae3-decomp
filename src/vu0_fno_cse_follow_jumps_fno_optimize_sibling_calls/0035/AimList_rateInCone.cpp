/* Tests whether the target stands inside a sighting range and grades how well it is centred. */
/* matching device: the folder's -fno-cse-follow-jumps keeps the saved offset apart from its vector register copy. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant numerator. */
register Vec unit asm("vf0");

/* Layouts inferred from the accesses below. */
struct Target {
    u8 pad[0x30];
    s128 position;
};

/* A cone of half-width angle, or a slab of half-width height when that is not zero. */
struct Range {
    s128 origin;
    s128 facing;
    s32 pad20;
    f32 radius, angle, height;
};

struct Sight {
    s128 point, offset;
    f32 centred, score;
};

extern "C" {
Vec getAimPoint(Target *);
f32 fastCos(f32);
f32 playerAttack_angleOfZX(f32, f32);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }
static inline f32 getZ(Vec v) { return getX((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0)); }

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: insert the height without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)lo);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 inverseLength(Vec squared)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squared, 1));
}

static inline Vec normalize(Vec v)
{
    return __builtin_mips5900_vmulf(15, v, inverseLength(dot3(v, v)), v);
}

/* matching device: the unit vector takes the register of the squared length. */
static inline Vec normalizeInPlace(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, inverseLength(d), d);
    return d;
}

static inline f32 root(f32 x)
{
    f32 r;
    /* matching device: the game's square root helper with its two latency slots. */
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: minimum, maximum and absolute value as single asm instructions keep the source order. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 absolute(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 truncate(f32 x)
{
    f32 r;
    /* matching device: truncate entirely in floating point registers. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 remainder(f32 x, f32 y) { return x - truncate(x / y) * y; }

static inline f32 wrapAngle(f32 a)
{
    if (a < 0.0f)
        return remainder(a - 3.1415927f, 6.2831855f) + 3.1415927f;
    return remainder(a + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline bool outsideCone(const Range *range, f32 along) { return along < fastCos(range->angle); }

extern "C" s32 AimList_rateInCone(void *self, Target *target, const Range *range, Sight *sight, bool useBone)
{
    s128 point = useBone ? (s128)getAimPoint(target) : target->position;
    s128 origin = range->origin;
    Vec delta = sub((Vec)point, (Vec)origin);
    s128 offset = (s128)delta;
    Vec direction = normalizeInPlace(delta);
    if (range->height == 0.0f) {
        f32 along = getX(dot3((Vec)range->facing, direction));
        if (outsideCone(range, along))
            return 0;
    } else {
        f32 y = getY((Vec)offset);
        bool inside = -range->height < y && y < range->height;
        if (!inside)
            return 0;
    }

    Vec flat = setY(sub((Vec)point, (Vec)origin), 0.0f);
    Vec heading = normalize(flat);
    f32 distance = root(getX(dot3(flat, flat)));
    bool near = distance < range->radius;
    if (!near)
        return 0;

    f32 front = playerAttack_angleOfZX(getZ((Vec)range->facing), getX((Vec)range->facing));
    f32 angle = absolute(wrapAngle(playerAttack_angleOfZX(getZ(heading), getX(heading)) - front));
    f32 limit = range->angle;
    if (distance < 8.0f)
        limit = maximum(limit, 1.39626324f);
    if (angle > limit)
        return 0;

    sight->offset = offset;
    sight->point = point;
    f32 centred = 1.0f - minimum(maximum((angle - 0.0436332263f) / (limit - 0.0436332263f), 0.0f), 1.0f);
    f32 closeness = 1.0f - minimum(distance * 0.00199999986f, 1.0f);
    sight->centred = centred;
    sight->score = closeness * 0.5f + centred * 0.5f;
    return 1;
}
