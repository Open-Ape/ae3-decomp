#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* Field names are inferred from use: the three words of extent are written to the diagonal of a scale matrix. */
struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct BoxShape { u8 pad0[0x20]; Matrix matrix; Vec4 extent; };

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00359F44(Matrix *, const Matrix *);
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
bool func_00242B4C(BoxShape *, Vec4 *);
}

/* Proxy for one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    f32 get() const { return func_0044BD5C(vector->q, index); }
    void set(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
    void operator=(const Lane &other) { set(other.get()); }
    f32 read() const { return shifted(index * 4); }
    /* matching device: the lane is shifted down with the quadword funnel shift, as in the shared lane helpers; the
       nops are the padding those helpers carry before the shift amount is set. */
    f32 shifted(s32 bytes) const
    {
        u128 t;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(bytes), "r"(vector->q));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

/* Stores one identity row through the given vector type. */
template <class T, class U> static inline void Put(Vec4 &row, U value) { *(T *)&row = (T)value; }

static inline v4sf Transform(const Matrix &m, const Vec4 &v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.row[0].q), F(v.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].q), F(v.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2].q), F(v.q), 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3].q), F(v.q), 8, t);
}

/* True when the first three lanes all lie strictly between -1 and 1. */
static inline u8 InsideUnitBox(Vec4 &v, s32 none)
{
    u8 inside = 0;
    if (Lane(&v, 0).shifted(none) < 1.0f && Lane(&v, 0).shifted(none) > -1.0f
        && Lane(&v, 1).read() < 1.0f && Lane(&v, 1).read() > -1.0f
        && Lane(&v, 2).read() < 1.0f && Lane(&v, 2).read() > -1.0f)
        inside = 1;
    return inside;
}

/* Tests whether a point lies inside an oriented box. */
bool func_00242B4C(BoxShape *self, Vec4 *point)
{
    /* matching device: the zero shift of lane 0 is held in s1 and hidden from constant propagation. */
    register s32 none asm("s1");
    asm("" : "=r"(none) : "0"(0));
    const Matrix *own = &self->matrix;
    Matrix world, scale, temp;

    func_00441F40(&world);
    func_00441F40(&temp);

    /* Both matrices start as identity; the rows are built from the constant (0, 0, 0, 1) in vf0.
       matching device: rows 1 and 2 are pinned to t6 and t4, and the vector type of each store fixes the order in
       which the eight stores are scheduled. */
    register v4sf unit asm("vf0");
    v2di zero = (v2di)(__int128_t)0;
    u128 row3 = (u128)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    register v4si row1 asm("t6");
    row1 = (v4si)__builtin_mips5900_pcpyud((v2di)row3, zero);
    Put<v4si>(temp.row[1], row1);
    Put<v4si>(temp.row[3], row3);
    u128 row0 = (u128)__builtin_mips5900_prot3w((v4si)row1);
    Put<v4sf>(temp.row[0], row0);
    register u128 row2 asm("t4");
    row2 = (u128)__builtin_mips5900_prot3w((v4si)row0);
    Put<v4si>(temp.row[2], row2);
    Put<v4sf>(scale.row[3], row3);
    Put<v4sf>(scale.row[2], row2);
    Put<u128>(scale.row[0], row0);
    Put<u128>(scale.row[1], row1);

    Lane(&scale.row[0], 0) = Lane(&self->extent, 0);
    Lane(&scale.row[1], 1) = Lane(&self->extent, 1);
    Lane(&scale.row[2], 2) = Lane(&self->extent, 2);

    func_00441F40(&temp);
    func_00441F70(&temp, own, &scale);
    world = temp;
    func_00441F40(&temp);
    func_00359F44(&temp, &world);

    Vec4 local;
    local.q = Q(Transform(temp, *point));
    return InsideUnitBox(local, none);
}
