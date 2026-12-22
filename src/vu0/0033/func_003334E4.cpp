/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* matching device: the helpers take and return whole quadwords, which keeps the copy of the normal and the retail
   registers. */
static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 mul(u128 a, u128 b) { return (u128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline u128 cross(u128 a, u128 b)
{
    return (u128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline u128 dot3(u128 a, u128 b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return (u128)d;
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v)
{
    Words rotated = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: extract the low word of the rotated lanes. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

static inline f32 getZ(u128 v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0);
    f32 z;
    /* matching device: extract the low word of the upper half. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return (u128)v;
}

/* Layouts inferred from the field accesses. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};
struct Walker {
    u8 pad0[0xC0];
    u128 from, to;
};
struct Map;
struct Polygon;
struct Table;

extern "C" {
extern Table *D_00647B80;
Map *func_0021D898(Table *, u128);
u128 func_0021B468(Map *);
void *func_00238BF8(u128);
u128 func_004C1B3C(Map *, u128, u128, Polygon **);
u128 func_0021B458(Polygon *, s32);
void func_0029023C(Hit *, u128, u128, s32, s32, s32);
}

/* Moves from start towards goal over the map and eases the end point to the height of the polygon below it. Returns 1
   when the raised path is clear; otherwise both ends are reset to start. */
extern "C" s32 func_003334E4(Walker *self, u128 start, u128 goal)
{
    Map *map = func_0021D898(D_00647B80, start);
    if (map && func_00238BF8(func_0021B468(map)))
        map = NULL;
    if (!map) {
        self->from = self->to = start;
        return 0;
    }
    self->from = start;
    Polygon *polygon = NULL;
    self->to = func_004C1B3C(map, start, goal, &polygon);
    if (!polygon) {
        self->from = self->to = start;
        return 0;
    }
    u128 p0 = func_0021B458(polygon, 0);
    u128 p1 = func_0021B458(polygon, 1);
    u128 p2 = func_0021B458(polygon, 2);
    u128 normal = cross(sub(p1, p0), sub(p2, p1));
    u128 to = self->to;
    u128 part = mul(normal, to);
    f32 y = (getX(dot3(normal, p0)) - getX(part) - getZ(part)) / getY(normal);
    u128 blend = add(scale(self->from, 0.050000012f), scale(setY(to, y), 0.95f));
    self->to = blend;
#ifndef VERSION_SCPS_15096
    u128 up = scale(unitY(), 4.0f);
    Hit hit;
    func_0029023C(&hit, add(self->from, up), add(blend, up), 0, 0, 0);
    if (hit.hit) {
        self->from = self->to = start;
        return 0;
    }
#endif
    return 1;
}
