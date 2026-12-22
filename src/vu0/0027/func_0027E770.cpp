/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    s128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix { Vec4 row[4]; Matrix(); };
struct Model { u8 pad[0xFC]; void *skeleton; };
struct State {
    u8 pad[0x60];
    Name key;
    s32 index, gridX, gridY;
    u8 pad8C[4];
    Name joint;
};

extern "C" {
Model *func_0027E470(State *, void *);
s32 func_0023CAA4(void *, s32);
s32 func_0023C168(void *, const Name *);
Matrix *func_0023CE90(void *);
f32 func_0036DEC8(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0026B1E0(Model *, Name *, s32, s128);
void func_0026B278(Model *, Name *, s32, s128);
}

static inline f32 Low(s128 v)
{
    f32 x;
    /* matching device: extract X from the low word of the packed vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 Position(s128 v)
{
    /* matching device: insert one in W. */
    s128 hi = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

static inline s128 SetX(s128 v, f32 x)
{
    s128 lo;
    /* matching device: rotate the inserted lane into X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(x), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(lo));
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y while preserving the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Matrix RotateZ(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    /* matching device: pack the first row before the three out-of-line calls. */
    s128 x = m2c_ee_vec4_bits(c, s, 0.0f, 0.0f);
    s128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    s128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return Matrix(m);
}

static inline f32 Snap(f32 x, s32 grid)
{
    f32 bias = x > 0.0f ? 0.0078125f : -0.0078125f;
    return (f32)(s32)(x * grid + bias) / grid;
}

extern "C" void func_0027E770(State *self, void *arg)
{
    Model *model = func_0027E470(self, arg);
    if (!model)
        return;
    void *skel = model->skeleton;
    if (func_0023CAA4(skel, 0) <= 0)
        return;
    s32 index = func_0023C168(skel, &self->joint);
    if (index < 0)
        return;

    Matrix *joint = func_0023CE90(skel) + index;
    s128 axis = joint->row[0].q;
    s32 xLane = 0;
    f32 angle = func_0036DEC8(Low(m2c_ee_prot3w(axis)) / Low(axis));
    /* matching device: pack the angle and the two translation components. */
    s128 angles = m2c_ee_vec4_bits(0, 0, angle, 0);
    Matrix result, shift, rotation;
    s128 p = m2c_ee_vec4_bits(joint->row[3][xLane], -joint->row[3][1], 0, 0);
    if (self->gridX > 0) {
        f32 x = Low(p);
        x = Snap(x, self->gridX);
        p = SetX(p, x);
    }
    if (self->gridY > 0) {
        f32 y = Low(m2c_ee_prot3w(p));
        y = Snap(y, self->gridY);
        p = SetY(p, y);
    }

    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    shift.row[3].q = w;
    shift.row[1].q = y;
    shift.row[0].q = m2c_ee_prot3w(y);
    shift.row[2].q = m2c_ee_prot3w(shift.row[0].q);
    /* matching device: pack the two opposite offsets about the center. */
    shift.row[3].q = Position(m2c_ee_vec4_bits(-0.5f, -0.5f, 0, 0));
    rotation = RotateZ(angle);
    Matrix tmp;
    func_00441F70(&tmp, &rotation, &shift);
    result.row[0] = tmp.row[0];
    result.row[1] = tmp.row[1];
    result.row[2] = tmp.row[2];
    Vec point = (Vec)tmp.row[3].q;
    result.row[3].q = (s128)point;
    Vec center = (Vec)m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0);
    point = __builtin_mips5900_vadd(15, point, center, point);
    point = __builtin_mips5900_vadd(15, point, (Vec)p, point);
    result.row[3].q = Position((s128)point);
    func_0026B1E0(model, &self->key, self->index, result.row[3].q);
    func_0026B278(model, &self->key, self->index, angles);
}
