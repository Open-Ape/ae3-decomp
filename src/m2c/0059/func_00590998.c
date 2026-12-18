/* Field names are inferred from access offsets and use. */
#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
f32 func_00344DC4(void *);
typedef struct Body Body;
void func_00349B50(Body **, const char *);
typedef struct { s128 a, b; s32 kind; f32 range, angle, time; } Params;
s32 func_003501C8(void *, Params *, s32, s32);
s32 func_00350F54(s32, s32, void *);
extern M2C_UNK D_0070C408;
extern M2C_UNK D_0070C458;

s32 func_00590998(void *arg0) {
    Params params;
    u8 sp[0x40] __attribute__((aligned(16)));
    u8 *var_s0;
    /* matching device: keep the name buffer in s1. */
    register u8 *var_s1 asm("s1");
    u8 *var_s2;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_t7;
    void *temp_t6;
    void *var_s3;

    var_s3 = arg0;
    var_s0 = M2C_FIELD(arg0, u8 **, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x1A0) - 1;
    M2C_FIELD(arg0, s32 *, 0x1A0) = temp_t7;
    if (temp_t7 == 0) {
        func_00349B50((Body **)(var_s0 + 0x3D0), (const char *)&D_0070C408);
    }
    temp_t7_2 = M2C_FIELD(var_s3, s32 *, 0x19C) - 1;
    M2C_FIELD(var_s3, s32 *, 0x19C) = temp_t7_2;
    if (temp_t7_2 == 0) {
        params.b = M2C_FIELD(var_s0, s128 *, 0xE0);
        params.a = 0;
        params.kind = 8;
        params.range = 25.0f;
        params.angle = 3.1415923f;
        params.time = 24.0f;
        if (func_003501C8(var_s0, &params, 4, 19) == 0) {
            goto block_4;
        }
        var_t7 = 3;
    } else {
block_4:
        var_s2 = M2C_FIELD(var_s3, u8 **, 0x20);
        M2C_FIELD(var_s2, s32 *, 0x8B8) = 0;
        if (M2C_FIELD(var_s3, _Bool *, 0x199) != 0) {
            if (func_00343800(var_s2) == 0) {
                f32 value = func_00344DC4(var_s2);
                var_s0 = (sp + 0x30);
                var_s1 = sp;
                /* matching device: keep both stack pointers live before initialization. */
                __asm__("" : "+r"(var_s1));
                func_0031ADC4(var_s0, 1.0f, value);
                func_00350F54((s32)var_s1, (s32)&D_0070C458, var_s0);
                temp_t6 = M2C_FIELD(func_0031AF8C(func_00344DA0(var_s2), var_s1, 0, 1.0f), void **, 0x140);
                M2C_FIELD(var_s3, _Bool *, 0x199) = 0U;
                M2C_FIELD(temp_t6, s32 *, 0x40) = 1;
            }
        }
        var_t7 = 5;
    }
    return var_t7;
}
