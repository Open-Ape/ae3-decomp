/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetW(u128 value, f32 w)
{
    Words tmp;
    /* matching device: pack the W component without spilling the float. */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(value));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (u128)__builtin_mips5900_pcpyld((Double)tmp, (Double)value);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

u128 Vector_withHeight(u128, f32);

u128 PlayerCameraTarget_getPoint(void *self)
{
    u8 *p = FIELD(u8 *, FIELD(void *, self, 4), 0x40);
    f32 y = FIELD(f32, p, 0x5C);
    Vec pos = (Vec)Vector_withHeight(FIELD(u128, p, 0x20), y);
    Vec a = Add(pos, FIELD(Vec, p, 0x920));
    f32 t = FIELD(f32, p, 0x94C);
    Vec b = FIELD(Vec, p, 0x930);
    Vec result = Add(Scale(a, 1.0f - t), Scale(b, t));
    return SetW((u128)result, 1.0f);
}
