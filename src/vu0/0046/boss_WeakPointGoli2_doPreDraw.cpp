/* matching device: -mvu0-use-vf1-vf31 permits the VU constant register. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU constant row. */
register v4sf vz asm("vf0");

/* matching device: pack the two scalar pairs separately before combining them. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the lower words of the first pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the upper pair separately. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Rows;
extern "C" void func_00441F40(Rows *);
struct Rows {
    u128 x, y, z, w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Unit matrix built from the VU constant row. The local and the returned copy are both written, as in VehicleEntity_tank_virtual_30. */
static inline Rows Unit()
{
    Rows m;
    func_00441F40(&m);
    v2di z = (v2di)(__int128_t)0;
    u128 axis = (u128)vz;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    /* The axis variable is reused for the Z row (same register in retail). */
    axis = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = (u128)r3;
    m.y = r1;
    m.x = r0;
    m.z = axis;
    return Rows(m);
}

struct boss_WeakPointGoli2;
struct ObjVt {
    u8 pad0[0x2C];
    Rows (*GetMatrix)(boss_WeakPointGoli2 *);
};
struct boss_WeakPointGoli2 {
    ObjVt *vt;
};

extern "C" void func_0028572C(s32, u128, const Rows *, v4si, boss_WeakPointGoli2 *, s32);

extern "C" void boss_WeakPointGoli2_doPreDraw(boss_WeakPointGoli2 *p)
{
    v4si scale = MakeVec4(30.0f, 30.0f, 30.0f, 0.0f);
    Rows unit = Unit();
    func_0028572C(4, p->vt->GetMatrix(p).w, &unit, scale, p, 0);
}
