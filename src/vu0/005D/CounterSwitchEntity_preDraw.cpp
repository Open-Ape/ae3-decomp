#include "game/entity/CounterSwitchEntity.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");
struct Matrix { s128 row[4]; };

extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
const Matrix *EntityTransform_makeMatrix(void *);
const Matrix *PathMotion_getMatrix(void *);
void Model_setMatrix(void *, const Matrix *);
void collision_addSphere(s32, v4sf, f32, void *, s32);
}
static inline v4sf transform(const Matrix &m, s128 v)
{
    v4sf u = (v4sf)v;
    v4sf acc = u;
    acc = __builtin_mips5900_vmulbc(15, (v4sf)m.row[0], u, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.row[1], u, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.row[2], u, 4, acc);
    return (v4sf)__builtin_mips5900_vmaddbc(15, acc, (v4sf)m.row[3], u, 8, acc);
}
static inline s128 point(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" void CounterSwitchEntity_preDraw(CounterSwitchEntity *self)
{
    Matrix world, temp;
    self->hit = false;
    self->touched = false;
    EntityTransform_makeMatrix(&self->transform);
    self->position = self->transform.position;
    Matrix_construct(&temp);
    /* The identity rows are rotated out of vf0. */
    s128 r3 = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    s128 r1 = m2c_ee_pcpyud(r3, 0);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    temp.row[3] = r3;
    temp.row[1] = r1;
    temp.row[0] = r0;
    temp.row[2] = r2;
    world.row[3] = r3;
    world.row[1] = r1;
    world.row[0] = r0;
    world.row[2] = r2;
    const Matrix *base;
    if (!self->path)
        base = EntityTransform_makeMatrix(&self->transform);
    else
        base = PathMotion_getMatrix(self->path);
    const Matrix *offset = EntityTransform_makeMatrix(&self->local);
    Matrix_construct(&temp);
    asm("" : : "r"(base)); /* matching device: one more use of base, so it gets its register first */
    Matrix_multiply(&temp, base, offset);
    world = temp;
    Model_setMatrix(self->model, &world);
    collision_addSphere(4, transform(world, point(0.0f, 0.0f, 0.0f, 1.0f)), 10.0f, self, 0);
}
