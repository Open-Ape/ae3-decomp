#include "common.h"

/* Returns self when the 32-byte name matches the lazily built static name (Octaword_fromText builds it on first use).
 * Two 16-byte compares: pceqw/ppach as builtins, nor/sltiu as asm so the second result is tested with sltu != 0. */
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

typedef struct {
    v4si a;
    v4si b;
} Name32;

extern s8 D_0072C7F0;      /* guard */
extern Name32 D_00771D70;  /* static name */
extern char D_006CDA00[];  /* its string */

s32 Octaword_fromText(Name32 *, char *);


static inline Name32 *getRef(void)
{
    if (!D_0072C7F0) {
        Octaword_fromText(&D_00771D70, D_006CDA00);
        D_0072C7F0 = 1;
    }
    return &D_00771D70;
}


static inline s64 Eq128(v4si a, v4si b)
{
    v4si eq = __builtin_mips5900_pceqw(a, b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)eq);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s64 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}





void *func_0049E61C(void *self, Name32 *name)
{
    Name32 *ref = getRef();
    s64 ok = Eq128(name->a, ref->a) && Eq128(name->b, ref->b);
    return ok ? self : 0;
}
