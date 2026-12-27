/* matching device: -mvu0-use-vf1-vf31 for the vector math and
 * -fno-optimize-sibling-calls to keep the final draw before the epilogue. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef m2c_ee_v4si Words;
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the sector list, angle bounds and distance test. */
struct Name { u128 a, b; };
struct Actor;
struct Sector {
    Actor *owner;
    f32 start, end;
};
struct Marker {
    u8 pad[0x30];
    s128 color, position;
};
struct Actor {
    u8 pad[0x30];
    Vec position;
    u8 gap40[0x40];
    Name name;
    u8 gapA0[0x20];
    f32 radius;
    u8 gapC4[0x19C];
    f32 fadeOut, fadeIn;
    u8 gap268[0x80];
    Marker *marker;
    u8 gap2EC[0x14];
    s128 color;
    u8 gap310[0x14];
    Sector **first, **last;
};

extern "C" {
u128 getPlayerPosition();
f32 simd_getZ(Vec);
f32 simd_getX(Vec);
f32 stationCamera_angleOfXY(f32, f32);
s128 StationCameraEntitySector_getTarget(Sector *);
}

static inline Vec setY(Vec input, f32 y)
{
    Words v = (Words)input;
    Words hi = (Words)m2c_ee_pcpyud((s128)v, (s128)v);
    Words lo;
    /* matching device: insert Y into the low pair while preserving X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld((s128)hi, (s128)lo);
}

static inline Vec delta(Actor *a)
{
    Vec target = setY((Vec)getPlayerPosition(), 8.0f);
    return __builtin_mips5900_vsub(15, target, a->position, target);
}

static inline bool contains(Sector *s, Actor *a)
{
    Vec d = delta(a);
    f32 z = simd_getZ(d);
    f32 angle = stationCamera_angleOfXY(simd_getX(d), z) * 57.29577637f;
    return s->start < angle && angle < s->end;
}

extern "C" {
f32 fastSin(f32);
f32 fastCos(f32);
void drawDebugLine(Vec, Vec, Words);
void drawDebugSphere(Words, Words, f32);
}

static inline Words makeVec(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the lane pairs before the final interleave. */
    Words xy = (Words)m2c_ee_ppacw_bits(y, x);
    Words zw = (Words)m2c_ee_ppacw_bits(w, z);
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline f32 getY(Vec v)
{
    f32 y;
    Words r = (Words)__builtin_mips5900_prot3w((Words)v);
    /* matching device: extract the low word of the rotated vector. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

static inline Vec origin(Words p, Words unitW)
{
    return __builtin_mips5900_vadd(15, (Vec)p, (Vec)unitW, (Vec)p);
}

static inline void edge(Sector *s, Words p, const f32 &angle, Words color, Words unitW)
{
    /* matching device: compute the two start arguments on opposite sides of the trig calls. */
    Vec start = origin(p, unitW);
    f32 x = fastCos(angle * 0.01745329052f);
    f32 z = fastSin(angle * 0.01745329052f);
    Vec axis = (Vec)makeVec(x, 0, z, 0);
    Vec offset = __builtin_mips5900_vmulf(15, axis, s->owner->radius, axis);
    Vec end = __builtin_mips5900_vadd(15, start, offset, start);
    drawDebugLine(origin(p, unitW), end, color);
}

/* Debug display of a sector of a station camera: its two edges, red while the player is in it, and the point the
 * camera looks at. */
extern "C" void StationCameraEntitySector_draw(Sector *s)
{
    Words color = contains(s, s->owner) ? makeVec(1, 0, 0, 1) : makeVec(1, 1, 1, 1);
    Words point = (Words)s->owner->position;
    /* matching device: two Y extractions keep the counter separate from the lower bound. */
    f32 t = getY((Vec)point);
    f32 y = getY((Vec)point);
    point = (Words)setY((Vec)point, 0.0f);
    for (; t < y + 16.0f; t += 8.0f) {
        /* matching device: use the VU constant vector (0, 0, 0, 1). */
        register Vec unit asm("vf0");
        Words unitW = (Words)unit;
        edge(s, point, s->start, color, unitW);
        edge(s, point, s->end, color, unitW);
    }
    drawDebugSphere((Words)StationCameraEntitySector_getTarget(s), color, 10.0f);
}
