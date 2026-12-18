#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void func_003494F4(u8 **, s128, s128);
extern s128 D_0070C090;
extern s128 D_0070C0B0;

typedef float Vec __attribute__((vector_size(16)));

/* matching device: transfer just the low word from the packed result. */
static inline f32 LowWord(Vec v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

s32 func_00591168(void *arg0, void *arg1, s32 arg2, void *arg3, s32 *arg4) {
    s128 key;
    Vec vector, product, sum;
    s32 result;
    void *actor;

    key = M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s128 *, 0x10);
    if (!EQ128(key, D_0070C090)) {
        int check = EQ128(key, D_0070C0B0);
        /* matching device: preserve the second comparison through the zero return. */
        __asm__ volatile("" : : "r"(check));
        if (!check)
            return 0;
    }
    if (arg1 != NULL) {
        result = 0;
        if (M2C_FIELD(arg1, s32 *, 0x48) == 7) {
            vector = M2C_FIELD(arg3, Vec *, 0);
            actor = M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), void **, 4);
            product = __builtin_mips5900_vmul(15, vector, M2C_FIELD(actor, Vec *, 0xE0), vector);
            sum = __builtin_mips5900_vaddbc(11, product, product, 2, product);
            sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
            if (LowWord(sum) < 0.0f) {
                func_003494F4((u8 **)(actor + 0x3D0), M2C_FIELD(arg3, s128 *, 0x10), (s128)vector);
                result = 1;
                *arg4 = 3;
            }
        }
    } else {
        result = 0;
    }
    return result;
}
