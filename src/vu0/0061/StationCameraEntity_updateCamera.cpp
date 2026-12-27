/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4 withY(f32 y) const
    {
        Pair hi = __builtin_mips5900_pcpyud((Pair)q, (Pair)q);
        Pair lo;
        /* matching device: insert Y into the low pair while preserving X. */
        asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(q));
        return Vec4((u128)__builtin_mips5900_pcpyld(hi, lo));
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

/* Layouts inferred from the field accesses. Names are guesses. */
struct Marker {
    u8 pad[0x30];
    Vec4 position, target;
};
struct Self {
    u8 pad[0x30];
    Vec4 position;
    u8 pad40[0x88];
    f32 follow;
    u8 padCC[0x218];
    Marker *marker;
    u8 pad2E8[0x18];
    Vec4 point, target;
    f32 timer;
    u8 pad324[0xC];
    s32 id;
};

extern "C" {
extern s32 D_006999FC;
extern Vec4 D_00745260;
u128 getPlayerPosition();
u128 getPlayerGroundPosition();
f32 Timer_get(f32 *);
}

/* matching device: the VU constant register (0, 0, 0, 1). */
register v4sf unit asm("vf0");

static inline Vec4 normalize(const Vec4 &a)
{
    v4sf v = (v4sf)a.q;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return Vec4((u128)d);
}

static inline Vec4 eye() { return Vec4(getPlayerPosition()).withY(8.0f); }

/* Keeps the camera 10 units behind its place, looking at the player; follows him slowly and looks a little higher
 * while he is in the air. */
extern "C" void StationCameraEntity_updateCamera(Self *self)
{
    Vec4 position = self->position;
    Vec4 dir = normalize(position - eye());
    Vec4 point = self->position + dir * 10.0f;
    if (Timer_get(&self->timer) < 1.0f) {
        self->point = point;
        self->target = eye();
    } else {
        f32 follow = self->follow;
        self->point = self->point + (point - self->point) * follow;
        Vec4 target = self->target;
        self->target = target + (eye() - self->target) * follow;
    }
    Marker *marker = self->marker;
    marker->position = self->point;
    Vec4 target = self->target;
    s32 id = self->id - 1;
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
    marker->target = target + drift;
}
