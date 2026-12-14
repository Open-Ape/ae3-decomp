#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Part {
    u8 pad[0x1AC];
    f32 scale;
    u8 pad1B0[4];
    f32 f1B4;
};
struct Obj {
    u8 pad0[0x30];
    u128 f30;
    u8 pad40[0x20];
    u128 f60;
    u8 pad70[0x10];
    u128 f80;
    u8 pad90[0x28];
    f32 fB8;
    Part *fBC;
    u8 padC0[0x44];
    void *f104;
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix func_00238DF8(u128);
Matrix *func_004585E0(Matrix *, u128);
s32 func_00267F8C(void *, Matrix *);
void func_00285EEC(u128, s32, f32, f32);
void func_004F5B10(Obj *self);
}

struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, func_0044BD3C(s, s, s, 0)));
}

void func_004F5B10(Obj *self)
{
    self->f30 = self->f60;
    if (self->f104) {
        Matrix result = Translate(self->f60) * func_00238DF8(self->f80) * RotY(self->fB8) * Scale(self->fBC->scale);
        func_00267F8C(self->f104, &result);
    }
    if (self->fBC->f1B4 != 0.0f) {
        func_00285EEC(self->f60, 0, self->fBC->f1B4, 80.0f);
    }
}
