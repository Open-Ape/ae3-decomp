#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 moves. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

/* matching device: use integer stores for X and Z to preserve the order of the two matrix copies. */
struct Rows {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf xyz = (v4sf)t;
    v4sf w;
    /* matching device: reserve a VU destination. The two moves overwrite all four lanes. */
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (u128)r0;
    m.y = (v4si)r1;
    m.z = (u128)r2;
    return Rows(m);
}

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
s128 func_00108830(void);
void func_00285E60(Rows *, f32, f32);
}

/* matching device: -fno-exceptions allows the s0 save in the first call delay slot. */
extern "C" void boss_StartDemo_doPreDraw(void)
{
    v4sf v = (v4sf)func_00108830();
#ifdef VERSION_SCPS_15096
    v = __builtin_mips5900_vadd(15, v, MakeVec4(0.0f, 0.5f, 0.0f, 0.0f), v);
#else
    v = __builtin_mips5900_vadd(15, v, MakeVec4(0.0f, 0.8f, 0.0f, 0.0f), v);
#endif
    Rows t = Translate((u128)v);
    func_00285E60(&t, 8.0f, 1.0f);
}
