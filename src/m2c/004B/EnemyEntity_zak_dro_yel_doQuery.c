#include "common.h"

/* Returns self + 0x68 when the 16-byte key equals D_006CFC70, else defers to func_0018D02C on the sub-object at +0xA0.
 * pceqw/ppach come from builtins; only nor+sltiu is asm, so the 0/1 flag stays a value and is tested with bnez. */
typedef int v4si __attribute__((mode(V4SI)));
typedef short v8hi __attribute__((mode(V8HI)));

extern v4si D_006CFC70;
extern void *func_0018D02C(u8 *a0, v4si a1);
extern v4si D_006CFC80;
extern void *func_001916D0(u8 *a0, v4si a1);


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




void *EnemyEntity_zak_dro_yel_doQuery(u8 *self, v4si key)
{
    if (Eq128(key, D_006CFC80)) return self + 0x68;
    return func_001916D0(self + 0xA0, key);
}
