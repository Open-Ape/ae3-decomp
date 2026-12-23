/* matching device: folder options -Os -G0 -mvu0-use-vf1-vf31 */
#include "text_letter.h"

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

/* Sets the color of a letter: its own color times the tint, and the opacity times the alpha of the tint. */
void func_004CAA28(TextLetter *self, s32 opacity)
{
    if (!D_0072D3B8) {
        /* matching device: retain the input through this operation. */
        asm("" : : "r"(self) : "memory");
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
    s32 r = self->style.red;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(self->style.green), "r"(r));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0), "r"(self->style.blue));
    v4sf packed = (v4sf)__builtin_mips5900_ppacw(zw, xy);
    v4sf rgb = __builtin_mips5900_vitof0(15, packed, rgb);
    v4sf scale = __builtin_mips5900_vmul(15, *(v4sf *)&self->tint, D_00772020, *(v4sf *)&self->tint);
    v4si factor = (v4si)__builtin_mips5900_vftoi0(15, scale, scale);
    rgb = __builtin_mips5900_vmul(15, rgb, scale, rgb);
    rgb = __builtin_mips5900_vmul(15, rgb, D_00772010, rgb);
    v4si out = (v4si)__builtin_mips5900_vftoi0(15, rgb, rgb);
    s32 a = GetX(__builtin_mips5900_prot3w(Upper(factor)));
    self->alpha = ((opacity * a >> 8) * self->fade) >> 8;
    self->style.color = func_003B11D0(GetX(out), GetX(__builtin_mips5900_prot3w(out)), GetX(Upper(out)), self->alpha, (s32)self->style.q);
    self->shown = 1;
}
