/* matching device: -Os -G0 -fno-expensive-optimizations -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
s32 atexit(void (*)(void));
s32 func_0025C358();
void * func_00290F68();
void func_0036D498();
s32 func_0036D6F4();
s32 func_0050D7B8();
extern s8 D_0072D450;
extern M2C_UNK D_0072D458;
void func_0025D474(void);

s32 func_0025C794(void *arg0)
{
    s32 temp_a1;
    s32 var_s1;
    s32 var_s3;
    s32 var_t7;
    s32 var_v0;
    void *temp_s0;
    void *temp_t5;
    void *temp_v0;

    temp_s0 = func_00290F68(arg0);
    if (D_0072D450 == 0) {
        func_0036D498(&D_0072D458);
        D_0072D450 = 1;
        atexit(&func_0025D474);
    }
    temp_v0 = (void *)func_0036D6F4(&D_0072D458, M2C_FIELD(temp_s0, s32 *, 0x68));
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    var_v0 = 0;
    if (temp_v0 != NULL) {
        temp_a1 = func_0025C358();
        /* matching device: keep the operand in a register here. */
        __asm__("" : "+f"(var_v0));
        /* matching device: preserve the filter across the list length check. */
        __asm__ volatile("" : "+r"(temp_a1) : : "memory");
        var_v0 = 0;
        if (M2C_FIELD(temp_v0, s32 *, 4) > 0) {
            var_s1 = 0;
            var_s3 = 0;
            /* matching device: constrain the lifetime of var_s3. */
            while (0) {}
            do {
                temp_t5 = M2C_FIELD(temp_v0, void **, 0) + (var_s1 * 0x30);
                var_s1 += 1;
                var_t7 = 0;
                if (EQ128((s128) M2C_FIELD(temp_t5, s128 *, 0), (s128) M2C_FIELD(arg0, s128 *, 0)) != 0) {
                    var_t7 = (EQ128((s128) M2C_FIELD(temp_t5, s128 *, 0x10), (s128) M2C_FIELD(arg0, s128 *, 0x10)) != 0) & 0xFF;
                }
                if ((u8)var_t7 != 0) {
                    if ((func_0050D7B8(temp_t5, temp_a1, 0) != 0)) {
                        var_s3 = (var_s3 + 1);
                    }
                }
            } while (var_s1 < M2C_FIELD(temp_v0, s32 *, 4));
            var_v0 = var_s3;
        }
    }
    return var_v0;
}
