// func_004F9134: per-frame draw step of an effect that follows its position. Registers the two contact spheres, places
// the scaled model and refreshes the instance behind the handle. Field names are inferred from their use.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 WithW(u128 v, f32 w)
{
    v4si t;
    /* matching device: set W while preserving the first three lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* matching device: the row types decide how the row stores are scheduled; the model placement uses packed 128-bit
   words and the instance placement uses vectors. */
template <typename Row, typename Last>
struct Rows {
    Row x;
    v4si y;
    Row z;
    Last w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* One drawn copy of the effect. */
struct Instance {
    v4si x, y, z;
    u128 w;
    u128 color;
};

struct Obj {
    u8 pad00[0x30];
    u128 previous;
    u8 pad40[0x30];
    f32 innerRadius;
    f32 outerRadius;
    u8 pad78[0x18];
    u128 position;
    u8 padA0[0x68];
    void *model;
    u8 handle[4];
};

extern "C" {
void func_00441F40(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044C3C8(u128, f32);
Matrix *func_004585E0(Matrix *, u128);
s32 func_00267F8C(void *, Matrix *);
void func_002857AC(s32, u128, f32, u128, Obj *, s32);
s32 func_001651E4(void *);
Instance *func_001652A8(void *);
}

template <typename Row, typename Last>
static inline Rows<Row, Last> Translate(u128 t)
{
    Rows<Row, Last> m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (Last)w;
    m.x = (Row)r0;
    m.y = (v4si)r1;
    m.z = (Row)r2;
    return Rows<Row, Last>(m);
}

template <typename Row, typename Last>
static inline Matrix operator*(const Rows<Row, Last> &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix Scale(u128 factors)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, factors));
}

extern "C" void func_004F9134(Obj *self)
{
    self->previous = self->position;
    func_002857AC(1, self->position, self->innerRadius, Vec(0.0f, 1.0f, 0.0f, 0.0f), self, 0);
    func_002857AC(1, self->position, self->outerRadius, Vec(0.0f, 1.0f, 0.0f, 0.0f), self, 1);
    if (self->model) {
        Matrix world = Translate<u128, u128>(self->position) * Scale(
            func_0044BD3C(self->outerRadius * 0.5f, 1.0f, self->outerRadius * 0.5f, 0.0f));
        func_00267F8C(self->model, &world);
    }
    if (func_001651E4(self->handle)) {
        Instance *instance = func_001652A8(self->handle);
        Rows<v4si, v4sf> place = Translate<v4si, v4sf>(WithW(self->position, 1.0f));
        u128 color = Vec(1.0f, 1.0f, 1.0f, 0.0f);
        instance->x = place.x;
        instance->y = place.y;
        instance->z = place.z;
        instance->w = func_0044C3C8((u128)place.w, 1.0f);
        instance->color = color;
    }
}
