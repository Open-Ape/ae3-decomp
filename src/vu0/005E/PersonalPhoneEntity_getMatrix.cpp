#include "game/entity/PersonalPhoneEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0"); /* matching device: use the VU constant register. */

typedef short v8hi __attribute__((vector_size(16)));

static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    s64 r;
    /* matching device: reduce the packed comparison to one bit. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(p));
    return r;
}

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

extern "C" {
extern v4si D_0071A480;
void func_00441F40(Matrix *);
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;

    /* matching device: pack two pairs of floating-point words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4si VSub(v4si a, v4si b)
{
    v4sf r = (v4sf)a;
    r = __builtin_mips5900_vsub(15, r, (v4sf)b, r);
    __asm__("" : "+j"(r)); /* matching device: keep the result in that register. */
    return (v4si)r;
}

static inline Matrix Translate(v4si t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w; /* xyz and w are overwritten by successive masked moves. */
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

extern "C" s32 PersonalPhoneEntity_getMatrix(PersonalPhoneEntity *self, v4si name, Matrix *out)
{
    if (Eq128(name, D_0071A480)) {
        v4si position = (v4si)self->position;
        *out = Translate(VSub(position, Vec4(0.0f, 0.0f, 0.0f, 0.0f)));
        return 1;
    }
    return 0;
}
