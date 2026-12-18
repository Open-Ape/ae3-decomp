/* matching device: enable VU0 for the homogeneous translation column. */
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
};

extern "C" void func_00441F40(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    /* matching device: reserve a fresh VU destination. Both masked moves together
       set all four lanes before the first use of the column. */
    v4sf w;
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
    return Matrix(m);
}

struct Name { u128 a, b; };
/* The local name follows the 0x90-byte output area. */
struct Result { u128 pos; u8 rest[0x80]; };
extern "C" void func_00379B9C(Result *, const Name &, int);
extern "C" void func_00234FEC(int, void *, Matrix);
extern "C" void func_005DC91C(u8 *self)
{
    self[0x60] = self[0x70];
    if (self[0x110] && !self[0x1F0]) {
        struct { Result result; Name name; } data;
        data.name = *(Name *)(self + 0x140);
        func_00379B9C(&data.result, data.name, 1);
        func_00234FEC(2, self + 0x120, Translate(data.result.pos));
    }
}
