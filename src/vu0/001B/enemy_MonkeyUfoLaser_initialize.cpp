/* Stores the target, then creates a model from the name at D_006D4DB0 with an all-zero scale and keeps its handle. */
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read the VU0 constant vector for the last row. */
register v4sf unit asm("vf0");

struct Vec4 { u128 q; Vec4() {} };
struct Matrix { Vec4 r[4]; Matrix(); };
struct MatrixArg { u128 r0, r1, r2, r3; };
struct Name { u128 a, b; };
struct Obj { u8 pad[0x20]; void *target; s32 handle; };

extern "C" {
extern const Name D_006D4DB0;
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
s32 Scene_createModel(void *, const Name &, const MatrixArg &, s32);
}

extern "C" void enemy_MonkeyUfoLaser_initialize(Obj *self, void *target)
{
    self->target = target;

    MatrixArg copy;
    Matrix m;
    Name name;
    v4sf s = (v4sf)simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    /* each row keeps one lane of the scale and clears the others */
    v4sf x = __builtin_mips5900_vsub(14, s, s, s);
    v4sf y = __builtin_mips5900_vsub(13, s, s, s);
    /* matching device: adds no code; delays the Y row so that its stores come after the other rows. */
    asm("" : "+j"(y));
    v4sf z = __builtin_mips5900_vsub(11, s, s, s);
    m.r[0].q = (u128)x;
    m.r[1].q = (u128)y;
    m.r[2].q = (u128)z;
    m.r[3].q = (u128)unit;
    name = D_006D4DB0;
    copy.r2 = m.r[2].q;
    copy.r0 = m.r[0].q;
    copy.r3 = m.r[3].q;
    copy.r1 = m.r[1].q;
    self->handle = Scene_createModel(target, name, copy, 0);
}
