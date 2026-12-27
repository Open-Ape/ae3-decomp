/* Fills the ten matrices of the object with a translation to its position at the stored height. */
/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the EE schedule and register allocation. */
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

extern "C" void Matrix_construct(Matrix *);

static inline Matrix Translate(u128 t)
{
    Matrix m;
    Matrix_construct(&m);
    /* the two masked moves below define all four lanes */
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

extern "C" void PlayerBody_resetJoints(u8 *self)
{
    v4si pos = *(v4si *)(self + 0x20);
    s32 y = *(s32 *)(self + 0x5C);
    v4si lo;
    /* matching device: replace the second component with the height. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(pos));
    v2di hi = __builtin_mips5900_pcpyud((v2di)pos, (v2di)pos);
    u128 t = (u128)__builtin_mips5900_pcpyld(hi, (v2di)lo);
    Matrix value = Translate(t);
    /* read before the loop registers are set up: the move to the general register precedes the last copy store */
    u128 ww = (u128)value.w;
    u8 *p = self;
    /* matching device: keep the loop counter in t2. */
    register int i asm("t2") = 10;
    /* matching device: keep the X row available in t3. */
    register u128 x asm("t3") = (u128)value.x;
    /* matching device: keep the Z row available in t4. */
    register u128 z asm("t4") = (u128)value.z;
    /* matching device: hold both rows until the copy loop starts. */
    asm("" : "+r"(x), "+r"(z));
    do {
        *(u128 *)(p + 0x490) = (u128)x;
        *(u128 *)(p + 0x4A0) = (u128)value.y;
        *(u128 *)(p + 0x4B0) = (u128)z;
        *(u128 *)(p + 0x4C0) = ww;
        p += 64;
    } while (--i >= 0);
}
