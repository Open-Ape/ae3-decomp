/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    f32 x() const { return low(q); }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }
    f32 z() const { return low((u128)__builtin_mips5900_pcpyud((Pair)q, (Pair)(u128)0)); }
    Vec4 withY(f32 y) const
    {
        Pair hi = __builtin_mips5900_pcpyud((Pair)q, (Pair)q);
        Pair lo;
        /* matching device: insert Y into the low pair while preserving X. */
        asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(q));
        return Vec4((u128)__builtin_mips5900_pcpyld(hi, lo));
    }
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }

private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct Actor {
    u8 pad[0x30];
    Vec4 position;
    u8 gap40[0x214];
    f32 distance, height, heading;
    u8 gap260[0xD0];
    s32 id;
};
struct Sector {
    Actor *owner;
    f32 start, end;
    u8 padC[4];
    Vec4 target;
    f32 rate;
    bool follow;
};

extern "C" {
extern s32 D_006999FC;
extern Vec4 D_00745260;
u128 getPlayerPosition();
u128 getPlayerGroundPosition();
f32 stationCamera_angleOfXY(f32, f32);
f32 stationCamera_angleDifference(f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Vector_dot(u128, u128);
}

static inline f32 length(const Vec4 &v) { return __builtin_sqrtf(Vector_dot(v.q, v.q)); }

static inline f32 heading(Vec4 d)
{
    d = d.withY(0.0f);
    return stationCamera_angleOfXY(d.x(), d.z());
}

/* The point a sector looks at: turned towards the player when follow is set, else at the middle of its angles.
   A drift of the player's height over the ground is taken once per owner and added to the point. */
extern "C" u128 StationCameraEntitySector_getTarget(Sector *s)
{
    Vec4 p;
    if (s->follow) {
        f32 angle = heading(s->target - s->owner->position);
        f32 current = heading(Vec4(getPlayerPosition()) - s->owner->position);
        angle += stationCamera_angleDifference(angle, current) * s->rate;
        f32 radius = length(s->target - s->owner->position);
        Vec4 c = s->owner->position;
        f32 x = radius * fastCos(angle);
        f32 z = radius * fastSin(angle);
        p = (c + Vec4(x, 0.0f, z, 0.0f)).withY(s->target.y());
    } else {
        f32 angle = (s->start + s->end) * 0.5f * 0.01745329052f + s->owner->heading * 0.01745329052f;
        f32 radius = s->owner->distance;
        f32 zero = 0.0f;
        Vec4 c = s->owner->position;
        f32 x = fastCos(angle) * radius;
        f32 z = fastSin(angle) * radius;
        p = (c + Vec4(x, zero, z, zero)).withY(s->owner->height);
    }
    s32 id = s->owner->id;
    Vec4 drift;
    if (id == D_006999FC) {
        drift = D_00745260;
    } else {
        Vec4 here = getPlayerPosition();
        Vec4 there = getPlayerGroundPosition();
        D_006999FC = id;
        D_00745260 = (here - there) * 0.2f;
        drift = D_00745260;
    }
    p = p + drift;
    return p.withW(1.0f).q;
}
