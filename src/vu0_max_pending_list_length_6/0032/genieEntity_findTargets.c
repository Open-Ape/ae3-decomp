#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The parameter layout is inferred from stores before the four-argument call. */
typedef struct {
    Vec point;
    u128 arg;
    s32 kind;
    f32 distance, angle, value;
} Params;

u128 Vector_withHeight(u128, f32);
s32 AimList_findTargets(void *, Params *, s32, u8);

/* matching device: use VU0 and a pending list of six to schedule the point and scalar stores. */
s32 genieEntity_findTargets(u8 *self)
{
    Params args;
    u8 *link = M2C_FIELD(self, u8 **, 0x64);
    u8 *owner = M2C_FIELD(link, u8 **, 0x4);
    f32 y = M2C_FIELD(self, f32 *, 0xBC);
    u128 point = M2C_FIELD(self, u128 *, 0x80);
    Vec pos = (Vec)Vector_withHeight(point, y);
    Vec delta = (Vec)Pack(0, 5, 0, 0);
    s32 *p = M2C_FIELD(owner, s32 **, 0x40C);

    args.point = __builtin_mips5900_vadd(15, pos, delta, pos);
    args.arg = M2C_FIELD(self, u128 *, 0x140);
    args.kind = 8;
    args.distance = 50.0f;
    args.angle = 3.1415923f;
    args.value = 10.0f;
    p[6] = 18;
    AimList_findTargets(p, &args, 1, 1);
    return M2C_FIELD(owner, s32 **, 0x40C)[2] > 0;
}
