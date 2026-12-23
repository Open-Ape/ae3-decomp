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

typedef struct Str64 {
    u128 q[4];
} Str64;

typedef struct boss_Dragon {
    u8 pad0[0xE0];
    s32 idE0;
} boss_Dragon;

extern v4si D_006C2850;
extern char D_006C2690[];
extern s32 func_0010F894(s32);
extern void func_00105710(Str64 *, s32, const char *);

s32 boss_Dragon_getMatrix(boss_Dragon *self, v4si key, Str64 *out)
{
    if (Eq128(key, D_006C2850)) {
        Str64 buf;
        func_00105710(&buf, func_0010F894(self->idE0), D_006C2690);
        *out = buf;
        return 1;
    }
    return 0;
}
