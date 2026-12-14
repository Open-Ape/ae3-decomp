#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "0"((v4si)v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

register v4sf vz asm("vf0");

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return normalized((v4sf)SetW((v4si)v, 0.0f));
}

struct Q4 { u128 q[4]; };
extern "C" void func_0044D264(Q4 *, u128, u128, u128, u128);

extern "C" Q4 *func_0010647C(Q4 *out, v4sf direction)
{
    v4sf up = F(SetY(0, 1.0f));
    u128 x = Q(Cross(up, direction));
    u128 y = Q(Cross(direction, F(x)));
    v4sf z = Cross(F(x), F(y));
    func_0044D264(out, x, y, Q(z), MakeVec4(0, 0, 0, 1));
    return out;
}
