/* Cull a model against the view, pick its level of detail by distance and queue the draw. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Vec4;

/* A lane reference: the source writes v[i] and reads it as a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    Vec v;
    Vec4() {}
    Vec4(Vec a) : v(a) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->v));
    f32 f;
    /* matching device: transfer the selected low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m[0]; y = m[1]; z = m[2]; w = m[3]; }
    const Vec4 &operator[](s32 i) const { return (&x)[i]; }
};

/* Transform by all four rows, or take w as 1 for a point. */
static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m[0].v, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m[1].v, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m[2].v, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m[3].v, v, 8, a);
}

static inline Vec transformPoint(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m[0].v, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m[1].v, v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m[2].v, v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m[3].v, unit, 8, a);
}

static inline f32 length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(low(d));
}

struct Skeleton { u8 pad[0xC]; s32 joints; };
struct Lod { s32 id; void *mesh; u8 pad8[0x28]; f32 near, far; u8 pad38[0x48]; };
struct Overrides;
struct Shadow;
struct Context;
struct Camera { u8 pad[0xE0]; Matrix view; };
/* One animation time per layer; the mask says which layers are given. */
struct DrawParams {
    s32 mask;
    f32 time[5];
};
struct Model {
    u8 pad0[0x28];
    s32 hidden;
    u8 pad2C[4];
    u8 active, pad31, cull, pad33;
    u8 pad34[8];
    Lod *lods;
    s32 lodCount;
    u8 pad44[0xC];
    Matrix world;
    u8 pad90[0x30];
    Vec bounds;
    u8 padD0[0x20];
    f32 time, rate;
    s32 mode;
    Skeleton *skeleton;
    u8 pad100[0xC];
    void *shadow;
    Overrides *overrides;
};

extern "C" {
extern f32 D_00635488;
extern void *D_0064942C;
extern bool D_006496F0;
f32 func_0023C9CC(Skeleton *);
s32 func_0023CAA4(Skeleton *, s32);
f32 func_0023CAE8(Skeleton *, s32);
void *func_0023CEF8(Skeleton *, s32);
s32 func_00269800(void *, Context *, bool);
void *func_0026A854(Model *);
s32 func_0026AC6C(void *);
void func_0026AE00(void *, void *, s32);
void func_0026AE18(void *, void *);
void func_0026AE9C(void *, Skeleton *, Context *);
s32 func_0026B474(Model *);
Matrix func_0026B5B4(Model *, bool);
void func_0035A1CC(Matrix *, Vec4 *, const Matrix *);
u32 func_003B3C60(void *);
s32 func_003B45E8(Context *, void *, void *, Matrix *, DrawParams *);
Camera *func_003B7738(Context *);
s32 func_003BAAC0(Camera *, Vec *, f32 *, f32);
bool func_0026831C(Model *self, Context *ctx, bool full, f32 scale);
}

bool func_0026831C(Model *self, Context *ctx, bool full, f32 scale)
{
    func_0023C9CC(self->skeleton);
    if (func_0023CAA4(self->skeleton, 0) >= 0)
        func_0023CAE8(self->skeleton, 0);
    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->time += D_00635488 * self->rate;
        break;
    }
#ifdef VERSION_SCPS_15096
    if (!self->active)
#else
    if (!self->active || D_006496F0)
#endif
        return false;

    s32 lod = 0;
    if (!self->hidden) {
        lod = -1;
        Vec center = transformPoint(self->world, self->bounds);
        Camera *camera = func_003B7738(ctx);
        if (self->cull || self->skeleton->joints <= 0) {
            f32 largest = 0.0f;
            Matrix rotation;
            Vec4 size;
            Vec4 *scales = &size;
            func_0035A1CC(&rotation, scales, &self->world);
            if (largest < (*scales)[0])
                largest = (*scales)[0];
            if (largest < (*scales)[1])
                largest = (*scales)[1];
            if (largest < (*scales)[2])
                largest = (*scales)[2];
            Vec4 bounds;
            bounds.v = self->bounds;
            f32 radius = bounds[3] * largest;
            if (!func_003BAAC0(func_003B7738(ctx), &center, 0, radius))
                return true;
        }
        Matrix view(camera->view);
        f32 distance = length(transform(view, center)) / scale;
        for (s32 i = 0; i < self->lodCount; i++) {
            Lod *entry = &self->lods[i];
            if (entry->near <= distance && distance <= entry->far) {
                lod = i;
                break;
            }
        }
        if (lod < 0)
            return true;
        void *mesh = 0;
        if (self->overrides) {
            if (func_0026AC6C(func_0026A854(self))) {
                Lod *entry = self->lods + lod;
                mesh = entry->mesh;
                func_0026AE00(func_0026A854(self), mesh, lod);
            }
            if (func_0026B474(self))
                func_0026AE9C(func_0026A854(self), self->skeleton, ctx);
        }
        if (func_003B3C60(D_0064942C) <= 0x3FFFF)
            return true;
        DrawParams params;
        params.mask = 0x1F;
        f32 time = self->time;
        params.time[0] = time;
        params.time[2] = time;
        params.time[1] = time;
        params.time[4] = time;
        params.time[3] = time;
        Matrix world = func_0026B5B4(self, full);
        Lod *entry = self->lods + lod;
        void *drawn = entry->mesh;
        func_003B45E8(ctx, drawn, func_0023CEF8(self->skeleton, lod), &world, &params);
        if (mesh)
            func_0026AE18(func_0026A854(self), mesh);
    }
    if (lod == 0 && self->shadow)
        func_00269800(self->shadow, ctx, full);
    return true;
}
