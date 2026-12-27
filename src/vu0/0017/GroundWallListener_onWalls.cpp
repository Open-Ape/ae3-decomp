/* matching device: -mvu0-use-vf1-vf31 for the plane tests. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

/* Layouts inferred from the plane tests and the calls below. */
struct Table {
    u8 pad[0x38];
    s32 *data;
    s32 count;
    s32 get(s32 i) const { return i < count ? data[i] : 0; }
};
struct Actor {
    u8 pad[0x18];
    Table *table;
    u8 pad1C[0x4C - 0x1C];
    void *walls;
    u8 pad50[0x1A0 - 0x50];
    Vec position;
};
struct Owner {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x70 - 0xC];
    u128 position;
};
struct Self {
    void *vt;
    Owner *owner;
    void *machine;
};
struct WallSet {
    u8 pad[0x10];
    Vec plane[3];
};

extern "C" {
/* matching device: the definition names its own state machine type. */
s32 zak_gnd_Machine_dispatch(void *, s32);
/* matching device: the definition reads only the first argument; retail passes the position as well. */
void NavWalker_isInside(void *, u128);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getW(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 inverse(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
}
static inline void normalize(Vec &v) { v = __builtin_mips5900_vmulf(15, v, inverse(v), v); }

static inline const Vec *at(const WallSet *walls, s32 i) { return &walls->plane[i]; }

static inline bool bit(u32 mask, s32 i) { return mask >> i & 1; }

/* When the enemy crosses the outline of its navigation triangle and its target lies straight beyond that edge,
 * provokes the target if there is a PROVOKE motion. */
extern "C" s32 GroundWallListener_onWalls(Self *self, const WallSet *walls, const Vec *point, s32, u32 mask)
{
    Vec p = *point;
    Vec way = self->owner->actor->position;
    way = sub(p, way);
    normalize(way);
    for (s32 i = 0; i < 3; i++) {
        if (bit(mask, i)) {
            const Vec *plane = at(walls, i);
            if (dot(*plane, p) + getW(*plane) < 0.0f) {
                if (self->owner->actor->table->get(22) && dot(way, *plane) > 0.8f && zak_gnd_Machine_dispatch(self->machine, 14))
                    return 1;
                break;
            }
        }
    }
    NavWalker_isInside(self->owner->actor->walls, self->owner->position);
    return 1;
}
