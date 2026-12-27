#include "common.h"

/* matching device: use VU0 registers for the final scale and addition. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

/* matching device: pack two scalar lanes without a stack conversion. */
static inline Words Pair(f32 x, f32 y)
{
    Words p;
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern const f32 game_pictureTime, game_pictureRate, D_00697000;
void PlayerBody_readInput(void *);
void *PlayerBody_getMotion(void *);
void ModelHolder_runUpdate(void *);

void PlayerBody_beginUpdate(u8 *self)
{
    f32 a = game_pictureTime;
    u128 pos = SetY(FIELD(u128, self, 32), FIELD(f32, self, 92));
    f32 b = game_pictureRate;
    /* matching device: finish packing the position before storing the two scales. */
    __asm__("" : : "f"(a), "f"(b), "r"(pos) : "memory");
    FIELD(f32, self, 1120) = a;
    FIELD(f32, self, 1124) = b;
    FIELD(u128, self, 1968) = pos;
    PlayerBody_readInput(self);
    if (FIELD(s32, self, 2000) <= 0) {
        FIELD(u128, self, 208) = Pack(0, 0, 0, 0);
        FIELD(f32, PlayerBody_getMotion(self), 12) = D_00697000;
        ModelHolder_runUpdate(FIELD(void *, self, 740));
    }
    Vec v = (Vec)SetY(FIELD(u128, self, 528), FIELD(f32, self, 588));
    Vec delta = __builtin_mips5900_vmulf(15, v, FIELD(f32, self, 1120), v);
    FIELD(Vec, self, 1936) = __builtin_mips5900_vadd(15, delta, FIELD(Vec, self, 1920), delta);
}
