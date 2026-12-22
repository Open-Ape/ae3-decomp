#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct Part {
    Vec4 center, half;
    s32 bone;
    s32 pad24[3];
};
struct Group {
    s32 unk0;
    u16 count;
    Part *part;
    s32 size() const { return count; }
};
struct Model {
    u8 pad0[0x14];
    u16 count;
    Group *group;
    s32 size() const { return count; }
};
/* A box collision shape fitted around the parts of a model that follow one bone. */
struct BoneShape {
    u8 pad0[0x20];
    Matrix matrix;
    Model *model;
    s32 unk64;
    s32 bone;
};

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD80(u128, s32, f32);
/* matching device: the definition takes the matrix by value; the ABI passes its address, so the call is the same. */
void func_00241230(const Matrix *, Vec4 *, Vec4 *);
void func_0023990C(s32 *, const Vec4 *, const Vec4 *, BoneShape *);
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
static inline v4sf ToFloat(u128 a) { return (v4sf)a; }

/* Computes the bounds of the parts that follow the bone and passes them to func_0023990C. */
extern "C" void func_002416D0(BoneShape *self, s32 *handle)
{
    v4sf hi, lo;
    s32 found = 0;
    Model *model = self->model;
    s32 groups = model->size();
    /* matching device: this branch is never taken and is removed; it only makes the count look
       signed, so the loop entry test keeps its form. The same is done for parts below. */
    s32 never = (s32)handle & 1;
    never >>= 1;
    if (never)
        groups = -1;
    for (s32 i = 0; i < groups; i++) {
        Group *group = &model->group[i];
        s32 parts = group->size();
        s32 never = (s32)handle & 1;
        never >>= 1;
        if (never)
            parts = parts - 0x20000;
        for (s32 j = 0; j < parts; j++) {
            Part *part = &group->part[j];
            if (part->bone == self->bone) {
                u128 hq = part->half.q;
                u128 cq = part->center.q;
                /* matching device: load both vectors before either moves to a VU register. */
                asm("" : "=r"(hq) : "0"(hq), "r"(cq));
                v4sf h = (v4sf)hq;
                v4sf c = (v4sf)cq;
                v4sf a, b;
                a = __builtin_mips5900_vsub(7, c, h, a);
                b = __builtin_mips5900_vadd(7, c, h, b);
                if (!found) {
                    hi = __builtin_mips5900_vadd(7, c, h, hi);
                    found = 1;
                    lo = __builtin_mips5900_vsub(7, c, h, lo);
                } else {
                    hi = __builtin_mips5900_vmax(7, hi, b, hi);
                    lo = __builtin_mips5900_vmini(7, lo, a, lo);
                }
            }
        }
    }
    if (found == 1) {
        Matrix scale, temp;
        Vec4 extent, unused, center;
        /* matching device: the last lane index and the matrix address are set before the first call
           and stay in saved registers. */
        s32 last = 2;
        const Matrix *own = &self->matrix;
        v4sf d, m;
        d = __builtin_mips5900_vsub(7, hi, lo, d);
        m = __builtin_mips5900_vadd(7, hi, lo, m);
        d = __builtin_mips5900_vmulf(7, d, 0.5f, d);
        m = __builtin_mips5900_vmulf(7, m, 0.5f, m);
        extent.q = (u128)d;
        Vec4 *size = &extent;
        u128 mid = (u128)m;
        func_00441F40(&temp);
        SetIdentity(scale, temp);
        Lane(&scale.row[0], 0) = Lane(size, 0).get();
        Lane(&scale.row[1], 1) = Lane(size, 1).get();
        Lane(&scale.row[2], last) = Lane(size, last).get();
        func_00441F40(&temp);
        func_00441F70(&temp, own, &scale);
        func_00241230(&temp, &unused, size);
        Vec4 *out = &center;
        v4sf t, o;
        t = __builtin_mips5900_vmulbc(15, ToFloat(self->matrix.row[0].q), ToFloat(mid), 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, ToFloat(self->matrix.row[1].q), ToFloat(mid), 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, ToFloat(self->matrix.row[2].q), ToFloat(mid), 4, t);
        o = __builtin_mips5900_vmaddbc(15, t, ToFloat(self->matrix.row[3].q), unit, 8, o);
        center.q = (u128)o;
        func_0023990C(handle, out, size, self);
    }
}
