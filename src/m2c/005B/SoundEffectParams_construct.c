#include "common.h"

typedef int v4si_5B514C __attribute__((vector_size(16)));
static inline v4si_5B514C Vec4_5B514C(f32 x, f32 y, f32 z, f32 w)
{
    v4si_5B514C xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    v4si_5B514C a;
    v4si_5B514C b;
} P_5B514C;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    v4si_5B514C f10;
    u8 f20;
    s32 f24;
    P_5B514C f30;
    s32 f50;
    u8 f54;
    f32 f58;
    u8 f5C;
} S_5B514C;

/* Sets the parameters for a sound effect from set, bank, request and name; volume 127, volume factor 1, without a place. */
void SoundEffectParams_construct(S_5B514C *self, s32 a, s32 b, s32 c, P_5B514C p)
{
    self->f0 = a;
    self->f4 = b;
    self->f8 = c;
    self->fC = 0;
    self->f10 = Vec4_5B514C(0.0f, 0.0f, 0.0f, 1.0f);
    self->f20 = 0;
    self->f24 = 0x7F;
    self->f30 = p;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 1.0f;
    self->f5C = 0;
}
