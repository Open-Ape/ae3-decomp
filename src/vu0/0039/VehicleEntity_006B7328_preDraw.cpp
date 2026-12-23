#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the translation matrices. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the matrix products, attached effects and field accesses. */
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
struct Part { u8 pad[0x70]; };
struct VehicleEntity_006B7328 {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x20];
    f32 health;
    u8 pad64[0x6F0];
    u8 shake[0x4C];
    u8 blink[0x20];
    s128 direction, target;
    u8 pad7E0[0x90];
    Vec velocity;
    u8 pad880[0x50];
    void *model;
    bool active;
    Matrix first, second;
    void *camera;
    f32 field964;
    s32 state;
    u8 pad96C[0x2C];
    void *spark;
    u8 pad99C[0x14];
    s128 marker;
    Name effectName;
    Handle effect;
    u8 pad9E4[0x7C];
    u8 pad9F0[0x0];
    Part parts[7];
};

extern "C" {
extern const char D_0071F2E0[], D_0071F2F0[], D_0071F2F8[];
void func_003A02D8(void *, Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00275F78(void *, const Matrix *);
void func_00276234(void *, s128 *);
void func_00278014(void *);
void *func_00276130(void *);
Name Octaword_fromText(const char *);
s32 func_002564AC(void *, const Name &, Matrix *);
void func_0039B638(void *);
void func_0039B784(Part *, void *);
s32 func_003A62AC(void *);
s32 func_003A62B8(void *, s128 *, f32 *);
void func_00276274(void *, s128, f32);
void func_002762A0(void *);
u8 func_003A6A90(void *);
s32 func_003A6A38(void *, s128 *, f32 *);
void *func_0015BDE0();
void *func_0015BA58(void *, s32);
void func_0015BE88(void *, s32, s32);
void func_0015BE30(void *, const char *, ...);
f32 func_004748AC(Vec, Vec);
s32 func_003A6B24(VehicleEntity_006B7328 *);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
Handle func_0016563C(const Name &, const Matrix *);
void func_00165410(Handle *, f32);
void func_0016525C(Handle *, s32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix Translate(s128 offset)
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

/* matching device: clear the vertical component with a packed word interleave. */
static inline Vec flat(Vec v)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(func_004748AC(v, v)); }

extern "C" void VehicleEntity_006B7328_preDraw(VehicleEntity_006B7328 *self)
{
    Matrix world;
    func_003A02D8(&self->direction, &world);
    world = world * Translate(m2c_ee_vec4_bits(0.0f, -20.0f, 0.0f, 0.0f));
    func_00275F78(self->model, &world);
    func_00276234(self->model, &world.w);
    func_00278014(self->model);
    func_002564AC(func_00276130(self->model), Octaword_fromText(D_0071F2E0), &self->second);
    self->marker = self->second.w;

    if (self->active) {
        func_0039B638(self->spark);
        void *skeleton = func_00276130(self->model);
        for (s32 i = 0; i < 7; ++i)
            func_0039B784(&self->parts[i], skeleton);
    }

    if (func_003A62AC(self->shake)) {
        s128 offset;
        f32 amount;
        if (func_003A62B8(self->shake, &offset, &amount))
            func_00276274(self->model, offset, amount);
    } else {
        func_002762A0(self->model);
    }
    if (func_003A6A90(self->blink)) {
        s128 colour;
        f32 amount;
        if (func_003A6A38(self->blink, &colour, &amount))
            func_00276274(self->model, colour, amount);
    }

    if (self->active) {
        void *text = func_0015BA58(func_0015BDE0(), 2);
        func_0015BE88(text, 400, 324);
        func_0015BE30(text, D_0071F2F0, (s32)(length(flat(self->velocity)) * 0.35999995f));
        func_0015BE88(text, 400, 300);
        func_0015BE30(text, D_0071F2F8, self->health);
    }

    self->position = self->target;
    if (self->state == 1 && func_003A6B24(self)) {
        Matrix node;
        func_002564AC(func_00276130(self->model), Octaword_fromText(D_0071F2E0), &node);
        node = node * Translate(m2c_ee_vec4_bits(0.0f, 12.0f, -1.0f, 0.0f));
        Handle *effect = &self->effect;
        if (func_001651E4(effect)) {
            func_0015DF6C(func_001652A8(effect), &node);
        } else {
            *effect = func_0016563C(self->effectName, &node);
            func_00165410(effect, 1.5f);
        }
    } else {
        Handle *effect = &self->effect;
        if (func_001651E4(effect))
            func_0016525C(effect, 3);
    }
    self->position = self->target;
}
