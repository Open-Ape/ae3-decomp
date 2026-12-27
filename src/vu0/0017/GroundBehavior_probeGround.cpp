/* matching device: -mvu0-use-vf1-vf31 for the ground probe and the contact basis. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Layouts inferred from the probe result and the contact transform stores. */
struct Hit {
    Vec point, normal;
    s32 fields[2], index;
    bool hit;
};
struct Matrix { Vec x, y, z, w; };
struct Actor {
    u8 pad[0x6C];
    s32 mode;
    u8 pad70[0x8C - 0x70];
    f32 reach;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x6A0 - 0xC];
    Matrix contact;
    u8 active;
};

extern "C" void LineHit_construct(Hit *, Vec, Vec, s32, s32, u8);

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

static inline f32 getZ(Vec v)
{
    return getX((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec setW(Vec v, f32 w)
{
    Words hi;
    /* matching device: retain xyz and replace W. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (Vec)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline Words pack(f32 x, f32 y)
{
    Words r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    Words lo = pack(x, y);
    Words hi = pack(z, w);
    return (Vec)__builtin_mips5900_ppacw(hi, lo);
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec forward()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* Stores the contact basis when the probe found ground. */
static inline void attach(Self *self, const Hit &hit, const Vec *pos)
{
    Vec point = hit.point;
    Vec side = forward();
    Vec front = setW(hit.normal, 0.0f);
    self->contact.y = front;
    /* matching device: keep the contact normal in vf2 for both cross products. */
    register Vec y asm("vf2") = front;
    side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(y, side), side, y);
    side = setW(side, 0.0f);
    self->contact.x = side;
    s32 one;
    /* matching device: load the flag value after the first row has been stored. */
    asm("li %0,1" : "=r"(one) : "m"(self->contact.y));
    self->active = one;
    side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(side, y), y, side);
    self->contact.z = setW(side, 0.0f);
    self->contact.w = vector(getX(*pos), getY(point), getZ(*pos), 1.0f);
}

/* During movement, records ground contact for the shadow and returns the adjusted position, preserving the input if
 * probing is disabled or misses. */
extern "C" Vec GroundBehavior_probeGround(Self *self, const Vec *pos, f32 drop)
{
    Actor *actor = self->actor;
    if (actor->mode != 2) {
        Vec offset = up();
        offset = __builtin_mips5900_vmulf(15, offset, actor->reach, offset);
        Vec base = *pos;
        Hit near;
        Vec bottom = __builtin_mips5900_vsub(15, base, offset, base);
        Vec top = __builtin_mips5900_vadd(15, base, offset, base);
        LineHit_construct(&near, top, bottom, 0, 0, 0);
        if (near.hit) {
            attach(self, near, pos);
            return self->contact.w;
        }
        Vec down = up();
        down = __builtin_mips5900_vmulf(15, down, drop, down);
        Vec from = *pos;
        Hit far;
        LineHit_construct(&far, from, __builtin_mips5900_vsub(15, from, down, from), 0, 0, 0);
        if (far.hit)
            attach(self, far, pos);
        if (far.hit)
            return setY(*pos, getY(far.point));
    }
    return *pos;
}
