#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pextlw asm helper to replace the y word of a vector */
static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"((v4si)v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

struct Matrix_00182624 {
    v4sf r[4];
};

extern "C" void func_00441F40(Matrix_00182624 *);
extern "C" void func_00185B5C(void *, Matrix_00182624 *);

extern "C" u128 func_00182624(u8 *self)
{
    Matrix_00182624 m;
    func_00441F40(&m);
    func_00185B5C(self + 0x10, &m);
    v4sf fwd;
    fwd = __builtin_mips5900_vsub(11, vz, vz, fwd);
    fwd = __builtin_mips5900_vaddbc(4, vz, vz, 8, fwd);
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, m.r[0], fwd, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], fwd, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], fwd, 4, t);
    return Q(normalized(F(SetY(Q(t), 0.0f))));
}
