#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: -mvu0-use-vf1-vf31 supports the matrix operations. */
typedef float Vec __attribute__((vector_size(16)));
struct Matrix {
    Vec4 x, y, z, w;
    Matrix();
    Matrix &operator=(const Matrix &m) {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
        return *this;
    }
};
struct Model { u8 pad[0x80]; Matrix world; };
extern "C" {
s32 func_0023C168(Model *, void *);
Matrix *func_0023CE90(Model *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

/* matching device: keep the matrix constructor and product in the caller. */
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

/* Layout inferred from the matrix and lookup parameters. */
struct Shape { u8 pad[0x30]; u8 key[0x24]; s32 index, flags; Matrix local; };
extern "C" void func_0035A1CC(Matrix *, Vec4 *, Matrix *);
extern "C" void func_002857AC(s32, Vec, f32, Vec, s32, s32);

extern "C" void func_0051F998(Shape *self, Model *model, s32 a, s32 b, s32 mask, u8 skip)
{
    if (self->index < 0)
        self->index = func_0023C168(model, self->key);
    Matrix m, rot;
    if (self->index >= 0 && !skip) {
        Matrix &bone = func_0023CE90(model)[self->index];
        m = model->world * bone * self->local;
    } else {
        m = model->world * self->local;
    }
    Vec4 scale;
    func_0035A1CC(&rot, &scale, &m);
    Vec axis = __builtin_mips5900_vmulf(15, (Vec)m.y.q, 2.0f, (Vec)m.y.q);
    func_002857AC(self->flags & mask,
                  __builtin_mips5900_vsub(15, (Vec)m.w.q, (Vec)m.y.q, (Vec)m.w.q), scale[0], axis, a, b);
}
