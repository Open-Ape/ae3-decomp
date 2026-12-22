#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
/* A box collision shape: a unit cube scaled by its extents and placed by its matrix. */
struct BoxShape {
    u8 pad0[0x20];
    Matrix matrix;
    Vec4 extent;
};

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD80(u128, s32, f32);
void func_00247C1C(DbgDraw *, const Matrix *, u128, s32);
}

/* A reference to one float lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
    f32 get() const
    {
        u128 t;
        /* matching device: preserve the shift latency before extracting the selected lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        /* matching device: move the low word into a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

/* Writes one identity into both matrices.
   matching device: the store types and their order fix the scheduling. */
static inline void SetIdentity(Matrix &scale, Matrix &m)
{
    v2di zero = (v2di)(__int128_t)0;
    v2di row3 = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di row1 = __builtin_mips5900_pcpyud(row3, zero);
    v4si row0 = __builtin_mips5900_prot3w((v4si)row1);
    v4si row2 = __builtin_mips5900_prot3w(row0);
    *(u128 *)&m.row[0] = (u128)row0;
    *(u128 *)&m.row[3] = (u128)row3;
    *(v4sf *)&m.row[1] = (v4sf)row1;
    *(u128 *)&m.row[2] = (u128)row2;
    *(u128 *)&scale.row[0] = (u128)row0;
    *(u128 *)&scale.row[1] = (u128)row1;
    *(u128 *)&scale.row[2] = (u128)row2;
    *(u128 *)&scale.row[3] = (u128)m.row[3].q;
}

static inline void Mul(Matrix &w, Matrix &m, const Matrix &a, const Matrix &b)
{
    func_00441F40(&m);
    func_00441F70(&m, &a, &b);
    w = m;
}

/* Draws the box in the given color. */
extern "C" void func_00241A40(BoxShape *self, u128 color)
{
    Vec4 *size = &self->extent;
    /* matching device: the last lane index is set before the first call and stays in a saved register. */
    s32 last = 2;
    Matrix world, scale, temp;
    func_00441F40(&world);
    func_00441F40(&temp);
    SetIdentity(scale, temp);
    Lane(&scale.row[0], 0) = Lane(size, 0).get() * 2.0f;
    Lane(&scale.row[1], 1) = Lane(size, 1).get() * 2.0f;
    Lane(&scale.row[2], last) = Lane(size, last).get() * 2.0f;
    Mul(world, temp, self->matrix, scale);
    func_00247C1C(&GetD_0072C6E0(), &world, color, 0);
}
