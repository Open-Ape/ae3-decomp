/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix {
    u128 row[4];
    Matrix();
};
struct Name;

struct Model {
    u8 pad[0x40];
    u128 position;
};

/* A model that swings around an axis. Names are inferred. */
struct Swing {
    void *unused;
    Model *model;
    u8 pad8[4];
    f32 angle, speed;
    u8 pad14[0xC];
    Matrix base;
    u128 offset;
    u128 axis;
    s32 mode;
};

extern "C" {
extern f32 D_00635488;
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0044C3C8(u128, f32);
Matrix *func_00359E74(Matrix *, u128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00275F78(Model *, const Matrix *);
void func_00276598(Model *, f32);
const Name *func_004A06CC();
Matrix func_00277E6C(Model *, const Name *);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Mul(u128 v, f32 k) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, k, (Vec)v); }

/* matching device: replace the W lane with one while preserving XYZ. */
static inline u128 Point(u128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

static inline u128 AxisTurn(u128 axis, f32 half)
{
    u128 xyz = Mul(axis, func_0036DA14(half));
    return func_0044C3C8(xyz, func_0036DBF4(half));
}

static inline Matrix TurnMatrix(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline Matrix Turn(u128 axis, f32 angle)
{
    Matrix m;
    m = TurnMatrix(AxisTurn(axis, angle * 0.5f));
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

extern "C" s32 func_0017F704(Swing *self)
{
    self->angle += self->speed * D_00635488;
    if (self->angle < -3.1415927f)
        self->angle += 6.2831855f;
    if (self->angle > 3.1415927f)
        self->angle -= 6.2831855f;
    switch (self->mode) {
    case 0:
        func_00276598(self->model, self->angle);
        break;
    case 1: {
        Matrix pose = Turn(self->axis, self->angle) * self->base;
        pose.row[3] = Point(Add(self->model->position, self->offset));
        func_00275F78(self->model, &pose);
        u128 position = pose.row[3];
        Matrix joint = func_00277E6C(self->model, func_004A06CC());
        pose.row[3] = Point(Add(pose.row[3], Sub(position, joint.row[3])));
        func_00275F78(self->model, &pose);
        break;
    }
    }
    return 0;
}
