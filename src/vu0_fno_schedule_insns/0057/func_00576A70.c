/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void *func_0020B3F4(void *, void *);
s32 func_0020B470(void *);
float func_004748AC(s128, s128);

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
void func_00576A70(void *arg0, s128 arg1, s32 arg2, s128 arg3) {
    f32 temp_f20;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf2;
    void *temp_s3;
    s32 var_t7;

    temp_s3 = arg0 + 0x14;
    if (func_0020B470(temp_s3) != 0) {
        temp_vf2 = EE_qmtc2_ni(arg3);
        if (M2C_FIELD(arg0, u8 *, 0x30) != 0) {
            temp_vf1 = EE_vsub_xyzw(temp_vf2, EE_qmtc2_ni(arg1));
            temp_f20 = func_004748AC(EE_qmfc2_ni(temp_vf1), EE_qmfc2_ni(temp_vf1));
            temp_vf1_2 = EE_vsub_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x20), EE_qmtc2_ni(arg1));
            /* matching device: separate adjacent operations. */
            __asm__ volatile("" : : : "memory");
            f32 test = func_004748AC(EE_qmfc2_ni(temp_vf1_2), EE_qmfc2_ni(temp_vf1_2));
            var_t7 = temp_f20 < test;
            if (var_t7 & 0xFF) {
                goto block_6;
            }
        } else {
            goto block_6;
        }
    } else {
block_6:
        func_0020B3F4(temp_s3, (void *)arg2);
        M2C_FIELD(arg0, s128 *, 0x20) = arg3;
        M2C_FIELD(arg0, _Bool *, 0x30) = 1U;
    }
}
