#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack lane pairs with ppacw. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: bind the VU constant vector. */
register v4sf vz asm("vf0");

typedef struct { v4sf r[4]; } M;
struct O;
typedef struct { void *f0; void *f4; void *f8; s32 (*fC)(struct O *, v4si, M *); } VT;
typedef struct O { VT *vt; } O;
extern v4si D_006B9900;
void func_00441F40(M *);
int func_00221644(void);

v4sf func_00106328(void) {
    M m;
    O *o;
    v4sf p, t, d, o2;
    f32 inv;
    func_00441F40(&m);
    o = (O *)func_00221644();
    {
        VT *vt = o->vt;
        s32 (*fn)(O *, v4si, M *) = vt->fC;
        fn(o, D_006B9900, &m);
    }
    p = (v4sf)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    o2 = __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, o2);
    d = __builtin_mips5900_vmul(15, o2, o2, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, o2, inv, o2);
}
