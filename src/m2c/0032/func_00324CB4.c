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
    /* matching device: reduce the packed equality mask */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

s128 func_003235C8(void);
s32 func_00323E58(void *);
struct Owner;
struct State *func_00326128(struct Owner *);
void func_003497A8(void *, int);

s32 func_00324CB4(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    temp_s0 = M2C_FIELD(arg0, void **, 0x24);
    temp_s2 = M2C_FIELD(temp_s1, void **, 4);
    s128 key = func_003235C8();
    if ((Eq128((s128) M2C_FIELD(temp_s0, s128 *, 0x10), key) == 0) && (func_00323E58(temp_s2) != 0)) {
        if (M2C_FIELD(temp_s2, f32 *, 0x18) > 0.0f) {
#ifdef VERSION_SCPS_15096
            func_003497A8(temp_s1 + 0x3D0, 0x26);
#else
            func_003497A8(temp_s1 + 0x3D0, 0x27);
#endif
        }
        return (s32)func_00326128(temp_s1);
    }
    return 0;
}
