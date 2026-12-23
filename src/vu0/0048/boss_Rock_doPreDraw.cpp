#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 moves. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the VU constant row (0, 0, 0, 1). */
register v4sf vz asm("vf0");

/* matching device: pack the two scalar pairs separately before combining them. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Lane {
    u128 *vec;
    s32 axis;
    Lane(u128 *v, s32 i) : vec(v), axis(i) {}
    void operator=(f32 f);
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline void Lane::operator=(f32 f)
{
    u128 &r = *vec;
    r = func_0044BD80(r, axis, f);
}

/* The vector at 0xF0 supplies the position before the Y adjustment. */
struct boss_Rock {
    u8 pad0[0x30];
    u128 f30;
    u8 pad40[0x18];
    s32 f58;
    u8 pad5C[0x94];
    u128 fF0;
};

/* matching device: integer X and Z rows preserve the order of the two copies. */
struct Mtx {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
};
extern "C" void func_00441F40(Mtx *);
extern "C" void func_0028572C(s32, v4sf, Mtx *, v4si, boss_Rock *, s32);
extern "C" void func_00285E60(Mtx *, f32, f32);

extern "C" void boss_Rock_doPreDraw(boss_Rock *p)
{
    Mtx a;
    Mtx b;

    p->f30 = p->fF0;
    if (p->f58 == 1) {
        v4si scale = MakeVec4(10.0f, 10.0f, 10.0f, 0.0f);
        func_00441F40(&b);
        {
            v2di z = (v2di)(__int128_t)0;
            v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
            b.w = (v4sf)r3;
            v2di r1 = __builtin_mips5900_pcpyud(r3, z);
            b.y = (v4si)r1;
            v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
            b.x = (u128)r0;
            v4si r2 = __builtin_mips5900_prot3w(r0);
            b.z = (u128)r2;
        }
        a.x = b.x;
        a.y = b.y;
        a.z = b.z;
        a.w = b.w;
        v4sf off = (v4sf)MakeVec4(0.0f, 10.0f, -10.0f, 0.0f);
        v4sf pos = __builtin_mips5900_vadd(15, (v4sf)p->fF0, off, (v4sf)p->fF0);
        func_0028572C(4, pos, &a, scale, p, 0);
    }

    u128 tmp = p->fF0;
    Lane(&tmp, 1) = 0.0f;
    u128 t = tmp;
    func_00441F40(&a);
    {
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
        a.w = w;
        b.w = a.w;
        a.x = (u128)r0;
        b.x = a.x;
        a.y = (v4si)r1;
        b.y = a.y;
        a.z = (u128)r2;
        b.z = a.z;
    }
    func_00285E60(&b, 15.0f, 1.0f);
}
