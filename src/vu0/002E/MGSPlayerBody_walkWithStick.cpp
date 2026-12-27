#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x220];
    v4sf facing;
    v4sf motion;
    u8 pad240[0x10];
    v4sf turn;
    u8 pad260[0x420];
    v4sf worldInput;
    u8 pad690[0x10];
    v4sf rightWorldInput;
    u8 pad6B0[0x24];
    f32 speed;
    f32 rightSpeed;
    u8 pad6DC[0x74];
#ifndef VERSION_SCPS_15096
    f32 scale; /* not in the Japanese version */
#endif
};

extern "C" {
f32 fastCos(f32);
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

/* Moves the standing player forwards by the left stick, running or walking, and turns him towards it by at most 18
 * degrees a frame. */
extern "C" void MGSPlayerBody_walkWithStick(Self *self)
{
    f32 s = self->speed;
#ifdef VERSION_SCPS_15096
    if (s > 0.8f)
        self->motion = __builtin_mips5900_vadd(15, self->motion,
            __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, self->facing, s, self->facing), 0.6666666f, self->facing), self->motion);
    else if (s > 0)
        self->motion = __builtin_mips5900_vadd(15, self->motion,
            __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, self->facing, s, self->facing), 0.25f, self->facing), self->motion);
#else
    if (s > 0.8f)
        self->motion = __builtin_mips5900_vadd(15, self->motion,
            __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, self->facing, s, self->facing), 0.6666666f, self->facing), self->scale, self->facing), self->motion);
    else if (s > 0)
        self->motion = __builtin_mips5900_vadd(15, self->motion,
            __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, __builtin_mips5900_vmulf(15, self->facing, s, self->facing), 0.25f, self->facing), self->scale, self->facing), self->motion);
#endif
    f32 zero = 0;
    v4sf in = self->worldInput;
    if (Dot(in, in) > zero) {
        f32 d = Dot(self->facing, in);
        bool turn = Less(d, fastCos(s * 0.31415924f));
        /* matching device: up starts undefined in vf2 (its x/z/w lanes are written below) */
        register v4sf up asm("vf2");
        __asm__("" : "=j"(up));
        if (turn) {
            v4sf c = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(self->facing, self->worldInput), self->worldInput, self->facing);
            up = __builtin_mips5900_vsub(13, vz, vz, up);
            up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
#ifdef VERSION_SCPS_15096
            if (Dot(c, up) < zero)
                self->turn = __builtin_mips5900_vadd(15, self->turn, (v4sf)MakeVec4(zero, self->speed * -0.31415924f, zero, zero), self->turn);
            else
                self->turn = __builtin_mips5900_vadd(15, self->turn, (v4sf)MakeVec4(zero, self->speed * 0.31415924f, zero, zero), self->turn);
#else
            if (Dot(c, up) < zero)
                self->turn = __builtin_mips5900_vadd(15, self->turn, (v4sf)MakeVec4(zero, self->speed * self->scale * -0.31415924f, zero, zero), self->turn);
            else
                self->turn = __builtin_mips5900_vadd(15, self->turn, (v4sf)MakeVec4(zero, self->speed * self->scale * 0.31415924f, zero, zero), self->turn);
#endif
        } else {
            v4sf a = __builtin_mips5900_vmulf(15, self->facing, 0.5f, a);
            v4sf b = __builtin_mips5900_vmulf(15, self->worldInput, 0.5f, b);
            v4sf v = __builtin_mips5900_vadd(15, a, b, v);
            self->facing = (v4sf)SetW((v4si)v, zero);
            /* matching device: the unit vector stays in vf2 */
            register v4sf r asm("vf2") = Normalized(self->facing);
            __asm__("" : "+j"(r));
            self->facing = r;
        }
    }
}
