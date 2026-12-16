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
struct Obj_001AF3CC {
    u8 pad0[0x24];
    void *unk20;
    u8 pad28[0x8];
    Matrix_00277E6C m;
    u8 pad70[0x702 - 0x70];
    bool on;
};

extern "C" const v4si D_006D4A00;
extern "C" const v4si D_006D4A10;
struct Name;
extern "C" Name D_00734B30;
extern "C" Matrix_00277E6C func_00277E6C(void *, const Name &);

extern "C" bool func_001AF3CC(Obj_001AF3CC *self, void *a1, void *a2, v4si key, Matrix_00277E6C *out)
{
    if (!self->on) {
        return false;
    }
    if (Eq128(key, D_006D4A00)) {
        *out = self->m;
        return true;
    }
    if (Eq128(key, D_006D4A10)) {
        *out = func_00277E6C(self->unk20, D_00734B30);
        return true;
    }
    return false;
}
