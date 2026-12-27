#include "m2c_ee_packed.h"

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: extract the low word without converting the bits. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

typedef struct { s128 rows[4]; } Matrix;
typedef struct { u8 pad[16]; Matrix transform; s128 scale; } Object;

extern s128 D_0073EF70[42], D_0073ECD0[];
extern s32 D_00649300;
extern void *debugDraw_drawTriangleStrip(void *, s32, s32, s32, s32, s32, s32);

/* Adds the arrow with its matrix to the drawing packet, its shading mixed with its color. */
void *DebugPrimitive_Arrow_draw(Object *self, void *renderer)
{
    s128 colors[42];
    Matrix m;
    s128 scale = self->scale;
    u32 i;
    for (i = 0; i < 42; i++) {
        s128 c = D_0073EF70[i];
        s128 hi = m2c_ee_pcpyud(scale, 0);
        f32 unit = 0.003921568393707275f;
        f32 x = low(c) * low(scale) * unit;
        f32 y = low(m2c_ee_prot3w(c)) * low(m2c_ee_prot3w(scale)) * unit;
        f32 z = low(m2c_ee_pcpyud(c, 0)) * low(hi) * unit;
        f32 w = low(m2c_ee_prot3w(hi));
        /* matching device: preserve the four float bit patterns when packing. */
        colors[i] = m2c_ee_vec4_bits(x, y, z, w);
    }
    m = self->transform;
    return debugDraw_drawTriangleStrip(renderer, D_00649300, (s32)&m, 42, 0, (s32)colors, (s32)D_0073ECD0);
}
