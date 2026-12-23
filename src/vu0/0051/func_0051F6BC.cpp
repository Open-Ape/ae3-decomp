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
    Vec4(u128 n) : q(n) {}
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
};
struct Model { u8 pad[0x80]; Matrix world; };
extern "C" {
s32 func_0023C168(Model *, void *);
Matrix *func_0023CE90(Model *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

/* matching device: use the VU constant for the homogeneous coordinate. */
register Vec unit asm("vf0");
static inline Vec transform(const Matrix &m, Vec point)
{
    Vec v = __builtin_mips5900_vmulbc(15, (Vec)m.x.q, point, 1, point);
    v = __builtin_mips5900_vmaddbc(15, v, (Vec)m.y.q, point, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, (Vec)m.z.q, point, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, (Vec)m.w.q, unit, 8, v);
}

/* Layout inferred from the lookup and vector arguments. */
struct Shape { u8 pad[0x30]; u8 key[0x24]; s32 index, flags; Vec4 pos; };
extern "C" s32 func_00285774(s32, Vec, f32, s32, s32);

extern "C" void func_0051F6BC(Shape *self, Model *model, s32 a, s32 b, s32 mask, u8 skip)
{
    if (self->index < 0)
        self->index = func_0023C168(model, self->key);
    Vec position;
    if (self->index >= 0 && !skip) {
        Matrix &bone = func_0023CE90(model)[self->index];
        position = transform(model->world * bone, (Vec)self->pos.q);
    } else {
        /* matching device: use the world rows directly to avoid a separate matrix base. */
        Vec point = (Vec)self->pos.q;
        Vec v = __builtin_mips5900_vmulbc(15, (Vec)model->world.x.q, point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.y.q, point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.z.q, point, 4, v);
        position = __builtin_mips5900_vmaddbc(15, v, (Vec)model->world.w.q, unit, 8, v);
    }
    func_00285774(self->flags & mask, position, self->pos[3], a, b);
}
