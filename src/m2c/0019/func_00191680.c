#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

extern v4si D_006CE250;
typedef struct { v4si m[4]; } Mtx;
extern v4si D_006D17A0;

static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}



s32 func_00191680(u8 *self, s32 a1, s32 a2, v4si key, Mtx *out)
{
    if (Eq128(key, D_006D17A0)) {
        *out = *(Mtx *)(self + 0x40);
        return 1;
    }
    return 0;
}
