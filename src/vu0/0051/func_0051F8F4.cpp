#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct M44 {
    v2di r0;
    v2di r1;
    v2di r2;
    v4sf r3;
};

/* matching device: use the VU constant register for the identity basis. */
register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

extern "C" void func_0051F8F4(const u8 *self, M44 *out)
{
    /* matching device: preserve the matrix slot before the constructor temporary. */
    M44 scratch;
    M44 local;
    v4si pos = *(const v4si *)(self + 0x60);
    func_00441F40(&local);
    v4sf p;
    p = __builtin_mips5900_vmove(7, (v4sf)pos, p);
    p = __builtin_mips5900_vmove(8, vz, p);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    out->r1 = r1;
    out->r0 = (v2di)r0;
    out->r2 = (v2di)r2;
    out->r3 = p;
}
