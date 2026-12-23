#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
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

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
v4sf *func_004585E0(Matrix *, u128);
s32 func_00267F8C(void *, Matrix *);
void func_00285774(s32, u128, f32, void *, s32);
void func_00285EEC(u128, s32, f32, f32);
}

struct Rotation { v4sf r[4]; };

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

static inline Matrix operator*(const Rows &a, const Rotation &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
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
    return Matrix(*(Matrix *)func_004585E0(&m, (u128)func_0044BD3C(s, s, s, 0)));
}

struct Part {
    u8 pad[0x21C];
    f32 scale;
    f32 radius;
    f32 range;
};

struct Obj {
    u8 pad[0x30];
    u128 previous;
    u8 pad40[0x30];
    u128 pos;
    u8 padPos[0x10];
    u128 rotation;
    u8 padRot[0x2B0];
    Part *part;
    u8 padPart[0x24];
    void *model;
};

extern "C" Matrix *func_00238DF8(Matrix *, v4sf);

static inline Rotation Rotate(v4sf dir)
{
    Rotation m;
    func_00238DF8((Matrix *)&m, dir);
    return m;
}

extern "C" void func_004FAA9C(Obj *self)
{
    self->previous = self->pos;
    if (self->model) {
        Matrix result = Translate(self->pos) * Rotate((v4sf)self->rotation) * Scale(self->part->scale);
        func_00267F8C(self->model, &result);
    }
    if (self->part->radius > 0.0f)
        func_00285774(4, self->pos, self->part->radius, self, 0);
    if (self->part->range != 0.0f)
        func_00285EEC(self->pos, 0, self->part->range, 80.0f);
}
