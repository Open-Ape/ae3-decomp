/* matching device: -mvu0-use-vf1-vf31 enables the translation column moves. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit basis. */
register v4sf vz asm("vf0");

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" void Matrix_construct(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    Matrix_construct(&m);
    /* matching device: stage the translation in vf2 and reserve a separate destination.
       The two masked moves define all four lanes before the column is used. */
    register v4sf source asm("vf2") = (v4sf)t;
    v4sf w;
    __asm__("" : "=&j"(w) : "r"(t));
    w = __builtin_mips5900_vmove(7, source, w);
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

extern "C" f32 fastSin(f32);
extern "C" f32 Timer_get(f32 *);
/* Extra movement of an escalator platform: shakes it up and down by 3 units in a fast sine wave. */
extern "C" Matrix EscalatorPlugin_getMatrix(u8 *self)
{
    f32 time = Timer_get((f32 *)(self + 0xC));
    f32 zero = 0.0f;
    v4si zw, xy;
    /* matching device: preserve the zero pair across the call to fastSin. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zero));
    f32 y = fastSin(time * 32.0f) * 3.0f;
    /* matching device: pack the vertical offset from the low scalar words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(zero));
    return Translate((u128)__builtin_mips5900_ppacw(zw, xy));
}
