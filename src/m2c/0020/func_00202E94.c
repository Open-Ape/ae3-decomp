#include "common.h"
#include "m2c_macros.h"
typedef int PackedWords __attribute__((vector_size(16)));

static inline _Bool Eq128(u128 a, u128 b)
{
    PackedWords t = __builtin_mips5900_pceqw((PackedWords)a, (PackedWords)b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

s32 func_0020299C(void);
void *func_002029C0(void *, s32);
extern void *D_006477E8;

s32 func_00202E94(s32 arg0) {
    s128 sp[2];
    s32 var_s1;
    s32 var_v0;
    void *temp_s0;

    var_s1 = 0;
    if (func_0020299C() == 0) {
        temp_s0 = D_006477E8;
        func_002029C0(sp, arg0);
        var_v0 = 0;
        if (Eq128((s128) M2C_FIELD(temp_s0, s128 *, 0x10), sp[0]) != 0) {
            var_v0 = Eq128((s128) M2C_FIELD(temp_s0, s128 *, 0x20), sp[1]) != 0;
        }
        var_s1 = var_v0 ^ 1;
    }
    return var_s1;
}
