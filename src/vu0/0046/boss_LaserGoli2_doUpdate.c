/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix products. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;

/* Layout inferred from the mode tests and the two transformed vectors. */
typedef struct {
    u8 pad[0x58];
    s32 mode;
    u8 gap[0x94];
    Vec position, direction;
    u8 rest[0x20];
    s32 handle;
    const char *name;
} boss_LaserGoli2;

extern Matrix D_0072DD50;
void func_00461D88(boss_LaserGoli2 *);
void func_00461C7C(boss_LaserGoli2 *);
Matrix func_00105710(s32, const char *);

static inline Vec Transform(const Matrix *m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, m->row[3], v, 8, v);
}

/* matching device: construct the two scalar pairs with EE word packs. */
static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

void boss_LaserGoli2_doUpdate(boss_LaserGoli2 *p)
{
    switch (p->mode) {
    case 0:
        break;
    case 1:
        func_00461C7C(p);
        break;
    case 2:
        func_00461D88(p);
        break;
    }
    Matrix m = func_00105710(p->handle, p->name);
    /* matching device: select the three row registers and keep the scalar one in t6. */
    register Vec r1 asm("vf8") = m.row[1];
    register Vec r2 asm("vf5") = m.row[2];
    register Vec r3 asm("vf2") = m.row[3];
    register f32 one asm("t6") = 1.0f;
    Vec a;
    {
        Vec v = Pack(0.0f, 0.0f, 0.0f, one);
        Vec acc = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, r1, v, 2, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, r2, v, 4, v);
        a = __builtin_mips5900_vmaddbc(15, acc, r3, v, 8, v);
    }
    Vec b;
    {
        Vec v = Pack(0.0f, one, 0.0f, 0.0f);
        Vec acc = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, r1, v, 2, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, r2, v, 4, v);
        b = __builtin_mips5900_vmaddbc(15, acc, r3, v, 8, v);
    }

    /* matching device: keep the first global row in vf6 during the local products. */
    register Vec g0 asm("vf6") = D_0072DD50.row[0];
    /* matching device: load the fourth row after the second local product. */
    Vec g3;
    asm("lqc2 %0,%1" : "=j"(g3) : "m"(D_0072DD50.row[3]), "j"(b));
    Vec acc = __builtin_mips5900_vmulbc(15, g0, a, 1, a);
    acc = __builtin_mips5900_vmaddbc(15, acc, D_0072DD50.row[1], a, 2, a);
    acc = __builtin_mips5900_vmaddbc(15, acc, D_0072DD50.row[2], a, 4, a);
    p->position = __builtin_mips5900_vmaddbc(15, acc, g3, a, 8, a);
    p->direction = Transform(&D_0072DD50, b);
}
