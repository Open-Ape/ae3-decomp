#include "game/entity/DummyMonkeyEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 reserves vf0 for the fixed VU basis vector. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void func_00441F40(Matrix *);

extern "C" {
void func_00278014(void *);
Matrix *func_00275FF8(void *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00234FEC(s32, void *, Matrix *);
}

/* matching device: keep the local matrix and the returned copy in distinct slots. */
static inline Matrix Translate(v4sf t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    /* matching device: reserve the VU destination while keeping the input in a GPR.
       The first move sets XYZ and the second sets W before the first store. */
    asm("" : "=j"(w), "+r"(t));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.y = (v4si)r1;
    m.w = w;
    m.x = r0;
    m.z = r2;
    return Matrix(m);
}

extern "C" void DummyMonkeyEntity_preDraw(DummyMonkeyEntity *self)
{
    Matrix result;
    void *part = &self->model;
    func_00278014(part);
    Matrix *base = func_00275FF8(part);
    /* matching device: share the zero lane between the two translation pairs. */
    register s32 zero asm("t6") = 0;
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(6.0f), "r"(zero));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(zero));
    Matrix offset = Translate((v4sf)__builtin_mips5900_ppacw(zw, xy));
    func_00441F40(&result);
    func_00441F70(&result, base, &offset);
    func_00234FEC(1, &self->name, &result);
}
