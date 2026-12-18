/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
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

void func_00253FBC(void *, int, int);
void func_002540E4(void *, u128, u128, u128, f32);
void func_00254094(void *, f32);
void func_00254280(void *);

s32 func_00337A5C(void *self, void *camera)
{
    u8 *p = FIELD(u8 *, FIELD(void *, self, 4), 0x1D0);
    func_00253FBC(camera, 128, 128);
    Vec target = Add((Vec)SetW(FIELD(u128, p, 0x40), 1), (Vec)SetW(FIELD(u128, p, 0x70), 0));
    Vec eye = Add((Vec)SetW(FIELD(u128, p, 0x30), 1), (Vec)SetW(FIELD(u128, p, 0x60), 0));
    func_002540E4(camera, (u128)eye, (u128)target, FIELD(u128, p, 0x50), 0.0f);
    func_00254094(camera, FIELD(f32, p, 0x84));
    func_00254280(camera);
    return 1;
}
