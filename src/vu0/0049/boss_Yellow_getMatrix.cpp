#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };

/* Inferred from the model test and the position offset. */
struct boss_Yellow {
    u8 pad[0xE0];
    void *model;
    u8 gapE4[12];
    s128 position;
};

extern "C" {
extern const s128 D_006C3790;
extern const char D_006C3360[];
void func_00441F40(Matrix *);
void *func_0010F894(void *);
Matrix func_00105710(void *, const char *);
}

/* matching device: pack each pair of scalar words before combining the halves. The const parameters place the
   constants straight into the packs. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 add(s128 a, s128 b)
{
    Vec r = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
    return (s128)r;
}

/* matching device: the explicit copy keeps the working matrix and its result in separate stack slots. */
static inline Matrix translate(s128 position)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

/* Answers one named transform: the model's joint, or a point 30 units above the object. */
extern "C" s32 boss_Yellow_getMatrix(boss_Yellow *p, s128 name, Matrix *out)
{
    if (m2c_ee_eq128(name, D_006C3790)) {
        if (p->model)
            *out = func_00105710(func_0010F894(p->model), D_006C3360);
        else
            *out = translate(add(p->position, vec4(0.0f, 30.0f, 0.0f, 0.0f)));
        return 1;
    }
    return 0;
}
