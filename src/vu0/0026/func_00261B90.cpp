/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU zero and one lanes from vf0. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
};

extern "C" void func_00441F40(Matrix *);

static inline void Translate(u128 t, Matrix &m, Matrix &out)
{
    func_00441F40(&m);
    v4sf w;
    /* matching device: reserve a VU destination overwritten by the two masked moves. */
    __asm__ volatile("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

/* Model and effect fields inferred from the translation and handle calls. */
struct Name { u128 lo, hi; Name() {} Name(const char *); };
struct Handle { u16 id, serial; };
struct Self {
    u8 pad[0x40];
    void *model;
    u8 gap[0x62];
    u8 active;
    Handle effect;
};

extern "C" {
extern const char D_006EC3A8[], D_006EC3B8[];
void *func_00268AA4(void *);
s32 func_002564AC(void *, const Name &, Matrix *);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
Handle *func_0016563C(Handle *, const Name &, const Matrix *);
void func_0016525C(Handle *, s32);
}

extern "C" void func_00261B90(Self *self)
{
    Matrix node;
    func_00441F40(&node);
    if (self->active) {
        void *model = func_00268AA4(self->model);
        if (func_002564AC(model, Name(D_006EC3A8), &node)) {
            Handle *handle = &self->effect;
            Matrix effect, scratch;
            Translate((u128)node.w, scratch, effect);
            if (func_001651E4(handle)) {
                func_0015DF6C(func_001652A8(handle), &effect);
            } else {
                Handle h;
                Name copy;
                Name name(D_006EC3B8);
                copy = name;
                func_0016563C(&h, copy, &effect);
                self->effect = h;
            }
        }
    } else if (func_001651E4(&self->effect)) {
        func_0016525C(&self->effect, 3);
    }
}
