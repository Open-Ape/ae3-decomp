/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 for the retail instruction sequence. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

void func_00253FBC(void *, int, int);
void func_002540E4(void *, u128, u128, u128, f32);
void func_00254094(void *, f32);
void func_00254280(void *);
void func_00254068(void *, f32);
void func_00254560(void *, int);
extern Vec D_00734250;

s32 func_001A8A90(void *self, void *camera)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    func_00253FBC(camera, 256, 256);
    Vec up;
    up = __builtin_mips5900_vsub(13, z, z, up);
    up = __builtin_mips5900_vaddbc(2, z, z, 8, up);
    Vec down = Sub(Sub(z, z), up);
    Vec target = Add(D_00734250, (Vec)Pack(0, 4, 0, 1));
    Vec eye = Add(target, (Vec)Pack(0, 0, 10, 1));
    func_002540E4(camera, (u128)eye, (u128)target, (u128)down, 0.0f);
    func_00254094(camera, 30.0f);
    func_00254068(camera, 1.5f);
    func_00254560(camera, 0);
    func_00254280(camera);
    return 1;
}
