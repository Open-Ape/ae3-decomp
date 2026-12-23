/* matching device: enable VU0 for direction normalization and translation. */
#include "game/entity/BusterEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit numerator and the identity row. */
register Vec unit asm("vf0");

/* The X and Z rows use a horizontal direction and its perpendicular. */
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern Matrix D_00697C40;
void func_0033A950(BusterModel *, u8);
void func_0033A404(BusterModel *, Matrix *);
void func_0033A9D8(BusterModel *);
void func_00441F40(void *);
}

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: select the low word from each input. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    s128 hi = m2c_ee_pcpyud(p, p);
    return m2c_ee_pcpyld(hi, lo);
}

static inline s128 SetW(s128 p, f32 w)
{
    /* matching device: pair Z with the replacement W. */
    s128 hi = m2c_ee_ppacw_bits(w, p);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), p);
}

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 Normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    Vec n = __builtin_mips5900_vmulf(15, v, inv, v);
    return (s128)n;
}

static inline Matrix Identity()
{
    /* matching device: keep the initialized matrix and its returned copy in separate slots. */
    Matrix tmp, m;
    func_00441F40(&tmp);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    tmp.w = w;
    tmp.y = y;
    tmp.x = x;
    tmp.z = z;
    m = tmp;
    return m;
}

extern "C" void BusterEntity_preDraw(BusterEntity *self)
{
    *(s128 *)&self->position = SetY(*(s128 *)&self->path.value, self->height.value);
    BusterModel *model = &self->model;
    func_0033A950(model, 1);
    s128 dir = Normalize((Vec)SetY(*(s128 *)&self->direction, 0.0f));
    Matrix m = Identity();
    f32 x = GetX(dir);
    f32 z = GetX(m2c_ee_pcpyud(dir, 0));
    /* matching device: pack the perpendicular in the XZ plane. */
    m.x = m2c_ee_vec4_bits(z, 0, -x, 0);
    m.z = SetW(dir, 0.0f);
    s128 p = SetY(*(s128 *)&self->path.value, self->height.value);
    if (self->countdown > 0) {
        Vec delta = __builtin_mips5900_vmulf(15, self->direction, -9.0f, self->direction);
        Vec shifted = __builtin_mips5900_vadd(15, (Vec)p, delta, delta);
        p = (s128)shifted;
    }
    m.w = SetW(p, 1.0f);
    func_0033A404(model, &m);
    D_00697C40 = m;
    D_00697C40.w = SetY(*(s128 *)&self->path.value, self->height.value);
    self->model.width = 6.0f;
    self->model.height = 15.0f;
    func_0033A9D8(model);
}
