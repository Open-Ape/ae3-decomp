#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

/* matching device: pextlw asm for the lane insert, as retail does */
static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

static inline v4sf Normalize(v4sf v)
{
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

typedef struct {
#ifdef VERSION_SCPS_15096
    u8 pad0[0x100];
#else
    u8 pad0[0x110];
#endif
    v4si f110;
#ifdef VERSION_SCPS_15096
    u8 pad120[0x1AC4];
#else
    u8 pad120[0x1AE4];
#endif
    f32 f1C04;
    u8 pad1C08[0x8];
    v4sf f1C10;
    u128 f1C20;
    u8 pad1C30[0x40];
    f32 f1C70;
    u8 pad1C74[0x100];
    f32 f1D74;
    f32 f1D78;
} S;

void func_00444A24(S *p)
{
    v4sf v = (v4sf)SetY(p->f110, 0.0f);
    f32 scale = p->f1D74 * 10.0f;
    f32 b = p->f1D78;
    v4sf n = Normalize(v);
    p->f1C70 = scale;
    p->f1C04 = b;
    p->f1C20 = 0;
    p->f1C10 = n;
}
