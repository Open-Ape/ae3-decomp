#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

struct Matrix {
    v4si x, y, z;
    v4si w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

static inline Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4si)r3;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}


struct Object {
    u8 pad[16];
    void *ptr;
    u8 pad14[0x180-0x14];
    Matrix m;
    s32 data[3];
};

extern "C" void func_0010E734(Object *o)
{
    o->data[2] = 0;
    o->ptr = o->data;
    Matrix m = Identity();
    o->m.x = m.x;
    o->m.y = m.y;
    o->m.z = m.z;
    o->m.w = m.w;
}
