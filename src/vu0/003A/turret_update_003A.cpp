#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the translation and scaling matrices. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* matching device: values kept over a call go through the word vector type into a general register. */
typedef int Words __attribute__((vector_size(16)));

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};
struct Name { s128 lo, hi; };
/* The handle is copied as one unaligned word. */
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_0016563C. */
struct Handle {
    char id[4];
    Handle(const Handle &h) { *this = h; }
};
struct Motion { s128 direction, position; };
struct Aim { u8 pad0[0x30]; s128 origin, target; };
struct Model { u8 pad0[0x30]; bool visible; };

/* Layout inferred from the model calls, the aim target, the two sparks and the effect handles. */
struct VehicleEntity_tank {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x1C];
    bool manual;
    f32 health;
    u8 pad64[0x6F0];
    u8 shake[0x6C];
    Motion motion;
    u8 pad7E0[0x170];
    Matrix world, body;
    u8 pad9D0[0x60];
    Model *model;
    bool active;
    s32 state;
    u8 padA3C[0x24];
    Aim *aim;
    f32 elapsed, angle;
    u8 padA6C[8];
    u8 beams[0x24];
    bool leftSpark, rightSpark;
    Handle sparks[2];
    u8 padAA2[0x4E];
    Name sparkName;
    u8 padB10[4];
    f32 turn, pitch;
    Vec effectOffset;
    Name effectName;
    Handle effect;
};

extern "C" {
void func_003A02D8(Motion *, Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00267F8C(void *, const Matrix *);
void *func_00268A50(void *);
s32 func_002460A0(void *, VehicleEntity_tank *);
void *func_002689F8(void *);
/* matching device: the object is passed as a pointer here; the definition takes an integer. */
s32 func_00285C44(void *, VehicleEntity_tank *, s32, s32);
extern const char D_0071FC80[], D_0071FC98[];
Name Octaword_fromText(const char *);
/* matching device: the object and name are passed by address here; the definition takes integers. */
void func_0026B1E0(void *, const Name &, s32, s128);
void func_0026B310(void *, s128, f32);
/* matching device: the object is a pointer here; the definition takes an integer. */
void func_0026B3A4(void *, s32);
s32 func_003A62AC(void *);
s32 func_003A62B8(void *, s128 *, f32 *);
void func_003A07C8(void *);
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: the object is passed here; the definition takes no arguments. */
s32 func_003A6B24(VehicleEntity_tank *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
void func_0016525C(Handle *, s32);
Handle func_0016563C(const Name &, const Matrix *);
}

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w) __attribute__((always_inline));
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Replaces the fourth component. */
static inline s128 withW(s128 v, const f32 w)
{
    s128 t = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(t, v);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix translation(s128 offset)
{
    Matrix m;
    Vec w;
    /* matching device: the two masked moves define all four lanes. */
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline Matrix scaling(s128 factor)
{
    Matrix m;
    Vec s = (Vec)factor;
    m.x = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (s128)unit;
    return Matrix(m);
}

static inline Matrix rotateX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vec4(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    s128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline s128 transform(const Vec &x, const Vec &y, const Vec &z, const Vec &w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, w, v, 8, v);
}

static inline s128 transform(const Matrix &m, Vec v)
{
    return transform((Vec &)m.x, (Vec &)m.y, (Vec &)m.z, (Vec &)m.w, v);
}
/* The same with a fourth component of one. */
static inline s128 transformPoint(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec &)m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec &)m.y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec &)m.z, v, 4, v);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, (Vec &)m.w, unit, 8, v);
}

/* Reads the rows as packed values. */
static inline s128 transformRows(const Matrix &m, Vec v)
{
    s128 x = m.x, y = m.y, z = m.z, w = m.w;
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)z, v, 4, v);
    return (s128)(Words)__builtin_mips5900_vmaddbc(15, a, (Vec)w, v, 8, v);
}

static inline void stop(Handle *effect, s32 mode)
{
    if (func_001651E4(effect))
        func_0016525C(effect, mode);
}

extern "C" void VehicleEntity_tank_preDraw(VehicleEntity_tank *self)
{
    Matrix joint;
    func_003A02D8(&self->motion, &joint);
    self->body = joint * translation(vec4(0.0f, 0.0f, 0.0f, 0.0f));
    joint = joint * translation(vec4(0.0f, -5.0f, 0.0f, 0.0f)) * scaling(vec4(1.25f, 1.25f, 1.25f, 0.0f));
    func_00267F8C(self->model, &joint);
    func_0026B1E0(self->model, Octaword_fromText(D_0071FC80), 0, vec4(0.0f, self->turn, 0.0f, 0.0f));
    func_0026B1E0(self->model, Octaword_fromText(D_0071FC98), 0, vec4(0.0f, self->pitch, 0.0f, 0.0f));
    if (self->leftSpark) {
        Matrix m = joint * translation(vec4(8.0f, 0.0f, 0.0f, 1.0f));
        Handle *effect = &self->sparks[0];
        if (func_001651E4(effect))
            func_0015DF6C(func_001652A8(effect), &m);
        else
            *effect = func_0016563C(self->sparkName, &m);
    } else {
        stop(&self->sparks[0], 1);
    }
    if (self->rightSpark) {
        Matrix m = joint * translation(vec4(-8.0f, 0.0f, 0.0f, 1.0f));
        Handle *effect = &self->sparks[1];
        if (func_001651E4(effect))
            func_0015DF6C(func_001652A8(effect), &m);
        else
            *effect = func_0016563C(self->sparkName, &m);
    } else {
        stop(&self->sparks[1], 1);
    }
    if (self->state > 0) {
        if (!self->active)
            func_002460A0(func_00268A50(self->model), self);
        func_00285C44(func_002689F8(self->model), self, -1, 0);
    }
    self->aim->origin = transform(joint, (Vec)vec4(0.0f, 10.0f, 0.0f, 1.0f));
    Matrix turned = rotateX(self->angle);
    turned.w = withW(vec4(0.0f, 10.0f, 0.0f, 0.0f), 1.0f);
    self->aim->target = transformPoint(joint, (Vec)transformRows(turned, (Vec)vec4(0.0f, 0.0f, 100.0f, 1.0f)));
    if (func_003A62AC(self->shake)) {
        s128 colour;
        f32 amount;
        if (func_003A62B8(self->shake, &colour, &amount))
            func_0026B310(self->model, colour, amount);
    } else {
        func_0026B3A4(self->model, 0);
    }
    if (self->manual) {
        if (self->elapsed > 0.08f)
            self->model->visible = false;
    } else {
        if (self->elapsed > 0.08f)
            self->model->visible = true;
    }
    self->position = self->motion.position;
    if (!self->active && self->health > 0.0f && func_003A6B24(self)) {
        Matrix m = translation(transform((Vec &)self->world.x, (Vec &)self->world.y, (Vec &)self->world.z,
                                         (Vec &)self->world.w, self->effectOffset));
        Handle *effect = &self->effect;
        if (func_001651E4(effect))
            func_0015DF6C(func_001652A8(effect), &m);
        else
            *effect = func_0016563C(self->effectName, &m);
    } else {
        stop(&self->effect, 3);
    }
    func_003A07C8(self->beams);
    self->position = self->motion.position;
}
