/* matching device: -mvu0-use-vf1-vf31 enables the VU moves. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: the VU constant register has xyz zero and w one. */
register v4sf vz asm("vf0");

struct Rows {
    s128 x, y, z, w;
};

/* matching device: results have their own plain type, so they never reuse the stack slot of a scratch matrix. */
struct Matrix {
    s128 r[4];
};
struct Node {
    u8 pad[0x190];
    void *rotationSource, *positionSource;
};

extern "C" {
s128 FloatFlorePlugin_getSinkOffset(Node *);
Matrix FloatFlorePlugin_getTilt(Node *) throw();
void Matrix_construct(void *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix Translate(s128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.y = (s128)r1;
    m.w = (s128)w;
    m.x = (s128)r0;
    m.z = (s128)r2;
    return *(Matrix *)&m;
}

static inline Matrix Identity()
{
    Rows m;
    Matrix_construct(&m);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    s128 y = (s128)__builtin_mips5900_pcpyud(last, zero);
    s128 x = (s128)__builtin_mips5900_prot3w((v4si)y);
    s128 z = (s128)__builtin_mips5900_prot3w((v4si)x);
    s128 w = (s128)last;
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
    return *(Matrix *)&m;
}

static inline void Mul(Matrix *out, const Matrix &a, const Matrix &b)
{
    Matrix_construct(out);
    Matrix_multiply(out, &a, &b);
}

/* Extra movement of a floating platform: how deep it lies and how far it is tilted. */
extern "C" Matrix *FloatFlorePlugin_getMatrix(Matrix *out, Node *self)
{
    Matrix position = self->positionSource ? Translate(FloatFlorePlugin_getSinkOffset(self)) : Identity();
    Matrix rotation = self->rotationSource ? FloatFlorePlugin_getTilt(self) : Identity();
    Mul(out, position, rotation);
    return out;
}
