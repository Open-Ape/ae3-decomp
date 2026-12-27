#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack the float pairs without conversion */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Body {
    u8 pad[0xE0];
    v4sf offset;
    u8 padF0[0x54];
    f32 field144;
    f32 field148;
    u8 pad14C[8];
    f32 x, y, z;
};
struct Object {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x68];
    f32 size, unused, distance, degrees;
};

extern "C" {
void Matrix_construct(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    Matrix_construct(&m);
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Finds the player's standing point relative to the target and sets the model's turn angle for the chosen swing. */
extern "C" u128 CatchAction_getStandPlace(Object *self, u128 position)
{
    Body *p = self->body;
    f32 scale = self->size * 0.0174532905f;
    p->field148 = 0.0f;
    p->field144 = 0.0f;
    p->x = scale;
    p->z = scale;
    p->y = scale;
    Matrix m = RotY(self->degrees * 0.0174532905f);
    v4sf dir, t, out;
    dir = __builtin_mips5900_vmulf(15, p->offset, self->distance, p->offset);
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), dir, 1, dir);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), dir, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), dir, 4, t);
    out = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), dir, 8, dir);
    return Q(__builtin_mips5900_vsub(15, F(position), out, out));
}
