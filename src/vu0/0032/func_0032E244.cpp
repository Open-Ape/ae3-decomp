/* matching device: enable VU0 for the matrix and vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Matrix { Vec row[4]; };
extern "C" void func_00441F40(Matrix *);
/* Layout inferred from the joint lookups and the two position writes. */
struct Rows { u128 row[4]; };
struct Skeleton { u8 pad[0x80]; Rows world; };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; };
struct Point { u128 pos; f32 radius; };

extern "C" {
/* matching device: the joint table is used as a pointer here; its definition returns the address as an s32. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
}

template<class RowsType>
static inline Vec Transform(const RowsType &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
}

static inline u128 Position(Vec v)
{
    /* matching device: pack Z with 1.0f and retain both low lanes. */
    s128 hi = m2c_ee_ppacw_bits(1.0f, (s128)v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), (s128)v);
}

static inline u128 Translation(const Matrix *joints, s32 index)
{
    /* matching device: keep the 32-bit joint base first in the address sum. */
    return (u128)((const Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
}

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    /* matching device: pack the first row before the three out-of-line calls. */
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = (Vec)x;
    m.row[1] = (Vec)y;
    m.row[2] = (Vec)z;
    m.row[3] = (Vec)w;
    Matrix out;
    out.row[0] = m.row[0];
    out.row[1] = m.row[1];
    out.row[2] = m.row[2];
    out.row[3] = m.row[3];
    return out;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y while preserving the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline u128 Normalize(u128 v)
{
    /* matching device: the length and the result share one register that starts unset. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (u128)r;
}
/* matching device: the result starts unset so each operand gets its own register transfer. */
static inline u128 Sub(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

struct Part { u8 pad[4]; Owner *owner; };
struct State {
    u8 pad[0x5C];
    Part *part;
    u8 pad60[0x10];
    s128 pos;
    u8 pad80[0x2C];
    f32 height;
    u8 padB0[0x280];
    Point *first, *second;
};

extern "C" {
extern const Name D_0070CF50;
s128 func_0047DACC(s128, f32);
}

extern "C" void func_0032E244(State *self)
{
    Skeleton *skel = self->part->owner->model->skeleton;
    Matrix *joints = func_0023CE90(skel);
    Rows world;
    world.row[0] = skel->world.row[0];
    world.row[1] = skel->world.row[1];
    world.row[2] = skel->world.row[2];
    world.row[3] = skel->world.row[3];
    Name name;
    name = D_0070CF50;
    u128 joint = Translation(joints, func_0023C168(skel, &name));
    u128 p = Position(Transform(world, (Vec)joint));
    f32 height = self->height;
    s128 origin = func_0047DACC(self->pos, height);
    s128 dir = Normalize(SetY(Sub(p, origin), 0.0f));
    Matrix rot = RotateY(-1.57079613f);
    /* matching device: a named radius loads its constant before the step. */
    f32 radius = 5.0f;
    Vec step = __builtin_mips5900_vmulf(15, (Vec)dir, 7.0f, (Vec)dir);
    Vec offset = Transform(rot, step);
    Vec q = __builtin_mips5900_vadd(15, (Vec)p, offset, (Vec)p);
    Point *first = self->first;
    first->pos = (u128)p;
    first->radius = radius;
    self->second->pos = (u128)q;
    self->second->radius = radius;
}
