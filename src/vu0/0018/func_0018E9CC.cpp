#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 holds the homogeneous unit vector. */
register Vec unit asm("vf0");

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};
struct Matrix {
    Vec x, y, z, pos;
};
struct Handle { s16 index, id; };

/* Layout inferred from the four attached effects, the timer and the two sound names. */
struct Model {
    u8 pad0[0x40];
    u128 pos;
};
struct Info { const char *names[2]; };
struct Self {
    u8 pad0[0x20];
    Model *model;
    s32 joint;
    u8 pad28[0x7A8 - 0x28];
    s32 phase;
    u8 pad7AC[4];
    f32 time;
    u8 pad7B4[0xCE8 - 0x7B4];
    u8 clip[0xD60 - 0xCE8];
    Handle body, tip, left, right;
    u8 padD70[0x28];
    Info *info;
};

extern "C" {
extern const Name D_006D10C0, D_006D10E0;
extern u8 D_006D1538[];
extern f32 D_00635488;
Matrix func_00277E6C(Model *, const Name &) throw();
/* matching device: the result, the same matrix pointer, is not used here. */
void func_0027639C(Matrix *, Model *, s32);
const Matrix *func_00275FF8(Model *);
/* matching device: the second argument is a matrix pointer; the definition types it as an integer. */
s32 func_0018BFA4(Handle *, const Matrix *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Name Octaword_fromText(const char *) throw();
void func_0018C3B8(const Name &, u128, f32);
void func_0017CFE8(void *, void *);
}

static inline Vec MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in integer registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline void Translate(Matrix &out, Vec pos)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    /* matching device: the XYZ and W moves write every lane before the first use. */
    w = __builtin_mips5900_vmove(7, pos, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.pos = w;
    m.x = (Vec)r0;
    m.y = (Vec)r1;
    m.z = (Vec)r2;
    out.x = (Vec)r0;
    out.y = (Vec)r1;
    out.z = (Vec)r2;
    out.pos = w;
}

extern "C" s32 func_0018E9CC(Self *self)
{
    Matrix grip, joint, shift;
    if (self->phase != 2) {
        func_0018BFA4(&self->left, &(const Matrix &)func_00277E6C(self->model, Name(D_006D10C0)));
        func_0018BFA4(&self->right, &(const Matrix &)func_00277E6C(self->model, Name(D_006D10E0)));
        return 0;
    }
    f32 first = 1.0f;
    func_0027639C(&joint, self->model, self->joint);
    Translate(shift, MakeVec(0.0f, 6.2f, -0.7f, first));
    func_00441F40(&grip);
    func_00441F70(&grip, &joint, &shift);
    func_0018BFA4(&self->tip, &grip);
    func_0018BFA4(&self->body, func_00275FF8(self->model));
    bool early = self->time < first;
    bool late = self->time < 2.0f;
    self->time += D_00635488;
    if (early && self->time >= first) {
        u128 pos = self->model->pos;
        func_0018C3B8(Octaword_fromText(self->info->names[0]), pos, first);
    }
    if (late && self->time >= 2.0f) {
        u128 pos = self->model->pos;
        func_0018C3B8(Octaword_fromText(self->info->names[1]), pos, 1.0f);
    }
    f32 end = 3.0f;
    if (self->time > end) {
        func_0017CFE8(self->clip, D_006D1538);
        self->time = end;
    }
    return 0;
}
