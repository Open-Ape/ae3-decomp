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
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Rows &operator=(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

extern "C" {
void func_00441F40(Rows *);
v4sf *func_00441F70(void *, const void *, const void *);
Matrix *func_00359E74(Rows *, u128);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4sf)w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F40((Rows *)&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix QuatMatrix(u128 q)
{
    Rows m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, q));
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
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
    func_00441F40((Rows *)&m);
    v4sf v = (v4sf)value;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    result.r[3] = vz;
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    func_00441F40((Rows *)&r);
    func_00441F70(&r, &a, &b);
    return r;
}

struct Key { u128 pos, rotation, scale; };

extern "C" void func_00107948(void *, int, Key *);

extern "C" Matrix func_0010771C(void *timer, int index)
{
    Key key;
    func_00107948(timer, index, &key);
    u128 pos = key.pos;
    u128 rotation = key.rotation;
    /* matching device: preserve scale across matrix initialization */
    register u128 scale asm("s1") = key.scale;
    Key local;
    local.pos = pos;
    local.rotation = rotation;
    local.scale = scale;
    return Translate(pos) * QuatMatrix(rotation) * Scale(scale);
}
