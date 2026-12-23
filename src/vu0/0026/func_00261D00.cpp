/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name &);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix Translate(s128 offset)
{
    /* matching device: reserve a destination for the masked XYZ and W writes. */
    register Vec initial asm("vf1");
    /* matching device: reserve vf1 only. XYZ and W are defined before the vector is used. */
    asm("" : "=j"(initial));
    Matrix m;
    Vec w = __builtin_mips5900_vmove(7, (Vec)offset, initial);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (u128)w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}

/* The handle is copied as one unaligned word. */
struct Handle { char id[4]; };
struct Model {
    u8 pad[0x50];
    Matrix world;
    u8 pad90[0x6C];
    void *skeleton;
};
struct Actor {
    u8 pad[0x40];
    Model *model;
    u8 pad44[0x64];
    Handle effect;
};

extern "C" {
extern const char D_006EC3C8[], D_006EC3D8[];
Name Octaword_fromText(const char *) throw();
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
Handle *func_0016563C(Handle *, Name *, const Matrix *);
void func_00165410(Handle *, f32);
}

extern "C" void func_00261D00(Actor *self)
{
    Matrix world = self->model->world;
    void *skel = self->model->skeleton;
    s32 index = func_0023C168(skel, Octaword_fromText(D_006EC3C8));
    if (index < 0)
        return;

    Matrix *joints = func_0023CE90(skel);
    /* matching device: pack the translation in a single 128-bit register. */
    world = world * joints[index] * Translate(m2c_ee_vec4_bits(0.838f, 0.4789f, 0.04000002f, 0.0f));
    Handle *effect = &self->effect;
    if (func_001651E4(effect)) {
        func_0015DF6C(func_001652A8(effect), &world);
    } else {
        Handle result;
        Name name = Octaword_fromText(D_006EC3D8);
        Name copy = name;
        func_0016563C(&result, &copy, &world);
        *effect = result;
        func_00165410(effect, 0.25f);
    }
}
