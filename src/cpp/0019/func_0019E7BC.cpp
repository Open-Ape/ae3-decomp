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

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct Obj_0019E7BC {
    u8 pad0[0x20];
    void *unk20;
    u8 pad24[0xC];
    Matrix_00277E6C m;
};

extern "C" const v4si D_006D2AB0;
extern "C" const v4si D_006D2AC0;
struct Name;
extern "C" Name D_00733630;
extern "C" Matrix_00277E6C func_00277E6C(void *, const Name &);

extern "C" bool func_0019E7BC(Obj_0019E7BC *self, void *a1, v4si key, Matrix_00277E6C *out)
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
