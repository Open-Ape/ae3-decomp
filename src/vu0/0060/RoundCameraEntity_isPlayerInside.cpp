#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u8 pad0[0x30];
    v4sf pos;
} Target;

typedef struct {
    u8 pad0[0x8C];
    f32 height;
    f32 radius;
    u8 pad94[0xC];
    v4sf pos;
} Self;

extern "C" Target *getPlayer(void);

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

/* matching device: the two wait slots before the square root */
static inline f32 Root(f32 x)
{
    f32 y;
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(y) : "f"(x));
    return y;
}

static inline bool IsNear(f32 dist, f32 radius)
{
    return dist < radius;
}

/* Whether the target is within the horizontal radius and between 0 and height above this object. */
extern "C" s32 RoundCameraEntity_isPlayerInside(Self *self)
{
    Target *target = getPlayer();
    v4sf to = target->pos;
    v4sf from = self->pos;
    v4sf d = __builtin_mips5900_vsub(15, FlattenY(from), FlattenY(to), d);
    f32 toY = GetY(to);
    f32 fromY = GetY(from);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    if (IsNear(Root(GetX(d)), self->radius)) {
        f32 dy = toY - fromY;
        if (dy >= 0.0f && dy < self->height) {
            return 1;
        }
    }
    return 0;
}
