#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" void func_00441F40(Matrix *);
extern "C" s32 func_00267F8C(void *, Matrix);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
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
    return Matrix(m);
}

extern "C" void boss_FlyingTatol_doUpdate(u8 *self)
{
    /* matching device: keep zero out of the result register. */
    register s32 zero asm("t6") = 0;
    v4si xy, zw;
    /* matching device: pack the translation vector in two pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(1.0f), "r"(zero));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(48.0f));
    func_00267F8C(*(void **)(self + 0x12C), Translate((u128)__builtin_mips5900_ppacw(zw, xy)));
}
