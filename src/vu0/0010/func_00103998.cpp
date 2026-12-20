/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    /* matching device: copy the packed axes and the VU translation row separately. */
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
void func_00441F40(void *);
v4sf *func_00441F70(void *, const void *, const void *);
Matrix func_0010647C(v4sf);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    /* matching device: reserve the destination. XYZ and W are both written before use. */
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (v2di)r0;
    m.y = r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = vz;
    }
};

static inline ScaleMatrix Scale(u128 value)
{
    ScaleMatrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)value;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* Three consecutive vectors supply the translation, direction and scale. */
struct Transform {
    u8 pad[0xF0];
    u128 pos, direction, scale;
};

extern "C" Matrix func_00103998(const Transform *self)
{
    return Translate(self->pos) * func_0010647C((v4sf)self->direction) * Scale(self->scale);
}
