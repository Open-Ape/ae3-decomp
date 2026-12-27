/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Layout inferred from the query results, hit flag at +0x2C and vector updates. */
struct Hit {
    Vec point, normal;
    s32 fields[2], index;
    u8 hit;
};

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vertical(f32 y)
{
    u128 hi = pack(0.0f, 0.0f);
    u128 lo = pack(0.0f, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

static inline Vec makePoint(Vec v, f32 w = 1.0f)
{
    Words hi;
    /* matching device: retain xyz and set w to one. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (Vec)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

/* Field names inferred from the ledge probes and position update. */
struct Mover {
    u8 pad[0x10];
    f32 time, duration;
    u8 pad18[8];
    Vec pos, target, start;
    f32 heightTime, heightDuration;
    u8 pad58[4];
    f32 height, targetHeight, startHeight;
    u8 pad68[0xE0 - 0x68];
    Vec facing;
    u8 padF0[0x24C - 0xF0];
    f32 speed;
    u8 pad250[0x300 - 0x250];
    Vec ground, origin;
    u8 pad320[0x474 - 0x320];
    u8 flags;
    u8 pad475[0x84C - 0x475];
    s32 mode;
    u8 pad850[0x10];
    Vec reference;

    Vec position() const { return setY(pos, height); }
};

extern "C" {
void LineHit_construct(Hit *, Vec, Vec, s32, s32, u8);
void playerDebug_addLine(s32, u128, u128, u8);
s32 WallHit_getFlags(Hit *);
void LineHit_constructThick(Hit *, Vec, Vec, s32, s32, u8, f32);
void Heading_turnTo(Vec *, s128, f32);
Vec Vector_withHeight(Vec, f32);
f32 simd_getY(Vec);
}

extern "C" void PlayerBody_findLedge(Mover *self)
{
    f32 rise = self->height - getY(self->reference);
    f32 high = 16.0f;
    if (self->mode == 3 && rise + high > 41.0f)
        high = 41.0f - rise;
    f32 low = high - 1.5f;
    if ((u32)self->mode < 2 || self->speed > 0.0f)
        return;

    Vec ahead = add(self->position(), scale(self->facing, 9.0f));
    Vec top = add(ahead, vertical(high));
    Vec bottom = add(ahead, vertical(low));
    Hit ledge, ceiling, across, wall;
    LineHit_construct(&ledge, top, bottom, 0, 0, 0);
    playerDebug_addLine(7, (u128)top, (u128)bottom, 0);
    if (!ledge.hit)
        return;
    u8 solid = (WallHit_getFlags(&ledge) ^ 1) & 1;
    if (!solid)
        return;

    s32 above = 0;
    s32 usable = 0;
    s32 clear = 0;
    if (self->height - getY(self->ground) >= 8.0f)
        above = 1;
    Vec point = ledge.point;
    Vec normal = ledge.normal;
    if (above) {
        s32 valid = getY(top) - getY(point) < 4.0625f &&
                    getX(dot3(normal, vertical(1.0f))) > 0.707107f;
        /* matching device: retain the byte conversion on the combined slope test. */
        asm("" : "+r"(valid));
        usable = (u8)valid != 0;
    }
    if (usable) {
        /* matching device: keep the ledge point in vf2 for both ends of the ceiling query. */
        register Vec p asm("vf2") = point;
        f32 radius = 5.0f;
        Vec up = vertical(11.25f);
        Vec offset = vertical(9.009999275f);
        Vec upper = __builtin_mips5900_vadd(15, p, up, up);
        Vec lower = __builtin_mips5900_vadd(15, p, offset, p);
        LineHit_constructThick(&ceiling, lower, upper, 0, 0, 0, radius);
        if (!ceiling.hit) {
            f32 y = getY(upper);
            Vec from = setY(self->position(), y);
            Vec to = setY(point, y);
            LineHit_constructThick(&across, from, to, 0, 0, 0, radius);
            clear = !across.hit;
        }
    }
    if (!clear)
        return;

    /* matching device: prepare the downward step in t6 before the wall query. */
    register f32 minus asm("t6") = -1.0f;
    Vec base = point;
    /* matching device: transfer the ledge point to the vector unit before packing the step. */
    asm("" : : "j"(base), "r"(minus));
    u128 zero = 0;
    Words lo;
    /* matching device: insert the downward step into Y. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(minus), "r"(zero));
    Pair hi = __builtin_mips5900_pcpyud((Pair)zero, (Pair)zero);
    /* matching device: hold the original height in t5 across the vector addition. */
    register f32 h asm("t5");
    /* matching device: load the height directly into the general register. */
    asm("lw %0,%1" : "=r"(h) : "m"(self->height));
    /* matching device: keep the height load ahead of the final pack. */
    asm("" : : "r"(h));
    Vec down = (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
    Vec end = __builtin_mips5900_vadd(15, base, down, down);
    LineHit_construct(&wall, setY(setY(self->pos, h), getY(end)), end, 0, 0, 0);
    if (wall.hit) {
        Vec neg = sub(sub(unit, unit), wall.normal);
        Heading_turnTo(&self->facing, (s128)neg, 94.247765f);
        Vec pos = sub(wall.point, setY(scale(self->facing, 2.5f), 13.0f));
        Vec flat = Vector_withHeight(pos, 0.0f);
        /* matching device: reload the position for the height query before the interpolation stores. */
        asm("" : "+j"(pos) : : "memory");
        self->target = self->start = self->pos = flat;
        self->time = self->duration = 0.0f;
        f32 y = simd_getY(pos);
        self->targetHeight = self->startHeight = self->height = y;
        self->heightTime = self->heightDuration = 0.0f;
    }
    self->flags |= 4;
    self->origin = makePoint(point);
}
