#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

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

extern char D_006A3450[];
struct Base {
    void *table;
    Base() : table(D_006A3450) {}
};
struct B_00105288 : Base {
    v4si x, y, z, w;
    u8 a, b, c;
    B_00105288();
};

B_00105288::B_00105288()
{
    func_00441F40(&x);
    c = false;
    a = false;
    Matrix result = Identity();
    x = result.x;
    y = result.y;
    z = result.z;
    w = result.w;
    b = false;
    c = false;
}
