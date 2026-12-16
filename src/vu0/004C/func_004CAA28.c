/* matching device: folder options -Os -G0 -mvu0-use-vf1-vf31 */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two pairs of raw float lanes before interleaving */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef struct {
    u8 pad[0x5C];
    s32 color;
    u8 pad60[0x18];
    s32 r, g, b, a, q;
    u8 pad8C[0x44];
    v4sf scale;
    u8 padE0[0x1C];
    u8 ready;
    u8 padFD[11];
    s32 alpha, pad10C, factor;
} State;

extern s8 D_0072D3B8, D_0072D3B0;
extern __attribute__((weak)) v4sf D_00772020, D_00772010;
u64 func_003B11D0(s32, s32, s32, s32, f32);

/* matching device: select the low word of a packed integer */
static inline s32 GetX(v4si v)
{
    s32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4si Upper(v4si v)
{
    return (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
}

void func_004CAA28(State *s, s32 alpha)
{
    if (!D_0072D3B8) {
        /* matching device: retain the input through this operation. */
        asm("" : : "r"(s) : "memory");
        D_0072D3B8 = 1;
        D_00772020 = (v4sf)Vec4(256.0f, 256.0f, 256.0f, 256.0f);
    }
    if (!D_0072D3B0) {
        /* matching device: keep this store at the field update. */
        *(volatile __typeof__(D_0072D3B0) *)&(D_0072D3B0) = 1;
        D_00772010 = (v4sf)Vec4(0.00390625f, 0.00390625f, 0.00390625f, 0.00390625f);
    }
    v4si xy, zw;
    /* matching device: pack the three integer channels */
    s32 r = s->r;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(s->g), "r"(r));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0), "r"(s->b));
    v4sf packed = (v4sf)__builtin_mips5900_ppacw(zw, xy);
    v4sf rgb = __builtin_mips5900_vitof0(15, packed, rgb);
    v4sf scale = __builtin_mips5900_vmul(15, s->scale, D_00772020, s->scale);
    v4si factor = (v4si)__builtin_mips5900_vftoi0(15, scale, scale);
    rgb = __builtin_mips5900_vmul(15, rgb, scale, rgb);
    rgb = __builtin_mips5900_vmul(15, rgb, D_00772010, rgb);
    v4si out = (v4si)__builtin_mips5900_vftoi0(15, rgb, rgb);
    s32 a = GetX(__builtin_mips5900_prot3w(Upper(factor)));
    s->alpha = ((alpha * a >> 8) * s->factor) >> 8;
    s->color = func_003B11D0(GetX(out), GetX(__builtin_mips5900_prot3w(out)), GetX(Upper(out)), s->alpha, s->q);
    s->ready = 1;
}
