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

void Octaword_fromText(void *, const void *);
extern u8 D_00692030[];
extern u8 D_006920C0[];

void **func_0029B8F8(void *arg0) {
    s128 sp[2];
    s32 var_t5;
    s32 var_t5_2;
    u32 var_s2;
    u32 var_s2_2;
    void **temp_s0;
    void **temp_s0_2;
    void **var_v0;

    var_s2 = 0;
loop_1:
    temp_s0 = (void **)(D_006920C0 + var_s2 * 0x18);
    var_s2 += 1;
    Octaword_fromText(sp, *temp_s0);
    var_v0 = temp_s0;
    var_t5 = 0;
    if (Eq128(sp[0], (s128) M2C_FIELD(arg0, s128 *, 0)) != 0) {
        var_t5 = Eq128(sp[1], (s128) M2C_FIELD(arg0, s128 *, 0x10)) != 0;
    }
    if (!(var_t5 & 0xFF)) {
        if (var_s2 >= 9U) {
            var_s2_2 = 0;
loop_6:
            temp_s0_2 = (void **)(D_00692030 + var_s2_2 * 0x18);
            var_s2_2 += 1;
            Octaword_fromText(sp, *temp_s0_2);
            var_v0 = temp_s0_2;
            var_t5_2 = 0;
            if (Eq128(sp[0], (s128) M2C_FIELD(arg0, s128 *, 0)) != 0) {
                var_t5_2 = Eq128(sp[1], (s128) M2C_FIELD(arg0, s128 *, 0x10)) != 0;
            }
            if (!(var_t5_2 & 0xFF)) {
                if (var_s2_2 >= 3U) {
                    var_v0 = NULL;
                } else {
                    goto loop_6;
                }
            }
        } else {
            goto loop_1;
        }
    }
    return var_v0;
}
