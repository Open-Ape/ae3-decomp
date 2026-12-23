#include "game/entity/MGSDogTagEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}
static inline void RotY(Matrix &m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
}

/* matching device: read the Y lane via a word rotation */
static inline f32 GetY(u128 q)
{
    f32 y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((v4si)q)));
    return y;
}

/* matching device: VU constant register */
register v4sf unit asm("vf0");
extern "C" s128 func_0044C3C8(s128, f32);
extern "C" s32 func_00267F8C(void *, Matrix *);

extern "C" void MGSDogTagEntity_preDraw(MGSDogTagEntity *self)
{
    *(u128 *)&self->position = Q(self->place);
    Matrix m;
    RotY(m, GetY((u128)self->rotation));
    v4sf up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    up = __builtin_mips5900_vmulf(15, up, 4.0f, up);
    v4sf pos = __builtin_mips5900_vadd(15, self->place, self->offset, pos);
    pos = __builtin_mips5900_vadd(15, pos, up, pos);
    m.r[3].q = func_0044C3C8((s128)pos, 1.0f);
    func_00267F8C(self->model, &m);
}
