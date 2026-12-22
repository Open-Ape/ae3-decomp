#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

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
f32 func_0044BD5C(u128, s32);
/* matching device: the definition takes the matrix by value; the ABI passes its address, so the call is the same. */
void func_00241230(const Matrix *, Vec4 *, Vec4 *);
void func_0023990C(s32 *, const Vec4 *, const Vec4 *, BoxShape *);
}

/* A reference to one float lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
    f32 load() const { return func_0044BD5C(vector->q, index); }
    /* The lane write expanded in place; func_0044BD80 is the out-of-line copy of the same helper. */
    void set(const Lane &o)
    {
        v2di mask, word;
        u128 old;
        s32 shift;
        f32 value;
        mask = (v2di)(u128)0xFFFFFFFF;
        value = o.get();
        shift = 16 - index * 4;
        old = vector->q;
        /* matching device: the value and the word share a register. */
        asm("pand %0,%1,%2" : "=r"(word) : "0"(value), "r"(mask));
        /* matching device: rotate the word and the mask with one shift amount; the second statement
           reads the word only to keep the order. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,%0,%0" : "+r"(word) : "r"(shift));
        asm("qfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
        mask = __builtin_mips5900_pand((v2di)old, mask);
        mask = __builtin_mips5900_por(mask, word);
        vector->q = (u128)mask;
    }
    f32 get() const
    {
        u128 t;
        /* matching device: preserve the shift latency before extracting the selected lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        /* matching device: move the low word into a scalar that shares its register. */
        asm("sll %0,%1,0" : "=r"(f) : "0"(t));
        return f;
    }
};

/* Writes one identity into both matrices.
   matching device: the store types and their order fix the scheduling, and the helper is forced inline. */
static inline __attribute__((always_inline)) void SetIdentity(Matrix &scale, Matrix &m)
{
    v2di zero = (v2di)(__int128_t)0;
    v4si row3 = (v4si)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di row1 = (v2di)__builtin_mips5900_pcpyud((v2di)row3, zero);
    v4sf row0 = (v4sf)__builtin_mips5900_prot3w((v4si)row1);
    u128 row2 = (u128)__builtin_mips5900_prot3w((v4si)row0);
    *(v4sf *)&m.row[3] = (v4sf)row3;
    *(u128 *)&m.row[1] = (u128)row1;
    *(v2di *)&scale.row[1] = (v2di)row1;
    *(u128 *)&scale.row[0] = (u128)row0;
    *(u128 *)&m.row[0] = (u128)row0;
    *(v4sf *)&scale.row[3] = (v4sf)row3;
    *(v4si *)&m.row[2] = (v4si)row2;
    *(v4sf *)&scale.row[2] = (v4sf)row2;
}

/* Computes the bounds of the box and passes them to func_0023990C. */
extern "C" void func_00241384(BoxShape *self, s32 *handle)
{
    Vec4 *size = &self->extent;
    /* matching device: the last lane index is set before the first call and stays in a saved register. */
    s32 last = 2;
    Matrix world, scale, temp;
    Vec4 center, extent;
    /* matching device: these addresses are taken before the first call and stay in saved registers. */
    Vec4 *pc = &center;
    Vec4 *pe = &extent;
    const Matrix *own = &self->matrix;
    func_00441F40(&world);
    func_00441F40(&temp);
    SetIdentity(scale, temp);
    Lane(&scale.row[0], 0).set(Lane(size, 0));
    {
        Lane to(&scale.row[1], 1);
        Lane from(size, 1);
        to = from.load();
    }
    {
        Lane to(&scale.row[2], last);
        Lane from(size, last);
        to = from.load();
    }
    func_00441F40(&temp);
    func_00441F70(&temp, own, &scale);
    world = temp;
    func_00241230(&world, pc, pe);
    func_0023990C(handle, pc, pe, self);
}
