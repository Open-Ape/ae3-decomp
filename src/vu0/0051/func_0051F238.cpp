#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 supplies the VU constant. */
register v4sf vz asm("vf0");

/* matching device: pack colour lanes in pairs before the final interleave. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The draw context is initialized on first use under guard D_0072C6C8. */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* Layout inferred from the name lookup and local transform. */
struct Shape { u8 pad[0x30]; u8 key[0x24]; s32 index, flags; Matrix local; };
struct Model { u8 pad[0x80]; Matrix world; };
extern "C" {
s32 func_0023C168(Model *, void *);
Matrix *func_0023CE90(Model *);
Matrix *func_00441F70(Matrix *, const void *, const void *);
void func_00247C1C(DbgDraw *, const Matrix *, u128, s32);
u128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(void *);
}

struct M44 {
    v4sf r0, r1, r2, r3;
};

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    void scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
    }
};

/* matching device: keep the scale matrix and its returned copy distinct. */
static inline M44 Scale(f32 s)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40(&m);
    u128 v = func_0044BD3C(s, s, s, 0);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

/* matching device: inline the product so the two draws reuse their matrix slots. */
template <class Rows>
static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

extern "C" void func_0051F238(Shape *self, Model *model, s32 flags)
{
    if (self->index < 0) {
        s32 index = func_0023C168(model, self->key);
        self->index = index < 0 ? 0 : index;
    }
    Matrix &bone = func_0023CE90(model)[self->index];
    Matrix world = model->world * bone * self->local;
    if (flags & 2) {
        u128 color = MakeVec4(0, 1, 1, 1);
        Matrix m = world * Scale(1.1f);
        func_00247C1C(&GetD_0072C6E0(), &m, color, 0);
    }
    if ((u8)(flags & 1)) {
        u128 color = MakeVec4(1, 0, 1, 1);
        Matrix m = world * Scale(1.05f);
        func_00247C1C(&GetD_0072C6E0(), &m, color, 0);
    }
}
