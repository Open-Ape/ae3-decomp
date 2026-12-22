#include "common.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");
struct Matrix { s128 row[4]; };
struct Self {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x2C];
    void *model;
    u8 pad70[8];
    bool a, b;
    u8 pad7A[0x26];
    s128 start;
    u8 padB0[0x190];
    u8 offset[0x70];
    void *owner;
};

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
const Matrix *func_0037A1CC(void *);
const Matrix *func_0037FF04(void *);
void func_00267F8C(void *, const Matrix *);
void func_00285774(s32, v4sf, void *, s32, f32);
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

extern "C" void func_005D0A90(Self *self)
{
    Matrix world, temp;
    self->b = false;
    self->a = false;
    func_0037A1CC(&self->start);
    self->position = self->start;
    func_00441F40(&temp);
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
    if (!self->owner)
        base = func_0037A1CC(&self->start);
    else
        base = func_0037FF04(self->owner);
    const Matrix *offset = func_0037A1CC(self->offset);
    func_00441F40(&temp);
    asm("" : : "r"(base)); /* matching device: one more use of base, so it gets its register first */
    func_00441F70(&temp, base, offset);
    world = temp;
    func_00267F8C(self->model, &world);
    func_00285774(4, transform(world, point(0.0f, 0.0f, 0.0f, 1.0f)), self, 0, 10.0f);
}
