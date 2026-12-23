// For key D_006C06D0 copies the matrix of the handle at 0xE0 (func_00105710) to *out; for key D_006C06E0 copies
// that matrix times a (0, 2, 0) translation. Returns 1 when it wrote *out, else 0.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    u128 r[4];
    Matrix();
};

extern "C" {
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_0010F894(void *);
Matrix func_00105710(s32, const char *);
extern v4si D_006C06D0;
extern v4si D_006C06E0;
extern const char D_006C0168[];
}
struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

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
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

inline Matrix::Matrix() { func_00441F40((Rows *)this); }

static inline s32 Equal(v4si a, v4si b)
{
    v4si bits = __builtin_mips5900_pceqw(a, b);
    s32 result;
    /* matching device: the 128-bit compare tail (ppach, nor, sltiu) in asm, as in the 128-bit recipe. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct boss_Specter { u8 pad[0xE0]; void *handle; };

extern "C" s32 boss_Specter_getMatrix(boss_Specter *p, v4si key, Matrix *out)
{
    if (Equal(key, D_006C06D0) && p->handle) {
        *out = func_00105710(func_0010F894(p->handle), D_006C0168);
        return 1;
    }
    if (Equal(key, D_006C06E0) && p->handle) {
        *out = func_00105710(func_0010F894(p->handle), D_006C0168) * Translate(MakeVec4(0.0f, 2.0f, 0.0f, 0.0f));
        return 1;
    }
    return 0;
}
