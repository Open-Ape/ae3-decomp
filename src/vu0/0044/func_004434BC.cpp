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

/* matching device: always_inline */
static inline __attribute__((always_inline)) Matrix Identity()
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

extern char D_006A3360[];
struct Base {
    void *table;
    Base() : table(D_006A3360) {}
};

/* the game's Splat(x) vector helper: an asm ppacw pair and a builtin ppacw */
static inline v4si Splat(s32 x)
{
    v4si pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return __builtin_mips5900_ppacw(pair, pair);
}

struct Object : Base {
    s32 value;
    v4si a, b;
    Matrix m;
    s32 last;
    Object()
    {
        value = 0;
        s32 v = *(volatile s32 *)&value; /* matching device: volatile reload */
        a = Splat(v);
        b = Splat(v);
        Matrix result = Identity();
        m.x = result.x;
        m.y = result.y;
        m.z = result.z;
        m.w = result.w;
        last = v;
    }
};

/* placement form without throw(): no null test on the result */
inline void *operator new(unsigned int, void *p) { return p; }

extern "C" void func_004434BC(void *p)
{
    new (p) Object;
}




