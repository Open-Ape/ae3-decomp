#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Self {
    u8 pad0[0x220];
    v4sf v220;
    u8 pad230[0x20];
    v4sf v250;
    u8 pad260[0x440];
    v4sf input;
    u8 pad6B0[0x28];
    f32 speed;
#ifndef VERSION_SCPS_15096
    u8 pad6DC[0x74];
    f32 scale;
#endif
};

extern "C" {
f32 func_0036DBF4(f32);
}

static inline bool Less(f32 a, f32 b)
{
    return a < b;
}

static inline f32 GetX(v4sf v)
{
    f32 x;
    /* matching device: extract the low word */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

static inline v4sf UnitY()
{
    v4sf v;
    /* matching device: v starts undefined (its x/z/w lanes are written below) */
    __asm__("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: interleave the replacement W lane */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

extern "C" void func_002E50B8(Self *self)
{
    f32 zero = 0;
    v4sf in = self->input;
    if (Dot(in, in) > zero) {
        f32 d = Dot(self->v220, in);
        bool turn = Less(d, func_0036DBF4(self->speed * 0.7853982f));
        v4sf up = UnitY();
        if (turn) {
            v4sf c = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(self->v220, self->input), self->input, self->v220);
#ifdef VERSION_SCPS_15096
            if (Dot(c, up) < zero)
                self->v250 = __builtin_mips5900_vadd(15, self->v250, (v4sf)MakeVec4(zero, self->speed * -0.31415924f, zero, zero), self->v250);
            else
                self->v250 = __builtin_mips5900_vadd(15, self->v250, (v4sf)MakeVec4(zero, self->speed * 0.31415924f, zero, zero), self->v250);
#else
            if (Dot(c, up) < zero)
                self->v250 = __builtin_mips5900_vadd(15, self->v250, (v4sf)MakeVec4(zero, self->speed * self->scale * -0.31415924f, zero, zero), self->v250);
            else
                self->v250 = __builtin_mips5900_vadd(15, self->v250, (v4sf)MakeVec4(zero, self->speed * self->scale * 0.31415924f, zero, zero), self->v250);
#endif
        } else {
            v4sf a = __builtin_mips5900_vmulf(15, self->input, 0.2f, a);
            v4sf b = __builtin_mips5900_vmulf(15, self->v220, 0.79999995f, b);
            v4sf v = __builtin_mips5900_vadd(15, b, a, v);
            self->v220 = (v4sf)SetW((v4si)v, zero);
            /* matching device: the unit vector stays in vf2 */
            register v4sf r asm("vf2") = Normalized(self->v220);
            __asm__("" : "+j"(r));
            self->v220 = r;
        }
    }
}
