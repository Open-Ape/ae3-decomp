#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppach/nor/sltiu asm tail of the 128-bit compare (pceqw result to bool), as retail */
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Mtx_0019E7BC {
    v4si r[4];
};
struct Obj_0019E7BC {
    u8 pad0[0x20];
    void *unk20;
    u8 pad24[0xC];
    Mtx_0019E7BC m;
};

extern "C" const v4si D_006D2AB0;
extern "C" const v4si D_006D2AC0;
extern "C" u8 D_00733630[];
extern "C" Mtx_0019E7BC func_00277E6C(void *, void *);

extern "C" bool func_0019E7BC(Obj_0019E7BC *self, void *a1, v4si key, Mtx_0019E7BC *out)
{
    if (Eq128(key, D_006D2AB0)) {
        *out = self->m;
        return true;
    }
    if (Eq128(key, D_006D2AC0)) {
        *out = func_00277E6C(self->unk20, D_00733630);
        return true;
    }
    return false;
}
