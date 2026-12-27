#include "common.h"
#include "game/entity/BarEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector subtraction. */
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

extern "C" v4sf getPlayerPosition(void);
extern "C" f32 Vector_dot(v4sf, v4sf);

/* matching device: sign-extend the low word in one shift, as retail */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4sf v)
{
    return GetX((v4sf)__builtin_mips5900_prot3w((v4si)v));
}

/* matching device: the y lane is replaced by zero with pextlw, as retail */
static inline v4sf FlattenY(v4sf v)
{
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    v2di lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld(hi, lo);
}

static inline bool Between(BarEntity *self, f32 y)
{
    s32 inside = GetY(*(v4sf *)&self->lower.position) < y && y < GetY(*(v4sf *)&self->upper.position);
    /* matching device: keep the byte mask before converting the comparison to bool. */
    __asm__("" : "+r"(inside));
    return (u8)inside;
}

/* Tells whether the player is less than 20 units beside the pole and between the heights of its two ends. */
extern "C" bool BarEntity_isPlayerNear(BarEntity *self)
{
    v4sf from = FlattenY(*(v4sf *)&self->lower.position);
    v4sf to = FlattenY(getPlayerPosition());
    v4sf d = __builtin_mips5900_vsub(15, from, to, from);
    if (__builtin_sqrtf(Vector_dot(d, d)) < 20.0f) {
        f32 y = GetY(getPlayerPosition());
        return Between(self, y);
    }
    return false;
}
