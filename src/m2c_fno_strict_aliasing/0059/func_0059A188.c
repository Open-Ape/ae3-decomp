/* matching device: -fno-strict-aliasing preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

/* matching device: min.s */
static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void func_0059A188(void *arg0, void *arg1) {
    f32 temp_f1;
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 0xC);
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
    if (M2C_FIELD(temp_t5, u8 *, 0x3C) == 0) {
        if (M2C_FIELD(M2C_FIELD(temp_t5, void **, 0x20), f32 *, 0x330) >= 35.0f) {
            goto apply;
        }
    } else {
apply: ;
        f32 zero = 0.0f;
        temp_f1 = Min((f32) (M2C_FIELD(temp_t5, f32 *, 0x38) * 100.0f), 50.0f);
        M2C_FIELD(arg1, f32 *, 0x208) = zero;
        M2C_FIELD(arg1, f32 *, 0x214) = zero;
        M2C_FIELD(arg1, f32 *, 0x210) = temp_f1;
        M2C_FIELD(temp_t5, _Bool *, 0x3C) = 1U;
        M2C_FIELD(arg1, f32 *, 0x204) = (f32) (temp_f1 * -0.2f);
        M2C_FIELD(arg1, f32 *, 0x220) = 40.0f;
        M2C_FIELD(arg1, f32 *, 0x224) = 0.5f;
        M2C_FIELD(arg1, f32 *, 0x20C) = (f32) 30.0f;
        M2C_FIELD(arg1, f32 *, 0x218) = 20.0f;
    }
}
